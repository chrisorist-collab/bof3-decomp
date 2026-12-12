# Area program format

An area image `emi/world<NN>/area<NNN>/{13,14}` loads at `0x801F2C00`. It is code (the overlay's functions) followed by a
tail. The tail is the `AreaLoad` record (`include/area/map.h`, 0x44 bytes) plus everything the record points to, plus a few
tables only the overlay's own code reads. 196 images follow this; 16 are data only (no function, no record in the tail).
`world00/area030` also loads two programs elsewhere (slots 04 and 05) and is not covered here.

## How the engine finds each section

The exe reads `g_AreaLoads[area]` (200 absolute addresses, `src/engine/slus/actor_owner_run_data_2.c`); 179 of the 180
areas with code point into the area's own tail. Every field of the record is an absolute address into that tail, so the
sections can sit in any order and a split of the tail must keep every byte in place.

- 0x00 → `setup_stream`; section: setup stream; reader: `Area_RunSetupStream`; tails: 179
- 0x04 → `setup_lists`; section: `u32[]` of setup chains, indexed by `message_id & 0xFFF`; reader: `actor_turn_step.c`, `actor_wander.c`; tails: 103
- 0x08 → `def_rows`; section: actor definition rows, 8 bytes each; reader: `actor_spawn_from_def_row.c`, `actor_spawn_party.c`; tails: 179
- 0x0C → `route_points`; section: route points, three `u16` (x, y, z) each; reader: `area_move_route.c`; tails: 28
- 0x10 → `scripts`; section: `u32[]` of actor scripts, by `ScriptState.script_index`; reader: `actor_wander.c`; tails: 179
- 0x14 → `scripts_14`; section: `u32[]` of actor scripts; the 0x18 list is a later slice of it; reader: none found; tails: 127
- 0x18 → `actor_indices`; section: `u32[]` by the `SET_RECORD_INDEX` operand and by party slot; reader: `script_ops_stage.c`, `scene_setup_party.c`; tails: 127
- 0x1C → `camera_scripts`; section: `u32[]` of scripts, by `D_80143FBF`; reader: `actor_move.c`; tails: 101
- 0x20 → `exits`; section: 12-byte exit records, `last_exit + 1` of them; reader: `Area_RequestLinkAtCell`; tails: 171
- 0x24 → `exit_lists`; section: 10-byte rows of conditional exits; reader: same; tails: 10
- 0x28 → `exit_counts`; section: one count per exit list; reader: same; tails: 10
- 0x2C → `unk_2C`; section: 8-byte rows, in front of the setup stream; reader: none found; tails: 91
- 0x30 → `last_exit`; section: index of the last exit; reader: `Game_EnterArea`, `Area_RequestLinkAtCell`; tails: 162 nonzero
- 0x32 → `flags`; section: `AreaLoadFlags`; reader: `Game_EnterArea`; tails: 179
- 0x34 → `steps`; section: `Callback[]` by answer step id below 0x80; reader: `ui_message_dispatch_answer_step.c`; tails: 104
- 0x38 → `matrix`; section: 32-byte GTE colour matrix; reader: `game_area_change.c`; tails: 1 (area 77)
- 0x3C → `area_scripts`; section: `Callback[]` of op `CALL_AREA_SCRIPT`; reader: `script_ops_flow.c`, `script_ops_wait.c`, `area_action_run.c`; tails: 119
- 0x40 → `callback`; section: the overlay's own setup function; reader: `Game_EnterArea`; tails: 67

The record is the last object in 80 tails; in the other 99 something follows it. Areas with conditional exits (0x24 and
0x28): 0, 3, 23, 87, 98, 102, 131, 135, 170 and 188. `flags` values seen: 0 (142), 0x10 fairy village (11), 0x01 world map
(9), 0x06 (9), 0x40 shop (6), 0x21 (2).

A tail symbol is named `g_Area<Member>` after the record member that points to it (`g_AreaSetupStream`, `g_AreaExits`),
private to its image like `g_AreaModeHandlers`; the entries of a list add their index (`g_AreaScript0`, `g_AreaSetupChain1`).

## Section formats

**Exits.** 12 bytes: `cx, cy, u16 key, u16 x, u16 y, u8 mode, u8 span, u8 kind, pad`.
The section ends exactly `12 * count` bytes before the next one in 160 of 171 tails. The other 11
have 12 to 84 extra bytes.

**Setup stream and setup chains.** Records are `type << 4 | arg`. Their lengths are `s_ScriptOpcodeLengths`
(`area_run_setup_record.c`): 0x11, 0x10, 0x13, 0x12, 0x11, 0x12, 0x10, 0x11, 0x0C, 0x0D, 0x0E, 0x0E, 0x02, 0x04, 0x07 for
types 0 to E. Control records: `F0`/`F1` (test block), `F4` (if chain with `F6 arg`, `F7`, `F8`, `F5`), `F9 id`, `FA`, `FD`,
`FE`; `FF` ends the stream. A test is `F0 test arg`: one argument byte for tests 0, 2, 8 and 12, three for test 9
(`g_AreaScriptTests`). Walked with these lengths, 175 of 179 setup streams reach `FF`.

**Actor scripts (0x10, 0x14, 0x18, 0x1C).** Byte code run by `Script_Run`. `s_ActorScriptLengths[256]`
(`src/engine/game/00/data.c`) holds the total bytes of each opcode, the opcode byte included; `Script_FindLabel` steps by it.
With the rules below, 3,482 of the 3,497 script, index and camera entries tile (99.6%): the walk ends inside the entry with only
zero padding left. A zero table entry (`00`, `67`..`7F`, `8D`..`8F`, `96`, `97`, `9E`, `B6`, `B7`, `BF`, `CF`) is not an opcode.

- `0E`, `0F` run script, run talk script → 4, or 5; rule: 5 when operand 3 has `ACTOR_SCRIPT_RUN_BEGIN`: one more operand, the route row
- `F8` set actor mode → 2, or 5; rule: 5 when operand 1 is `ACTOR_MODE_ATTACH` (`Area_SetActorMode` moves the cursor 3 more)
- `03`, `DE` call area script → 2 and more; rule: the area script may move `g_ScriptState->cursor` itself, so the length depends on the area and the script index
- `C1` add palette fade → 4; rule: the handler advances 4; the table says 5, so the label search steps one byte too far over a `C1`
- `A0`..`AF` variable ops → 2, 2, 1, 1; rule: by `opcode & 3`: set, is-equal, inc, never (`Game_ScriptVarSet`, `Game_ScriptVarIsEqual`, `Game_ScriptVarInc`, `Game_TestNever`)

Every other opcode takes its table total; `04`..`09` are 7 bytes, `01` and `02` 3, `C7` 11, `FE` 3. Of the 15 entries that do not
tile, 12 follow a `03` or `DE`.

The enums in `src/engine/actor/ops/ops.h` lack: the `A0` group (its four ops and the `opcode & 3` selector), the walk
opcodes `10`..`4F` (facing in bits 3 to 5, count in bits 0 to 2) and the route-wait opcodes `50`..`5F` (wait in the low
nibble). Two comments disagree with the handlers: `ACTOR_SCRIPT_APPEARANCE_ADD_PALETTE_FADE` lists three operands where the
table gives 5 bytes (the handler reads three and takes 4), and `ACTOR_SCRIPT_CONTROL_RUN_ACTOR` says seven operand bytes where
the handler reads eight.

The setup record list entries are setup chains, not actor scripts: records and control codes of the setup grammar above, ended by `FF`. Walked with `s_ScriptOpcodeLengths` and one test argument byte, 654 of 670 reach their end; 15 never reach an `FF` and 1 stops short.

**Actor definition rows (0x08).** Bytes 0 to 3 are the scratchpad setup the row copies; bytes 4 to 7 are a pointer into the
tail. A setup record of type A or B names a row by `script[9]`.

**Handler tables.** `steps` and `area_scripts` hold function pointers into the overlay; they are the only code-side parts
of a tail.

## Order and size

The first occurrence of each section, over 179 tails: exits, the 0x2C block, setup stream, `scripts`, the 0x14 and 0x18
lists, camera list, setup lists, definition rows, `steps`, `area_scripts`, record. The 179 tails add up to 415,815 bytes:
actor scripts 48%, setup stream 21%, setup chains 13%, exits 4%, overlay-private tables 4%, record 3%, the rest 7%.

## Overlay-private tables

The overlay's own code reads 582 tables at fixed offsets in the tail (`AREA_PAYLOAD_FIELD`, `Area_ClaimPartyActor`, the cell-actor
macros, `SYS_DISPATCH_BYTE`). They are parallel arrays indexed by a pair or an entry, for example in `area148` x at `0x40 +
pair`, y at `0x41 + pair`, z `u16` at `0x14 + pair`. Each tail keeps one `bin` row, `<archive>_<slot>_payload`, that covers
them.

## Deviations

- `world01/area049/13`: `g_AreaLoads[49]` is `0x8011818C`, outside the window; the tail has no record.
- The 16 data-only images have no record; `g_AreaLoads` repeats `D_801F2DD4`, `D_801F2EC8` and `D_801F2C9C` for them.
- 0x24 and 0x28 are used by 10 areas, 0x38 by area 77 only.
- 99 tails have bytes after the record (2,597 bytes the next section does not claim).
- 4 of 179 setup streams do not reach `FF` in a linear walk: a control record the grammar above misses.

## Open

1. A reader for `scripts_14` and `unk_2C` (nothing in `src/engine` references them; scenario code may).
2. The bytes 0 to 3 of a definition row and the row layout of `unk_2C`.
3. The 15 actor script entries that do not tile, and the per-area lengths of `03` and `DE`.
4. Tail bytes that neither a pointer nor a code read reaches.

Splitting a tail into one `bin` row per section needs an address anchor for each row; the actor-script streams and the setup chains parse.
