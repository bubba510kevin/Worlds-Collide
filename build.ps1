# Builds all three DLLs: core.dll, ui_cpp.dll (SCons) and ui_rust.dll (cargo).
# Usage: ./build.ps1 [-Target debug|release]
param([ValidateSet("debug", "release")][string]$Target = "debug")

$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

scons platform=windows target=template_$Target -j8
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

$cargoArgs = @("build", "--manifest-path", "UI/src/rust/Cargo.toml")
if ($Target -eq "release") { $cargoArgs += "--release" }
cargo @cargoArgs
exit $LASTEXITCODE
