# Documentation

**Public BOF3 projects:** [Decompilation](https://github.com/raulcorreia7/bof3-decomp) · [Classic](https://github.com/raulcorreia7/bof3-classic) · [Enhanced](https://github.com/raulcorreia7/bof3-enhanced) · [Downloads](https://github.com/raulcorreia7/bof3-downloads) · [Tools](https://github.com/raulcorreia7/bof3-tools) · [Player](https://github.com/raulcorreia7/bof3-player) · [Mod packs](https://github.com/raulcorreia7/bof3-modpacks) · [Mod releases](https://github.com/raulcorreia7/bof3-mods) · [Wiki](https://github.com/raulcorreia7/bof3-wiki) · [Status](https://github.com/raulcorreia7/bof3-status)

Each page owns one topic. Modders start with [reproduce](reproduce.md) and
[subsystems](subsystems.md); developers start with [build](build.md), [matching](matching.md), and
[conventions](conventions.md); coding agents start with [AGENTS](../AGENTS.md) and
[llms.txt](../llms.txt).

## Pages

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

## Root and tool files

- [README](../README.md): project overview, quickstart, and license.
- [CONTRIBUTING](../CONTRIBUTING.md): contributor workflow, release cadence, and engineering rules.
- [AGENTS](../AGENTS.md): coding-agent rules, entry points, seam headers, and limitations.
- [llms.txt](../llms.txt): compact Markdown index for LLM inference.
- [Tools reference](../tools/README.md): every build/check command and the `tools/gate.txt` gate table.
- [Inputs](../inputs/README.md): local US disc requirements and hashes.
- [Third-party tools](../third_party/README.md): submodules, downloads, and licenses.
