#ifndef OVERLAY_AREA_AREA_H
#define OVERLAY_AREA_AREA_H

/* The area group's declarations: the symbols two or more area images read or call. */

#include "game.h"
#include "area/effects.h"
#include "scenario/runtime.h"
#include "menu/save_data.h"

/* func_801576FC */
void Area_ApplyCellPatches(u8* record);

/* A ring of glow points around `center`: screen positions of the ring points, projected each frame. */
typedef struct AreaRing {
    VECTOR  base;                     /* 0x00 */
    VECTOR  center;                   /* 0x10 - the ring centre */
    s16     radius;                   /* 0x20 */
    u8      cone_shade;               /* 0x22 */
    u8      band_shade;               /* 0x23 */
    DVECTOR screen_base;              /* 0x24 */
    DVECTOR screen_center;            /* 0x28 */
    DVECTOR screen[AREA_RING_POINTS]; /* 0x2C - one screen position per ring point */
} AreaRing;

ASSERT_OFFSET(AreaRing, base, 0x00);
ASSERT_OFFSET(AreaRing, center, 0x10);
ASSERT_OFFSET(AreaRing, radius, 0x20);
ASSERT_OFFSET(AreaRing, screen, 0x2C);
ASSERT_SIZE(AreaRing, 0x6C);

/* One AREA024 vertex row: four packed points at +0x02. The program copies
 * 0x28-byte rows (`emi/world00/area024/14@0x801F3314`) and advances both
 * buffers by 0x28 (`@0x801F362C`). */
typedef struct AreaVertex {
    s16     clut;
    Vec3S16 points[QUAD_VERTEX_COUNT]; /* 0x02 */
    s16     normal[VEC3_AXIS_COUNT];   /* 0x1A */
    u16     uv[QUAD_VERTEX_COUNT];     /* 0x20 */
} AreaVertex;

ASSERT_OFFSET(AreaVertex, points, 0x02);
ASSERT_SIZE(AreaVertex, WORLD_VERTEX_RECORD_SIZE);

typedef struct PartyMemberMessages {
    u8  tags[PARTY_MEMBER_MESSAGE_COUNT];     /* 0x00 */
    s16 messages[PARTY_MEMBER_MESSAGE_COUNT]; /* 0x04 message ids */
} PartyMemberMessages;

ASSERT_OFFSET(PartyMemberMessages, tags, 0x00);
ASSERT_OFFSET(PartyMemberMessages, messages, 0x04);
ASSERT_SIZE(PartyMemberMessages, PARTY_MEMBER_MESSAGE_SIZE);

/* One cell of a payload's data tables: `offset` is the table's byte offset and
 * `index` the byte offset of the row. */
#define AREA_PAYLOAD_FIELD(payload, type, offset, index) (*(type*)&(payload)[(offset) + (index)])

/* One cell of a payload's quad table: the map cell the quad sits on, as x and y, and the signed
 * depth of its base. Every area's floor payload carries such a table. */
typedef struct AreaQuadCell {
    u8 x;
    u8 y;
    s8 z;
} AreaQuadCell;

ASSERT_SIZE(AreaQuadCell, 3);

/* Two depth values selected by gate/elevator state (open vs closed). */
#define AREA_CELL_DEPTH_STATE_COUNT 2

typedef struct AreaCellDepthPair {
    s8 depths[AREA_CELL_DEPTH_STATE_COUNT];
} AreaCellDepthPair;

ASSERT_SIZE(AreaCellDepthPair, 2);

/* Byte count of the packed cell word in AreaQuadPart. */
#define AREA_QUAD_CELL_BYTE_COUNT 4

/* One quad of an area part table: the packed cell word (bytes: depth row, shape, cell y,
 * cell x) and the tile word Area_ApplyTileToQuad reads. */
typedef struct AreaQuadPart {
    union {
        u32 packed;
        u8  bytes[AREA_QUAD_CELL_BYTE_COUNT];
    } cell;

    u32 tile;
} AreaQuadPart;

ASSERT_SIZE(AreaQuadPart, 8);

/* A span of map cells: the first column and row, then the column and row it stops before (or includes). */
typedef struct AreaCellSpan {
    u8 x0;
    u8 y0;
    u8 x_end;
    u8 y_end;
} AreaCellSpan;

ASSERT_SIZE(AreaCellSpan, 4);

/* A rectangle of map cells: origin (x, y) and extent (w, h). */
typedef struct AreaCellRect {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} AreaCellRect;

ASSERT_SIZE(AreaCellRect, 4);

/* One flagged trigger box: inclusive cell bounds (x0, y0)..(x1, y1), base facing, and flip scene flag. */
typedef struct FlaggedTriggerBox {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 facing;
    u8 flag_id;
} FlaggedTriggerBox;

ASSERT_SIZE(FlaggedTriggerBox, 6);

/* Halfword count of an SVECTOR normal slot (vx, vy, vz, pad). */
#define AREA_NORMAL_HALFWORD_COUNT 4

/* The per-sprite transform state at 0x800E4940 (0x18-byte stride): the halfword translation base,
 * the normal and the rotation angles. */
typedef struct AreaTransform {
    /* 0x00 */ u16 base_x;
    /* 0x02 */ u16 base_y;
    /* 0x04 */ u16 base_z;
    /* 0x06 */ u16 pad_06;
    /* 0x08 */ union {
        SVECTOR vec;
        u16     word[AREA_NORMAL_HALFWORD_COUNT];
    } normal;

    /* 0x10 */ SVECTOR rotation;
} AreaTransform;

ASSERT_OFFSET(AreaTransform, base_x, 0x00);
ASSERT_OFFSET(AreaTransform, normal, 0x08);
ASSERT_OFFSET(AreaTransform, rotation, 0x10);
ASSERT_SIZE(AreaTransform, 0x18);

/* One panel marker row selected by a controller mask: the mask, the panel
 * step it selects and an unused byte. */
typedef struct WorldMapMarker {
    u16           mask;
    /* 0x02 */ u8 step;
    u8            pad_03;
} WorldMapMarker;

ASSERT_SIZE(WorldMapMarker, 4);

#define AREA_HUD_SPRITE_CELL_BYTES 88
#define AREA_HUD_MARKER_COUNT      6
#define FISHING_SPOT_FISH_COUNT_4  4
#define FISHING_SPOT_FISH_COUNT_5  5
#define FISHING_SPOT_FISH_COUNT_11 11

/* One fishing location row: the location type a WorldMapPoint carries, then the five fish ids
 * the location lists on the Fishing_ShowLocation message. */
typedef struct FishingLocationRow {
    u8 type;                               /* 0x00 */
    u8 fish_id[FISHING_SPOT_FISH_COUNT_5]; /* 0x01 */
} FishingLocationRow;

ASSERT_SIZE(FishingLocationRow, 6);

/* Compact 4-fish fishing location row used on Wyndia and Rhapala world maps. */
typedef struct FishingLocationRow4 {
    u8 type;                               /* 0x00 */
    u8 fish_id[FISHING_SPOT_FISH_COUNT_4]; /* 0x01 */
} FishingLocationRow4;

ASSERT_SIZE(FishingLocationRow4, 5);

/* Extended 11-fish fishing location row used on the Urkan Tapa world map. */
typedef struct FishingLocationRow11 {
    u8 type;                                /* 0x00 */
    u8 fish_id[FISHING_SPOT_FISH_COUNT_11]; /* 0x01 */
} FishingLocationRow11;

ASSERT_SIZE(FishingLocationRow11, 12);

/* One world key row: the key matched against g_GameEntryAreaId and the mode it
 * selects. The area key tables are scanned at a 4-byte stride by
 * WORLD_MAP_SELECT_KEY_SCRIPT. */
typedef struct WorldMapKey {
    u16 key;    /* 0x00 */
    u8  mode;   /* 0x02 */
    u8  pad_03; /* 0x03 */
} WorldMapKey;

ASSERT_SIZE(WorldMapKey, 4);

/* One 2-byte cell of the torch gauge's bar texture: the clut byte and the texture column of the
 * cell. Area104 indexes the arrow cells of its two states and area121 the bar's two states. */
typedef struct TorchGaugeCell {
    u8 clut; /* 0x00 */
    u8 u;    /* 0x01 */
} TorchGaugeCell;

/* State count of a torch gauge cell table (two gauge states). */
#define TORCH_GAUGE_STATE_COUNT 2

/* The torch gauge cells, one per gauge state. */
typedef struct TorchGaugeCells {
    TorchGaugeCell rows[TORCH_GAUGE_STATE_COUNT]; /* 0x00 */
} TorchGaugeCells;

ASSERT_SIZE(TorchGaugeCell, 0x02);
ASSERT_OFFSET(TorchGaugeCell, u, 0x01);
ASSERT_SIZE(TorchGaugeCells, 0x04);
ASSERT_OFFSET(TorchGaugeCells, rows, 0x00);

/* D_80143F06 */
FAKE_ALIAS_DECL(u8 g_GameLastCellType);
/* D_801D4285 */
extern u8 g_MenuMasterStep;
/* func_801F3360 */
void      Area_ActorZoomOut(void);
s32       Actor_StartMessage(ScriptState* entry_record);
void      Area_DrawHUDSprite(s32 x, s32 y, u32 sprite_id);
void      Area_DrawHUDBanner(s16 x, s16 y);

/* Ask Actor_ClaimSlot what the party battler in `member_slot` finds at its position using `order_slot`'s field party index in `table`, run the probe of `type`, and store a found result in the battler's unk_0B. */
static inline void Area_ClaimPartyActorForOrder(s32 member_slot, s32 order_slot, const u8* table, s32 type) {
    PartyMember* battler;
    u8           index;
    s16          y;
    s16          x;
    u8           selection;
    s32          result;

    SELF_SET(&g_Game.members[member_slot]);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][order_slot];
    y         = g_Game.members[member_slot].screen_y.signed_value;
    x         = g_Game.members[member_slot].screen_x.signed_value;
    selection = table[index];
    result    = Actor_ClaimSlot(type, 0, selection, x, y);
    if ((u8)result != GAME_NONE) {
        battler             = SELF(PartyMember);
        battler->param.vars = (u8)result;
    }
}

/* Ask Actor_ClaimSlot what the party battler in `slot` finds at its position: aim the task at the battler, look the party slot's selection up in `table`, run the probe of `type`, and store a found result in the battler's unk_0B. */
static inline void Area_ClaimPartyActor(s32 slot, const u8* table, s32 type) {
    Area_ClaimPartyActorForOrder(slot, slot, table, type);
}

/* Set two horizontally adjacent map cells in one row to the same code. */
static inline void Area_CellSetRow2(s32 col, s32 row, s32 code) {
    Area_CellSetCode(col, row, code);
    Area_CellSetCode(col + 1, row, code);
}

/* Set three map cells in one column to the same code. */
static inline void Area_CellSetColumn(s32 col, s32 row0, s32 row1, s32 row2, s32 code) {
    Area_CellSetCode(col, row0, code);
    Area_CellSetCode(col, row1, code);
    Area_CellSetCode(col, row2, code);
}

/* Set a 2x2 block of map cells in row-major order, applying `code0` to `row0` and `code1` to `row1`. */
static inline void Area_CellSetRect2x2Row(s32 col, s32 row0, s32 row1, s32 code0, s32 code1) {
    Area_CellSetCode(col, row0, code0);
    Area_CellSetCode(col + 1, row0, code0);
    Area_CellSetCode(col, row1, code1);
    Area_CellSetCode(col + 1, row1, code1);
}

/* Set a 2x2 block of map cells in column-major order, applying `code0` to `col0` and `code1` to `col1`. */
static inline void Area_CellSetRect2x2Col(s32 col0, s32 col1, s32 row, s32 code0, s32 code1) {
    Area_CellSetCode(col0, row, code0);
    Area_CellSetCode(col0, row + 1, code0);
    Area_CellSetCode(col1, row, code1);
    Area_CellSetCode(col1, row + 1, code1);
}

/* Set a 3x2 block of map cells in row-major order, applying `code0` to `row0` and `code1` to `row1`. */
static inline void Area_CellSetRect3x2Row(s32 col, s32 row0, s32 row1, s32 code0, s32 code1) {
    Area_CellSetCode(col, row0, code0);
    Area_CellSetCode(col + 1, row0, code0);
    Area_CellSetCode(col + 2, row0, code0);
    Area_CellSetCode(col, row1, code1);
    Area_CellSetCode(col + 1, row1, code1);
    Area_CellSetCode(col + 2, row1, code1);
}

/* Walk the map bundle's object list g_AreaMapBundle.object_list_28 through Area_ApplyCellPatches until its zero
 * terminator. */
static inline void Area_RunBundleObjects(void) {
    u8* record;

    record = (u8*)AREA_MAP_SECTION(g_AreaMapBundle.object_list_28);
    while (LOWU(((AreaMapPartHeader*)record)->tag) != 0) {
        Area_ApplyCellPatches(record);
        record += ((AreaMapPartHeader*)record)->body_size * 4 + 4;
    }
}

/* A cell and facing that toggles a scene event flag when activated. */
typedef struct AreaSwitchTrigger {
    u8 x;
    u8 y;
    u8 facing;
    u8 flag;
} AreaSwitchTrigger;

ASSERT_SIZE(AreaSwitchTrigger, 0x4);

/* A cell and facing that starts a scene event at the given step. */
typedef struct SceneTrigger {
    u8 x;
    u8 y;
    u8 facing;
    u8 step;
} SceneTrigger;

ASSERT_SIZE(SceneTrigger, 0x4);

/* The body of a scene trigger check `u8 f(u8 x, u8 y)`: the party at (x, y) facing the leader's way stands on one of
 * the `count` triggers of `table`. It starts the scene event `mode` at the trigger's step and returns 1, else returns
 * 0. A block statement macro: it declares a local, so it is the first statement of the function. */
#define AREA_START_SCENE_TRIGGER(table, count, scene_mode)                                                     \
    s32 i;                                                                                                     \
                                                                                                               \
    for (i = 0; i < (count); i++) {                                                                            \
        if (x == (table)[i].x && y == (table)[i].y && ((table)[i].facing & 0xF) == g_Game.members[0].facing) { \
            break;                                                                                             \
        }                                                                                                      \
    }                                                                                                          \
    if (i == (count)) {                                                                                        \
        return 0;                                                                                              \
    }                                                                                                          \
    Game_SetScriptActive();                                                                                    \
    g_SaveData.scene_event.mode = (scene_mode);                                                                \
    g_SaveData.scene_event.step = (table)[i].step;                                                             \
    return 1

/* Whether a step to (x, y) enters the trigger band that starts at `first_row`: with the scene ready it clears
 * the first script variable and runs script entry 0, which starts the area scene and blocks the step. */
static inline s32 Area_StepIntoTrigger(s32 x, s32 y, s32 first_row) {
    if (g_GameArea.cell_type == 2 && SYS_TestFlag(g_SaveData.scene_event_flags, 0x33) != 0 &&
        (u32)(FIX_INT(x) - 70) < 3U) {
        if ((u32)(FIX_INT(y) - first_row) < 3U &&
            (g_Game.members[0].facing == FACING_UP_LEFT || (u32)(g_Game.members[0].facing - 6) < 2U)) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0);
            return 1;
        }
    }
    return 0;
}

/* Store the step the cell code under the party leader's next position selects, then run it from `steps`.
 * A plain-block statement macro: as an inline the function is longer, and `do { } while (0)` adds an
 * instruction. */
#define AREA_STEP_BY_CELL_CODE(steps)                                                                              \
    {                                                                                                              \
        s32    x;                                                                                                  \
        s32    y;                                                                                                  \
        s32    scaled;                                                                                             \
        Actor* scratch;                                                                                            \
                                                                                                                   \
        scaled = g_Game.members[0].vars[0] * g_Game.members[0].arg.count;                                          \
        x      = FIX_INT(g_Game.members[0].pos.x.fixed + scaled);                                                  \
        y      = FIX_INT(g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count); \
                                                                                                                   \
        scratch        = SELF(Actor);                                                                              \
        scratch->vel.x = x;                                                                                        \
        scratch->vel.y = y;                                                                                        \
                                                                                                                   \
        /* The step stores re-read the work cell: the compiler must assume a call may have changed it. */          \
        if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA1) {                                                        \
            SELF(Actor)->param.value = 1;                                                                          \
        } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA0) {                                                 \
            SELF(Actor)->param.value = 2;                                                                          \
        } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xAE) {                                                 \
            SELF(Actor)->param.value = 3;                                                                          \
        } else if (g_Game.walk_flags & AREA_WALK_TRANSITION) {                                                     \
            SELF(Actor)->param.value = 4;                                                                          \
        } else {                                                                                                   \
            SELF(Actor)->param.value = 0;                                                                          \
        }                                                                                                          \
                                                                                                                   \
        steps[SELF(Actor)->header.mode]();                                                                         \
    }

/* Write the actor index of `record` (its distance from the actor table `base`) in script variable 3 as its own block; `part` and `step` are the caller's pinned temporaries. */
/* FAKE: retail divides byte delta by 0x8C with a shift-subtract sequence; native host computes the Actor pointer difference directly. */
#define AREA_WRITE_SCRIPT_RECORD_INDEX(record, base, part, step)                                              \
    do {                                                                                                      \
        FAKE((record) = (Actor*)((sptr)(record) - (base)); (part) = ((sptr)(record) << 3) - (sptr)(record);   \
             (part) = ((part) << 2) - (sptr)(record); (step) = ((part) << 9) - (part); (part) = (step) << 18; \
             (step) = -((step) + (part)); (step) >>= 3; g_ScriptVars[3] = (s8)(step);)                        \
        PORT((void)(part); (void)(step); g_ScriptVars[3] = (s8)((record) - (const Actor*)(base));)            \
    } while (0)

/* Starts a master-apprentice scene event for the active script actor with `selection_val` as the master selection.
 * Plain-block statement macro so the pinned register temps and order fence match retail scheduling. */
#define AREA_START_SCRIPT_MASTER_EVENT(selection_val)                       \
    /* FAKE: the product needs the retail temporary registers. */           \
    FAKE_REG(s32, step, "v1");                                              \
    FAKE_REG(s32, part, "a0");                                              \
    s32    request;                                                         \
    Actor* record1;                                                         \
    Actor* record2;                                                         \
    /* FAKE: pin carries the record row in a1 so the difference recycles */ \
    /* into it (subu a1,a1,v1). */                                          \
    FAKE_REG(Actor*, record, "a1");                                         \
    /* FAKE: pin carries the g_Actors row in v1; unpinned the address */    \
    /* materialization sinks and the schedule breaks. */                    \
    FAKE_REG(sptr, base, "v1");                                             \
                                                                            \
    Game_SetScriptActive();                                                 \
    record1               = g_ScriptActor;                                  \
    request               = 4;                                              \
    record1->header.mode  = request;                                        \
    record2               = g_ScriptActor;                                  \
    base                  = (sptr)g_Actors;                                 \
    record2->script_index = 0;                                              \
    /* FAKE: a block boundary keeps the g_Actors row materialized before */ \
    /* the unk_77 store. */                                                 \
    FAKE_ORDER_FENCE();                                                     \
    record                = g_ScriptActor;                                  \
    record->script_cursor = 0;                                              \
    AREA_WRITE_SCRIPT_RECORD_INDEX(record, base, part, step);               \
    step                             = (selection_val);                     \
    g_SaveData.scene_event.mode      = request;                             \
    g_SaveData.scene_event.selection = step;                                \
    return 0

/* Sets `switch_flag` in the 4-switch puzzle (flags 109..112) and sets completion flag 113 once all four are active. */
#define AREA_SWITCH_PUZZLE_FIRST    109
#define AREA_SWITCH_PUZZLE_END      113
#define AREA_SWITCH_PUZZLE_COMPLETE 113

static inline void Area_PressSwitchFlag(s32 switch_flag) {
    s32 bit;

    SYS_SetFlag(g_SaveData.scene_event_flags, switch_flag);
    for (bit = AREA_SWITCH_PUZZLE_FIRST; bit < AREA_SWITCH_PUZZLE_END; bit++) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, bit) == 0) {
            return;
        }
    }
    SYS_SetFlag(g_SaveData.scene_event_flags, AREA_SWITCH_PUZZLE_COMPLETE);
}

/* Selects a world-map marker actor's scene sprite record, resets tint/mirror/layer, and enters mode 1. */
static inline void Area_SetupSceneSpriteActor(u32 scene_record) {
    SELF(Actor)->active_flags = 0x80;
    Area_SceneSelectRecord(scene_record);
    SELF(Actor)->draw_layer = 5;
    SELF(Actor)->mirror     = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->header.mode = 1;
}

void Area_DrawHUD(s16 x, s16 y);

void Area_ClearWorkColumn(void);
u8*  Area_FindFreeWorkRow(void);
void Area_InitSpin(SpinEffect* spin);
void Area_ClaimSpawnSlot(void);
s32  Area_UpdateSpawnSlots(void);
void Area_DrawSpawnSlot(AreaSpawnSlot* slot);

/* Standard step/mode handler counts shared by world-map and flock overlays. */
#define AREA_WORLD_STEP_HANDLER_COUNT 4
#define AREA_FLOCK_MODE_COUNT         3

extern PORT(const) Callback g_AreaFlockModeHandlers[AREA_FLOCK_MODE_COUNT];

void Area_EncounterRollThreshold(u32 keep_armed);
s8   Area_FindOverlappingActor(void);
u8   Area_StartActorWalkTo(s32 pos_x, s32 pos_y, s32 step_count, ScriptState* deltas);

bool Game_RequestInteract(void);

bool Game_WorldMapRequest(void);

#define AREA_TARGET_START()           \
    do {                              \
        SELF(Actor)->timer       = 0; \
        SELF(Actor)->header.mode = 1; \
    } while (0)

#define AREA_SLIDE_BACK_STEP()                      \
    do {                                            \
        SELF(Actor)->counter = 0x40;                \
        SELF(Actor)->vars[1] = 1;                   \
        g_Game.current->u.field.slide_counter -= 2; \
    } while (0)

#define AREA_BURST_LAUNCH_START()             \
    Actor*    work;                           \
    WorldPos* pos;                            \
    s32       z;                              \
    work           = SELF(Actor);             \
    pos            = &g_Game.members[0].pos;  \
    work->angle.x  = pos->x.fixed;            \
    work->angle.y  = pos->y.fixed;            \
    z              = pos->z.fixed + 0x800000; \
    work->timer    = 8;                       \
    work->screen_x = 0;                       \
    work->angle.z  = z;                       \
    SELF(Actor)->header.mode++

#define AREA_TOGGLE_TRIGGER_SWITCH(x, y, t0, t1, t2, t3)                  \
    s32 i;                                                                \
    s32 off;                                                              \
    u8* mode;                                                             \
    i    = 0;                                                             \
    (x)  = (x) & BYTE_MASK;                                               \
    (y)  = (y) & BYTE_MASK;                                               \
    mode = &g_Game.members[0].facing;                                     \
    off  = 0;                                                             \
    for (; i <= 0; i++, off += 4) {                                       \
        if ((x) == (t0)[off] && (y) == (t1)[off] && (t2)[off] == *mode) { \
            break;                                                        \
        }                                                                 \
    }                                                                     \
    if (i == 1) {                                                         \
        return 0;                                                         \
    }                                                                     \
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {          \
        return 0;                                                         \
    }                                                                     \
    SYS_ToggleFlag(g_SaveData.scene_event_flags, (t3)[i * 4]);            \
    Scene_StartToggleLock(0xF);                                           \
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));                              \
    return 1

#define AREA_TOGGLE_SWITCH_TRIGGER(x, y, table)                                         \
    s32 i;                                                                              \
    u8* mode;                                                                           \
    i    = 0;                                                                           \
    (x)  = (x) & BYTE_MASK;                                                             \
    (y)  = (y) & BYTE_MASK;                                                             \
    mode = &g_Game.members[0].facing;                                                   \
    for (; i <= 0; i++) {                                                               \
        if ((x) == (table)[i].x && (y) == (table)[i].y && (table)[i].facing == *mode) { \
            break;                                                                      \
        }                                                                               \
    }                                                                                   \
    if (i == 1) {                                                                       \
        return 0;                                                                       \
    }                                                                                   \
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {                        \
        return 0;                                                                       \
    }                                                                                   \
    SYS_ToggleFlag(g_SaveData.scene_event_flags, (table)[i].flag);                      \
    Scene_StartToggleLock(0xF);                                                         \
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));                                            \
    return 1

#define AREA_ANSWER_PICK_EXPR(first_expr, second_expr)                  \
    Actor* record;                                                      \
    record = g_ScriptActor;                                             \
    MESSAGE_REQUEST_CLEAR();                                            \
    record->args[0] = (first_expr);                                     \
    /* FAKE: retail reloads the selection byte after the 0x18 store. */ \
    FAKE_BARRIER();                                                     \
    record->args[1] = (second_expr)

#define AREA_ANSWER_PICK_RECORD_PAIR(t0, t1)                                        \
    AREA_ANSWER_PICK_EXPR((t0)[g_UIMessageChoice * 2], (t1)[g_UIMessageChoice * 2])

#define AREA_ANSWER_PICK_SPEC(table)                                                               \
    AREA_ANSWER_PICK_EXPR((table)[g_UIMessageChoice].script_id, (table)[g_UIMessageChoice].mirror)

#define AREA_ANSWER_INN_OR_PICK_EXPR(first_expr, second_expr)           \
    Actor* record;                                                      \
    MESSAGE_REQUEST_CLEAR();                                            \
    if (g_UIMessageChoice == 3) {                                       \
        Scene_StartEvent(SCENE_EVENT_INN, 0x5);                         \
        g_SaveData.scene_event.selection = 0xFF;                        \
    }                                                                   \
    record          = (Actor*)g_ScriptActor;                            \
    record->args[0] = (first_expr);                                     \
    /* FAKE: retail reloads the selection byte after the 0x18 store. */ \
    FAKE_BARRIER();                                                     \
    record->args[1] = (second_expr)

#define AREA_ANSWER_INN_OR_PICK_SPEC(table)                                                               \
    AREA_ANSWER_INN_OR_PICK_EXPR((table)[g_UIMessageChoice].script_id, (table)[g_UIMessageChoice].mirror)

/* Requests the message for the player's current answer choice and stores `choice0` or `choice1` in script var 0. */
#define AREA_ANSWER_PICK_MESSAGE_SCRIPT2(messages, choice0, choice1) \
    do {                                                             \
        s8 state;                                                    \
                                                                     \
        state                    = g_UIMessageChoice;                \
        g_UIMessageState.request = (messages)[state];                \
        switch (state) {                                             \
            case 0:                                                  \
                g_ScriptVars[0] = (choice0);                         \
                break;                                               \
            case 1:                                                  \
                g_ScriptVars[0] = (choice1);                         \
                break;                                               \
            default:                                                 \
                return;                                              \
        }                                                            \
    } while (0)

/* Variant of AREA_ANSWER_PICK_MESSAGE_SCRIPT2 that reloads g_UIMessageChoice for the branch (retail schedule). */
#define AREA_ANSWER_PICK_MESSAGE_SCRIPT_DIRECT2(messages, choice0, choice1) \
    do {                                                                    \
        g_UIMessageState.request = (messages)[g_UIMessageChoice];           \
        switch (g_UIMessageChoice) {                                        \
            case 0:                                                         \
                g_ScriptVars[0] = (choice0);                                \
                break;                                                      \
            case 1:                                                         \
                g_ScriptVars[0] = (choice1);                                \
                break;                                                      \
        }                                                                   \
    } while (0)

/* Requests the message for the player's choice and sets script var 0 to `idle_value` when no option is selected. */
#define AREA_ANSWER_PICK_MESSAGE_IDLE(messages, idle_value)   \
    g_UIMessageState.request = (messages)[g_UIMessageChoice]; \
    if (MENU_SELECTION_IDLE()) {                              \
        g_ScriptVars[0] = (idle_value);                       \
    }

#endif
