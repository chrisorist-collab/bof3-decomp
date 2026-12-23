# BOF3 Godot host

The Windows x64 build runs the native game inside Godot 4.8. The GDExtension starts one Classic session on a dedicated thread. Godot displays the native framebuffer and supplies port-one input. Classic retains timing, SDL audio, disc access and memory cards. The extension can also load without the runtime on Windows and Linux for a media-free smoke check.

## Build the extension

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

The main scene offers disc selection after the Phase 4 DLLs are built.

A release extension can be configured separately with `-DGODOTCPP_TARGET=template_release -DCMAKE_BUILD_TYPE=Release`, using a distinct CMake build directory. It generates `bof3_host.release.dll` or `bof3_host.release.so` as declared in the manifest. Windows export is reserved for Phase 6.

## Build the Windows runtime

Use a separate Classic checkout at the tested revision. These commands run in an x64 Visual Studio Developer PowerShell from the fork root. The Classic preset requires CMake 3.28 or newer, Ninja, MSVC with C++23 support and Python 3.12+ with PyYAML. Use an empty sibling path for the clone. Keep this fork and Classic separate.

```powershell
$fork = (Get-Location).Path
git clone --no-checkout https://github.com/raulcorreia7/bof3-classic.git ../classic
Push-Location ../classic
git checkout --detach 95718672cd36eeeb10e1e570a7255a75f9558ba4
git submodule update --init --depth 1
python -m venv build/py
& ./build/py/Scripts/python.exe -m pip install PyYAML==6.0.3
cmake --preset windows-x64-msvc -B build/godot `
  "-DPython3_EXECUTABLE=$PWD/build/py/Scripts/python.exe" `
  "-DFETCHCONTENT_SOURCE_DIR_DECOMP=$fork" `
  "-DCMAKE_PROJECT_bof3-classic_INCLUDE=$fork/godot/runtime/classic.cmake"
cmake --build build/godot --target bof3_game_hosted --parallel 8
Pop-Location
```

The optional [CMake include](runtime/classic.cmake) adds two targets after Classic defines its libraries. It reuses the fork's native objects and Classic's module entry point. The hosted module imports its platform symbols from the provider DLL. Stock `game.dll` imports those symbols from the standalone executable and cannot be substituted. No Classic checkout edits are required.

The three debug host files in `godot/project/bin/` are `bof3_host.debug.dll`, `bof3_runtime.dll` and `bof3_game_hosted.dll`. Keep these local. Rebuild both runtime DLLs together when changing the Classic revision or native code.

## Run and test on Windows

Run the editor scan above once, then press **F5**. Choose **Open Disc Image** for your own US CUE or raw MODE2/2352 BIN track, or **Open Extracted Folder** for a complete extracted disc. You can also pass an absolute path after `--`. Close the Godot window or press **Escape** to end the session. When launched without command-line media, Escape returns to disc selection.

```powershell
$disc = (Resolve-Path 'D:/path/to/your/disc.cue').Path
godot --path godot/project -- "$disc"
```

For repeated editor playtests, create a local `godot/project/override.cfg`. Git ignores this file. An explicit command-line disc path takes precedence.

```ini
[bof3]
playtest/disc_path="D:/path/to/your/extracted-disc"
```

Use the arrow keys to move, Enter for Start, Backspace for Select, and Z/X/A/S for Cross/Circle/Square/Triangle. Q/W map to L1/R1, 1/2 to L2/R2, and 3/4 to L3/R3. Godot also accepts a standard mapped controller with its D-pad or left stick for directions. Input clears when the game window loses focus.

The short test below loads the real module and expects Classic to reject invalid media. The full test uses a disc and also verifies RGB frame delivery from Classic's windowless software renderer. Run these commands in a fresh shell to keep the test overrides separate from normal play.

```powershell
$env:BOF3_SAVE_DIR = (New-Item -Type Directory -Force build/test-saves).FullName
$env:SDL_AUDIO_DRIVER = 'dummy'
$env:BOF3_RENDERER = 'software'
$env:BOF3_RETAIL_TITLE_TIMING = '1'
godot --headless --path godot/project --script res://test_lifecycle.gd
godot --headless --path godot/project --max-fps 30 --script res://test_lifecycle.gd -- "$disc"
```

Require exit code zero and `PHASE3_INVALID_MEDIA_OK` for the short check. The full check must also print `PHASE3_LIFECYCLE_OK`. It covers single ownership, cancellation during startup, native VBlank progress while Godot processes frames, repeated stop, restart and removal of a live node. Dummy audio does not test audible output.

## Lifecycle

[BOF3RuntimeNode](bridge/runtime_node.cpp) exposes bridge API 3. Call `start_runtime(disc)` on a node in the tree. A true result means startup was accepted. Poll `runtime_state()` for `starting`, `running`, `stopping`, `exited` or `failed`. Running requires a native VBlank. Inspect `runtime_vsync()`, `bridge_status()` and `runtime_exit_code()` for progress and diagnostics. Call `request_stop()` to stop cooperatively.

The worker uses the [versioned C interface](runtime/lifecycle.h) to initialize Classic, run one Classic pacer iteration per tick with the port-one pad state and shut down. It never calls Godot. Godot sends the pad mask with `set_pad_buttons()` and updates a nearest-filtered texture from `take_video_frame()` in a 4:3 area. Audio and memory cards use the Classic backends, including `BOF3_SAVE_DIR` for isolated saves. Node removal joins the worker before unloading the provider. Classic's platform state is process-wide, so concurrent sessions are rejected.
