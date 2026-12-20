#!/usr/bin/env python
import os

# Pulls in godot-cpp's build setup (platform, target, arch, flags, ...).
base_env = SConscript("godot-cpp/SConstruct")


def collect(root, exts):
    # SCons' Glob() is not recursive, so walk the tree.
    found = []
    for dirpath, _, files in os.walk(root):
        for f in files:
            if f.endswith(exts):
                found.append(os.path.join(dirpath, f))
    return found


def make_library(name, sources, include_dirs, variant_dir):
    env = base_env.Clone()
    env.Append(CPPPATH=include_dirs)
    # Separate object dirs: both DLLs compile in the same SCons run and must
    # not share intermediate files.
    env.VariantDir(variant_dir, ".", duplicate=0)
    objs = [variant_dir + "/" + s.replace("\\", "/") for s in sources]
    return env.SharedLibrary(
        "bin/lib{}{}{}".format(name, env["suffix"], env["SHLIBSUFFIX"]),
        source=objs,
    )


# --- core.dll : game logic (C++), loaded via core.gdextension ---------------
core_sources = collect("core", (".cpp", ".c")) + ["main.cpp"]
core = make_library("core", core_sources, ["core/", "."], "build/core")

# --- ui_cpp.dll : C++ UI code, loaded via UI/ui_cpp.gdextension -------------
# (ui_rust.dll is built by cargo from UI/src/rust, see build.ps1)
ui_sources = collect("UI/src/cpp", (".cpp", ".c"))
ui_cpp = make_library("ui_cpp", ui_sources, ["core/", "UI/src/cpp"], "build/ui_cpp")

Default(core, ui_cpp)
