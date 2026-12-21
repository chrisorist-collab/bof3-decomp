# BOF3 Decomp – Godot development handoff

**Status:** Ready to begin, awaiting the project owner's explicit instruction to start development.

**Repository:** [chrisorist-collab/bof3-decomp](https://github.com/chrisorist-collab/bof3-decomp)

**Integration branch:** `godot` (fork-specific work, based on `main` at `69d40d77393504da17c8bf8ca8eae3d0d58139df`).

This handoff records the owner's approved integration brief. No implementation, compilation, or runtime validation has been performed as part of publishing it.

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

## Immediate work when authorized

Begin with Phase 1, then proceed to Phase 2 only after the baseline is confirmed:

1. Read the repository instructions and required build/seam files listed above.
2. Summarize the actual native Windows target, existing host interfaces, and available platform services.
3. Identify the minimal optional CMake changes and generic GDExtension host class needed, taking account of the actual library boundary. Confirm the build and extension-loading prerequisites.
4. Verify a minimal host extension loads in Godot 4 on Windows. Record results, changed files, and any unresolved integration dependencies.

Record a concise milestone handoff in GitHub with the exact commit, verification results, blockers, and next phase. Do not assert that a build or test passed unless it was actually executed.

## Resume instruction

When the owner explicitly prompts development to begin, start from the latest `godot` branch, read this handoff and repository instructions, and begin the first outstanding milestone. Do not restart the previous BOF3 investigation or introduce the previous project's workflow complexity.

Until that instruction arrives, leave development paused.
