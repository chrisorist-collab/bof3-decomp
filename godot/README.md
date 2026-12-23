# Godot host — Phase 2

A small Godot 4.8 C++ extension that verifies native library loading and class registration. The scene displays the native bridge's status. It does not load the game runtime, game media or platform stubs.

## Build

Requirements: Godot 4.8 stable, CMake 3.24+, Ninja, Python 3 and an x86-64 C++17 compiler. On Windows use an x64 Visual Studio Developer PowerShell (MSVC). On Linux use GCC or Clang. The first configure requires internet access to retrieve the verified godot-cpp source archive (10.0.1-stable, commit `7d69bf214ce5f4bd2a75ce9047f606bdd536e679`); subsequent builds reuse the local dependency. CMake FetchContent verifies the SHA-256 of the archive. The small binding profile accelerates the scaffold build; expand it only when later host features need more Godot classes.

From the repository root:

```powershell
cmake -S . -B build/godot-debug -G Ninja -DBUILD_GODOT_EXTENSION=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build/godot-debug --target bof3_host --parallel
```

On Windows with the installed Visual Studio CMake generator, the validated alternative is:

```powershell
cmake -S . -B build/godot-vs -A x64 -DBUILD_GODOT_EXTENSION=ON
cmake --build build/godot-vs --config Debug --target bof3_host --parallel
```

This optional root configuration builds only the Godot host. The existing PS1/native build and presets remain unchanged when the option is omitted; use separate build directories. Alternatively configure directly with `cmake -S godot -B build/godot-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug`.

Output: `godot/project/bin/bof3_host.debug.dll` on Windows, or `bof3_host.debug.so` on Linux. The dependency checkout, project cache, local builds and binaries are ignored.

## Open and verify

With Godot on PATH (otherwise use the full path to its executable; on Windows use the console executable for logged output), run:

```powershell
godot --headless --editor --path godot/project --quit-after 120
godot --headless --path godot/project --quit-after 120 -- --smoke-test
```

The first command scans and registers the extension in a fresh project; the second runs the scene. A passing check requires exit code zero **and** the line `PHASE2_GDEXTENSION_OK`. The debug build and both commands passed on Windows x64 MSVC in the [Phase 2 validation run](https://github.com/chrisorist-collab/bof3-decomp/actions/runs/51211800838) and locally on Linux x86-64. This confirms that Godot instantiated `BOF3RuntimeNode` and called the C++ bridge methods. It does not prove runtime/game integration. The bounded editor command is used instead of `--import`, which aborted on first discovery during Linux headless testing in this environment.

To open the editor normally:

```powershell
godot --editor --path godot/project
```

The main scene's status should be "Native host bridge loaded. Runtime not attached."

A release extension can be configured separately with `-DGODOTCPP_TARGET=template_release -DCMAKE_BUILD_TYPE=Release`, using a distinct CMake build directory. It generates `bof3_host.release.dll` or `bof3_host.release.so` as declared in the manifest. Windows export is reserved for Phase 6.

## Integration boundary

`bridge/register_types.cpp` registers the native node through godot-cpp. `bridge/runtime_node.cpp` provides only a version/status probe. `project/main.gd` handles display and the smoke assertion, not game logic. An authorized separately supplied native runtime with a supported host interface is required in Phase 3; the existing Classic-specific module is not linked to the scaffold.
