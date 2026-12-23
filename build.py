#!/usr/bin/env python3
"""Build and sign WorldsCollide.Core for Windows, Linux and macOS.

    python3 build.py debug
    python3 build.py release
    python3 build.py debug --no-sign
    python3 build.py debug --target all      # every OS from this machine
    python3 build.py debug --game            # core, then the Unreal project (this OS only)

Other operating systems are cross-compiled with Zig (pip install ziglang).

Settings come from the environment, or from environ.env (never commit it).
See environ.env.example.
"""
import argparse
import os
import platform
import shutil
import struct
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
TARGETS = {"windows": "Windows", "linux": "Linux", "mac": "Darwin"}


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


# --- cross compiling ---------------------------------------------------------

def find_zig():
    venv = ROOT / ".venv" / ("Scripts/python.exe" if SYSTEM == "Windows" else "bin/python")
    for python in (sys.executable, venv):
        if Path(python).exists() and subprocess.run(
                [str(python), "-m", "ziglang", "version"], capture_output=True).returncode == 0:
            return [python, "-m", "ziglang"]
    if shutil.which("zig"):
        return ["zig"]
    fail("cross-compiling needs Zig: python3 -m venv .venv && .venv/bin/pip install ziglang")


def zig_build(zig, triple, config, output, objects_dir):
    """Compile and link one architecture for another OS."""
    objects_dir.mkdir(parents=True, exist_ok=True)
    release = config == "Release"
    flags = ["-target", triple, "-fno-sanitize=undefined"]
    flags += ["-O2", "-DNDEBUG"] if release else ["-O0", "-g"]
    if "windows" not in triple:
        flags.append("-fPIC")
    objects = []
    for source in sorted((CORE / "src").rglob("*.c")) + sorted((CORE / "src").rglob("*.cpp")):
        is_c = source.suffix == ".c"
        obj = objects_dir / ("_".join(source.relative_to(CORE).with_suffix("").parts) + ".o")
        run([*zig, "cc" if is_c else "c++", "-std=c2x" if is_c else "-std=c++2c", "-c", "-Wall",
             "-fvisibility=hidden", "-DWC_CORE_BUILD", *flags,
             f"-I{CORE / 'include'}", f"-I{CORE / 'src'}", source, "-o", obj])
        objects.append(obj)
    command = [*zig, "c++", "-shared", *flags, *objects, "-o", output]
    if "macos" in triple:
        command.append(f"-Wl,-install_name,@rpath/{output.name}")
    run(command)


def write_universal(slices, output):
    """Combine per-architecture dylibs into one universal file (what `lipo` does)."""
    align = 14  # 16 KiB
    header = struct.pack(">II", 0xCAFEBABE, len(slices))
    body = []
    offset = 1 << align
    for (cpu_type, cpu_subtype), path in slices:
        data = path.read_bytes()
        header += struct.pack(">IIIII", cpu_type, cpu_subtype, offset, len(data), align)
        padded = data.ljust((len(data) + (1 << align) - 1) >> align << align, b"\0")
        body.append(padded)
        offset += len(padded)
    output.write_bytes(header.ljust(1 << align, b"\0") + b"".join(body))


def cross_compile(target, config, output, objects_dir):
    zig = find_zig()
    if target == "Windows":
        zig_build(zig, "x86_64-windows-gnu", config, output, objects_dir)
    elif target == "Linux":
        zig_build(zig, "x86_64-linux-gnu.2.28", config, output, objects_dir)
    else:
        slices = []
        for arch, cpu in (("aarch64", (0x0100000C, 0)), ("x86_64", (0x01000007, 3))):
            part = objects_dir / arch / output.name
            zig_build(zig, f"{arch}-macos.11.0", config, part, objects_dir / arch)
            slices.append((cpu, part))
        write_universal(slices, output)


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


# --- Unreal ------------------------------------------------------------------

def unreal_build_script():
    """Unreal's build script for this OS, from UE_ROOT (default ~/UnrealEngine)."""
    root = Path(os.environ.get("UE_ROOT") or Path.home() / "UnrealEngine").expanduser()
    script = root / "Engine" / "Build" / "BatchFiles" / {
        "Windows": "Build.bat", "Linux": "Linux/Build.sh", "Darwin": "Mac/Build.sh"}[SYSTEM]
    if not script.is_file():
        fail(f"Unreal Engine not found at {root}; set UE_ROOT")
    return script


def build_game(script, config):
    # Debug: the editor, which loads the Debug core.
    # Release: the Shipping game, which loads the Release core. This compiles it; it does not package it.
    name, unreal_config = (("WorldsCollide", "Shipping") if config == "Release"
                           else ("WorldsCollideEditor", "Development"))
    command = [script, name, PLATFORMS[SYSTEM][0], unreal_config,
               f"-project={ROOT / 'WorldsCollide.uproject'}", "-waitmutex"]
    if SYSTEM == "Linux":
        command.append("-NoUBA")  # UBA fails the link step ("cannot open rm") on Debian
    run(command)


def build(target, config, no_sign):
    cross = target != SYSTEM
    folder, extension = PLATFORMS[target]
    name = f"WorldsCollide.Core.{config}.{extension}"
    out_dir = ROOT / "Binaries" / "Core" / folder
    work_dir = ROOT / "Intermediate" / "Core" / folder / config
    for directory in (out_dir, work_dir):
        directory.mkdir(parents=True, exist_ok=True)

    if cross and config == "Release" and target != "Linux" and not no_sign:
        fail(f"a signed {folder} release must be built on that OS; use --no-sign for a test build")
    if not cross and target == "Windows" and not shutil.which("cl"):
        fail("run this from an 'x64 Native Tools Command Prompt for VS'")

    # Build and sign in the work folder, so a failed signing leaves nothing
    # unsigned where the game would load it.
    staged = work_dir / name
    Path(f"{staged}.sig").unlink(missing_ok=True)
    if cross:
        cross_compile(target, config, staged, work_dir)
    else:
        compile_library(config, staged, work_dir)

    if no_sign:
        print("warning: not signed (--no-sign)")
    elif cross and target == "Linux" and config == "Release":
        key = local_key("WC_LINUX_RELEASE_KEY", "signing/release.pem")
        if not key:
            fail("no release key; set WC_LINUX_RELEASE_KEY")
        openssl_sign(staged, key, "WC_LINUX_RELEASE_KEY_PASSWORD")
    elif cross:
        # signtool and codesign only exist on their own OS.
        key = local_key("WC_DEBUG_KEY" if SYSTEM == "Linux" else "", "signing/debug.pem")
        if key and shutil.which("openssl"):
            openssl_sign(staged, key, "")
            print(f"note: wrote a detached .sig only; build on {folder} for a native signature")
        else:
            print(f"warning: {name} is NOT signed")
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


def main():
    parser = argparse.ArgumentParser(description="Build and sign WorldsCollide.Core")
    parser.add_argument("config", choices=["debug", "release"], nargs="?", default="debug")
    parser.add_argument("--target", choices=[*TARGETS, "all"], help="default: this OS")
    parser.add_argument("--no-sign", action="store_true", help="skip signing")
    parser.add_argument("--game", action="store_true", help="also build the Unreal project (this OS only)")
    args = parser.parse_args()

    if SYSTEM not in PLATFORMS:
        fail(f"unsupported OS: {SYSTEM}")
    load_env_file()

    if args.target == "all":
        targets = list(TARGETS.values())
    else:
        targets = [TARGETS[args.target] if args.target else SYSTEM]
    script = None
    if args.game:
        if targets != [SYSTEM]:
            fail("--game only builds for this OS; drop --target")
        script = unreal_build_script()  # fail before building anything
    for target in targets:
        build(target, args.config.capitalize(), args.no_sign)
    if script:
        build_game(script, args.config.capitalize())


if __name__ == "__main__":
    main()
