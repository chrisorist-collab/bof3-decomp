# BOF3 Godot host

The Windows x64 build runs the native game inside Godot 4.8. The GDExtension starts one Classic session on a dedicated thread. Godot displays the native framebuffer and supplies port-one input. Classic retains timing, SDL audio, disc access and memory cards. The extension can also load without the runtime on Windows and Linux for a media-free smoke check.

See the [Milestone 4 closeout](ONLINE-ACCOUNTS-AND-SAVES.md#closeout-and-follow-up-coverage) for the accepted ONLINE build and the [Milestone 5 specification](AREA-EMI-EDITOR.md) for the standalone Area EMI Editor.

## Current Windows development workflow

From the existing checkout, run:

```powershell
.\godot\scripts\Build-Windows.bat
```

This discovers the installed MSVC toolchain and reuses the debug, release and Classic caches. Set BOF3_GODOT, BOF3_GODOT_TEMPLATE and BOF3_CLASSIC_ROOT if their installed paths differ from the sibling godot48/classic defaults. First-time Classic and Godot setup is described below. To build without replacing current or the Godot editor DLLs use -StageOnly; pass -Media <your extracted disc directory> to configure the package. The build performs production script parsing and native host/editor smoke checks. Focused development regression scripts, benchmark maps and work folders are intentionally kept in the local development checkout, not distributed in main. A successful build replaces the single ignored godot/build/current package. The separate standalone editor builder does not rebuild the game or server.

The current package contains:
- Play BOF3.bat - native game (online or offline)
- Start ONLINE Server.bat - normal server on port 7000
- Start ONLINE Development Server.bat and Play BOF3 (Development).bat - optional F1 development travel
- BOF3-Area-Editor-Preview.exe - independent AREA editor
- Reference-only authored starter world and backwards-compatible account migration maps

Use matching protocol 92 game and server. Build products, game-disc media, user saves and local work are excluded from Git. The original disc is required. The new runtime can be opened through godot/project/project.godot using Godot as usual.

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

The main scene offers disc selection after the runtime DLLs are built.

The Windows export uses a separate release extension build. See [Export for Windows x64](#export-for-windows-x64).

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

## Export for Windows x64

Build the debug extension and Classic runtime DLLs above, and install the Windows x64 export templates for the same
[Godot 4.8 stable editor](https://godotengine.org/download/archive/4.8-stable/). From the fork
root in x64 Visual Studio Developer PowerShell, build the release extension and export into an
empty directory.

```powershell
cmake -S . -B build/godot-release -G Ninja -DBUILD_GODOT_EXTENSION=ON `
  -DGODOTCPP_TARGET=template_release -DCMAKE_BUILD_TYPE=Release
cmake --build build/godot-release --target bof3_host --parallel
$project = (Resolve-Path godot/project).Path
$stage = (New-Item -ItemType Directory -Path godot/build/windows-x64-project).FullName
$stageBin = (New-Item -ItemType Directory -Path (Join-Path $stage 'bin')).FullName
foreach ($file in 'project.godot', 'main.tscn', 'main.gd', 'main.gd.uid',
    'online_protocol.gd', 'online_session.gd', 'online_server.gd',
    'online_accounts.gd', 'online_card.gd', 'online_tls.gd', 'online_recent.gd',
    'bof3_host.gdextension', 'bof3_host.gdextension.uid', 'export_presets.cfg') {
  Copy-Item -LiteralPath (Join-Path $project $file) -Destination $stage
}
foreach ($dll in 'bof3_host.debug.dll', 'bof3_host.release.dll', 'bof3_runtime.dll', 'bof3_game_hosted.dll', 'libcrypto-3-x64.dll') {
  Copy-Item -LiteralPath (Join-Path $project "bin/$dll") -Destination $stageBin
}
$exportDir = (New-Item -ItemType Directory -Path godot/build/windows-x64).FullName
godot --headless --editor --path $stage --quit-after 120
godot --headless --path $stage --export-release "Windows x64" (Join-Path $exportDir "BOF3.exe")
```

The preset embeds the Godot project in `BOF3.exe`. The exporter places `bof3_host.release.dll`
beside the executable and the two Classic runtime DLLs plus libcrypto-3-x64.dll in `bin/`. Keep this layout when zipping
the export. Include [Windows-Quickstart.txt](Windows-Quickstart.txt) as `README.txt` and
the Godot, godot-cpp, Classic, decomp and OpenSSL license notices in `licenses/`. The preset excludes the
editor-only disc override and test scripts. Package only the export and accompanying
documentation. Launch the exported `BOF3.exe` from the extracted package to check both the
media picker and a disc start. The packaged application uses the directory containing the
executable to find its runtime DLLs.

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

### Play ONLINE on one PC

Rebuild the host extension and both hosted runtime DLLs. Start the local server in its own
terminal from the repository root.

```powershell
godot --headless --path godot/project -- --online-server
```

For a Windows export, run `BOF3.exe --headless -- --online-server` from the export folder.
The server listens on `127.0.0.1:7000` and can run without a disc. Set BOF3_ONLINE_PORT in all matching shells to override. Use the current matching protocol on the server and both clients so all peers use the same battle rolls. Account storage retains the Milestone 4 format and requires OpenSSL 3.2+ with Argon2id. Git for Windows' local libcrypto was verified. BOF3_OPENSSL_DIR or BOF3_OPENSSL_CRYPTO_DLL can specify a provider. See [Milestone 4](ONLINE-ACCOUNTS-AND-SAVES.md) for the current qualification and [quickstart](Windows-Quickstart.txt) for account storage and backup.

Open two separate copies of the game on that PC and choose the US disc in each. Press
### ONLINE real-time combat

Regular eligible ONLINE random encounters use the real-time combat system described in
[Combat Specification v1.0](ONLINE-REALTIME-COMBAT-SPEC-v1.0.md). Offline New Game and
Load Game retain the original turn-based battle flow.

- Cross, Square and Triangle execute the three current assignments; press L1 to switch
  between two banks. Time subsequent Attack presses during the combo window, up to three
  native strikes. On keyboard use Z/A/S for Cross/Square/Triangle, Q for L1, W for R1,
  and arrow keys for D-pad. D-pad changes persistent enemy/ally focus. Healing targets
  the selected friendly actor, or the caster when no friendly actor is focused.
- R1 opens the live combat menu; attacks, spells/skills, items, Defend, Examine and Escape
  remain accessible while the encounter runs. Square on a menu action assigns it to a
  destination shortcut. The field combat-mapping menu is available outside encounters.
- The host owns combat results and loot; each participant's native costs, EXP and learned
  skills belong to its own account. The server and clients must run the same protocol.

The v1.0 regular-encounter scope is one or two players using native formations and animations.
Accession/dragon fusion, larger parties and exceptional story/scripted encounters are not
qualified for real-time action execution. Scripted encounters retain the native flow.
Before a regular encounter, open the field MENU, then R1 Combat Mapping, and toggle Style
to Native turns (or back to Real time). The per-character choice is saved automatically.
Setting `BOF3_ONLINE_LEGACY_TURNS=1` before launching the host also selects the native ONLINE
turn mode. Joining clients follow the encounter host's mode. No new combatant sprites or
original disc assets are distributed.

**Start**, then select **ONLINE**. Create or log in with distinct accounts. New accounts choose a character and enter McNeil (`AREA000.EMI`); returning accounts load their last durable field save.
Switch window focus to control each player. Movement, facing and idle state are visible to the
other player. Escape requests a clean exit and waits for outstanding account saves before freeing its slot.

The first spawn pair is (21.5, 19.5) and (22.5, 19.5) in McNeil map cells.
The native client checks the loaded map and looks for nearby alternate ground when needed.

See the [implementation specification](ONLINE-MULTIPLAYER.md) for the scope and acceptance
criteria. For an automated playtest, run `test_online.gd` in two headless game processes
alongside the server. Pass the disc path followed by `A` or `B` after `--` and use a fresh
`BOF3_SAVE_DIR` for each client.

In a development build, press **F1** to travel to Cedar Woods (`AREA009.EMI`). With both
players there, walk into a random encounter on one client. On the other client, stop facing
the fighting player and press the field Action button (default **S** or the controller's top
face button). Accept the game's join dialogue. When the joining client shows **Your turn**,
use the usual directional, confirm, and cancel controls on the game's battle menu.
Run the same build on both clients and the server.

The guest loads a checkpoint at the next available command phase, including the current round,
formation, enemies, HP, AP, and statuses. Both clients render the battle from their local game
data. Players choose independently in their own native menus. Confirming an action and its
target, when required, locks it for the round. If the encounter starter locks first, the
guest has 10 seconds to lock an action. The server chooses Defend for the guest when
time expires. A guest who locks first can wait for the starter without a timer. The server
holds both commands until resolution, then relays the host's battle playback inputs.
Equipment changes and Accession selections stay private during command entry. Each
client applies the equipment and genes when the round resolves.

Use normal exits to move between areas and **Start** to enter search mode. F1
also offers direct travel to the two test areas. If you choose a destination
during ordinary menus or battles, travel starts when field control returns. For explicit F1 development travel, escape to the selected area by restoring the last acknowledged account checkpoint, retiring the transient scenario/event continuation and skipping the destination chapter entry trigger once. It never marks the abandoned script completed. Press F1 again to cancel a queued trip.

The short test below loads the real module and expects Classic to reject invalid media. The full test uses a disc and also verifies RGB frame delivery from Classic's windowless software renderer. Run these commands in a fresh shell to keep the test overrides separate from normal play.

```powershell
$env:BOF3_SAVE_DIR = (New-Item -Type Directory -Force build/test-saves).FullName
$env:SDL_AUDIO_DRIVER = 'dummy'
$env:BOF3_RENDERER = 'software'
$env:BOF3_RETAIL_TITLE_TIMING = '1'
godot --headless --path godot/project --script res://test_lifecycle.gd
godot --headless --path godot/project --max-fps 30 --script res://test_lifecycle.gd -- "$disc"
```

Require exit code zero and `PHASE3_INVALID_MEDIA_OK` for the short check. The full check must also print `PHASE5_DISPLAY_ASPECT_OK` and `PHASE3_LIFECYCLE_OK`. It covers single ownership, cancellation during startup, native VBlank progress while Godot processes frames, repeated stop, restart and removal of a live node. Use the default playback device to test audible output.

## Lifecycle

[BOF3RuntimeNode](bridge/runtime_node.cpp) exposes bridge API 9. Call `start_runtime(disc)` on a node in the tree. A true result means startup was accepted. Poll `runtime_state()` for `starting`, `running`, `stopping`, `exited` or `failed`. Running requires a native VBlank. Inspect `runtime_vsync()`, `bridge_status()` and `runtime_exit_code()` for progress and diagnostics. Call `request_stop()` to stop cooperatively.

The worker uses the [versioned C interface](runtime/lifecycle.h) to initialize Classic, run one Classic pacer iteration per tick with the port-one pad state and shut down. It never calls Godot. Godot sends the pad mask with `set_pad_buttons()` and updates a nearest-filtered texture from `take_video_frame()`. `video_display_aspect()` returns Classic's console display aspect for the last frame taken by the scene. Audio and memory cards use the Classic backends, including `BOF3_SAVE_DIR` for isolated saves. Node removal joins the worker before unloading the provider. Classic's platform state is process-wide, so concurrent sessions are rejected.

Set `BOF3_TRACE` to a writable TSV path to collect the Classic pacer events and per-VBlank audio-buffer counters from the hosted runtime. Use a separate trace path for each process.
