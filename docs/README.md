# Documentation

**BOF3 projects:** [Workspace](https://github.com/raulcorreia7/bof3) · [Decompilation](https://github.com/raulcorreia7/bof3-decomp) · [Classic](https://github.com/raulcorreia7/bof3-classic) · [Enhanced](https://github.com/raulcorreia7/bof3-enhanced) · [Downloads](https://github.com/raulcorreia7/bof3-downloads)
[Tools](https://github.com/raulcorreia7/bof3-tools) · [Player](https://github.com/raulcorreia7/bof3-player) · [Studio](https://github.com/raulcorreia7/bof3-studio) · [Mod packs](https://github.com/raulcorreia7/bof3-modpacks) · [Mod releases](https://github.com/raulcorreia7/bof3-mods) · [OpenBOF](https://github.com/raulcorreia7/openbof3) · [Wiki](https://github.com/raulcorreia7/bof3-wiki) · [Status](https://github.com/raulcorreia7/bof3-status) · [Remaster toolkit](https://github.com/raulcorreia7/bof3/tree/main/remaster-assets)

Each page owns one part of the project. Modders start with [reproduce](reproduce.md) and
[subsystems](subsystems.md); developers start with [build](build.md), [matching](matching.md) and
[conventions](conventions.md).

| Page                            | Job                                                                             |
| ------------------------------- | ------------------------------------------------------------------------------- |
| [build](build.md)               | Requirements, every `make` target, and the two build modes                      |
| [branches](branches.md)         | `main` vs `enhanced` responsibilities and forward-merge (dogfood) workflow      |
| [toolchain](toolchain.md)       | Set up, build, compile, inspect bytes and find twins                            |
| [matching](matching.md)         | Match, diagnose and polish a function: gates, markers and labels                |
| [conventions](conventions.md)   | Write the code: types, values, helpers and comments                             |
| [naming](naming.md)             | Name a function, global, type, value, local, parameter or member                |
| [layout](layout.md)             | Where source, headers and symbols live, and how a header is laid out            |
| [units](units.md)               | Translation units: the evidence and the build to the disc                       |
| [portability](portability.md)   | `TARGET_PSX=1` vs `TARGET_PSX=0` seams, `PSX_ADDR`, types and `AVOID_UB` rules  |
| [seams](seams.md)               | Compile-time seams: the PS1 default and native form of each platform interface  |
| [subsystems](subsystems.md)     | Which `src/` directories, records and headers each subsystem owns, and its debt |
| [area-program](area-program.md) | The area image tail: the `AreaLoad` record and the sections it points to        |
| [reproduce](reproduce.md)       | `bof3` commands to inspect, export, and repack disc data                        |
| [ci](ci.md)                     | Self-hosted CI runners, fork fallback and check coverage                        |

The root files: [README](../README.md), [CONTRIBUTING](../CONTRIBUTING.md),
[AGENTS](../AGENTS.md) for coding agents, and the [tools reference](../tools/README.md).
