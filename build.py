#!/usr/bin/env python3
"""Build and sign WorldsCollide.Core for the OS this runs on.

    python3 build.py debug
    python3 build.py release
    python3 build.py debug --no-sign

Settings come from the environment, or from environ.env (never commit it).
See environ.env.example.
"""
import argparse
import os
import platform
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CORE = ROOT / "Source" / "WorldsCollideCore"
SYSTEM = platform.system()  # "Windows", "Linux" or "Darwin"

PLATFORMS = {
    # system: (folder name Unreal uses, extension)
    "Windows": ("Win64", "dll"),
    "Linux": ("Linux", "so"),
    "Darwin": ("Mac", "dylib"),
}


def fail(message):
    sys.exit(f"error: {message}")


def run(command, **kwargs):
    print("  " + " ".join(str(c) for c in command))
    try:
        subprocess.run([str(c) for c in command], check=True, **kwargs)
    except FileNotFoundError:
        fail(f"'{command[0]}' was not found on PATH")
    except subprocess.CalledProcessError as error:
        # Do not print the command again: it can contain a key password.
        fail(f"'{Path(str(command[0])).name}' failed with exit code {error.returncode}")


def load_env_file():
    path = ROOT / "environ.env"
    if not path.exists():
        return
    for line in path.read_text(encoding="utf-8-sig").splitlines():
        line = line.strip()
        if line and not line.startswith("#") and "=" in line:
            key, value = line.split("=", 1)
            value = value.strip().strip("\"'")
            if value:
                os.environ.setdefault(key.strip(), value)  # real environment wins


# --- compiling ---------------------------------------------------------------

def compile_library(config, output, objects_dir):
    c_sources = sorted((CORE / "src").rglob("*.c"))
    cpp_sources = sorted((CORE / "src").rglob("*.cpp"))
    includes = [CORE / "include", CORE / "src"]
    release = config == "Release"
    objects = []

    for source in c_sources + cpp_sources:
        is_c = source.suffix == ".c"
        name = "_".join(source.relative_to(CORE).with_suffix("").parts)
        if SYSTEM == "Windows":
            obj = objects_dir / f"{name}.obj"
            command = ["cl", "/nologo", "/c", "/utf-8", "/DWC_CORE_BUILD"]
            command += ["/std:clatest"] if is_c else ["/std:c++latest", "/EHsc"]
            command += ["/O2", "/MD", "/DNDEBUG"] if release else ["/Od", "/MDd", "/Zi"]
            command += [f"/I{path}" for path in includes]
            command += [f"/Fo{obj}", f"/Fd{objects_dir / name}.pdb", source]
        else:
            obj = objects_dir / f"{name}.o"
            compiler = os.environ.get("CC", "cc") if is_c else os.environ.get("CXX", "c++")
            standard = "-std=c2x" if is_c else "-std=c++2c"  # C23 / C++26
            command = [compiler, standard, "-c", "-fPIC", "-fvisibility=hidden", "-Wall", "-DWC_CORE_BUILD"]
            command += ["-O2", "-DNDEBUG"] if release else ["-O0", "-g"]
            if SYSTEM == "Darwin":
                command += ["-arch", "arm64", "-arch", "x86_64"]
            command += [f"-I{path}" for path in includes]
            command += [source, "-o", obj]
        run(command)
        objects.append(obj)

    if SYSTEM == "Windows":
        run(["link", "/nologo", "/DLL", "/DEBUG", f"/OUT:{output}",
             f"/IMPLIB:{objects_dir / output.stem}.lib", f"/PDB:{output.with_suffix('.pdb')}", *objects])
    else:
        command = [os.environ.get("CXX", "c++"), "-shared", *objects, "-o", output]
        if SYSTEM == "Darwin":
            command += ["-arch", "arm64", "-arch", "x86_64", f"-Wl,-install_name,@rpath/{output.name}"]
        else:
            command += ["-Wl,--no-undefined", "-ldl"]
        run(command)


# --- signing -----------------------------------------------------------------

def local_key(variable, default):
    path = Path(os.environ.get(variable) or ROOT / default).expanduser()
    return path if path.is_file() else None


def find_signtool():
    found = shutil.which("signtool")
    if found:
        return found
    kits = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Windows Kits" / "10" / "bin"
    candidates = sorted(kits.glob("*/x64/signtool.exe"))
    if not candidates:
        fail("signtool.exe not found; install the Windows SDK")
    return candidates[-1]


def apple_identity(variable, prefix):
    """Identity named in `variable`, else the only keychain identity of that kind."""
    wanted = os.environ.get(variable)
    listing = subprocess.run(["security", "find-identity", "-v", "-p", "codesigning"],
                             capture_output=True, text=True, check=True).stdout
    names = sorted({line.split('"')[1] for line in listing.splitlines() if '"' in line})
    matches = [n for n in names if n.startswith(prefix) and (not wanted or wanted in n)]
    if len(matches) > 1:
        fail(f"several '{prefix}' identities found; set {variable} to one of: {', '.join(matches)}")
    return matches[0] if matches else None


def openssl_sign(library, key, password_variable):
    """Linux has no built-in library signing, so write a detached signature."""
    command = ["openssl", "dgst", "-sha256", "-sign", key]
    if os.environ.get(password_variable):
        command += ["-passin", f"env:{password_variable}"]
    run([*command, "-out", f"{library}.sig", library])


def sign_debug(library):
    """Sign with a key on this machine. Returns False if there is none."""
    if SYSTEM == "Darwin":
        # A named identity can be any certificate, including a self-signed one.
        identity = os.environ.get("WC_DEBUG_IDENTITY") or apple_identity("WC_DEBUG_IDENTITY", "Apple Development")
        if not identity:
            return False
        run(["codesign", "--force", "--sign", identity, library])
        run(["codesign", "--verify", "--strict", library])
    elif SYSTEM == "Windows":
        key = local_key("WC_DEBUG_KEY", "signing/debug.pfx")
        if not key:
            return False
        command = [find_signtool(), "sign", "/fd", "SHA256", "/f", key]
        if os.environ.get("WC_DEBUG_KEY_PASSWORD"):
            command += ["/p", os.environ["WC_DEBUG_KEY_PASSWORD"]]
        run([*command, library])
    else:
        key = local_key("WC_DEBUG_KEY", "signing/debug.pem")
        if not key:
            return False
        openssl_sign(library, key, "WC_DEBUG_KEY_PASSWORD")
    return True


def sign_release(library):
    if SYSTEM == "Darwin":
        identity = apple_identity("WC_APPLE_IDENTITY", "Developer ID Application")
        if not identity:
            fail("no 'Developer ID Application' certificate in your keychain")
        run(["codesign", "--force", "--timestamp", "--options", "runtime", "--sign", identity, library])
        run(["codesign", "--verify", "--strict", library])
    elif SYSTEM == "Windows":
        vault = os.environ.get("WC_AZURE_VAULT_URL")
        certificate = os.environ.get("WC_AZURE_CERT_NAME")
        if not vault or not certificate:
            fail("set WC_AZURE_VAULT_URL and WC_AZURE_CERT_NAME")
        # The key never leaves Key Vault. -kvm takes credentials from the Azure
        # environment variables or `az login`, so no secret is on the command line.
        run(["AzureSignTool", "sign", "-kvu", vault, "-kvc", certificate, "-kvm",
             "-fd", "sha256", "-tr", "http://timestamp.digicert.com", "-td", "sha256", library])
    else:
        key = local_key("WC_LINUX_RELEASE_KEY", "signing/release.pem")
        if not key:
            fail("no release key; set WC_LINUX_RELEASE_KEY")
        openssl_sign(library, key, "WC_LINUX_RELEASE_KEY_PASSWORD")


def main():
    parser = argparse.ArgumentParser(description="Build and sign WorldsCollide.Core")
    parser.add_argument("config", choices=["debug", "release"], nargs="?", default="debug")
    parser.add_argument("--no-sign", action="store_true", help="skip signing")
    args = parser.parse_args()

    if SYSTEM not in PLATFORMS:
        fail(f"unsupported OS: {SYSTEM}")
    if SYSTEM == "Windows" and not shutil.which("cl"):
        fail("run this from an 'x64 Native Tools Command Prompt for VS'")
    load_env_file()

    config = args.config.capitalize()
    folder, extension = PLATFORMS[SYSTEM]
    name = f"WorldsCollide.Core.{config}.{extension}"
    out_dir = ROOT / "Binaries" / "Core" / folder
    work_dir = ROOT / "Intermediate" / "Core" / folder / config
    for directory in (out_dir, work_dir):
        directory.mkdir(parents=True, exist_ok=True)

    # Build and sign in the work folder, so a failed signing leaves nothing
    # unsigned where the game would load it.
    staged = work_dir / name
    Path(f"{staged}.sig").unlink(missing_ok=True)
    compile_library(config, staged, work_dir)

    if args.no_sign:
        print("warning: not signed (--no-sign)")
    elif config == "Release":
        sign_release(staged)
    elif not sign_debug(staged):
        print("warning: no local signing key found, debug library is NOT signed")

    final = out_dir / name
    Path(f"{final}.sig").unlink(missing_ok=True)
    for extra in (staged, Path(f"{staged}.sig"), staged.with_suffix(".pdb")):
        if extra.exists():
            os.replace(extra, out_dir / extra.name)
    print(f"built {final.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
