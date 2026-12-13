# Coding conventions

Rules for evidence, types, values, storage, SDK usage, and comments that are not mechanically
enforced by `make gate`. Formatting (`format.sh`), C89/enums/K&R/raw addresses (`check_tree.sh`),
linkage (`linkage.py`), prototypes (`prototypes.py`), header order (`order.py`), and breadcrumbs
(`crumbs.py`) are checked automatically.

## Evidence

Every name, type, and constant needs retail evidence from a reader, writer, API argument, or table.
Record the evidence in the commit body; without evidence, keep `func_<ADDR>`, `D_<ADDR>`, or
`unk_<OFF>`.

- **Order of evidence:** (1) developer disc labels, (2) retail text and data (the player's words),
  (3) reference notes, (4) what the code visibly does in game terms (`Area_ActorFly`,
  `Effect_CountDownTimer`).
- **Not evidence:** a matching count ("3 entries, so party"), an offset coincidence, a type alone,
  or a tool's guess. Community notes confirm uses already shown by code; they are never sole proof.
- **`config/symbols/<image>.toml` `source`:** one short present-tense sentence in game terms saying
  what the symbol does or holds. Omit callers, addresses, implementation details, and naming
  rationale; omit the field if unknown.
- **Language:** identifiers are English (translate romaji/shorthand: `SISYOU` → `Master`); retail
  data tables and strings keep their retail bytes and spelling.

## Types and values

A type reflects the shape retail accesses prove; a value reflects what readers/writers prove.

- **Fewest types:** reuse shared fundamentals in `include/common/{geometry,color,fixed}.h` (`Pos2`,
  `Vec2U16`, `Vec3S16`, `Vec3S32`, `Coord2`, `Coord3`, `RGBU8`, `RGBS8`, `RGBU16`) and PsyQ types
  (`VECTOR`, `SVECTOR`, `DVECTOR`, `CVECTOR`, `RECT`) where padding matches. A recurring role is a
  `typedef` (`WorldPos`, `SpriteScale`, `CameraAngle`).
- **Casts to member access:** convert `*(T *)(base + off)` only when multiple accesses prove the
  struct layout. Signedness comes from the load instruction (`lb` → `s8`, `lbu` → `u8`, `lh` →
  `s16`, `lhu` → `u16`) and belongs in the declaration, never in repeated site casts. Never cast a
  pointer through `u32`/`s32`.
- **Enum vs `#define`:**
  - Flag bits (`|` / `&`) → `typedef enum <Name>Flags` (bit 31 as `0x80000000`).
  - Closed state/mode/command sets (`==` / `switch`) → `typedef enum <Name>` with explicit values.
  - IDs → retail fixed-width integer + anonymous `enum` of values (struct members never use enum
    types because GCC 2.7.2 makes enums 4 bytes; enforced by `sources.py`).
  - Counts, sizes, strides, limits, `#if` values, asm/linker values → `#define`.
  - Full-word yes/no values → `bool` (`s32`) with `true`/`false`; byte-wide yes/no → `u8` with
    `true`/`false`.

### Values and units

Write numbers the way their readers use them:

| Use                                              | Form                                                             | Example                            |
| ------------------------------------------------ | ---------------------------------------------------------------- | ---------------------------------- |
| Bit test/set/clear (`&`, `\|`, `^`, `~`, shifts) | Named flag or hex                                                | `ITEM_FLAG_VITAL`, `0x80`          |
| Byte/halfword mask                               | `BYTE_MASK`, `HALF_MASK`                                         | `id & BYTE_MASK`                   |
| Counts, indices, bounds, timers                  | Decimal                                                          | `8`, `24`                          |
| Coords, pixels, speed, HP, damage, price, color  | Decimal (signed if negative)                                     | `-4`, `320`, `128`                 |
| Byte offsets and strides                         | Hex                                                              | `0x140`                            |
| Angles (`4096` = full turn)                      | `ANGLE_45`/`90`/`180`/`270`, `DEG(d)`, else decimal              | `ANGLE_90`, `341`                  |
| Fixed point 4.12 (`4096` = 1.0)                  | `ONE`, `ONE / 2`, `ONE / 4`, `FIXED_MUL`                         | `ONE / 2`                          |
| Fixed point 16.16                                | `Coord` union (`COORD_INT`/`COORD_FRAC`) or `FIX_INT`/`FIX_FRAC` | `FIX_INT(x)`                       |
| Empty/none sentinel                              | Named sentinel or width-matched hex                              | `GAME_NONE`, `0xFF`                |
| Sound effect                                     | `EMI_SE_ID(bank, index)` (`include/audio/se.h`)                  | `EMI_SE_ID(SND_BANK_COMMON, 0x00)` |
| Pad buttons / SDK constants                      | PsyQ names                                                       | `PADLup \| PADLdown`               |
| Text control codes                               | `include/game/text.h` macros                                     | `STRING_END`                       |

Keep a `U` suffix on `#define` constants compared against unsigned retail operands. Keep angles
(`ANGLE_180`) distinct from fixed-point scales (`ONE / 2`). A constant shared by 2+ sites gets a
`TAG_UPPER_SNAKE` name with its unit; a one-off stays literal with a comment if non-obvious.

### Strings, tables, and `static const`

- **Strings:** always string literals, never hex byte arrays. Use `char` for C library/SDK/disc
  strings (`"MATH_TBL"`) and `u8` with `include/game/text.h` pieces for game text (`"Set" T_SP "rod"`).
- **Data and function tables:** typed arrays of structs or function pointers (`Callback` /
  `<Role>Callback`), never `u32` address blobs. Use plain brace rows (macros only for designer-authored
  item/enemy/character records or error-prone bit packing).
- **`static const` scalar caveat:** GCC 2.7.2 `-O2 -G0` keeps `static` functions, initialized
  `static` `.data`/`.rodata` tables, and `static` `.bss` in place without changing bytes—**except** a
  `static const` scalar read by code, which GCC folds into an immediate, dropping retail's symbol
  load. Keep such scalars as non-`static` `const`.

## SDK names

PsyQ is linked into every image: never shadow SDK/libc names or define `CHAR_BIT`, `CHAR_MAX`, or
`CHAR_MIN`. Call PsyQ functions and macros directly (`CdControl`, `setXY0`, `setRGB0`, `getClut`,
`gte_*`) rather than open-coding or wrapping them 1-to-1; keep open-coded forms only where the SDK
macro changes bytes (`kept: <reason>`). Keep `include/platform/psx/psyq/` unmodified; game-only SDK additions live
in `include/platform/sdk.h`.

## Comments

Comments state **what** or **why**, never **how**, and only where a name or type cannot:

- Above a type, table, or shared-header function: role, units/ranges, or reader (with address) when
  not obvious from the name.
- Beside a struct member: `/* 0xXX */` offset, then role if needed.
- At a fake-match helper: `/* FAKE: <reason>. */` (the only marker form; never leave failed attempts
  in source).
- At a retail bug kept for byte-matching: `/* @bug <what goes wrong and when>. */`.
- Tool directives (`clang-format off`, `M2CTX` guards) and legal text stay as required.
