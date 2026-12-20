// Entry point for ui_rust.dll (see UI/ui_rust.gdextension: entry_symbol = "gdext_rust_init").
use godot::prelude::*;

struct UiRustExtension;

#[gdextension]
unsafe impl ExtensionLibrary for UiRustExtension {}
