# Worlds Collide (Unreal Engine 5)

## Layout
- `Source/WorldsCollideCore/`: the core library (C++26 / C23, no engine dependencies); `include/` is its C interface
- `Source/WorldsCollide/Skills/`: Unreal wrapper for the skill tree
- `Source/WorldsCollide/UI/`: start menu

## Build the core first
    python3 build.py debug      # or: release

Output: `Binaries/Core/<Win64|Linux|Mac>/WorldsCollide.Core.<Debug|Release>.<dll|so|dylib>`.
The game loads Release in Shipping builds and Debug otherwise. 
To build for another OS, install Zig once, then pass `--target windows|linux|mac|all`:

    python3 -m venv .venv && .venv/bin/pip install ziglang
    python3 build.py debug --target all

Cross-built debug libraries get only a detached `.sig`, not a Windows or Apple signature.
Signed Windows and macOS releases must be built on those systems.

| | Debug (unsigned with a warning if no key) | Release (fails if it cannot sign) |
|---|---|---|
| Windows | `signing/debug.pfx` | Azure Key Vault through [AzureSignTool](https://github.com/vcsjones/AzureSignTool) |
| macOS | "Apple Development" identity | "Developer ID Application" certificate |
| Linux | `signing/debug.pem`, writes `.sig` | `signing/release.pem`, writes `.sig` |

Settings: see `environ.env.example`. A Linux debug key:

    mkdir -p signing && openssl genrsa -out signing/debug.pem 3072

Needs: Visual Studio C++ tools (Windows, run from the x64 Native Tools prompt), Xcode tools (macOS) or g++ (Linux).

## Build the game
    python3 build.py debug --game      # core + editor
    python3 build.py release --game    # core + Shipping game (compiled, not packaged)

`--game` builds for the OS you are on only. Set `UE_ROOT` if the engine is not in `~/UnrealEngine`.

## Running Unreal's build by hand (Linux)
With `UE` set to your Unreal Engine folder:

    "$UE/Engine/Build/BatchFiles/Linux/Build.sh" WorldsCollideEditor Linux Development -project="$PWD/WorldsCollide.uproject" -waitmutex -NoUBA
    "$UE/Engine/Binaries/Linux/UnrealEditor" "$PWD/WorldsCollide.uproject"

`-NoUBA` works around a link step failure ("cannot open rm") seen on Debian 13.

The start menu appears on Play. "Start Game" loads `/Game/Maps/Game`, which you still need to create.
