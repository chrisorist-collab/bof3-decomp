# BOF3 Decomp – Godot development handoff

**Milestone 4 is closed locally on Windows x64 with protocol 19.** The [closeout](ONLINE-ACCOUNTS-AND-SAVES.md#closeout-and-follow-up-coverage) records the accepted build, verified results and deferred Garr/Teepo timeout.

**ONLINE Multiplayer Milestone 3 is accepted locally.** [Character selection and setup](ONLINE-CHARACTER-SELECT.md) records the native party selector, naming screen and Config flow before entering McNeil.

**ONLINE Multiplayer Milestone 2 is complete.** The [battle-joining spec](ONLINE-BATTLE-JOIN.md) records the accepted scope and verification. Additional combat, targeting, input, and compatibility checks are deferred to a later stage.

**Phase 6 is complete on Windows x64.** The standalone package and its validation are recorded
below. See the [Windows quickstart](Windows-Quickstart.txt) to run it.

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

Use the [Windows export instructions](README.md#export-for-windows-x64) to rebuild the package.
Use the Phase 5 Windows results as the runtime comparison baseline. Verify startup with
user-supplied media after extracting each new package.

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

## Phase 5 — Initial Windows parity results, 2026-12-23

Compared the existing Phase 4 Godot 4.8 debug build (`9983285735`) with standalone Classic
`95718672` on Windows x64. Both graphical runs used the same extracted US disc, Classic's
software renderer, retail title timing and the default audio device. Each had its own copy of
both memory cards. Originals retained their starting SHA-256 hashes.

| Check | Result |
| --- | --- |
| Native pacing | The first 120 seconds produced 7,180 VBlanks in each build at 59.826 Hz. The median and 95th-percentile tick intervals were 16.715 ms and 16.716 ms in both. Classic ran for 240.1 seconds and Godot for 171.8 seconds with no multi-VBlank ticks. The runs covered the intro, title and attract sequence. |
| Presentation | Both displayed the title and attract sequence. The title logo was visibly wider in Godot relative to the viewport. Classic uses the console's current display ranges to set the aspect, while the Godot scene uses a fixed 4:3 area. |
| Shutdown | Both graphical processes exited with code 0 after a Windows close request. The 30 FPS Godot lifecycle regression also passed with copied cards and dummy audio. |
| Memory cards | The Godot runtime loaded the existing save from the card 1 copy and restored the room with the diary. Saving through that diary created a new file in the empty card 2 copy. A fresh Godot process loaded the new file from card 2 and returned to the same room. This check drove the native port-one interface with dummy audio. |
| Audio buffering | Classic reported a 48 kHz device, a median ring fill of 48.40 ms against a 47.98 ms target, and no underruns or overflows in the first 120 seconds. The Godot trace contains pacing events and omits audio-buffer counters. |

### Phase 5 closeout

The Godot host now forwards Classic's console display aspect with the frame. The bridge uses
provider tick ABI 3 and Godot bridge API 4. The existing software renderer, scheduler, audio
device and card backend still run in Classic. Rebuild both runtime DLLs and the extension
together.

| Check | Final Windows x64 result |
| --- | --- |
| Presentation | Compared the title, attract sequence and room with the diary in the two windows. Godot used the Classic ratio of 1.21905 and a centered 585.14 × 480 image in a 640 × 480 viewport at the title and in the room. Classic displayed the same aspect at twice the viewport size. |
| Native pacing | With the same US disc, software rendering and retail title timing, each build advanced 7,180 VBlanks in the first 120 seconds at 59.826 Hz. The 95th-percentile tick interval was 16.716 ms in both. The stock Classic and Godot runs lasted 224.5 and 169.2 seconds respectively and exited with code 0. |
| Audio | Windows playback meters registered a signal from each process. Both sessions and the default endpoint were unmuted. At 48 kHz, the first two minutes had a median buffer fill of 53.49 ms in Classic and 51.98 ms in Godot, with a 47.98 ms target in both. Both traces reported zero underruns and overflows across the full runs. |
| Input and focus | Synthetic controller A and B activated the Cross and Circle mappings. Switching focus to a second native window cleared pending input, ignored further input sent to the unfocused host and allowed input after focus returned. |
| Memory-card interoperability | A local standalone Classic test build with scripted port-one input loaded the Godot-written card 2 save and wrote a second slot. The normal Godot scene used synthetic controller button events to select and load that Classic-written slot from a fresh copy. Both applications returned to the same room. Both original card hashes still matched after the tests. |
| Lifecycle | The rebuilt extension passed the media-free smoke check. The Godot lifecycle regression passed invalid media, cancellation, ownership, restart, cooperative stop, node removal and the new aspect check. All five standalone Classic CTests passed. |

No physical controller was available. Hardware connection, sticks and triggers remain unverified.
Playback was verified at the Windows output endpoint. The runs covered startup, title, the
attract sequence and the tested save area. Linux lifecycle, retail matching and a full
playthrough remain unverified. Local traces, test cards and frames are outside the repository.

## Phase 6 — Standalone Windows export, 2026-12-23

Exported `BOF3-Godot-Windows-x64.zip` using the verified official Godot 4.8 stable Windows x64
release template, godot-cpp 10.0.1, MSVC 19.52.37029.0 and Classic `95718672`. The package contains
`BOF3.exe` with the Godot project embedded, `bof3_host.release.dll`, both Classic DLLs under
`bin/`, startup instructions and license notices. The export stage contained only the host
project and its build inputs. Game media, memory cards, developer test files and local overrides
are outside the package.

- Extracted the ZIP into a different location and launched the executable with a separate
  working directory. The release extension smoke test exited 0. An invalid disc folder was
  rejected with the expected message and exit code 1.
- A command-line launch with the extracted US disc recorded 291 native VBlanks and exited 0.
  In the graphical release, the image dialog offered CUE and BIN, and selecting the extracted
  US disc through the folder dialog rendered the intro. Closing the running window exited 0
  after 917 traced VBlanks. Both original memory-card hashes matched after the tests.
- The rebuilt editor host passed the existing lifecycle and aspect checks. The Windows package
  is unsigned. Live media testing used an extracted disc folder.

## Local ONLINE Milestone 2 stop point - 2026-12-23

See [ONLINE-BATTLE-JOIN.md: Stop-point handoff](ONLINE-BATTLE-JOIN.md#stop-point-handoff---2026-12-23-1909-est). Action, native two-person formation, paired lossless visuals, both connection orders, a shared turn, travel blocking, both participant disconnects and native escape have scoped passing evidence. Transport race/timeout coverage passed separately. Victory was interrupted at owner request; defeat, enabled native menu, full snapshot/independent stats contract, residual race/targeting and offline/export checks remain. Latest work is local only; no merge or push. Resume from the local checkout and recorded tests rather than the older published Phase 3 branch.

### Milestone 2 continuation - 2026-12-23 evening

Protocol v7 and bridge API v6 supersede the older PNG-stream stop point. See the newest section in `godot/ONLINE-BATTLE-JOIN.md` for the local validation, export and outstanding Sol HIGH reasoning handoff. Milestone 2 is not yet fully qualified. No publication.

### End-of-cycle status - 2026-12-23 21:14 EST

Double Dot advanced native Milestone 2 to protocol v7 (bridge API v6) and verified the clean Windows 4.8 export. Native ordinary late joining, private menus/command deadline, victory/escape, both disconnects/server loss, native pending Cancel, independent travel, actual no-open-cell fallback and roof-occluded busy marker passed. The latest acceptance table and precise Sol HIGH handoff are at the end of `godot/ONLINE-BATTLE-JOIN.md`. v7 defeat remains unresolved when the starter falls and guest survives; independent guest profile/inventory ownership and remaining scoped acceptance tests are also open. Do not mark Milestone 2 complete or publish. Latest local package: `godot/build/dot-m2-audit-20261223-204625/windows-x64-v7-final/BOF3.exe`, matching clean game DLL BFF2D5180CE0D099B6FB6BA704E9CDA9C386EB4E2436DB804DB1D391885F2F51. No GitHub publication.

## 2026-12-23 21:59 EST follow-up - protocol v8 guest stance and results

Read the final follow-up in ONLINE-BATTLE-JOIN.md for evidence. The new protocol v8 local build corrects the guest's initial VRAM/CLUT stance setup and changes the terminal close to let both native end overlays run, including local guest confirmation and the original field BGM reload. Victory-third passed on both native clients (matching 3 EXP screen, independent field pose, unchanged test cards), and the Windows export passed smoke/native boot. Local export: godot/build/dot-m2-audit-20261223-204625/windows-x64-v8/BOF3.exe. Restart both clients and server on the same v8 build. Speaker audio not auditioned; no source push. Remaining Sol HIGH items include independent character/experience/inventory ownership, fallen-starter defeat stall and previous remaining acceptance checks.
Final host-disconnect/guest field recovery and copied save-card checks also passed. The two native EXP result screenshots were byte-identical.
## 2026-12-23 22:07 EST follow-up - protocol v9 native guest HP/AP gauge

Initial guest gauge task is now correctly activated and initialized. Native full gauges and independent AP spending on both clients verified in v9-hud/gauge-heal. Use the matching protocol v9 server and both clients; local export godot/build/dot-m2-audit-20261223-204625/windows-x64-v9/BOF3.exe. Original saves unchanged. Read ONLINE-BATTLE-JOIN.md for detailed evidence.
Reverse-role damage/removal acceptance also passed: HP 17/20 and 16/20 produce exactly 46 and 44 green pixels on both native views, then solo retains only the host's 46-pixel bar.
## 2026-12-23 22:19 EST follow-up - protocol v10 native frame hold

Fixed guest black flashes at the source: skipped native battle updates now suppress the corresponding empty ordering-table submission and framebuffer swap while preserving all loader/audio/input progression. Old v9 delayed trace test reproduced 38 black scans in 1567 delivered images; v10 under delayed traces passed with 0 in 446, real HP and solo return preserved. Exported local Windows build godot/build/dot-m2-audit-20261223-204625/windows-x64-v10/BOF3.exe passed smoke/native disc boot. See ONLINE-BATTLE-JOIN.md for evidence and test-only scanout instrumentation. Restart both clients and server with v10; no source push.
Normal-timing guest Heal also passed (369 guest images, 0 black, 276 after trace receipt; 0 black). All tests stopped, original cards unchanged.

## 2026-12-23 evening follow-up - protocol v11 guest combat pacing

Removed the global 8x speed trigger from guest replay backlog; fast-forward is now title-loading-only. Real stress validation with 650/400 ms packet delivery delays showed peak 20 queued frames, all 705 high-backlog native pacing ticks at 1x, and no black frames in 1,678 sampled scans. Both clients matched actual HP; reversed-order normal Heal test and isolated-port protocol fixture passed. Local Windows export godot/build/dot-m2-audit-20261223-204625/windows-x64-v11/BOF3.exe passed smoke and native disc boot. All original cards unchanged. Restart server and both clients on v11; no source push. See ONLINE-BATTLE-JOIN.md for exact evidence and outstanding Sol HIGH acceptance.


## Milestone 3 local release candidate � 2026-12-24

Protocol 17 (native bridge ABI v9). Read
[ONLINE-CHARACTER-SELECT.md](ONLINE-CHARACTER-SELECT.md) for the full specification,
implementation ownership, evidence directories, and final qualification.
The seven native character setup and solo encounters pass; mixed Teepo/Garr
victory passes both host directions, even with different message speed settings;
duplicate Garr/Garr with same and different names passes. Native name-edit,
reselection, retry, exact field return, offline New Game/Load and native
ten-second timeout Defend pass. Source and export are local only; no push.

Candidate Windows executable:
`godot/build/dot-m3-export-v17/windows-x64/BOF3.exe`. Use the matching
server and both clients, not protocol 13 or 16. Smoke/native boot passed.
Original memory cards unchanged. Further regression results are appended
to the Milestone 3 spec as completed.

Final M3 regressions passed: selector Cancel plus empty-name reselect/retry,
Start search mode, protocol races, native Escape on both clients, delayed
guest Heal (21-frame peak backlog, 478 high-backlog 1x ticks, 586/0 black),
and final identical-name Garr/Garr victory (1,505/0 black scans). The
release folder includes the matching quickstart and component license notices.
Automated qualification passed; physical keyboard/controller, audible audio
and longer playtest are not claimed. See the M3 spec for logs and receipts.


## Milestone 3 playtest polish � protocol 17

Owner approved visual/battle behavior, reported menu audio, preview loading
and missing borders. Fixed selector to read the predecoded source PL section
without replacing START menu bank; native cue 0 and repeat navigation.
Original textured menu frames used on both panes. Before cross-group change
1.48/1.56 seconds; final measured 26�51 ms, held repeat five changes/zero
load snapshots. Native menu SE/header fingerprints remained identical
through title/selector/name/config. Peco normal solo encounter passed,
Windows export/smoke/disc boot passed. See ONLINE-CHARACTER-SELECT.md.

**Latest Windows build:** `godot/build/dot-m3-menu-polish/windows-x64/BOF3.exe`.
Keep previous v17 export for rollback. Audible confirmation is pending;
original saves unchanged, no publication.
Final Garr/Teepo mixed native victory regression also passed after polish: both exits 0, 1,235/0 black guest scanouts, and four copied cards unchanged.

**Owner acceptance (2026-12-24 03:30 EST):** All three menu polish fixes confirmed working, following previously accepted visuals and battles. Milestone 3 closed locally. Latest accepted build: `godot/build/dot-m3-menu-polish/windows-x64/BOF3.exe` (protocol 17). No GitHub publication.

## Milestone 4 — Accounts and server saves (2026-12-24)

Local protocol 18, native ABI 10, bridge API 9. Native login and character
resume, durable server-owned MCR accounts, two-account atomic round/result
commits and independent progression are implemented. EXP follows native
mechanics; only battle host receives zenny and drops. Independent HP/AP and
item use persist through a fresh login and actual next encounter. Native
mixed/reversed/identical victories, identical level growth, escape and both
role departures tested. Store corruption/journal recovery and retry verified.
No offline original card changes; no GitHub push.

Candidate: `godot/build/dot-m4-stage/windows-x64/BOF3.exe`.
Use matching server/clients. Previous M3 accepted export remains available.
Local source updated but standard project/bin is still held by old process;
staged source project and Windows export include the new binaries. See
`ONLINE-ACCOUNTS-AND-SAVES.md` for exact test evidence and open acceptance
items. **Not full acceptance:** shared host-first KO defeat replay divergence
(round 2 frame 511, expected 4d6bef, actual 89bf7a) deferred for Sol HIGH
architectural review; no bypass. Retry/release path corrected, not a defeat
pass. Remaining exhaustive physical UI, gear/drop and offline camp-save tests
are listed in the spec. Keep original offline cards isolated.

Final Windows smoke and live exported-server login/save/movement passed.
Native offline Load Game from a copied server MCR loaded Garr into Cedar
Woods without a network session. Normal build output cache paths restored.
No Sol HIGH calls for Milestone 4.

2026-12-24 11:39 EST: Normal project/bin synchronized after the old Godot editor/runtime closed. All five DLL hashes match tested M4 stage. Source project smoke (PHASE2_GDEXTENSION_OK) and native lifecycle/disc test (PHASE3_LIFECYCLE_OK) exit 0 with isolated saves. Normal editor F5 launch is ready.

2026-12-24 login navigation fix: main.gd now routes all four physical arrow keys to native pad input during AUTH, while printable keys remain text-only. Actual main scene InputEventKey test_online_auth_navigation.gd verified Username -> Password -> Username, typed z without triggering gameplay, moved to Create Account and opened it with Enter. Native captures auth-nav-51c16640; exit 0. Updated source, staged and Windows release; export smoke exit 0. New EXE SHA256: 669A00AB6874933458DB7DFCA18B0DE625CCFE55B4B1F419EE069EE85C012C3E.

2026-12-24 BGM login fix: Game_NewGame previously overwrote Area_SelectEntryMusic result with the cleared saved snd_bgm_id on online resume with nonzero play clock. Online now keeps native area selection; offline load retains original path. Copied TestbattleB Cedar Woods account before fix cue 255 (bgm-before-7dad8df6); after fix same position and profile, previously silent saved card cue 10 (bgm-after-4b3bc1f3), exit 0. Native sequence start path verified by active selection; audible owner check pending. Windows export smoke exit 0; EXE SHA256 669A00AB6874933458DB7DFCA18B0DE625CCFE55B4B1F419EE069EE85C012C3E.

Owner closed clients; music-corrected native DLLs synchronized to standard project/bin and smoke passed. No server restart required.

2026-12-24 login menu redesign: native camp-style horizontal Recent/Log In/Create Account choices with distinct framed submenus and contextual Back. Controller grid displays actively edited field; masked password remains masked. Menu choices behind online window suppressed. Main-scene physical keyboard and synthetic controller tests auth-popup-grid-bb3e24c2 passed; account creation and native returning lookup popup-account-e8338f80 passed; final Cedar Woods returning login popup-login-final-e795252a passed (BGM cue 10, same position). Source DLLs synchronized, normal project and Windows export smoke exit 0. No protocol or data format change. No publication. EXE SHA256 669A00AB6874933458DB7DFCA18B0DE625CCFE55B4B1F419EE069EE85C012C3E.

2026-12-24: Keyboard Cancel (S/Triangle) was being treated only as printable text by auth input. Fixed menu-only S/s handling without restricting credential entry; Escape remains Back when typing, and controller Triangle/Y is unchanged. Main-scene regression auth-cancel-before-902543a5 failed phase 8, auth-cancel-after-db157f5d passed phase 5; captures show S in username, masked password, Recent -> ONLINE -> title, and controller Cancel. Normal project and Windows export smoke passed; native game DLL SHA256 CC52759008875D62B0329F5ACEA1F38FB10A91018280E8CF23057B9A0B7859E6. No protocol change or publication.

2026-12-24: ONLINE title choice now uses the native START.EMI 4-bit title texture letter regions, original title CLUT/shading and transition blend. Reuses disc sheet in memory; no new copyrighted font or asset. Selected/dimmed two-choice and three-choice screenshots reviewed and full login navigation passed (title-style-eaf1162d, title-style-nonblank-7a14d92b). Both nonblank card hashes unchanged. Normal source and Windows export smoke passed; matching game DLL 672F68C4EF99E6543914DA3D8753A1E959A89B03300D125B53DB56F1A8B14A9D. No protocol change or publication.

## Milestone 4 closeout and Milestone 5 specification — 2026-12-24

Protocol 18 failure evidence and the protocol 19 fix are recorded in the [engineering handoff](SOL-HIGH-HANDOFF.md#protocol-19-closeout). The [Milestone 4 closeout](ONLINE-ACCOUNTS-AND-SAVES.md#closeout-and-follow-up-coverage) is the current acceptance record. See the finalized [Area EMI Editor specification](AREA-EMI-EDITOR.md) for Milestone 5. The next implementation phase is the source and loader audit.

## Milestone 5 AREA editor

See [AREA-EDITOR-HANDOFF.md](AREA-EDITOR-HANDOFF.md) for the separate, partial
Milestone 5 implementation and native audit checkpoint. Standalone source
preview only; ONLINE custom map activation is not yet qualified. Existing
normal game/client/server builds were not replaced and no publication occurred.

## Milestone 5 continuation (14:49 EST)
Protocol 20 private ONLINE terrain editor/playtest candidate staged at godot/build/dot-m5-integrated-v2. See AREA-EDITOR-HANDOFF.md for latest evidence, tested boundaries, intermittent battle replay issue, and remaining native authoring/preview work. No production promotion.

### Milestone 5 continuation — 2026-12-24 15:36 EST
See AREA-EDITOR-HANDOFF.md, protocol 21 checkpoint. Native actor
relocation and searched-state behavior, region editing, source media
reader, paired shared turn and offline isolation tested in
godot/build/dot-m5-integrated-v3. Not published or promoted.
### Milestone 5 visual parity — 2026-12-24 15:50 EST
See AREA-EDITOR-HANDOFF.md v4 checkpoint: matched native render matrix,
actual source actor visual proof, terrain shared-corner seam correction,
live native editor view and packaged candidate. No publication.
2026-12-24 16:34 EST: Milestone 5 v5 adds native Mount Glaus AREA023 terrain/actor override, real Nue Cave <-> Mount Glaus two-client walking transitions, pixel-identical no-op and real slope/solid traversal, native source search flag and private editor target. See AREA-EDITOR-HANDOFF.md v5. Local isolated preview, no GitHub publication.
