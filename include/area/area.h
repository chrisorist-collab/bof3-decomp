#ifndef AREA_AREA_H
#define AREA_AREA_H

/* A world area: the map bundle the area program loads at 0x80104000 (grid
 * dimensions, per-cell corner heights, tile rectangles, the per-cell byte-code
 * table, and the object and record lists), the scene/step table at 0x800E3800
 * and the area script table at 0x800D3800. The area overlays build the field
 * mesh, place objects and run the area script from these bytes; the game
 * overlay queries the same grid. Format: @source: wiki:formats/area.
 *
 * Readers: `exe/slus_004_22@0x80155560` indexes the interleaved tile table offsets;
 * `exe/slus_004_22@0x8014DD3C` stores scene record byte +0x07 at work+0x2C and
 * `exe/slus_004_22@0x8014D6DC` uses it as a script-table index.
 *
 * Per-cell byte-code values, record-list opcodes and `scroll_1E` have no known
 * meaning and keep offset names.
 *
 * One definition per world object: the area overlays include this header
 * instead of redeclaring a record (@source: wiki:formats/area).
 *
 * The formats:
 *
 * - `AreaMapBundle` and its cell rows: map bundle.
 * - `AreaActorDef`, `AreaActorDefs`: scene/step table.
 * - `AreaScripts`, `AreaScriptSection`: area script table.
 * - `Vec2U16`: a neighboring buffer; the area program owns it.
 *
 * The format sections are in @source: wiki:formats/area.
 */

#include "gfx/prim.h"
#include "types.h"
#include "match/match.h"
#include "common/fixed.h"
#include "common/geometry.h"
#include "platform/mem.h"
#include "platform/platform.h"
#include "sys/scene.h"
#include "engine/actor/motion/motion.h"

/* The world overlays' own records. Every area program keeps its scratch in
 * the `0x800E4800` window (@source: wiki:formats/area#neighboring-buffers):
 * the AREA027 trail rows, the AREA028 slot rows and the AREA028 position ring
 * live there, each overlay reading its own shape of the same bytes. */

#define AREA_MAP_BUNDLE_SIZE             0x30

/* A scenario script owns the field while the active bit is set. */
#define GAME_SCRIPT_ACTIVE()             (g_Game.flags & GAME_FLAG_SCRIPT_ACTIVE)

#define AREA_MAP_CELL_RECORD_SIZE        0x04

#define AREA_TILE_RECT_SIZE              0x04

#define AREA_MAP_LIST_RECORD_HEADER_SIZE 0x04

#define AREA_MAP_CELL_HEADER_SIZE        0x04

#define AREA_MAP_OBJECT_HEADER_SIZE      0x04

#define AREA_ACTOR_DEF_SIZE              0x08

#define AREA_WORK_POINTERS_SIZE          0x10

/* The palette arena: one 16 KB CLUT arena (256 units of 0x40 bytes) that the
 * area, ETC, BATTLE and BMAGIC families fill in slices, with a working copy the
 * engine uploads wholesale when `g_GfxPalettePending` is set (`@0x8014E22C`, 32 rows of
 * 0x200 bytes; `@0x8014E284` does the copy). `include/gfx/prim.h` names
 * the working copy. */
#define AREA_PALETTE_ARENA               PSX_ARENA_PALETTE            /* offset 0 in the arena */
#define AREA_PALETTE_ARENA_33A00         (PSX_ARENA_PALETTE + 0x200u) /* +0x200, 512 B; panel colors at +8 */
#define AREA_PALETTE_ARENA_33C00         (PSX_ARENA_PALETTE + 0x400u) /* +0x400, 512 B, BMAGIC/BATTLE */
#define AREA_PALETTE_ARENA_33E00         (PSX_ARENA_PALETTE + 0x600u) /* +0x600, 1024-6144 B, 200 archives */
/* The working copy of the palette banks (g_GraphicsPaletteDest): palette animations and fades write it, and the pending
 * flag g_GfxPalettePending asks the next frame to upload it. */
#define AREA_PALETTE_WORK                PSX_ARENA_PALETTE_WORK
/* The script tables g_Scripts alternates between: the field's, the battle's and the battle magic's. */
#define AREA_SCRIPT_TABLE                PSX_ARENA_AREA_SCRIPTS
#define BATTLE_SCRIPT_TABLE              PSX_ARENA_BATTLE_SCRIPTS
#define BMAGIC_SCRIPT_TABLE              PSX_ARENA_BMAGIC_SCRIPTS
#define AREA_PALETTE_UNIT                0x40u  /* one CLUT entry */
#define AREA_PALETTE_ROW                 0x200u /* one upload row (32 rows) */
#define AREA_PALETTE_COLORS              256    /* colour words of one upload row */
#define AREA_PALETTE_ROWS                32u    /* rows of one palette bank */

/* The palette bank rows the BMAGIC and BATTLE families own: 26 is the BATL_OVR bank, 2 the BMAGIC/BATTLE slice at AREA_PALETTE_ARENA_33C00. */
#define AREA_PALETTE_BATL_OVR_ROW        26
#define AREA_PALETTE_BMAGIC_ROW          2
/* Entry 0 of a palette cell is the transparent colour (the battle effects clear it); the visible colours start at entry 1. */
#define AREA_PALETTE_FIRST_VISIBLE_COLOR 1
/* Row `row` of the working palette and of the arena copy it is rebuilt from. */
#define AREA_PALETTE_UPLOAD_ROW(row)     (AREA_PALETTE_WORK + (row) * AREA_PALETTE_ROW)
#define AREA_PALETTE_ARENA_ROW(row)      (AREA_PALETTE_ARENA + (row) * AREA_PALETTE_ROW)

/* One palette upload row: 256 colour words. */
typedef u16 PaletteRow[AREA_PALETTE_COLORS];

/* The rows of one palette bank. */
typedef PaletteRow PaletteBank[AREA_PALETTE_ROWS];

ASSERT_SIZE(PaletteRow, AREA_PALETTE_ROW);
ASSERT_SIZE(PaletteBank, AREA_PALETTE_ROWS* AREA_PALETTE_ROW);

#define g_AreaPaletteArena           (*MEM_PTR(PaletteBank, AREA_PALETTE_ARENA))
#define g_AreaPaletteCopy            (*MEM_PTR(PaletteBank, AREA_PALETTE_WORK))

/* The area view space: a cell is 0x80 units wide and cell 128 sits on the origin;
 * a cell's centre is half a cell past its corner. */
#define AREA_CELL_ORIGIN             0x4000
#define AREA_CELL_HALF               0x40
#define AREA_COUNT                   200
#define AREA_CELL_GRID_ROWS          56                   /* rows of the cell grids: g_AreaCellGrid and g_AreaCells */
#define AREA_CELL_GRID_COLS          28                   /* columns of the cell grids */
#define MAP_BUNDLE_BASE              PSX_ARENA_MAP_BUNDLE /* the map bundle */

/* The area program's work memory (AreaRuntimePointers.work). */
#define AREA_WORK                    PSX_ARENA_AREA_WORK

/* The work memory read as one layout: each task names the table it lays there for its effect. */
#define AREA_WORK_AS(Type)           MEM_PTR(Type, AREA_WORK)

#define WORLD_VERTEX_RECORD_SIZE     0x28

/* The trail row: 0x98 bytes. The AREA027 program keeps three of them at
 * `0x800E4800` (`@0x801F2D5C` walks them with that stride) and stages each
 * one through `@0x801F2E3C` and `@0x801F304C`. */
#define WORLD_TRAIL_SIZE             0x98
#define WORLD_TRAIL_MAX              32

#define WORLD_SLOT_WORK_SIZE         0x10
#define WORLD_WORK_SLOT_COUNT        32u
#define WORLD_WORK_SLOT_STRIDE       0x10u

/* One area slot's message record: WORLD_ShowAreaSlotMessage shows messages[i]
 * through func_80150224 for the first tag that equals byte 0 of a battle
 * record row. Each area program holds its records back to back (1-7 per
 * image, for example world04/area197/13 at 0x801F4A2C). */
#define PARTY_MEMBER_MESSAGE_COUNT   4
#define PARTY_MEMBER_MESSAGE_SIZE    0x0C

#define AREA_MAP_TILE_SELECTOR_COUNT 4
#define FLOCK_FACING_COUNT           4

/* Word offsets of the 4-byte rectangular UV and 8-byte explicit quad UV entries for one selector slot in AreaMapBundle. */
typedef struct AreaMapTileOffsets {
    u16 rect_uvs; /* 0x00 */
    u16 quad_uvs; /* 0x02 */
} AreaMapTileOffsets;

ASSERT_OFFSET(AreaMapTileOffsets, quad_uvs, 0x02);
ASSERT_SIZE(AreaMapTileOffsets, 0x04);

/* Script id and horizontal mirror flag chosen per facing for a world-map flock bird. */
typedef struct FlockFacingScript {
    u8 script; /* 0x00 */
    u8 mirror; /* 0x01 */
} FlockFacingScript;

ASSERT_OFFSET(FlockFacingScript, mirror, 0x01);
ASSERT_SIZE(FlockFacingScript, 0x02);

/* `0x80104000` - the map bundle: a fixed 0x30-byte header of `u16` section
 * offsets in 4-byte units, then the per-cell tables. Readers: the area init
 * `@0x80153DE8` (publishes the byte-code base into `g_AreaCellCodes`), the height
 * query `@0x8015477C` (119 overlay call sites), the mesh builders and the
 * record-list interpreters `@0x801576FC`, `@0x80157F98`, `@0x801580A4`,
 * `@0x80158B24`, `@0x8015507C`, `@0x80155B40`; the grid readers live in
 * emi/etc/game/00 (`@0x8019C4F0`, `@0x8019C794`, `@0x8019EC20`). */
#define AREA_MAP_BUNDLE_COLOR_COUNT 2
#define AREA_CELL_CORNER_PAIR_COUNT 2
#define AREA_MAP_LIST_OPERAND_COUNT 2

typedef struct AreaMapBundle {
    u8                 width;                                      /* 0x00 - grid width in cells */
    u8                 height;                                     /* 0x01 */
    u16                grid_offset;                                /* 0x02 - cell grid, 4-byte units:
                                     *        (0x30 + width*height*4 + align4(width*height)) / 4 */
    AreaMapTileOffsets tile_offsets[AREA_MAP_TILE_SELECTOR_COUNT]; /* 0x04-0x13 - per selector, A then B */
    u16                byte_code_offset;                   /* 0x14 - per-cell byte-code table (`g_AreaCellCodes`):
                                *        (0x30 + width*height*4) / 4; equals
                                *        width*height + 12 in 200/200 payloads */
    u16                reserved_16;                        /* 0x16 - zero in 200/200, no reader */
    u16                reserved_18;                        /* 0x18 - zero in 200/200, no reader */
    u16                color[AREA_MAP_BUNDLE_COLOR_COUNT]; /* 0x1A-0x1D - runtime color words, written by the engine
                                *            (`@0x801583BC` is the only header store) and
                                *            read at `0x8010401A + (mask >> 3) * 2` */
    u16                scroll;                             /* 0x1E - shipped 0xF300-0xFA90 in 76/200, meaning open */
    u16                opcode_list_offset;                 /* 0x20 - record list, opcode byte & 0x3f */
    u16                record_list_offset;                 /* 0x22 - record list, opcode byte & 0x7f */
    u16                cell_record_offset;                 /* 0x24 - indexed by the 4-byte-unit ids in g_AreaCellGrid */
    u16                reserved_26;                        /* 0x26 - zero in 200/200, no reader */
    u16                object_list_28;                     /* 0x28 - tag + body size, walked by the map interpreter */
    u16                height_offset;                      /* 0x2A - height-byte table; u16[+0x2A]*4 == size in 187
                                *        payloads, == size - width*height in the rest */
    u16                reserved_2C;                        /* 0x2C - zero in 200/200, no reader */
    u16                reserved_2E;                        /* 0x2E - zero in 200/200, no reader */
} AreaMapBundle;

ASSERT_SIZE(AreaMapBundle, AREA_MAP_BUNDLE_SIZE);
/* A bundle record's first word carries its type in the top byte. */
#define AREA_RECORD_TYPE_MASK (0xFFu << 24)
#define AREA_RECORD_TYPE_81   (0x81u << 24)
ASSERT_OFFSET(AreaMapBundle, width, 0x00);
ASSERT_OFFSET(AreaMapBundle, height, 0x01);
ASSERT_OFFSET(AreaMapBundle, grid_offset, 0x02);
ASSERT_OFFSET(AreaMapBundle, tile_offsets, 0x04);
ASSERT_OFFSET(AreaMapBundle, byte_code_offset, 0x14);
ASSERT_OFFSET(AreaMapBundle, opcode_list_offset, 0x20);
ASSERT_OFFSET(AreaMapBundle, height_offset, 0x2A);

/* D_80104000 */
FAKE_ALIAS_DECL(AreaMapBundle g_AreaMapBundle);

/* The bundle at its load address; a section address built from it adds the base last, a local copy adds it first. */
#define AREA_MAP_BUNDLE          MEM_PTR(AreaMapBundle, MAP_BUNDLE_BASE)
/* The bundle bytes at its load address, routed through PSX_ADDR. */
#define AREA_MAP_BYTES           MEM_PTR(u8, MAP_BUNDLE_BASE)
/* The per-cell corner heights immediately following the 0x30-byte AreaMapBundle header. */
#define AREA_MAP_CELLS           MEM_PTR(AreaCellCorners, MAP_BUNDLE_BASE + AREA_MAP_BUNDLE_SIZE)
/* The bundle section `offset` 4-byte words past its start. */
#define AREA_MAP_SECTION(offset) (MEM_PTR(u32, MAP_BUNDLE_BASE) + (offset))
/* The cell grid: one u16 tile-descriptor index per cell, 0 for an empty cell. */
#define AREA_MAP_GRID            ((u16*)AREA_MAP_SECTION(AREA_MAP_BUNDLE->grid_offset))
/* Row y of the cell grid. */
#define AREA_MAP_GRID_ROW(y)     (AREA_MAP_GRID + (y) * AREA_MAP_BUNDLE->width)
/* The tile descriptors, one word each, after the grid's (width * height + 1) / 2 words. */
#define AREA_MAP_TILES                                                                                            \
    (AREA_MAP_SECTION(AREA_MAP_BUNDLE->grid_offset) + (AREA_MAP_BUNDLE->width * AREA_MAP_BUNDLE->height + 1) / 2)

/* Word bits of D_80146258, the world input/scheduler lock word. Bit 3 skips
 * Area_ScrollAdvance; bit 6 blocks the menu request; bit 8 is set while a
 * scenario script owns the field. */
typedef enum GameFlags {
    GAME_FLAG_SCROLL_LOCK   = 1 << 3,
    GAME_FLAG_MENU_LOCK     = 1 << 6,
    GAME_FLAG_SCRIPT_ACTIVE = 1 << 8,
} GameFlags;

/* The world entry/step busy word. Bit n of the low three marks party slot n still busy with an entry. */
typedef enum AreaWalkFlags {
    AREA_WALK_BUSY_ALL             = (1 << 0) | (1 << 1) | (1 << 2),
    AREA_WALK_ENTRY_ACTIVE         = 1 << 3,
    AREA_WALK_ACCEPT_LOCK          = 1 << 4,
    AREA_WALK_ENTRY_PENDING        = 1 << 6,
    AREA_WALK_LEADER_SWITCH_ACTIVE = 1 << 10,
    AREA_WALK_MENU_ACTIVE          = 1 << 11,
    AREA_WALK_TRANSITION           = 1 << 12,
    AREA_WALK_MAP_LOADING          = 1 << 15,
} AreaWalkFlags;

/* Modes of the field task (SELF(Actor)->header.mode) that the pad requests start. */
typedef enum FieldTaskMode {
    FIELD_TASK_MODE_LEADER_SWITCH   = 3,
    FIELD_TASK_MODE_MENU            = 4,
    FIELD_TASK_MODE_CLIMB           = 8,
    FIELD_TASK_MODE_PERSONAL_ACTION = 0x0A,
} FieldTaskMode;

/* The colours of g_PartyDamageColors that Party_FlashDamage floods the party member's palette row with. */
typedef enum PartyDamageColor {
    PARTY_DAMAGE_COLOR_RED    = 0,
    PARTY_DAMAGE_COLOR_PURPLE = 1,
    PARTY_DAMAGE_COLOR_YELLOW = 2,
    PARTY_DAMAGE_COLOR_BLUE   = 3,
} PartyDamageColor;

/* The floor damage types: the damage cell type 0x80 + n selects row n of g_PartyFloorDamages and g_PartyFloorDamageColors.
 * The magnitude words order the rows by the size of the HP or AP loss. */
typedef enum PartyFloorDamage {
    PARTY_FLOOR_DAMAGE_HP_LIGHT,
    PARTY_FLOOR_DAMAGE_HP_MEDIUM,
    PARTY_FLOOR_DAMAGE_HP_HEAVY,
    PARTY_FLOOR_DAMAGE_HP_SEVERE,
    PARTY_FLOOR_DAMAGE_POISON,
    PARTY_FLOOR_DAMAGE_CONFUSION,
    PARTY_FLOOR_DAMAGE_AP_LIGHT,
    PARTY_FLOOR_DAMAGE_AP_MEDIUM,
    PARTY_FLOOR_DAMAGE_AP_HEAVY,
    PARTY_FLOOR_DAMAGE_COUNT
} PartyFloorDamage;

/* g_Game.current->u.field.mode while the character field action runs. */
#define GAME_PANEL_MODE_PERSONAL_ACTION 8

/* Garr pushes after walking this many frames against an object. */
#define GARR_PUSH_HOLD_FRAMES           0x10

/* g_Game.current->u.field.counter, the walk speed index: Teepo and Peco act on a rock only at the run index. */
#define FIELD_SPEED_RUN                 4

/* One +0x24 cell record: four signed corner heights, loaded as s8 by `@0x801530D0`, `@0x8015684C` and `@0x80157CE4`, or whole by the cell side drawer. */
typedef union AreaCellCorners {
    s8  corner_height[QUAD_VERTEX_COUNT];
    u16 corner_pair[AREA_CELL_CORNER_PAIR_COUNT]; /* the heights in pairs, as halfwords */
    s32 word;
} AreaCellCorners;

ASSERT_SIZE(AreaCellCorners, AREA_MAP_CELL_RECORD_SIZE);

/* The g_AreaCellPrims slot bits of AreaCell.prim_slot. */
#define AREA_CELL_PRIM_MASK 0xFFF

/* One cell of the 56 x 28 screen grid: the tile it shows (the grid-wrapped panel position that
 * Area_CellGet stores) and its slot in g_AreaCellPrims (0 = none). */
typedef struct AreaCell {
    u8  tile_x;
    u8  tile_y;
    u16 prim_slot; /* low 12 bits: the g_AreaCellPrims slot; upper bits are flags */
} AreaCell;

ASSERT_SIZE(AreaCell, 0x4);

/* D_8012C000 */
extern AreaCell g_AreaCells[AREA_CELL_GRID_ROWS][AREA_CELL_GRID_COLS];
/* Zero in the load image: 0x400 slots of one POLY_FT4 per display buffer
 * (g_GfxBufferIndex). In a slot's second record, pad1 and pad2 hold the slots of the two linked
 * cells (0 = none); in its first, pad1 holds the pending upload request. */
/* D_8012D880 */
extern POLY_FT4 g_AreaCellPrims[DECOMP_CELL_STORAGE][GFX_BUFFER_COUNT];
/* D_80141880 */
extern u16      g_AreaCellGrid[AREA_CELL_GRID_ROWS][AREA_CELL_GRID_COLS];
/* D_801424C0 */
extern u16      g_AreaCellPrimFreeSlots[DECOMP_CELL_STORAGE];
/* D_80149324 */
FAKE_ALIAS_DECL(s16 g_AreaGridColCursor);
/* D_80149326 */
FAKE_ALIAS_DECL(s16 g_AreaGridRowCursor);
/* D_80149334 */
extern u16 g_AreaCellPrimFreeIndex;

/* Four-byte tile table A rectangle. */
typedef union AreaTileRect {
    s32 raw;

    struct {
        u8 dv;
        u8 du;
        u8 v;
        s8 u; /* signed: `lb a0,3(a1)` at 0x80155670; 0x80 reads as -128 */
    } fields;

    /* The size pair and the page corner read as one signed halfword, as Area_ApplyTileToQuad does before masking the low byte. */
    struct {
        u8  height;
        u8  width;
        s16 v;
    } box;
} AreaTileRect;

ASSERT_SIZE(AreaTileRect, AREA_TILE_RECT_SIZE);

/* +0x20/+0x22 list entry header; the body follows as u32 words. */
typedef struct AreaMapListHeader {
    u8 operand[AREA_MAP_LIST_OPERAND_COUNT];
    u8 size; /* includes this 4-byte header */
    u8 opcode;
} AreaMapListHeader;

ASSERT_SIZE(AreaMapListHeader, AREA_MAP_LIST_RECORD_HEADER_SIZE);

/* +0x24 cell header; words_02 includes this header and its record chain. */
typedef struct AreaMapCellHeader {
    u8  y_00;
    u8  x_01;
    u16 words_02;
} AreaMapCellHeader;

ASSERT_SIZE(AreaMapCellHeader, AREA_MAP_CELL_HEADER_SIZE);

/* +0x28 object header; the body follows as body_words_02 words. */
typedef struct AreaMapPartHeader {
    u16 tag;
    u16 body_size;
} AreaMapPartHeader;

ASSERT_SIZE(AreaMapPartHeader, AREA_MAP_OBJECT_HEADER_SIZE);

/* `0x800D3800` - the area script table, a table of actor animation streams: a
 * `u32` directory, then per section a `u16` slot table followed by its
 * records. Each record is one stream (see `Script_AnimStageStep`). `dir_size == 4 * L` is the
 * directory's own size, not an entry count: read as a count it overruns the
 * payload (`WORLD00/AREA016.EMI` slot 4: `u32[0] = 28`, `u32[29] = 0x240018` in
 * 2,708 bytes). The only reader is `exe/slus_004_22@0x8014D6DC`, which reaches
 * the block through `g_Scripts`: `section = u32[table + 4*lhu(work+0x2C)]`,
 * `record = table + section + u16[table + section + 2*lbu(work+0x4B)]`, stored to
 * `work+0x50`. The battle overlays swap `BATTLE_SCRIPT_TABLE` in for the duration of a
 * battle handler. */
#define AREA_SCRIPTS_FLEX_COUNT        1
#define AREA_SCRIPT_SECTION_FLEX_COUNT 1
#define AREA_ACTOR_DEFS_FLEX_COUNT     1
#define AREA_SPAWN_SLOT_PAD_BYTES      4

typedef struct AreaScripts {
    u32 dir_size;                                /* 0x00 - == 4 * L, the directory's own size */
    u32 section_offset[AREA_SCRIPTS_FLEX_COUNT]; /* 0x04 - L-1 entries, block-relative, strictly increasing */
} AreaScripts;

ASSERT_SIZE(AreaScripts, 0x8);

/* One section: `slot_size == 2 * M`, and the distinct `record_offset` values increase strictly and tile the section, one stream each. */
typedef struct AreaScriptSection {
    u16 slot_size;                                     /* 0x00 - == 2 * M */
    u16 record_offset[AREA_SCRIPT_SECTION_FLEX_COUNT]; /* 0x02 - M entries, relative to the section base */
} AreaScriptSection;

ASSERT_SIZE(AreaScriptSection, 0x4);

/* `0x800E3800` - the scene table: a `u32` count then 8-byte records.
 * `exe/slus_004_22@0x8014DD3C` copies `script_section` to work+0x2C;
 * `@0x8014D6DC` uses it as a script-table directory index and
 * `@0x80167E00` compares it before resolving the record id in a terminated
 * list. `g_SceneActorDefs` publishes the record array at `0x800E3800 + 4`. */
typedef struct AreaActorDef {
    u16 id;             /* 0x00 - match key in @0x8014DD3C and @0x80167E00 */
    u16 clut_select;    /* 0x02 - low byte to work+0x27; the u16 is work+0x2C */
    u8  texture_page;   /* 0x04 - to work+0x25 (4 distinct values) */
    u8  texture_v;      /* 0x05 - to work+0x26 (31 distinct values) */
    u8  texture_mode;   /* 0x06 - PaletteType copied to work+0x28 */
    u8  script_section; /* 0x07 - copied to work+0x2C; script-table index */
} AreaActorDef;

ASSERT_OFFSET(AreaActorDef, script_section, 0x07);
ASSERT_SIZE(AreaActorDef, AREA_ACTOR_DEF_SIZE);

typedef struct AreaActorDefs {
    u32          count;                               /* 0x00 - == (size - 4) / 8 in 200/200, count 4-51 */
    AreaActorDef records[AREA_ACTOR_DEFS_FLEX_COUNT]; /* 0x04 */
} AreaActorDefs;

ASSERT_SIZE(AreaActorDefs, 0xc);

/* `0x801459F0` - the four pointers the loader publishes together. Each word keeps
 * its own retail alias (`g_Scripts`, `g_SceneActorDefs`, `g_SysSectorBuffer`, `g_GfxUploadCursor`)
 * for PS1 codegen parity while native builds map them onto `g_AreaRuntime`. */
typedef struct AreaRuntimePointers {
    volatile u32  scripts;       /* 0x00 -> 0x800D3800 (swapped per battle handler) */
    AreaActorDef* scene_records; /* 0x04 -> 0x800E3804 */
    void*         work;          /* 0x08 -> 0x800E4800 */
    u8*           code_base;     /* 0x0C -> 0x800F5000 */
} AreaRuntimePointers;

ASSERT_OFFSET(AreaRuntimePointers, scripts, 0x00);
ASSERT_PSX_OFFSET(AreaRuntimePointers, scene_records, 0x04);
ASSERT_PSX_OFFSET(AreaRuntimePointers, work, 0x08);
ASSERT_PSX_OFFSET(AreaRuntimePointers, code_base, 0x0C);
ASSERT_PSX_SIZE(AreaRuntimePointers, AREA_WORK_POINTERS_SIZE);

/* D_801459F0 */
extern AreaRuntimePointers g_AreaRuntime;

/* Transient field camera offset, step speed, and refresh counters. */
typedef struct AreaCameraMotion {
    s16 offset_x;      /* 0x00 */
    s16 offset_y;      /* 0x02 */
    s16 offset_z;      /* 0x04 */
    s16 speed;         /* 0x06 */
    s16 height_delta;  /* 0x08 */
    u8  moving;        /* 0x0A */
    u8  refresh_count; /* 0x0B */
} AreaCameraMotion;

ASSERT_OFFSET(AreaCameraMotion, offset_z, 0x04);
ASSERT_OFFSET(AreaCameraMotion, moving, 0x0A);
ASSERT_SIZE(AreaCameraMotion, 0x0C);

#define AREA_SPAWN_SLOT_COUNT 8

/* One entry of the spawn table: a shrinking glow disc at an actor position. */
typedef struct AreaSpawnSlot {
    u8       active;                            /* 0x00 - 0 marks a free slot */
    u8       unk_01;                            /* 0x01 */
    u8       life;                              /* 0x02 - frames left; counts down and frees the slot at 0 */
    u8       shade;                             /* 0x03 - RGB shade level for the glow disc */
    WorldPos pos;                               /* 0x04 */
    u8       pad_10[AREA_SPAWN_SLOT_PAD_BYTES]; /* 0x10 */
    u16      radius;                            /* 0x14 - disc radius, shrinks every frame */
    u8       core_shade;                        /* 0x16 - shade at the disc centre */
    u8       rim_shade;                         /* 0x17 - shade at the disc rim */
} AreaSpawnSlot;

ASSERT_OFFSET(AreaSpawnSlot, pos, 0x04);
ASSERT_OFFSET(AreaSpawnSlot, radius, 0x14);
ASSERT_OFFSET(AreaSpawnSlot, core_shade, 0x16);
ASSERT_OFFSET(AreaSpawnSlot, rim_shade, 0x17);
ASSERT_SIZE(AreaSpawnSlot, 0x18);

#define AREA_RING_POINTS     16
#define AREA_RING_ANGLE_STEP 0x100

/* The area view: the camera rotation, its matrix, the scroll target and the camera position. */
typedef struct AreaCamera {
    CameraAngle angle;          /* 0x00 */
    CameraAngle previous_angle; /* 0x08 */
    MATRIX      matrix;         /* 0x10 */
    Coord       scroll_x;       /* 0x30 */
    Coord       scroll_y;       /* 0x34 */
    s32         x;              /* 0x38 */
    u32         y;              /* 0x3C */
    s32         height;         /* 0x40 */
} AreaCamera;

ASSERT_OFFSET(AreaCamera, angle, 0x00);
ASSERT_OFFSET(AreaCamera, previous_angle, 0x08);
ASSERT_OFFSET(AreaCamera, matrix, 0x10);
ASSERT_OFFSET(AreaCamera, scroll_x, 0x30);
ASSERT_OFFSET(AreaCamera, scroll_y, 0x34);
ASSERT_OFFSET(AreaCamera, x, 0x38);
ASSERT_OFFSET(AreaCamera, y, 0x3C);
ASSERT_OFFSET(AreaCamera, height, 0x40);
ASSERT_SIZE(AreaCamera, 0x44);

/* The area's cell grid: the code table and the tile origin and grid cursors the cell code walks. */
typedef struct AreaMap {
    u8* cell_codes;    /* 0x00 */
    s16 tile_origin_x; /* 0x04 */
    s16 tile_origin_y; /* 0x06 */
    s16 grid_column;   /* 0x08 */
    s16 grid_row;      /* 0x0A */
} AreaMap;

ASSERT_OFFSET(AreaMap, cell_codes, 0x00);
ASSERT_PSX_OFFSET(AreaMap, tile_origin_x, 0x04);
ASSERT_PSX_OFFSET(AreaMap, tile_origin_y, 0x06);
ASSERT_PSX_OFFSET(AreaMap, grid_column, 0x08);
ASSERT_PSX_OFFSET(AreaMap, grid_row, 0x0A);
ASSERT_PSX_SIZE(AreaMap, 0x0C);

/* The camera orbit work block. */
typedef struct CameraOrbitState {
    MATRIX      matrix;      /* 0x00 - D_801481B8 */
    CameraAngle angle;       /* 0x20 - D_801481D8 */
    CameraAngle bias;        /* 0x28 - g_AreaCameraBias */
    Vec3S32     origin;      /* 0x30 - g_CameraOrbitOrigin */
    s32         step_frames; /* 0x3C - g_CameraAngleStepFrames */
    Vec3S32     offset;      /* 0x40 - g_CameraOrbitStep */
    s32         pad_4C;      /* 0x4C */
} CameraOrbitState;

ASSERT_OFFSET(CameraOrbitState, angle, 0x20);
ASSERT_OFFSET(CameraOrbitState, bias, 0x28);
ASSERT_OFFSET(CameraOrbitState, origin, 0x30);
ASSERT_OFFSET(CameraOrbitState, step_frames, 0x3C);
ASSERT_OFFSET(CameraOrbitState, offset, 0x40);
ASSERT_SIZE(CameraOrbitState, 0x50);

#define AREA_CELL_TYPE_MASK 0xF0

/* High-nibble map cell collision and behavior classes (Area_CellGetCode & AREA_CELL_TYPE_MASK). */
typedef enum AreaCellType {
    AREA_CELL_OPEN        = 0x00, /* walkable floor */
    AREA_CELL_SOLID       = 0x10, /* solid obstacle, rock, actor, or push-block (0x11) */
    AREA_CELL_SPLIT_LAYER = 0x20, /* two-layer boundary (0x20 and 0x21 cannot cross each other) */
    AREA_CELL_COUNTER     = 0x30, /* NPC/shop counter (blocks walk, interact reaches one cell past) */
    AREA_CELL_BLOCKED_40  = 0x40, /* impassable terrain class 0x40 */
    AREA_CELL_EXAMINE     = 0x50, /* interactive/examinable object (0x50..0x55) */
    AREA_CELL_WALKABLE_60 = 0x60, /* passable terrain class 0x60 */
    AREA_CELL_LEDGE       = 0x70, /* jump-down ledge (triggers PARTY_MOVE_STEP_JUMP on height drop) */
    AREA_CELL_HAZARD      = 0x80, /* damaging/ailment floor (0x80..0x8A) */
    AREA_CELL_EXIT        = 0xA0, /* area exit, world-map point, fall-through (0xA4), or warp (0xAE) */
    AREA_CELL_LADDER      = 0xB0, /* climbable ladder (directional facing in low nibble) */
    AREA_CELL_THRESHOLD   = 0xC0, /* walkable exit approach paired with AREA_CELL_EXIT */
    AREA_CELL_PROP        = 0xF0, /* tall obstacle or personal-action prop (trees, grass, bushes) */
} AreaCellType;

/* Climb action selected by Area_ClimbFollower. */
typedef enum AreaClimbAction {
    AREA_CLIMB_UP       = 0,
    AREA_CLIMB_DOWN     = 1,
    AREA_CLIMB_JUMP_OFF = 2,
} AreaClimbAction;

/* Part patch record opcode (top byte of AreaMapPartPatchEntry.word). */
typedef enum AreaPartPatchType {
    AREA_PART_PATCH_TILE = 0,
    AREA_PART_PATCH_QUAD = 1,
    AREA_PART_PATCH_CELL = 2,
} AreaPartPatchType;

/* Bit mask selecting which quad layer of an area cell receives an overlay prim. */
typedef enum AreaCellLayer {
    AREA_CELL_LAYER_BASE = 1 << 0,
    AREA_CELL_LAYER_MID  = 1 << 1,
    AREA_CELL_LAYER_TOP  = 1 << 2,
} AreaCellLayer;

/* Finds the scene-table record for a wanted scene id and fills its palette and tile fields (exe/slus_004_22@0x8014DD3C). */

void func_801CF564(void);
void func_801CFB40(void);
void func_801CFF20(void);
void func_801F2C14(void);
void Fishing_ShowLocation(void);
void func_801F2C3C(void);

/* The area functions the resident tables and the area images call. */
void func_801F32C0(void);
void func_801F341C(void);
void func_801F34A0(void);
void func_801F36D4(void);
void func_801F38C0(void);
void func_801F3A8C(void);
void func_801F3F80(void);
void func_801F40AC(void);
void func_801F418C(void);
void func_801F41B0(void);
void func_801F41D0(void);
void func_801F4494(void);
void func_801F4C84(void);
void func_801F4D80(void);
void func_801F512C(void);
void func_801F52F8(void);
void Area_ActorNextStep(void);
void Area_ActorFly(void);
void func_801F45E4(void);
void Area_DrawScreenTint(void);
void Actor_FreePaletteFades(void);
void Actor_Reveal(void);
void Actor_TrackFocus(void);
void GFX_DrawShadedDisc(s16 x, s16 y, s16 radius, u8 center_shade, u8 rim_shade);

/* The flock tables the area flocks share: four velocities and their script rows. */
extern Vec2U16           g_FlockVelocity[FLOCK_FACING_COUNT];
extern FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT];

#define AREA_SPRITE_SPARKS_CLEAR()         \
    s32 index;                             \
    u8* row;                               \
    u8* tail;                              \
    row   = &AREA_SPRITE_SPARKS->active;   \
    index = 0;                             \
    tail  = &AREA_SPRITE_SPARKS->life;     \
    do {                                   \
        *row     = 0;                      \
        tail[-1] = 0;                      \
        *tail    = 0;                      \
        tail += 0x18;                      \
        index += 1;                        \
        row += 24;                         \
    } while ((index & HALF_MASK) < 0x100U)

/* Low-RAM arena cell aliases (PSX_ARENA_PALETTE_WORK, PSX_ARENA_SCENES, PSX_ARENA_AREA_WORK). */
#define AREA_PALETTE_WORK_WORDS 0x800
FAKE_ALIAS_DECL(u16 g_AreaPaletteMirrorSlot3[AREA_PALETTE_WORK_WORDS]);
FAKE_ALIAS_DECL(u16 g_AreaPaletteMirrorSlot3Color3);
FAKE_ALIAS_DECL(u16 g_AreaPaletteMirrorSlot3End);
FAKE_ALIAS_DECL(u8 g_AreaSceneRecordCount);
FAKE_ALIAS_DECL(s16 g_AreaLighthouseTraceHeadX);
FAKE_ALIAS_DECL(DVECTOR g_RingScreenCenter);
FAKE_ALIAS_DECL(u16 g_AreaTrailWidth);
FAKE_ALIAS_DECL(u16 g_SceneTrailWidth);
FAKE_ALIAS_DECL(s8 g_ShatterDustBrightness);
FAKE_ALIAS_DECL(s16 g_ShatterDustSize);
FAKE_ALIAS_DECL(u16 g_AreaLighthouseTrailAngle);
FAKE_ALIAS_DECL(u8 g_AreaLighthouseTrailSpinActive);
FAKE_ALIAS_DECL(s32 g_SceneSphereLightX);
FAKE_ALIAS_DECL(s32 g_SceneSphereLightY);
FAKE_ALIAS_DECL(s32 g_SceneSphereLightZ);

/* Cross-overlay area routines called from paired scenario overlays or game/00. */
/* func_801F2C04 */
void Area_DesertMapUpdateCamera(void);
/* func_801F315C */
bool Area_CheckDesertCampBoundary(s32 entry_x, s32 entry_y);
/* func_801F326C */
u16  Area_DesertCampSecondTalkMessage(u8 character_id);
/* func_801F32D4 */
void Area_LiftRideWrapScroll(void);
/* func_801F37AC */
u16  Area_DesertCampFirstTalkMessage(u8 character_id);
/* func_801F3868 */
void Area_TriggerWalkSync(void);
/* func_801F3C3C */
void Area_AngelTowerGarrFightFadePalette(s32 delta);
/* func_801F3E60 */
void Area_DragnierDimPalettes(s32 shift);
/* func_801F4400 */
void Area_SpawnPairAnimated(void);
/* func_801F4508 */
void Area_SpawnOneAnimated(void);
/* func_801F4584 */
void Area_SpawnPair(void);
/* func_801F4674 */
void Area_SpawnPairFromRecord(void);
/* func_801F4764 */
void Area_SpawnOne(void);
/* func_801F4CC4 */
s32  Area_TeepoStepHook(s32 x, s32 y);
/* func_801F4CD0 */
void Area_FactoryTriggerWalkSync(void);
/* func_801F5208 */
s32  Area_BlackShipStepTrigger(s32 x, s32 y);

#endif
