/* area052: one source file; the bytes show no boundary inside this image. */
#include "area052_13.h"

static void Area_ClearEffectRows(void);
static void Area_EffectRowsSpawn(void);
static s32  Area_UpdateEffectRows(void);
static s32  Area_GetCursor(s32* x, s32* y);
static void Area_BlockRestore(s32 x, s32 y);
static void Area_DumpSpawnBurstLarge(void);
static void Area_BlockDropColumn(s32 x, s32 y);

/* func_801F2CC4 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2D08 */
MATCH static void Area_EffectBurstInit(void) {
    SpawnedActor* slot;
    u8            i;

    slot = g_SpawnedActors;
    for (i = 0; i < ACTOR_SLOT_COUNT; i++) {
        if (slot->header.flags != 0 && slot->type == 0x48 && (void*)slot != (void*)g_Self) {
            Actor_Clear();
            return;
        }
        slot++;
    }
    SELF(Actor)->vars[3] = 0;
    SELF(Actor)->timer   = 0;
    Area_ClearEffectRows();
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    SELF(Actor)->header.mode++;
}

/* func_801F2DCC */
MATCH static void Area_EffectBurstRun(void) {
    if (SELF(Actor)->timer == 0) {
        Area_EffectRowsSpawn();
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer == 4) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->vars[3] += 1;
    }
    Area_UpdateEffectRows();
    if (SELF(Actor)->vars[3] == SELF(Actor)->param.value) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E94 */
MATCH static void Area_EffectRowsEnd(void) {
    if (!(Area_UpdateEffectRows() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F2EC8 */
MATCH static void Area_EffectRowDraw(AreaEffectRow* row) {
    DVECTOR   screen;
    u16       size[AREA052_PROJ_SIZE_COUNT];
    VECTOR    object;
    POLY_FT4* prim;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    screen.vx = row->z_depth >> 6;
    /* The row's four leading words are the projection input; retail copies them whole, and no
     * view type describes that prefix. */
    memcpy(&object, row, sizeof(object));
    object.vz <<= 8;

    Game_ProjectWorldPoint(&object, &screen, size);
    Camera_ProjectPoint(&object.vx, &screen);

    prim->x0 = prim->x2 = screen.vx - size[0];
    prim->x1 = prim->x3 = screen.vx + size[0];
    prim->y0 = prim->y1 = screen.vy - size[0];
    prim->y2 = prim->y3 = screen.vy + size[0];
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setUV4(prim, 224, 48, 255, 48, 224, 79, 255, 79);
    setRGB0(prim, row->shade, row->shade, row->shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801F3084 */
MATCH static void Area_EffectRowsSpawn(void) {
    AreaEffectRow* row;
    u16            angle;
    u8             i;

    angle = 128;
    for (i = 0; i < 4; i++) {
        row = (AreaEffectRow*)Area_FindFreeWorkRow();
        if (row != NULL) {
            row->active      = 1;
            row->life        = 8;
            row->pos.x.fixed = SELF(Actor)->pos.x.fixed + (rcos(angle) << 4);
            row->pos.y.fixed = SELF(Actor)->pos.y.fixed + (rsin(angle) << 4);
            row->pos.z.fixed = SELF(Actor)->pos.z.fixed;
            row->z_depth     = 0x1800;
            row->shade       = 0xC0;
        }
        angle += 256;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FindFreeWorkRow.inc.c"

/* func_801F3194 */
MATCH static void Area_ClearEffectRows(void) {
    s32            index;
    AreaEffectRow* cell;

    cell  = AREA_WORK_AS(AreaEffectRow);
    index = 0;
    do {
        cell->active = 0;
        index += 1;
        cell += 1;
    } while ((index & BYTE_MASK) < 0x10U);
}

/* func_801F31C0 */
MATCH static s32 Area_UpdateEffectRows(void) {
    MATRIX         camera;
    AreaEffectRow* row;
    s32            active;
    u8             i;
    u8             life;

    active = 0;
    Camera_SetMatrix(&camera);
    row = AREA_WORK_AS(AreaEffectRow);
    for (i = 0; i < 16; i++) {
        if (row->active != 0) {
            Area_EffectRowDraw(row);
            life = row->life - 1;
            row->pos.z.fixed += 0x3000;
            row->shade -= 0x18;
            row->life = life;
            if (life == 0) {
                row->active = 0;
            }
            active = 1;
        }
        row++;
    }
    return active;
}

/* Saves the cell codes of the two-by-two block under the actor in its two words, a byte per cell, and blocks the four cells. */
/* func_801F3280 */
MATCH static void Area_BlockCellsUnderActor(void) {
    s32 column;
    s32 row;
    s32 cell;
    u8  i;

    if (g_GameRequest == 5) {
        g_ScriptState->cursor -= 2;
        return;
    }
    column               = FIX_INT(SELF(Actor)->pos.x.fixed - COORD_HALF);
    row                  = FIX_INT(SELF(Actor)->pos.y.fixed - COORD_HALF);
    SELF(Actor)->args[0] = 0;
    SELF(Actor)->args[1] = 0;
    i                    = 0;
    do {
        Area_HeightSet((s16)column + i, (s16)row, 0x10);
        cell = (s16)(i + column);
        SELF(Actor)->args[0] |= (u8)Area_CellGetCode(cell, (s16)row) << (i * 8);
        Area_CellSetCode((s16)column + i, (s16)row, 0x11);
        Area_HeightSet((s16)column + i, (s16)row + 1, 0x10);
        SELF(Actor)->args[1] |= (u8)Area_CellGetCode(cell, (s16)((s16)row + 1)) << (i * 8);
        Area_CellSetCode((s16)column + i, (s16)row + 1, 0x11);
        i++;
    } while (i < 2);
}

/* func_801F3414 */
MATCH static void Area_BlockShiftZ(void) {
    Coord x;
    Coord y;

    if ((u8)Area_GetCursor(&x.fixed, &y.fixed) != 0) {
        Area_HeightSet(COORD_INT(x), COORD_INT(y), 0);
        Area_CellSetCode(COORD_INT(x), COORD_INT(y), (u8)SELF(Actor)->args[0]);
        Area_HeightSet(COORD_INT(x) + 1, COORD_INT(y), 0);
        Area_CellSetCode(COORD_INT(x) + 1, COORD_INT(y), (u8)(SELF(Actor)->args[0] >> 8));
        SELF(Actor)->args[0] = SELF(Actor)->args[1];
        SELF(Actor)->args[1] = 0;
        Area_HeightSet(COORD_INT(x), COORD_INT(y) += 2, 0x10);
        SELF(Actor)->args[1] |= (u8)Area_CellGetCode(COORD_INT(x), COORD_INT(y));
        Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
        Area_HeightSet(++COORD_INT(x), COORD_INT(y), 0x10);
        SELF(Actor)->args[1] |= (u8)Area_CellGetCode(COORD_INT(x), COORD_INT(y)) << 8;
        Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
        SELF(Actor)->direction = FACING_DOWN;
        Area_MoveActorRoute(g_ScriptState, 5);
        g_ScriptState->steps = 2;
    }
}

/* func_801F35A0 */
MATCH static void Area_BlockWrapConveyor(void) {
    s32 column_fixed;
    s32 initial_column;
    s32 column;
    s32 cell_column;
    s16 row;
    s32 i;
    u8  read_index;

    if (SELF(Actor)->pos.x.fixed != TO_COORD_HALF(0x11)) {
        return;
    }
    if (SELF(Actor)->pos.y.fixed != TO_COORD_HALF(0x29)) {
        return;
    }
    column_fixed   = TO_COORD(0x11);
    i              = 0;
    initial_column = 0x11;
    row            = 0x29;
    do {
        Area_HeightSet(initial_column + (i & BYTE_MASK), row, 0);
        Area_CellSetCode(initial_column + (i & BYTE_MASK), row,
                         (SELF(Actor)->args[0] >> ((i & BYTE_MASK) * 8)) & BYTE_MASK);
        Area_HeightSet(initial_column + (i & BYTE_MASK), row + 1, 0);
        Area_CellSetCode(initial_column + (i & BYTE_MASK), row + 1,
                         (SELF(Actor)->args[1] >> ((i & BYTE_MASK) * 8)) & BYTE_MASK);
        i++;
    } while ((u32)(i & BYTE_MASK) < 2U);

    SELF(Actor)->args[0]     = 0;
    SELF(Actor)->args[1]     = 0;
    SELF(Actor)->pos.y.fixed = TO_COORD_HALF(7);
    i                        = 0;
    column                   = FIX_INT(column_fixed);
    cell_column              = FIX_INT(column_fixed);
    row                      = 7;

    do {
        Area_HeightSet(column + (i & BYTE_MASK), row, 0x10);
        read_index = i;
        SELF(Actor)->args[0] |= (u8)Area_CellGetCode(read_index + cell_column, row) << ((i & BYTE_MASK) * 8);
        Area_CellSetCode(column + (i & BYTE_MASK), row, 0x11);
        Area_HeightSet(column + (i & BYTE_MASK), row + 1, 0x10);
        read_index = i;
        SELF(Actor)->args[1] |= (u8)Area_CellGetCode(read_index + cell_column, (s16)(row + 1)) << ((i & BYTE_MASK) * 8);
        Area_CellSetCode(column + (i & BYTE_MASK), row + 1, 0x11);
        i++;
    } while ((u32)(i & BYTE_MASK) < 2U);
}

/* Area_StepPartyToBridge */
/* Area_StepPartyToBridge */
/* func_801F37A8 */
MATCH static void Area_StepPartyToBridge(void) {
    AREA_STEP_PARTY_TO_BRIDGE(TO_COORD_HALF(104));
}

/* Area_StepBridge102 */
/* Area_StepBridge102 */
/* func_801F3894 */
MATCH static void Area_StepBridge102(void) {
    AREA_STEP_PARTY_TO_BRIDGE(TO_COORD_HALF(102));
}

/* func_801F3980 */
MATCH static s32 Area_GetCursor(s32* x, s32* y) {
    Actor* actor = SELF(Actor);
    s32    y_half;

    *x     = actor->pos.x.fixed - COORD_HALF;
    y_half = actor->pos.y.fixed - COORD_HALF;
    *y     = y_half;
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        Area_BlockRestore(*x, y_half);
    }
    if (g_ScriptVars[3] == 0) {
        g_ScriptState->cursor -= 2;
        return 0;
    }
    return 1;
}

/* func_801F3A14 */
MATCH void Area_BlockShiftX(Coord x, Coord y) {
    Actor* actor;
    s32    next_row;
    u8     left_code;
    u8     right_code;

    Area_HeightSet(COORD_INT(x), COORD_INT(y), 0);
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), (u8)SELF(Actor)->args[0]);
    next_row = COORD_INT(y) + 1;
    Area_HeightSet(COORD_INT(x), next_row, 0);
    Area_CellSetCode(COORD_INT(x), next_row, (u8)SELF(Actor)->args[1]);

    COORD_INT(x) += 2;
    actor = SELF(Actor);
    actor->args[0] >>= 8;
    actor->args[1] >>= 8;
    Area_HeightSet(COORD_INT(x), COORD_INT(y), 0x10);
    left_code = Area_CellGetCode(COORD_INT(x), COORD_INT(y));
    SELF(Actor)->args[0] |= left_code << 8;
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);

    COORD_INT(y)++;
    Area_HeightSet(COORD_INT(x), COORD_INT(y), 0x10);
    right_code = Area_CellGetCode(COORD_INT(x), COORD_INT(y));
    SELF(Actor)->args[1] |= right_code << 8;
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
    SELF(Actor)->direction = FACING_RIGHT;
    Area_MoveActorRoute(g_ScriptState, 3);
    g_ScriptState->steps = 2;
}

/* func_801F3BA0 */
MATCH static void Area_BlockDropColumn(s32 x, s32 y) {
    s32 column;
    s32 row;
    s32 row_integer;

    row_integer = FIX_INT(y);
    column      = FIX_INT(x) + 1;
    row         = row_integer;
    Area_HeightSet(column, row, 0);
    Area_CellSetCode(column, row, (u8)(SELF(Actor)->args[0] >> 8));
    row++;
    Area_HeightSet(column, row, 0);
    Area_CellSetCode(column, row, (u8)(SELF(Actor)->args[1] >> 8));
    SELF(Actor)->args[0] <<= 8;
    SELF(Actor)->args[1] <<= 8;
}

/* func_801F3C4C */
MATCH static void Area_BlockRestore(s32 x, s32 y) {
    s32 column;
    s32 row;
    u8  i;

    i      = 0;
    column = FIX_INT(x);
    row    = FIX_INT(y);
    do {
        Area_HeightSet(column + i, row, 0);
        Area_CellSetCode(column + i, row, (SELF(Actor)->args[0] >> (i * 8)) & BYTE_MASK);
        Area_HeightSet(column + i, row + 1, 0);
        Area_CellSetCode(column + i, row + 1, (SELF(Actor)->args[1] >> (i * 8)) & BYTE_MASK);
        i++;
    } while (i < 2);
}

/* func_801F3D24 */
MATCH static void Area_DumpTriggerBurstLarge(void) {
    Area_DumpSpawnBurstLarge();
}

/* func_801F3D44 */
MATCH static bool Area_IsPartyInRect(void) {
    u8  i;
    s32 rect_index;

    rect_index = g_SaveData.scene_event.step != 0;
    for (i = 0; i < g_Game.party_size; i++) {
        if ((u16)(COORD_INT(g_Game.members[i].pos.x) - g_AreaDumpHazardRects[rect_index].x) <
            g_AreaDumpHazardRects[rect_index].w) {
            if ((u16)(COORD_INT(g_Game.members[i].pos.y) - g_AreaDumpHazardRects[rect_index].y) <
                g_AreaDumpHazardRects[rect_index].h) {
                return true;
            }
        }
    }
    return false;
}

/* func_801F3E14 */
MATCH u8 Area_DumpSwitchHook(u8 x, u8 y) {
    s32 i;
    /* FAKE: retail addresses the scene flags (g_SceneEventFlags) from the mode byte. */
    u8* mode;

    for (i = 0; i < 4; i++) {
        if (x == g_AreaDumpSwitchTriggers[i].x && y == g_AreaDumpSwitchTriggers[i].y &&
            (g_AreaDumpSwitchTriggers[i].facing & 0xF) == g_Game.members[0].facing) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    Game_SetScriptActive();
    mode                        = &g_SaveData.scene_event.mode;
    *mode                       = 15;
    g_SaveData.scene_event.step = g_AreaDumpSwitchTriggers[i].step;
    if (Area_IsPartyInRect() & BYTE_MASK) {
        g_SaveData.scene_event.step = 10;
    } else {
        SYS_ToggleFlag(mode + 0x63D, g_AreaDumpSwitchTriggers[i].flag);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
    }
    return 1;
}

/* func_801F3F34 */
MATCH void Area_DumpConveyorEvent(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            g_ScriptVars[3]              = 1;
            g_SaveData.scene_event_timer = 16;
            g_SaveData.scene_event.step  = 1;
            g_AreaDefRows[0].setup[1]    = 0;
            break;

        case 1:
            if (--g_SaveData.scene_event_timer < 4) {
                g_ScriptVars[3]             = 0;
                g_SaveData.scene_event.step = 2;
            }
            break;

        case 2:
            if (--g_SaveData.scene_event_timer == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x24);
                AREA052_SETUP_FLAG(g_AreaDefRows[0]) = -1;
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;

        case 10:
            MESSAGE_START_WAIT(MSG_AREA052_CONVEYOR_WARNING);
            g_SaveData.scene_event.step = 11;
            break;

        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;

        case 20:
            g_ScriptVars[3]              = 10;
            g_SaveData.scene_event_timer = 16;
            g_AreaDefRows[0].setup[1]    = 0;
            g_SaveData.scene_event.step  = 21;
            break;

        case 21:
            if (--g_SaveData.scene_event_timer < 4) {
                g_ScriptVars[3]             = 0;
                g_SaveData.scene_event.step = 22;
            }
            break;

        case 22:
            if (--g_SaveData.scene_event_timer == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x26);
                AREA052_SETUP_FLAG(g_AreaDefRows[0]) = -1;
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;

        case 40:
            g_ScriptVars[3]              = 20;
            g_SaveData.scene_event_timer = 16;
            g_AreaDefRows[0].setup[1]    = 0;
            g_SaveData.scene_event.step  = 41;
            break;

        case 41:
            if (--g_SaveData.scene_event_timer < 4) {
                g_ScriptVars[3]             = 0;
                g_SaveData.scene_event.step = 42;
            }
            break;

        case 42:
            if (--g_SaveData.scene_event_timer == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x25);
                AREA052_SETUP_FLAG(g_AreaDefRows[0]) = -1;
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;

        case 45:
            g_ScriptVars[3]             = 0;
            g_SaveData.scene_event.step = 46;
            break;

        case 46:
            if (g_ScriptVars[3] == 30) {
                Area_DumpTriggerBurstLarge();
                g_SaveData.scene_event.step = 47;
            }
            break;

        case 47:
            if (g_ScriptVars[3] == 40) {
                Area_HeightSet(134, 17, 0);
                Area_CellSetCode(134, 17, 0);
                Area_HeightSet(134, 18, 0);
                Area_CellSetCode(134, 18, 0);
                Area_HeightSet(135, 17, 0);
                Area_CellSetCode(135, 17, 16);
                Area_HeightSet(135, 18, 0);
                Area_CellSetCode(135, 18, 16);
                g_SaveData.scene_event_timer = 10;
                g_SaveData.scene_event.step  = 41;
            }
            break;
    }
}

/* func_801F4268 */
MATCH static void Area_ClearSceneFlag37(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, 37U);
}

/* func_801F4290 */
MATCH static void Area_DumpSpawnBurstSmall(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0x48;
    slot->pos.x.fixed  = TO_COORD(136);
    slot->pos.y.fixed  = TO_COORD(17);
    /* A halfword extension moves the branch target at +0x18 by four bytes. */
    {
        Coord sample_x = {slot->pos.x.fixed};
        Coord sample_y = {TO_COORD(17)};

        slot->pos.z.fixed = FAKE_CALL_WORD2(Area_HeightSample)(sample_x.fixed, sample_y.fixed) * 256;
    }
    slot->link = 8;
}

/* func_801F431C */
MATCH static void Area_DumpSpawnBurstLarge(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->pos.x.fixed  = TO_COORD(137);
    slot->type         = 0x48;
    slot->pos.y.fixed  = TO_COORD(17) + COORD_HALF;
    /* A halfword extension moves the branch target at +0x18 by four bytes. */
    {
        Coord sample_x = {slot->pos.x.fixed};
        Coord sample_y = {TO_COORD(17) + COORD_HALF};

        slot->pos.z.fixed = FAKE_CALL_WORD2(Area_HeightSample)(sample_x.fixed, sample_y.fixed) * 256;
    }
    slot->link = 16;
}

/* func_801F43B0 */
MATCH static void Area_BlockShiftXBack(void) {
    Coord x;
    Coord y;

    Area_GetCursor(&x.fixed, &y.fixed);
    Area_HeightSet(--COORD_INT(x), COORD_INT(y), 0x10);
    SELF(Actor)->args[0] |= (u8)Area_CellGetCode(COORD_INT(x), COORD_INT(y));
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
    Area_HeightSet(COORD_INT(x), ++COORD_INT(y), 0x10);
    SELF(Actor)->args[1] |= (u8)Area_CellGetCode(COORD_INT(x), COORD_INT(y));
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
    SELF(Actor)->direction = FACING_LEFT;
    Area_MoveActorRoute(g_ScriptState, 7);
    g_ScriptState->steps = 2;
}

/* D_801F44B8 */
#define AREA052_EXIT_BYTES            60
#define AREA052_SETUP_STREAM_BYTES    400
#define AREA052_SCRIPT0_BYTES         16
#define AREA052_SCRIPT1_BYTES         44
#define AREA052_SCRIPT2_BYTES         44
#define AREA052_SCRIPT3_BYTES         4
#define AREA052_SCRIPT4_BYTES         4
#define AREA052_SCRIPT5_BYTES         40
#define AREA052_SCRIPT6_BYTES         8
#define AREA052_SCRIPT8_BYTES         4
#define AREA052_SCRIPT9_BYTES         4
#define AREA052_SCRIPT10_BYTES        44
#define AREA052_SCRIPT13_BYTES        44
#define AREA052_SCRIPT11_BYTES        288
#define AREA052_SCRIPT12_BYTES        188
#define AREA052_SCRIPT14_BYTES        220
#define AREA052_SCRIPT15_BYTES        160
#define AREA052_SCRIPT16_BYTES        84
#define AREA052_SCRIPT_COUNT          17
#define AREA052_SCRIPT14_0_BYTES      8
#define AREA052_SCRIPT14_1_BYTES      8
#define AREA052_SCRIPT14_2_BYTES      4
#define AREA052_SCRIPT14_3_BYTES      4
#define AREA052_SCRIPT14_4_BYTES      8
#define AREA052_SCRIPT14_5_BYTES      4
#define AREA052_SCRIPT14_6_BYTES      4
#define AREA052_SCRIPT14_7_BYTES      4
#define AREA052_SCRIPT14_8_BYTES      4
#define AREA052_SCRIPT14_9_BYTES      4
#define AREA052_SCRIPT14_10_BYTES     8
#define AREA052_SCRIPT14_11_BYTES     60
#define AREA052_SCRIPT14_12_BYTES     4
#define AREA052_SCRIPT14_13_BYTES     4
#define AREA052_SCRIPT14_14_BYTES     4
#define AREA052_SCRIPT14_15_BYTES     4
#define AREA052_SCRIPT14_16_BYTES     4
#define AREA052_SCRIPT14_17_BYTES     4
#define AREA052_SCRIPT14_18_BYTES     4
#define AREA052_SCRIPT14_19_BYTES     4
#define AREA052_SCRIPT14_20_BYTES     4
#define AREA052_SCRIPT14_21_BYTES     4
#define AREA052_SCRIPT14_22_BYTES     64
#define AREA052_SCRIPT14_23_BYTES     124
#define AREA052_SCRIPT14_24_BYTES     56
#define AREA052_SCRIPT14_25_BYTES     44
#define AREA052_SCRIPT14_32_BYTES     4
#define AREA052_SCRIPT14_33_BYTES     4
#define AREA052_SCRIPT14_26_BYTES     20
#define AREA052_SCRIPT14_27_BYTES     8
#define AREA052_SCRIPT14_28_BYTES     116
#define AREA052_SCRIPT14_29_BYTES     8
#define AREA052_SCRIPT14_30_BYTES     8
#define AREA052_SCRIPT14_31_BYTES     8
#define AREA052_SCRIPTS14_COUNT       34
#define AREA052_CAMERA_SCRIPT0_BYTES  4
#define AREA052_CAMERA_SCRIPT1_BYTES  12
#define AREA052_CAMERA_SCRIPT_COUNT   2
#define AREA052_DEF_TARGET_QUAD_COUNT 6
#define AREA052_AREA_SCRIPT_COUNT     9

/* D_801F44B8 */
PORT(const)
Callback g_AreaModeHandlers[AREA052_MODE_HANDLER_COUNT] = {
    Area_EffectBurstInit,
    Area_EffectBurstRun,
    Area_EffectRowsEnd,
};

u8 g_AreaExits[AREA052_EXIT_BYTES] = {8,   40, 52, 0,  128, 95, 0,  6, 0,   2,   5,  0, 95, 5,  52, 0,  128, 8, 0,  39,
                                      0,   2,  1,  0,  62,  40, 52, 0, 128, 147, 0,  7, 0,  2,  5,  0,  147, 6, 52, 0,
                                      128, 62, 0,  39, 0,   2,  1,  0, 38,  11,  65, 0, 0,  38, 0,  53, 0,   2, 4,  0};

u8 g_AreaSetupStream[AREA052_SETUP_STREAM_BYTES] = {
    240, 0,   5,   244, 8,   246, 1,   241, 2,   5,   118, 0,   240, 1,   1,   5,   61,  5,   26,  4,   2,   0,   72,
    255, 255, 7,   0,   254, 248, 246, 2,   241, 2,   5,   253, 241, 2,   8,   0,   0,   184, 0,   1,   1,   0,   137,
    0,   18,  4,   2,   0,   201, 255, 255, 16,  244, 4,   246, 0,   5,   0,   240, 0,   1,   1,   0,   131, 5,   17,
    4,   2,   0,   88,  0,   12,  10,  101, 5,   1,   1,   0,   134, 0,   13,  4,   2,   0,   72,  0,   21,  11,  1,
    101, 1,   1,   1,   0,   132, 0,   13,  4,   2,   0,   72,  0,   20,  12,  2,   248, 246, 1,   5,   0,   240, 0,
    1,   1,   0,   131, 5,   17,  4,   2,   0,   88,  0,   12,  13,  101, 5,   1,   1,   0,   134, 0,   13,  4,   2,
    0,   72,  0,   21,  14,  1,   101, 1,   1,   1,   0,   132, 0,   13,  4,   2,   0,   72,  0,   20,  15,  2,   248,
    245, 253, 254, 254, 248, 245, 254, 244, 8,   246, 0,   165, 5,   17,  5,   33,  4,   2,   0,   128, 0,   0,   0,
    255, 255, 165, 5,   17,  5,   31,  4,   2,   0,   128, 0,   0,   0,   255, 255, 165, 5,   17,  5,   25,  4,   2,
    0,   128, 0,   0,   0,   255, 255, 165, 5,   17,  5,   23,  4,   2,   0,   128, 0,   0,   0,   255, 255, 165, 5,
    17,  5,   17,  4,   2,   0,   128, 0,   0,   0,   255, 255, 165, 5,   17,  5,   15,  4,   2,   0,   128, 0,   0,
    0,   255, 255, 165, 5,   17,  5,   9,   4,   2,   0,   128, 0,   0,   0,   255, 255, 165, 5,   17,  5,   7,   4,
    2,   0,   128, 0,   0,   0,   255, 255, 144, 0,   75,  0,   0,   11,  0,   25,  40,  30,  255, 16,  0,   144, 0,
    75,  0,   0,   31,  0,   27,  41,  2,   3,   0,   0,   248, 246, 2,   183, 5,   120, 5,   17,  4,   2,   0,   128,
    0,   1,   1,   255, 255, 183, 5,   111, 5,   17,  4,   2,   0,   128, 0,   2,   2,   255, 255, 183, 5,   102, 5,
    1,   4,   2,   0,   128, 0,   4,   0,   255, 255, 183, 5,   102, 5,   3,   4,   2,   0,   128, 0,   4,   3,   255,
    255, 144, 0,   75,  0,   0,   129, 0,   6,   39,  19,  3,   0,   0,   144, 0,   75,  0,   0,   157, 0,   28,  42,
    26,  0,   0,   0,   248, 245, 255, 0,   0};

u8 g_AreaScript0[AREA052_SCRIPT0_BYTES] = {172, 0, 214, 222, 0, 10, 0, 222, 1, 222, 2, 1, 64, 0, 0, 0};

u8 g_AreaScript1[AREA052_SCRIPT1_BYTES] = {172, 0,   214, 222, 0,   10, 0,   222, 3, 1,  64,  0,  1,   64, 1,
                                           222, 8,   1,   64,  0,   10, 1,   212, 0, 0,  252, 0,  0,   0,  48,
                                           42,  222, 7,   42,  172, 30, 244, 0,   0, 32, 172, 40, 230, 0};

u8 g_AreaScript2[AREA052_SCRIPT2_BYTES] = {172, 0,   214, 222, 0,   10, 0,   222, 4, 1,  64,  0,  1,   64, 1,
                                           222, 8,   1,   64,  0,   10, 1,   212, 0, 0,  252, 0,  0,   0,  48,
                                           42,  222, 7,   42,  172, 30, 244, 0,   0, 32, 172, 40, 230, 0};

u8 g_AreaScript3[AREA052_SCRIPT3_BYTES] = {95, 95, 230, 0};

u8 g_AreaScript4[AREA052_SCRIPT4_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript5[AREA052_SCRIPT5_BYTES] = {14, 1,  0,   0,   161, 1,   145, 0,   28, 159, 162, 95,  95, 161,
                                           5,  88, 162, 161, 8,   228, 56,  145, 0,  28,  159, 233, 0,  0,
                                           0,  28, 248, 0,   255, 0,   232, 4,   47, 47,  162, 230};

u8 g_AreaScript6[AREA052_SCRIPT6_BYTES] = {161, 10, 14, 0, 0, 1, 255, 0};

u8 g_AreaScript8[AREA052_SCRIPT8_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript9[AREA052_SCRIPT9_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript10[AREA052_SCRIPT10_BYTES] = {10, 20,  80,  6,  30, 3,   64, 20,  64,  21, 10,  21,  6,   40, 3,
                                             64, 22,  64,  23, 10, 22,  79, 227, 14,  79, 160, 31,  230, 10, 23,
                                             46, 162, 232, 1,  44, 222, 6,  235, 161, 42, 162, 230, 0,   0};

u8 g_AreaScript13[AREA052_SCRIPT13_BYTES] = {10, 10,  80,  6,  30, 3,   64, 10,  64,  11, 10,  11,  6,   40, 3,
                                             64, 12,  64,  13, 10, 12,  79, 227, 14,  79, 160, 31,  230, 10, 13,
                                             46, 162, 232, 1,  44, 222, 6,  235, 161, 42, 162, 230, 0,   0};

u8 g_AreaScript11[AREA052_SCRIPT11_BYTES] = {
    13,  134, 0,   13,  0,   56,  161, 2,   14,  33,  0,   0,   161, 3,  145, 0,   40,  159, 14,  5,   0,   0,   227,
    8,   162, 161, 5,   14,  49,  0,   0,   88,  14,  5,   0,   0,   84, 14,  41,  0,   0,   88,  14,  5,   0,   0,
    95,  95,  95,  14,  33,  0,   0,   227, 10,  14,  5,   0,   0,   95, 95,  162, 226, 0,   21,  10,  0,   80,  6,
    30,  3,   64,  0,   64,  1,   10,  1,   6,   40,  3,   64,  2,   64, 3,   10,  2,   161, 31,  32,  40,  48,  56,
    161, 33,  147, 0,   48,  159, 255, 10,  3,   161, 43,  149, 0,   40, 159, 48,  40,  14,  53,  0,   0,   227, 24,
    95,  95,  227, 25,  146, 4,   32,  159, 95,  227, 15,  162, 161, 46, 228, 40,  161, 47,  146, 0,   40,  159, 161,
    48,  14,  48,  0,   0,   88,  14,  3,   0,   0,   84,  14,  39,  0,  0,   88,  14,  3,   0,   0,   162, 161, 50,
    228, 56,  161, 52,  145, 0,   40,  159, 161, 55,  232, 4,   62,  66, 56,  14,  81,  0,   0,   253, 14,  79,  0,
    0,   253, 227, 18,  162, 161, 57,  228, 64,  72,  16,  24,  14,  52, 0,   0,   95,  227, 26,  95,  95,  95,  95,
    162, 161, 60,  147, 0,   38,  159, 162, 161, 62,  14,  1,   0,   0,  162, 161, 64,  14,  29,  0,   0,   84,  14,
    1,   0,   0,   82,  14,  29,  0,   0,   84,  14,  1,   0,   0,   82, 227, 29,  228, 32,  40,  48,  56,  162, 161,
    68,  48,  40,  32,  24,  227, 31,  14,  29,  0,   0,   84,  14,  1,  0,   0,   82,  14,  29,  0,   0,   84,  14,
    1,   0,   0,   82,  95,  162, 161, 81,  230, 0,   0,   0};

u8 g_AreaScript12[AREA052_SCRIPT12_BYTES] = {
    13,  132, 0,   13,  0,   56,  161, 2,   14,  33, 0,   0,   161, 4,   14,  5,   0,   0,   227, 9,   162,
    161, 7,   162, 14,  33,  0,   0,   226, 0,   20, 10,  4,   80,  6,   30,  3,   64,  4,   64,  5,   10,
    5,   6,   40,  3,   64,  6,   64,  7,   10,  6,  161, 31,  32,  40,  48,  56,  95,  95,  162, 161, 33,
    147, 0,   28,  159, 162, 255, 10,  7,   161, 46, 228, 40,  162, 146, 0,   28,  159, 161, 48,  14,  48,
    0,   0,   88,  14,  3,   0,   0,   84,  14,  39, 0,   0,   88,  14,  3,   0,   0,   161, 50,  228, 56,
    161, 52,  145, 0,   28,  159, 161, 58,  147, 0,  28,  159, 161, 61,  58,  14,  49,  0,   0,   84,  14,
    5,   0,   0,   82,  14,  41,  0,   0,   84,  14, 5,   0,   0,   82,  227, 28,  162, 161, 65,  14,  84,
    0,   0,   253, 227, 30,  95,  95,  162, 161, 67, 14,  5,   0,   0,   149, 0,   28,  159, 162, 145, 0,
    28,  159, 161, 69,  162, 14,  33,  0,   0,   88, 14,  5,   0,   0,   84,  161, 81,  230, 0,   0};

u8 g_AreaScript14[AREA052_SCRIPT14_BYTES] = {
    10,  8,  80,  6,   30,  3,   64,  8,   64,  9,  10,  9,   6,   40,  3,   64,  10,  64,  11,  10,  10,  161,
    31,  32, 40,  48,  56,  161, 33,  147, 0,   28, 159, 255, 10,  11,  161, 43,  145, 0,   40,  159, 48,  40,
    14,  53, 0,   0,   227, 24,  95,  95,  227, 25, 146, 4,   32,  159, 95,  227, 15,  162, 161, 46,  228, 40,
    161, 47, 146, 0,   40,  159, 161, 48,  14,  48, 0,   0,   88,  14,  3,   0,   0,   84,  14,  39,  0,   0,
    88,  14, 3,   0,   0,   162, 161, 50,  228, 56, 161, 52,  145, 0,   40,  159, 161, 55,  232, 4,   62,  66,
    56,  14, 81,  0,   0,   253, 14,  79,  0,   0,  253, 227, 18,  162, 161, 57,  228, 64,  72,  16,  24,  14,
    52,  0,  0,   95,  227, 26,  95,  95,  95,  95, 162, 161, 60,  147, 0,   38,  159, 162, 161, 62,  14,  1,
    0,   0,  162, 161, 64,  14,  29,  0,   0,   84, 14,  1,   0,   0,   82,  14,  29,  0,   0,   84,  14,  1,
    0,   0,  82,  227, 29,  228, 32,  40,  48,  56, 162, 161, 68,  48,  40,  32,  24,  227, 31,  14,  29,  0,
    0,   84, 14,  1,   0,   0,   82,  14,  29,  0,  0,   84,  14,  1,   0,   0,   82,  95,  162, 161, 81,  230};

u8 g_AreaScript15[AREA052_SCRIPT15_BYTES] = {
    14,  33,  0,   0,   10,  12,  80,  6,   30,  3,   64,  12,  64,  13,  10,  13,  6,   40,  3,   64,  14,  64,  15,
    10,  14,  161, 31,  32,  40,  48,  56,  95,  95,  162, 161, 33,  147, 0,   28,  159, 162, 255, 10,  15,  161, 46,
    228, 40,  162, 146, 0,   28,  159, 161, 48,  14,  48,  0,   0,   88,  14,  3,   0,   0,   84,  14,  39,  0,   0,
    88,  14,  3,   0,   0,   161, 50,  228, 56,  161, 52,  145, 0,   28,  159, 161, 58,  147, 0,   28,  159, 161, 61,
    58,  14,  49,  0,   0,   88,  14,  5,   0,   0,   84,  14,  41,  0,   0,   88,  14,  5,   0,   0,   84,  227, 28,
    162, 161, 65,  14,  84,  0,   0,   253, 227, 30,  95,  95,  162, 161, 67,  14,  5,   0,   0,   149, 0,   28,  159,
    162, 145, 0,   28,  159, 161, 69,  162, 14,  33,  0,   0,   88,  14,  5,   0,   0,   84,  161, 81,  230, 0};

u8 g_AreaScript16[AREA052_SCRIPT16_BYTES] = {
    232, 4,   161, 49,  235, 178, 0,   14, 6,   0,   1,   233, 248, 252, 0,   112, 251, 0,   0,  1,   178,
    1,   14,  7,   0,   0,   253, 14,  1,  1,   0,   253, 162, 161, 51,  162, 227, 23,  238, 14, 9,   1,
    1,   227, 17,  161, 53,  162, 161, 54, 95,  95,  14,  10,  1,   0,   253, 14,  8,   1,   0,  253, 161,
    59,  14,  11,  1,   0,   253, 227, 27, 162, 161, 63,  14,  1,   1,   0,   253, 162, 161, 81, 230, 0};

u8* g_AreaScripts[AREA052_SCRIPT_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,
    g_AreaScript6,  g_AreaScript6,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11,
    g_AreaScript12, g_AreaScript13, g_AreaScript14, g_AreaScript15, g_AreaScript16};

u8 g_AreaScript14_0[AREA052_SCRIPT14_0_BYTES] = {3, 0, 5, 1, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA052_SCRIPT14_1_BYTES] = {3, 0, 5, 1, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA052_SCRIPT14_2_BYTES] = {131, 6, 7, 8};

u8 g_AreaScript14_3[AREA052_SCRIPT14_3_BYTES] = {131, 9, 10, 11};

u8 g_AreaScript14_4[AREA052_SCRIPT14_4_BYTES] = {3, 0, 5, 1, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA052_SCRIPT14_5_BYTES] = {129, 15, 0, 0};

u8 g_AreaScript14_6[AREA052_SCRIPT14_6_BYTES] = {129, 16, 0, 0};

u8 g_AreaScript14_7[AREA052_SCRIPT14_7_BYTES] = {129, 17, 0, 0};

u8 g_AreaScript14_8[AREA052_SCRIPT14_8_BYTES] = {129, 18, 0, 0};

u8 g_AreaScript14_9[AREA052_SCRIPT14_9_BYTES] = {131, 19, 20, 21};

u8 g_AreaScript14_10[AREA052_SCRIPT14_10_BYTES] = {95, 95, 227, 35, 162, 161, 99, 239};

u8 g_AreaScript14_11[AREA052_SCRIPT14_11_BYTES] = {161, 21,  14, 45,  0, 0,  84,  14,  1,  0,   0,  82,  14,  37,  0,
                                                   0,   84,  14, 1,   0, 0,  82,  14,  45, 0,   0,  84,  14,  1,   0,
                                                   0,   82,  14, 37,  0, 0,  84,  14,  1,  0,   0,  82,  227, 36,  95,
                                                   95,  227, 37, 146, 0, 40, 159, 227, 38, 160, 22, 161, 99,  239, 0};

u8 g_AreaScript14_12[AREA052_SCRIPT14_12_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_13[AREA052_SCRIPT14_13_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_14[AREA052_SCRIPT14_14_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_15[AREA052_SCRIPT14_15_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_16[AREA052_SCRIPT14_16_BYTES] = {161, 21, 239, 0};

u8 g_AreaScript14_17[AREA052_SCRIPT14_17_BYTES] = {161, 21, 239, 0};

u8 g_AreaScript14_18[AREA052_SCRIPT14_18_BYTES] = {161, 21, 239, 0};

u8 g_AreaScript14_19[AREA052_SCRIPT14_19_BYTES] = {161, 23, 239, 0};

u8 g_AreaScript14_20[AREA052_SCRIPT14_20_BYTES] = {161, 23, 239, 0};

u8 g_AreaScript14_21[AREA052_SCRIPT14_21_BYTES] = {161, 23, 239, 0};

u8 g_AreaScript14_22[AREA052_SCRIPT14_22_BYTES] = {
    13, 62,  0,   39, 0,   24,  88,  26,  162, 26,  30, 30,  161, 6,   16, 72,  64,  14,  26, 0,   0,   161,
    7,  146, 0,   28, 159, 162, 161, 9,   228, 72,  16, 24,  95,  227, 3,  162, 95,  227, 4,  162, 149, 0,
    24, 159, 161, 12, 147, 0,   28,  159, 162, 161, 13, 130, 162, 161, 14, 131, 162, 161, 99, 239};

u8 g_AreaScript14_23[AREA052_SCRIPT14_23_BYTES] = {
    13, 62,  0,   39,  0,   24,  161, 1,  26,  162, 30,  30,  161, 4,   74, 24,  161, 5,   95,  145, 0,
    40, 159, 40,  227, 1,   162, 161, 8,  14,  31,  0,   0,   95,  95,  95, 227, 2,   162, 228, 24,  161,
    11, 149, 0,   40,  159, 88,  227, 5,  147, 0,   40,  159, 227, 32,  14, 45,  0,   0,   84,  14,  1,
    0,  0,   82,  14,  37,  0,   0,   84, 14,  1,   0,   0,   82,  14,  45, 0,   0,   84,  14,  1,   0,
    0,  82,  14,  37,  0,   0,   84,  14, 1,   0,   0,   82,  227, 33,  95, 95,  95,  95,  95,  95,  146,
    0,  40,  159, 227, 34,  162, 147, 0,  40,  159, 161, 13,  130, 161, 14, 131, 161, 99,  239};

u8 g_AreaScript14_24[AREA052_SCRIPT14_24_BYTES] = {13,  62,  0,  39,  0,   24,  161, 2,   30,  30,  162, 161, 4,   34,
                                                   24,  95,  95, 95,  227, 0,   162, 161, 6,   16,  72,  95,  95,  162,
                                                   146, 0,   28, 159, 161, 9,   24,  161, 11,  149, 0,   28,  159, 161,
                                                   12,  147, 0,  28,  159, 161, 13,  130, 161, 14,  131, 161, 99,  239};

u8 g_AreaScript14_25[AREA052_SCRIPT14_25_BYTES] = {13,  133, 0,  15,  0,   56, 95,  95, 95,  95, 162, 227, 6,  95, 95,
                                                   95,  227, 7,  162, 161, 2,  14,  33, 0,   0,  95,  95,  95, 95, 162,
                                                   161, 4,   14, 5,   0,   0,  161, 6,  228, 58, 162, 161, 8,  239};

u8 g_AreaScript14_32[AREA052_SCRIPT14_32_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_33[AREA052_SCRIPT14_33_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_26[AREA052_SCRIPT14_26_BYTES] = {161, 32, 24, 95,  95,  162, 147, 0, 28, 159,
                                                   161, 34, 95, 162, 161, 99,  239, 0, 0,  0};

u8 g_AreaScript14_27[AREA052_SCRIPT14_27_BYTES] = {13, 133, 0, 16, 0, 56, 239, 0};

u8 g_AreaScript14_28[AREA052_SCRIPT14_28_BYTES] = {
    161, 41,  162, 161, 45, 95,  95,  95,  95,  227, 16,  162, 48, 222, 5,   161, 47, 146, 0, 28, 159, 227, 22, 95,  95,
    162, 14,  48,  0,   0,  84,  14,  4,   0,   0,   82,  14,  40, 0,   0,   84,  14, 4,   0, 0,  82,  161, 50, 228, 24,
    162, 161, 52,  145, 0,  28,  159, 162, 161, 54,  147, 0,   28, 159, 178, 7,   14, 66,  0, 0,  253, 14,  1,  0,   0,
    162, 161, 56,  147, 0,  30,  159, 162, 161, 58,  147, 0,   28, 159, 162, 161, 65, 147, 0, 28, 159, 161, 66, 147, 0,
    34,  159, 162, 161, 70, 147, 0,   34,  159, 95,  95,  160, 80, 161, 99,  239};

u8 g_AreaScript14_29[AREA052_SCRIPT14_29_BYTES] = {13, 133, 0, 21, 0, 48, 239, 0};

u8 g_AreaScript14_30[AREA052_SCRIPT14_30_BYTES] = {13, 132, 0, 21, 0, 48, 239, 0};

u8 g_AreaScript14_31[AREA052_SCRIPT14_31_BYTES] = {13, 133, 0, 20, 0, 48, 239, 0};

u8* g_AreaScripts14[AREA052_SCRIPTS14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33};

u8 g_AreaCameraScript0[AREA052_CAMERA_SCRIPT0_BYTES] = {30, 162, 239, 0};

u8 g_AreaCameraScript1[AREA052_CAMERA_SCRIPT1_BYTES] = {232, 2, 13, 131, 0, 17, 5, 46, 239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA052_CAMERA_SCRIPT_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1};

PanelPiece g_AreaDefTarget0[AREA052_DEF_TARGET_QUAD_COUNT] = {
    {3,
     {{-128, -128, -256}, {128, -128, -256}, {-128, 128, -256}, {128, 128, -256}},
     {0, 0, -ONE},
     {0x9726, 0x9700, 0x7026, 0x7000}},
    {3,
     {{-128, -128, -256}, {-128, -128, 0}, {128, -128, -256}, {128, -128, 0}},
     {0, -ONE, 0},
     {0x9826, 0xBF26, 0x9800, 0xBF00}},
    {3,
     {{128, 128, -256}, {128, 128, 0}, {-128, 128, -256}, {-128, 128, 0}},
     {0, ONE, 0},
     {0x9826, 0xBF26, 0x9800, 0xBF00}},
    {3,
     {{128, 128, -256}, {128, -128, -256}, {128, 128, 0}, {128, -128, 0}},
     {ONE, 0, 0},
     {0x9828, 0x984E, 0xBF28, 0xBF4E}},
    {3,
     {{-128, 128, -256}, {-128, 128, 0}, {-128, -128, -256}, {-128, -128, 0}},
     {-ONE, 0, 0},
     {0x984E, 0xBF4E, 0x9828, 0xBF28}},
    {3,
     {{128, 128, 0}, {128, -128, 0}, {-128, 128, 0}, {-128, -128, 0}},
     {0, 0, ONE},
     {0x7026, 0x9726, 0x7000, 0x9700}},
};

PanelPiece g_AreaDefTarget1[AREA052_DEF_TARGET_QUAD_COUNT] = {
    {3,
     {{-256, -128, -256}, {256, -128, -256}, {-256, 128, -256}, {256, 128, -256}},
     {0, 0, -ONE},
     {0x9758, 0x97A6, 0x7058, 0x70A6}},
    {3,
     {{-256, -128, -256}, {-256, -128, 0}, {256, -128, -256}, {256, -128, 0}},
     {0, -ONE, 0},
     {0x9858, 0xBF58, 0x98A6, 0xBFA6}},
    {3,
     {{256, 128, -256}, {256, 128, 0}, {-256, 128, -256}, {-256, 128, 0}},
     {0, ONE, 0},
     {0x98A6, 0xBFA6, 0x9858, 0xBF58}},
    {3,
     {{256, 128, -256}, {256, -128, -256}, {256, 128, 0}, {256, -128, 0}},
     {ONE, 0, 0},
     {0x98A8, 0x98CF, 0xBFA8, 0xBFCF}},
    {3,
     {{-256, 128, -256}, {-256, 128, 0}, {-256, -128, -256}, {-256, -128, 0}},
     {-ONE, 0, 0},
     {0x98CF, 0xBFCF, 0x98A7, 0xBFA7}},
    {3,
     {{256, 128, 0}, {256, -128, 0}, {-256, 128, 0}, {-256, -128, 0}},
     {0, 0, ONE},
     {0x70A6, 0x97A6, 0x7058, 0x9758}},
};

AreaDefRow g_AreaDefRows[AREA052_DEF_ROW_COUNT] = {
    {{6, 255, 1, 136}, g_AreaDefTarget0},
    {{6, 1, 1, 128},   g_AreaDefTarget1}
};

PORT(const)
Callback g_AreaAreaScripts[AREA052_AREA_SCRIPT_COUNT] = {
    Area_BlockCellsUnderActor, Area_BlockShiftZ,         Area_BlockWrapConveyor,
    Area_StepPartyToBridge,    Area_StepBridge102,       Area_ClearSceneFlag37,
    Area_DumpSpawnBurstSmall,  Area_DumpSpawnBurstLarge, Area_BlockShiftXBack};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[10],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       4,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

static u8 s_AreaDumpUnusedSetupBytes[AREA052_UNUSED_SETUP_BYTES] ALIGNED(4) = {
    0x00, 0x00, 0x83, 0x00, 0x03, 0x03, 0x01, 0x89, 0x00, 0x12, 0x04, 0x02, 0x00, 0x88, 0xFF, 0xFF, 0x03, 0x00,
    0x00, 0x83, 0x00, 0x03, 0x03, 0x00, 0x8B, 0x01, 0x0A, 0x04, 0x02, 0x00, 0x88, 0xFF, 0xFF, 0x03, 0x00, 0x00,
};

/* D_801F510C */
AreaCellRect g_AreaDumpHazardRects[AREA052_HAZARD_RECT_COUNT] ALIGNED(4) = {
    {17,  12, 2,  19},
    {102, 17, 33, 2 },
};

/* D_801F5114 */
AreaFlagTrigger g_AreaDumpSwitchTriggers[AREA052_SWITCH_TRIGGER_COUNT] ALIGNED(4) = {
    {19,  21, 1, 36, 0 },
    {9,   32, 1, 36, 0 },
    {132, 16, 7, 38, 20},
    {132, 19, 7, 37, 40},
};
