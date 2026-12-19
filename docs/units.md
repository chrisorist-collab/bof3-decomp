# Units

How retail object boundaries are proven and how functions and data group into translation units.

## The model

One `.c` file is one object of the retail link: its functions in address order, with data only those
functions use. Where the retail bytes show no boundary, the image or engine module stays one unit.

- **Unit file:** one `c` row in `splat.yaml` at its first function. Named for what it holds in
  `lower_snake_case` (never an address or offset): a wiki-identified place or spell (`mcneil.c`,
  `inferno.c`), `<archive>_<slot>.c` for a single-unit image with no unique name, or `<role>.c`
  (`battle_hooks.c`, `scene_frame.c`) when an image has multiple units.
- **Overlay header:** `overlay_header.c` (the module-id word at byte 0) is its own row and object.
- **Shared source:** a body or run linked by multiple images lives in one `.inc.c` under
  `src/overlays/<group>/shared/` or `src/shared/`, included at its link-order position inside the
  unit (no thin wrapper `.c`).
- **Handler tables beside their unit:** a contiguous table run beside its handler unit is one `.data`
  row of the unit's name, defined at file scope at the end of the `.c`. Use `<unit>_data.c` only when
  a unit's data sits in multiple non-contiguous chunks or the unit already owns a row of that section
  (the linker places one object's section at its first row).

## Boundary evidence

Measured across all 428 images (12,529 functions):

| Signal                   | Rule                                                                                                              | Grade      |
| ------------------------ | ----------------------------------------------------------------------------------------------------------------- | ---------- |
| `.rodata` alignment      | Each object's `.rodata` starts on an 8-byte offset from the rodata run, padded by a zero word (119/127 fills fit) | Proven     |
| Duplicate string literal | GCC pools one copy per TU; two copies (`"%d"` in `game/00`) prove two objects                                     | Proven     |
| PsyQ member              | 732 SDK objects in `config/sdk_units.jsonl` bound the game objects around them                                    | Proven     |
| Recurrence               | A run of bodies (equal after relocations) whose neighbour differs across images                                   | Recurrence |
| Shared beside unique     | A body linked by 3+ images next to code unique to one image                                                       | Probable   |
| Disjoint data runs       | Trailing data runs used by disjoint function runs in address order                                                | Probable   |
| `.text` padding          | Objects are 4-byte packed (only 5 `nop` pads in 12,529 gaps); code alone proves nothing                           | None       |

A proven boundary is an **interval**: after the last user of object A's `.rodata` and before the
first user of object B's. Within an interval, cut before the first function of the next repeated
block, else before the first table user. 204 images have no boundary and stay one unit. In
`scenario`, 22 fills contradict function order, so scenario fills are treated as probable.

What the bytes never show: boundaries between objects with no `.rodata` or 8-byte-aligned `.rodata`,
original filenames, `static` order beyond link order, and whether a shared run was linked as an
object or `#include`d.

## Unit rules and exceptions by image family

- **Boss (35 images):** 34 have no proven boundary and stay `<archive>_<slot>.c`; `boss004/13` has
  three units at proven fill words.
- **Scenario & `plchar`:** `scenario` splits only at proven fill words; `sce10eff` keeps three files
  because its `.data` lies in two non-contiguous runs. `plchar` splits at recurrence edges.
- **Commu:** `commu00` has two `.text` runs with no proven cut (keeps its files); splitting
  `commu02` at its recurrence edge or `commu05` at its duplicate string moved bytes, so both stay
  unsplit until the cut within the interval is pinned.
- **Area & `bmagic`:** recurring runs get canonical unit names across images (`area_screen`,
  `area_screen_slide`, `area_screen_update`, `area_flock`, `area_camera`, `area_palette_fades`,
  `area_advance_countdown`, `area_scene_init_actor`; `effect_brighten_palette`,
  `effect_sparkle_fade`, `effect_sparkle`, `bmagic_alloc_effect`, `bmagic_ring_band`,
  `bmagic_ring_disc`, `bmagic_fire_shadow`, `bmagic_vitalize_actor`, `effect_draw_textured_quad`).
  Any function requiring `FAKE_DECL_SELF_VOLATILE` must be its own unit because the macro is
  per-TU (e.g. `area099/13`).
- **Menu & battle:** split by role (`menu_save_slots`, `battle_round_end`); recurring window kit uses
  `menu_windows`, `menu_equip_windows`, `menu_inventory_windows`. A function needing a different
  global width or pre-include macro (`TASK_VOLATILE`, `FAKE_DECL_SELF_VOLATILE`) uses a local cast
  macro or stays its own unit.
- **Engine (`slus` & `game/00`):** never cross a `data_N` or `.text` segment break (each `data_N` is
  one object). These must stay separate units:
  - Functions with a `section_placements` row in `target.toml` (keyed by unit name; folding drops the
    jump table).
  - Functions with inner asm entry points (`LZ77_RestoreRegisters`, `LZ77_CopyBytes` in
    `lz77_decode`).
  - Second-`.text`-segment functions (`Camera_SetEncounter` and its four `func_801C7...` neighbours).
  - `Item_GetRecord`, `Item_GetEquipability`, `Item_GetFlags`, `Item_GetDescription`, `Item_CanEquip`
    (4-byte zero fills between `.rodata` tables `D_80149F3C`–`D_80149F84` prove separate objects;
    folding removes the fills and breaks the match).
  - `Battle_CommandGridIconStart` in `battle/15` (defines `FAKE_DECL_SELF_VOLATILE`).
  - `sound` and `emi`: already single units that include cross-module bodies
    (`Actor_PlayCueByDistance`, `CD_OnSync`); folding those bodies into the module folder violates
    `config/naming_tags.toml`.

## Data storage and `lui`-sharing caveat

Write text as string literals (`\xNN` only for non-ASCII glyph codes). Choose storage from the
compiled bytes:

- Constant copied to stack and read only from the copy → initialized local array/struct
  (e.g. `Menu_DrawButtonCaption`).
- Read-only data read in place → string literal or `const` (`static const` for one unit).
- Writable initialized / zero-filled data → file-scope global (`static` for one unit).

**`lui`-sharing caveat:** Group adjacent globals into a struct only when code proves one object
(shared base register, stride, block copy, or passed address) **and** bytes still match. GCC 2.7.2
shares one `lui` across members of a struct whereas separate symbols get one `lui` each, so
regrouping can change instructions. Known groups that must stay loose: the EMI ring/stream loader
words, the XA block, `g_UITitle*`, and the message-state words.

## Splitting a unit

Split only at a proven object boundary (never merely because names differ):

- Functions in each resulting unit must be contiguous in address order (never interleave).
- Place the cut after the last user of the prior `.rodata` and before the first user of the next.
- Jump-table `.rodata` rows take the name of the unit whose function uses them; `.data` rows follow
  the unit that reads them.
- Shared `.inc.c` files keep their include position in the unit that surrounds them.
- Drop any trailing `#undef` of a header macro when a function file joins a unit.
