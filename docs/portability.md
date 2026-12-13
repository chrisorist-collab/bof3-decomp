# Portability seams

Game source reads like 1997 C: no conditional compilation, no platform or compiler knowledge. Every
difference between the 1997 PS1 compiler and modern targets lives in the seam header folders
(`include/platform/`, `include/hooks/`, `include/match/`, plus the thin
`include/types.h` facade). Each seam macro has a matching form (`-DTARGET_PSX=1`, `MATCHING=1`,
token-identical to retail) and a portable form (`-DTARGET_PSX=0` or `-DNON_MATCHING=1`,
`AVOID_UB=1`).

- A port that maps PS1 memory elsewhere defines `PSX_ADDR` before including `mem.h` and **never
  edits a game file**.
- A host can override the defaults in `hooks/hooks.h` through its prelude. Only the game
  sources that call a hook include its header. `hooks/runtime.h` handles frame boundaries,
  suspension, playback and script timing. `hooks/overlay.h` handles loading and address
  resolution. `hooks/viewport.h` handles screen bounds and culling.
- `hooks/gameplay.h` preserves the original battle behavior by default. When a host's
  `DECOMP_FIX_BATTLE_ITEM_ROLLBACK()` returns nonzero, restoring a queued item leaves
  any other gear in its old row intact. The game uses `Item_Add` to find an existing
  stack or a free row. Matching builds reject this override.
- Format headers use `platform/types.h` for fixed-width fields and layout assertions. They can
  be included without the GPU tag types exposed by the compatibility header `types.h`.
- Game code uses `s32` and `u32`. The PS1 ABI uses `long` for these types. Host builds use exact-width
  integers. The hardware implementation includes the original PsyQ declaration directly.
  The generated host SDK uses standard `int32_t` and `uint32_t` for these words.
- The native source list in `tools/build/native.py` leaves hardware voice status to the host.
  The smoke test simulates silent voices. The PS1 implementation reads the SPU registers.
- `#ifdef AVOID_UB` is the only conditional allowed in game code, solely for a retail defect with no
  byte-keeping fix (`#else` keeps the retail lines, with a one-line defect comment and a matching
  `kind = "avoid-ub"` entry in `config/kept/portability.toml`).
- `tools/checks/portability.py` enforces the seam rules; `tools/tests/test_mem_seam.py` verifies
  `PSX_ADDR` translation.

## Runtime imports

```text
game.h
  slus/exports.h
    slus/functions.h
      platform/runtime.h
        stdio.h      sprintf
        string.h     strcat, strcpy, strlen, strncmp, strncpy
                     memcpy, memmove, memset
  common.h
    platform/platform.h  graphics, geometry, CD, kernel, sound
```

The retail compiler searches `include/platform/psx/psyq`. PsyQ 3.7's `string.h` includes
`strings.h`, which imports `memory.h`. The retail image supplies the functions
at the addresses in its symbol table. The standalone native build searches
`native/psyq` for generated declarations. A port can supply its own headers and
link its runtime through the native CMake target. Keep the provider's include
directory ahead of system headers. Game units need no SDK-specific string or
memory includes.

## Checking another CPU

After configuring the standalone build, compile every native game unit for a Clang target.
For example, run `python3 tools/checks/native_clang.py build/cmake mips64el-linux-gnu`.
CMake writes the shared compiler flags to `native/clang.rsp`. The check uses the generated
PsyQ headers, compiles freestanding objects and discards them. It requires a Clang build
with the selected backend.

A successful compile checks code generation and type layouts. Linking and running on a
device still require its platform libraries, SDK and runtime. Exercise byte order, memory
mapping, input, audio and graphics on the target before claiming support.

`TARGET_PSX` selects the retail platform. A MIPS CPU alone does not select the PS1 ABI.
The plain compiler and layout checks set `PSX_ABI=1` explicitly so they can inspect
PS1 records with matching assembly disabled.
