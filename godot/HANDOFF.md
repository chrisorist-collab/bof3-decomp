# BOF3 Decomp – Godot development handoff

**Phase 4 implemented and locally verified on Windows x64.** Godot displays the native framebuffer, passes port-one input, and offers disc selection. Classic continues to handle timing, audio, disc I/O and memory cards. Resume at **Phase 5 — Parity validation**.

**Repository:** [chrisorist-collab/bof3-decomp](https://github.com/chrisorist-collab/bof3-decomp)

**Integration branch:** `godot` (fork-specific work, synchronized to upstream `17fcfbf326ec7280e56a2849461b7be12da2fb87`; original fork `main` remains at `69d40d77393504da17c8bf8ca8eae3d0d58139df`).

The milestone notes below are chronological. Use the [build and launch instructions](README.md) and the latest Phase 3 results for the current configuration.

## Objective

Act as a senior C/C++ and Godot 4 systems engineer. Integrate the existing, separately supplied Windows-compatible portable 64-bit runtime into a Godot 4 host in this fork through a C++ GDExtension (`godot-cpp`).

The project is explicitly a minimal-diff compatibility and integration effort, not a new game, game reconstruction, decompilation, or refactoring effort. Use the existing implementation and its documented platform interfaces. Do not reproduce game logic or assets. Retain the requirement that the user supplies their own original game data and use only dependencies and code the project is authorized to use.

The owner reports that the Windows native build is already buildable. Treat that build as the baseline, not as a reason to restart reverse engineering. The first development session must confirm the actual working build configuration and existing runtime services; a successful native smoke build by itself does not establish a playable standalone runtime.

## Repository context

The upstream project documents US PlayStation release SLUS-00422, 428/428 byte-matching code images, and a portable 64-bit native build. See the existing [README](../README.md), [build documentation](../docs/build.md), [platform seams](../docs/seams.md), and [portability documentation](../docs/portability.md).

- Retail compatibility: `TARGET_PSX=1`, preserve existing matching behavior.
- Native compatibility: `TARGET_PSX=0`, `USE_ASM=0`, `AVOID_UB=1`, as defined by the existing build.
- Before making changes read [AGENTS.md](../AGENTS.md), [CLAUDE.md](../CLAUDE.md), [CMakeLists.txt](../CMakeLists.txt), [CMakePresets.json](../CMakePresets.json), and the linked seam and portability documentation.
- Keep fork-specific integration on the `godot` branch. Follow the repository's pull-request conventions and do not push directly to `main`. Keep upstream synchronization straightforward and avoid unrelated changes.

## Target layout

```text
bof3-decomp/
├── src/                  # Existing C89 code; minimal changes only
├── include/              # Existing headers and seams; preserve C89
├── docs/seams.md
├── CMakeLists.txt        # Optional Godot build entry point
├── CMakePresets.json     # Preserve existing presets
└── godot/
    ├── HANDOFF.md        # This brief
    ├── godot-cpp/        # Pinned submodule or FetchContent dependency
    ├── bridge/           # C++ GDExtension host glue
    └── project/          # Godot project, scenes, .gdextension
        └── bin/          # Local build products (ignored)
```

```text
Godot 4 application
        |
C++ GDExtension bridge
        |
Existing native runtime (provided separately)
        |
User-supplied original disc data
```

## Scope

- No new reverse engineering, gameplay reconstruction, C-to-GDScript translation, or unrelated refactoring.
- Preserve C89 compatibility, including appropriate C linkage when consuming C interfaces from C++.
- Keep Godot-specific implementation in `godot/`; limit changes to existing files to isolated, optional integration entry points or necessary interoperability fixes.
- Keep the existing standalone Windows and retail-compatible build paths intact.
- Reuse the working platform services wherever available. Investigate a replacement only if a demonstrated integration conflict requires it.
- No HD remastering, widescreen modifications, new game assets, or elaborate automation/MCP workflows.
- Do not distribute original game data, extracted assets, proprietary SDK binaries, or other material without permission.
- Keep development incremental: implement, build, validate, correct, commit, continue. Use the existing project checks proportionate to the change; report actual results and any unavailable hardware or media.

## Sequential milestones

### Phase 1 — Establish the Windows native baseline

Review the root CMake build, presets, and platform seam documentation. Identify the exact known-working Windows x86-64 target and confirm the standalone reference build. Identify whether it exposes the integration boundary required by a Godot-native shared library. Record the commit, compiler, build command, result, and any outstanding dependency.

**Completion:** verified native baseline and documented integration boundary. If only a stub or smoke executable is available, record that fact instead of claiming full runtime support.

### Phase 2 — In-repository Godot scaffolding

Set up the self-contained Godot project and C++ GDExtension under `godot/`. Use an optional build configuration (proposed name: `BUILD_GODOT_EXTENSION`), retain all current presets, and keep build output out of Git. Select a compatible, pinned Godot 4 / godot-cpp pair and confirm that a minimal host extension loads on Windows without missing dependencies.

**Completion:** Godot project opens and a minimal native extension loads; existing build configurations remain intact.

### Phase 3 — Runtime lifecycle

For an existing compatible runtime with an authorized integration interface, connect initialization, execution and shutdown to the Godot application's lifecycle without duplicating the runtime. Preserve the runtime's own scheduler and timing semantics. Use lifecycle methods appropriate for the actual runtime API rather than assuming that a long-running game loop can be called synchronously from a Godot frame callback.

**Completion:** lifecycle and shutdown behavior are verified through the host interface.

### Phase 4 — Platform connections

Use existing runtime output and supported interfaces for presentation, audio, controls, disc selection and persistence. Prefer retaining functioning services and using Godot as the application host. Keep the runtime authoritative for its own timing and data management. No new game-specific subsystem or content implementation is in scope.

**Completion:** the existing runtime's supported outputs and input are accessible through the host without introducing competing platform services.

### Phase 5 — Parity validation

Compare host behavior against the established standalone Windows baseline with user-provided data. Test for integration-induced problems, including presentation format, pacing, audio buffering, input, focus, and clean shutdown. Address only discrepancies attributable to the host integration.

**Completion:** documented host compatibility results and any known limitations, without claims of untested coverage.

### Phase 6 — Standalone Windows export

Export the Godot host for Windows with its extension, authorized runtime dependencies and simple user instructions. Provide a file-selection interface for the user's original game data. Do not bundle game assets or other unauthorized material.

**Completion:** a standalone Windows host package with documented startup and dependencies, verified on the target platform.

## Resume instruction

Start from the Phase 4 source and read the repository instructions and build and seam documents above. The next milestone is Phase 5. Compare the Godot host with standalone Classic using the same disc, settings and input. Preserve the existing native clock and platform services. Record actual checks and remaining limitations with each milestone.

## Phase 1 audit — 2026-12-22

**Result:** Source/build audit complete. An upstream Windows x64 reference build is confirmed by existing CI logs. A fresh standalone build using this fork's exact source revision and a launch with the owner's disc have not been executed; Phase 1 therefore remains open for that final check.

### Exact build boundary

- Fork source baseline: `69d40d77393504da17c8bf8ca8eae3d0d58139df`; integration branch before this audit: `cc6f8110a6dbdd252e95abe8db1a44052b50983f`.
- [Root CMake](../CMakeLists.txt) requires CMake 3.24+, uses `BOF3_DECOMP_BUILD_PSX` to select PS1 configuration, and enables C when a host compiler is present. `BOF3_DECOMP_GENERATOR_PYTHON` selects the generator interpreter. The existing root [presets](../CMakePresets.json) provide a default Ninja configuration, not a dedicated Windows desktop application preset.
- [Native CMake](../cmake/native.cmake) provides `native_game` and `native_slots` object targets. It sets `TARGET_PSX=0` and C90 semantics internally; do not assume that setting a top-level `-DTARGET_PSX=0` cache variable is enough. The portability headers select the nonmatching semantics. Modern compiler-specific flags are already handled. `native` (output `bof3-native`) and `native-smoke` use generated `native_stub` platform implementations. A smoke pass is a compile/link test, not a desktop gameplay baseline.
- The documented platform interfaces cover SDK/types, address mapping, runtime timing/frame/movie callbacks, and overlays. Graphics, audio, input, disc I/O, and persistence require the real host provider, not the generated stubs. Classic is the provider identified in [seams.md](../docs/seams.md).
- Classic already has a desktop executable plus a separately loaded shared module. [The current Classic link configuration](https://github.com/raulcorreia7/bof3-classic/blob/0452b9fa93ee6400abf98b2df7d081ae8b0a90dc/src/game/CMakeLists.txt) links its Windows module against the Classic executable; the DLL is not a self-contained general-purpose runtime or a GDExtension. Its host services and loader contract must be retained when using an authorized existing runtime. Do not link smoke stubs or reimplement those services.

### Windows baseline evidence

| Item | Result |
| --- | --- |
| Existing Classic revision that pins this fork's base | [`ab4d8e8277d84d6eec3fc08d1e7a956ca4293a95`](https://github.com/raulcorreia7/bof3-classic/tree/ab4d8e8277d84d6eec3fc08d1e7a956ca4293a95), verified submodule SHA `69d40d77393504da17c8bf8ca8eae3d0d58139df`; build not verified |
| Confirmed upstream Windows run | [Classic desktop #51181789680](https://github.com/raulcorreia7/bof3-classic/actions/runs/51181789680), Classic commit `95718672cd36eeeb10e1e570a7255a75f9558ba4` |
| Decomp pin in the confirmed run | `17fcfbf326ec7280e56a2849461b7be12da2fb87` (28 commits ahead of the fork's base, confirmed by upstream compare) |
| Windows compiler | MSVC 19.52.37032.0 (C and C++); Python 3.12.10 |
| Job | [Native Windows MSVC fallback #158077915589](https://github.com/raulcorreia7/bof3-classic/actions/runs/51181789680/job/158077915589) |
| Build result | Successfully linked `bin/bof3-classic.exe` and `bin/game.dll`; 5/5 media-free CTest tests passed, including module load and runtime tests |
| Fork-specific build | Not executed. No existing fork Actions runs found; current available execution environment is Linux x86-64, with no repository checkout, CMake, Ninja, or Windows toolchain on PATH. |
| Disc launch and full gameplay | Not tested. Classic's documentation also notes that a full playthrough has not been verified. |

The upstream MSVC job executed:

```powershell
cmake --preset windows-x64-msvc -DPython3_EXECUTABLE="$PWD/build/py/Scripts/python.exe"
cmake --build --preset windows-x64-msvc --target all all_verify_interface_header_sets
ctest --preset windows-x64-msvc --output-on-failure --no-tests=error --timeout 120
```

These are Classic commands, not commands to run at the decomp root. The independent upstream Windows success is evidence of the existing portable implementation; it is not evidence of a fresh build against the fork SHA.

### Shortest next path

1. Obtain or confirm the existing authorized standalone Windows runtime and its exact version/build receipt against the fork revision. The known-good newer upstream result is available as a comparison; do not silently change the fork baseline.
2. Keep the existing runtime and host platform services together. For Phase 2, isolate the optional Godot host project under `godot/` and prove ordinary GDExtension loading independently of the runtime, without altering the PS1 or standalone build. Any future connection to the runtime must use a supported, authorized library interface and respect its host dependencies.
3. Use the existing native build helpers rather than replacing their generators, flags, or platform services. Keep the bridge limited to generic hosting and lifecycle/presentation interfaces; do not perform new game reconstruction.

**Changes:** Handoff documentation only. No source, CMake, presets, disc data, or runtime binaries modified. Retail matching, native smoke, and Godot loading were not run in this session.

### Phase 1 follow-up — exact Windows revision

A second check found no Actions runs or commit statuses for the Classic revision `ab4d8e8277d84d6eec3fc08d1e7a956ca4293a95` (the exact fork-base submodule pin), or for the other Classic revisions carrying that pin. This is an evidence gap, not a confirmed build failure. The currently available execution host is Linux, with Godot 4.8 installed but no Windows toolchain on PATH.

The known-working upstream pin is particularly relevant: [decomp commit `17fcfbf326ec7280e56a2849461b7be12da2fb87`](https://github.com/raulcorreia7/bof3-decomp/commit/17fcfbf326ec7280e56a2849461b7be12da2fb87) is titled "fix(native): normalize source paths with posixpath on Windows (#4057)". The Classic dependency update [`353e479d6156a3fa361774da87c961691b3bda86`](https://github.com/raulcorreia7/bof3-classic/commit/353e479d6156a3fa361774da87c961691b3bda86) specifically cites Windows paths and MSVC tests. The fork's older pin predates that fix; we cannot infer its build success from the confirmed newer CI result.

Recommendation: use the already-validated upstream Windows pair as the reference rather than spend time diagnosing an older build, subject to the owner's approval to change the baseline. Alternatively, retain the fork pin and supply a Windows build/launch receipt for that exact pin. No revision change has been made. Phase 2 remains pending the owner's sequential baseline requirement.


### Phase 1 baseline synchronization — owner approved

The owner approved synchronizing the integration branch to the known Windows-tested upstream pin `17fcfbf326ec7280e56a2849461b7be12da2fb87`. This integrates the upstream Windows path fix rather than developing a duplicate fix. The prior baseline `69d40d77393504da17c8bf8ca8eae3d0d58139df` remains in history. All non-`godot/` files in the synchronization tree are intended to match the pinned upstream tree exactly; no independent game-source changes are part of this synchronization.

The selected Windows reference is the existing Classic build at `95718672cd36eeeb10e1e570a7255a75f9558ba4`, with MSVC 19.52.37032.0 and the exact new decomp pin. Its [recorded Windows job](https://github.com/raulcorreia7/bof3-classic/actions/runs/51181789680/job/158077915589) built the executable and DLL and passed 5/5 media-free tests. This is verification of the pinned upstream reference, not a fresh build or a disc launch in this environment. Full retail matching, native smoke and Windows/Godot validation were not rerun locally.

Next: proceed to Phase 2 with a minimal, independently testable Godot host scaffold; leave existing runtime interfaces and platform services unchanged.

## Phase 2 — Godot host scaffold

Implemented a media-free C++ GDExtension with a native `BOF3RuntimeNode` class, version/status methods, a minimal Godot scene and smoke assertion. See [README](README.md) for build/run commands. The phase intentionally does not link the game runtime or native smoke stubs; the real runtime provider and supported host interface are required for later lifecycle work.

- Pinned Godot 4.8 stable and godot-cpp 10.0.1 stable (`7d69bf214ce5f4bd2a75ce9047f606bdd536e679`), SHA-256-verified FetchContent archive.
- Opt-in root build `BUILD_GODOT_EXTENSION=ON` configures only the Godot host. Default existing CMake logic and presets remain unchanged. The Godot CMake project can also be configured independently.
- Local x86-64 Linux test: GCC 14.2.0, CMake 4.5.1, Ninja 1.13.2, Godot `4.8.stable.official.6b1d9928d`. Root configuration built `bof3_host.debug.so` and exported the manifest entry symbol. Fresh bounded headless editor startup and scene smoke both exited zero; scene printed `PHASE2_GDEXTENSION_OK`.
- Initial fresh `--import` invocation aborted on Linux; the documented bounded editor scan succeeded and allowed a clean runtime smoke. The immediate auto-exit import mode is not qualified.
- Windows x64 verification: [run #51211800838, job #158180024913](https://github.com/chrisorist-collab/bof3-decomp/actions/runs/51211800838/job/158180024913) passed. MSVC 19.52.37032.0, Python 3.15.3, Godot `4.8.stable.official.6b1d9928d`. The job compiled `bof3_host.debug.dll`, opened the editor headlessly, and the scene printed `PHASE2_GDEXTENSION_OK` with zero exit status. Validation commit `70e3984a88b048428809aac8c6d0813b639d839f` adds only a temporary workflow to scaffold commit `48b4a6426e63eaf3d939e7b377819b9bd60b5786`; the workflow is not part of the integration branch. The direct `godot/` CMake configure route was also checked locally.
- Only the optional root CMake entry point and `godot/` files changed. No existing C runtime, presets, game data or platform services changed; retail matching/native runtime tests not rerun. A release extension/export has not been validated.

## Phase 3 — Windows runtime lifecycle, 2026-12-22

The integration builds on Phase 2 commit `8684f24194e0717e7d5eda661af22fb996a87f09` and [Classic `95718672`](https://github.com/raulcorreia7/bof3-classic/tree/95718672cd36eeeb10e1e570a7255a75f9558ba4). The [optional Classic build include](runtime/classic.cmake) points Classic at this fork through `FETCHCONTENT_SOURCE_DIR_DECOMP`. It builds a provider DLL and a matching game module with the same host import contract. All changes are under `godot/`.

The main scene accepts an absolute disc path. The GDExtension loads the provider in process. Its dedicated worker initializes Classic, advances the native machine with Classic's `PacedLoop` and shuts it down. Godot observes the VBlank counter, handles close requests and joins the worker before unloading the provider. See [README](README.md) for commands and [test_lifecycle.gd](project/test_lifecycle.gd) for assertions.

### Local Windows x64 results

- MSVC 19.52.37029.0, Python 3.12.0, PyYAML 6.0.3, Godot 4.8 stable `6b1d9928d`, pinned godot-cpp 10.0.1. Built Classic's `windows-x64-msvc` preset and interface header checks. All five CTests passed.
- Fresh standalone `bof3-classic.exe` and `game.dll` accepted the extracted US disc and exited zero on window close. The Godot editor scan and `PHASE2_GDEXTENSION_OK` smoke passed.
- The main scene launched the same disc and exited zero on SDL window close. The Godot process contained `bof3_host.debug.dll`, `bof3_runtime.dll` and `bof3_game_hosted.dll`. Separate inspection after node removal confirmed that only the extension remained loaded.
- Invalid media, duplicate requests, two competing nodes, cancellation during startup, repeated stop, restart and active node removal passed. At a 30 FPS Godot cap with retail title timing, the first test session advanced from VBlank 3 to 120 over 59 Godot frames. Default accelerated title loading also passed. Test saves were isolated. No original disc files, logs or build products are included.
- The separate stub-only `native-smoke` reached frame 1 with local MSVC compatibility settings. Its default Windows build encountered a generated PsyQ `time_t` collision and a missing `sprintf` symbol. An untracked forced include isolated the PsyQ typedef after including the CRT time header, and the linker used `legacy_stdio_definitions.lib`. Neither workaround is part of the hosted or standalone Classic build.

### Remaining scope

The lifecycle test used software rendering and dummy audio on Windows. The Linux provider, retail byte matching, audible playback, controls, full playthrough, long-run parity and release export remain unverified. Phase 4 should connect presentation and input through the existing services. No game source or upstream platform service was changed.

## Phase 4 — Godot presentation and controls

The Windows provider runs Classic's software renderer without an SDL window and reads its active VRAM rectangle through `StoreImage`. It converts 15-bit and 24-bit scanout to RGB and passes the latest frame to the Godot thread. Godot displays a nearest-filtered texture in a 4:3 area. Classic's scheduler and SDL audio remain on the runtime side.

Godot maps keyboard and controller input into Classic's port-one digital pad mask and releases it on focus loss. Short presses stay active long enough for the native clock to sample them. The scene accepts a command-line disc path, an ignored local F5 override, or a disc image or extracted folder from the native dialogs. Classic still validates the disc and manages the existing memory-card files.

Verified locally with Godot 4.8 and MSVC x64. The media-free extension check passed. With US disc data, invalid-media rejection, startup cancellation, single ownership, restart, stop and active-node removal passed. The test delivered RGB8 320×240 frames and advanced about 118 native VBlanks across 59 Godot frames with retail timing and a 30 FPS Godot cap. In the graphical playtest, the intro and title rendered inside Godot, keyboard input advanced to Dauna Mine, and Escape returned to disc selection. Selecting the extracted folder restarted playback. Classic created memory cards in the isolated test save directory.

Phase 5 still needs a side-by-side comparison of the 4:3 presentation against Classic's dynamic display aspect, physical gamepad input, audible playback, in-game save/load and extended pacing. Linux lifecycle, retail matching and release export remain unverified.
