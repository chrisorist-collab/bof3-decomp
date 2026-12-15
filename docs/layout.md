# Layout

Structural rules that are not mechanically checked by `make gate`. Header order (`order.py`),
linkage (`linkage.py`), include layers and format-header purity (`include_layers.py`,
`config/include_layers.toml`), and header guards (`check_tree.sh`) are enforced automatically.

## Shared code (`.inc.c`)

Code compiled into multiple images lives in a guard-less `.inc.c` file at the lowest folder that
covers every includer (`src/overlays/<group>/shared/<Name>.inc.c`, then `src/shared/<Name>.inc.c`).

- An `.inc.c` file has no header role and no standalone `check-plain` unit.
- Include it where retail's link order places the function; put one comment line above a mid-file
  include run: `/* Shared code, placed here for link order. */`.
- Group adjacent bodies into one `.inc.c` only when every includer takes them in the same order;
  keep bodies whose neighbours differ separate.
- Headers hold declarations only.

## Translation units and engine modules

- An image's contiguous text run is one translation unit (`<archive>_<slot>.c`) that `#include`s
  its function `.c` files and shared `.inc.c` files in link order under one `c` row in `splat.yaml`.
  A `.data`/`.rodata`/`.bss` run, a proven object edge (a function run recurring in the same order
  in three or more images), or the module-id word ends the unit.
- A designed engine module (`src/engine/<module>/<module>.c` + `<module>.h`) is one unit and one
  header. `game/00` is never one unit: `"%d"` is pooled twice in its `.rodata`, proving
  `Actor_DrawValueDigits` and `AreaAction_ShowSmallZenny` came from separate objects.
- `actor/ops`, `area/action`, and `gfx/palette` in `game/00` stay per-function because their
  jump-table `.rodata` alternates with `.data` rows of other objects.

### Order-sensitive macros

Pre-include declaration switches select a declaration variant when headers are first included, so
their `#define` must appear **before the unit's first `#include`**. Each pair shares one name with a
different qualifier or visibility; never merge them or move the `#define` into a header (see
`include/match/match.h` for the full `FAKE_DECL_*` list):

- `FAKE_DECL_SELF_VOLATILE` (`include/platform/mem.h`): `volatile` view of `g_Self`.
- `FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE` (`include/slus/data.h`): `volatile u8 g_GfxPalettePending` (and sibling `FAKE_DECL_*` switches in `include/match/match.h`).
- `ENGINE_LOCAL_DECLS` (engine module headers): prototypes visible only to `slus` and `game/00`
  (hiding them from overlays is required because overlays without a prototype compile calls
  differently).

## `g_Self` and task header

- `g_Self` (`0x1F800044`, scratchpad) holds the record whose handler is running (`Actor`,
  `PartyMember`, spell effect, `FishingState`, etc.). `struct Self` is incomplete by design: read
  through `SELF(Type)->member`, set with `SELF_SET(record)`, save/restore through a typed local or
  `SELF(void)`.
- Every record `g_Self` points to starts with the three-byte task header `flags` (`0x00`), `mode`
  (`0x01`), `step` (`0x02`). Per-object scratch at the tail is a union (`ext.<role>`).
- A second width/`volatile` view of one address is a cast macro naming the object itself, never a
  second `extern` (taking the address hoists it and changes bytes).

## Code-side data vs asset data

Programmer tables live in C; designer/tool payloads stay as `bin` rows extracted from the retail
disc into `build/assets/` and linked byte-for-byte. Decide in this order and stop at the first match:

1. **Code-side**: C indexes it through a typed access with visible element type and stride (e.g.
   `g_Weapons[i].price`, `Callback` table, `Vec2U8[]`).
2. **Code-side**: under 256 bytes.
3. **Asset**: the EMI table of contents or wiki format spec lists it as its own section/entry.
4. **Asset**: C only passes its address to a loader, decoder, renderer, or interpreter, or reads it
   at raw byte offsets through a cast.

A mixed block splits where the typed table meets the payload (e.g. `area067/14`: leading `Callback`
pointers in C, trailing payload as a `bin` row). Asset rows take `<archive>_<slot>_payload` unless a
reader identifies their format and role.

## Symbols and the link

Each named symbol has one row in `config/symbols/<image>.toml` (address-ordered; keys: `addr`,
optional `type`, `size`, `source`, `alias = true` for link-only aliases). `tools/build/link_symbols.py`
emits `PROVIDE(NAME = 0xADDR);` for undefined symbols (visible from the image's own table, resident
tables in `config/link.toml`, and `symbol_owners` in `splat.yaml`, except `exe/logo` which is
isolated) and `ASSERT(NAME == 0xADDR, ...)` for every defined symbol to prove placement at link time.
