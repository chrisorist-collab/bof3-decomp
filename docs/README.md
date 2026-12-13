# Documentation

Each page owns one part of the project.

| Page                            | Job                                                                             |
| ------------------------------- | ------------------------------------------------------------------------------- |
| [toolchain](toolchain.md)       | Set up, build, compile, inspect bytes and find twins                            |
| [matching](matching.md)         | Match, diagnose and polish a function: gates, markers and labels                |
| [conventions](conventions.md)   | Write the code: types, values, helpers and comments                             |
| [naming](naming.md)             | Name a function, global, type, value, local, parameter or member                |
| [layout](layout.md)             | Where source, headers and symbols live, and how a header is laid out            |
| [units](units.md)               | Translation units: the evidence and the build to the disc                       |
| [portability](portability.md)   | `TARGET_PSX=1` vs `TARGET_PSX=0` seams, `PSX_ADDR`, types and `AVOID_UB` rules  |
| [subsystems](subsystems.md)     | Which `src/` directories, records and headers each subsystem owns, and its debt |
| [area-program](area-program.md) | The area image tail: the `AreaLoad` record and the sections it points to        |
| [reproduce](reproduce.md)       | `bof3` commands to inspect, export, and repack disc data                        |

The root files: [README](../README.md), [CONTRIBUTING](../CONTRIBUTING.md),
[AGENTS](../AGENTS.md) for coding agents, and the [tools reference](../tools/README.md).
