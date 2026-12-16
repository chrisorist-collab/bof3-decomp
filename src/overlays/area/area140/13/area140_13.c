/* area140: one source file; the bytes show no boundary inside this image. */
#include "area140_13.h"

#define AREA140_EXITS_BYTES         156
#define AREA140_UNK_2_C_BYTES       24
#define AREA140_SETUP_STREAM_BYTES  116
#define AREA140_SCRIPT_0_BYTES      8
#define AREA140_SCRIPT_1_BYTES      28
#define AREA140_SCRIPTS_COUNT       2
#define AREA140_SCRIPT_14_0_BYTES   4
#define AREA140_SCRIPT_14_1_BYTES   12
#define AREA140_SCRIPT_14_2_BYTES   12
#define AREA140_SCRIPT_14_3_BYTES   12
#define AREA140_SCRIPTS_14_COUNT    4
#define AREA140_SETUP_CHAIN_0_BYTES 28
#define AREA140_SETUP_CHAIN_1_BYTES 16
#define AREA140_SETUP_LISTS_COUNT   2
#define AREA140_AREA_SCRIPTS_COUNT  2
#define AREA140_STEPS_COUNT         1

static u8 Area_BlockRoomCellHook(s32 x, s32 y);

static void Area_BlockRoomDrawGate(void);
static void Area_BlockRoomDrawLift(s32 facing, s32 height);
static s32  Area_BlockRoomMemberNear(s32 x, s32 y);
/* func_801F4058 */
static bool Area_BlockRoomIsCellBlocked(s16 x, s16 y);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C34 */
MATCH static void Area_BlockRoomGateUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlockRoomGateStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C78 */
MATCH static void Area_BlockRoomGateStart(void) {
    Actor* work;
    s16    screen_y;

    COORD_INT(SELF(Actor)->pos.z) = -1472;
    SELF(Actor)->screen_y         = 0;
    SELF(Actor)->header.step++;
    if (!SYS_TestFlag(g_SaveData.scene_event_flags, 84)) {
        SELF(Actor)->header.step = 5;
    } else {
        work = SELF(Actor);
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(work->pos.x) + 1) | COORD_HALF)) > COORD_HALF) {
            goto call;
        }
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(work->pos.y))) > TO_COORD(1) &&
            abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(work->pos.y) + 1)) > TO_COORD(1)) {
            goto call;
        }
        screen_y          = -256;
        work->screen_y    = screen_y;
        work->header.step = 3;
    }
call:
    Area_BlockRoomDrawGate();
}

/* func_801F2D80 */
MATCH static void Area_BlockRoomGateWaitNear(void) {
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            }
            SELF(Actor)->header.step++;
        }
    }
    Area_BlockRoomDrawGate();
}

/* func_801F2E64 */
MATCH static void Area_BlockRoomGateOpen(void) {
    Actor* work;

    work           = SELF(Actor);
    work->screen_y = work->screen_y - 0x20;
    if (work->screen_y < -0xFF) {
        work->header.step++;
    }
    Area_BlockRoomDrawGate();
}

/* func_801F2EC0 */
MATCH static void Area_BlockRoomGateWaitAway(void) {
    Actor* work;

    work = SELF(Actor);
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(work->pos.x) + 1) | COORD_HALF)) > TO_COORD(2)) {
        goto advance;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y))) <= TO_COORD(2)) {
        goto call;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y) + 1)) <= TO_COORD(2)) {
        goto call;
    }
advance:
    work->header.step++;
call:
    Area_BlockRoomDrawGate();
}

/* func_801F2F7C */
MATCH static void Area_BlockRoomGateClose(void) {
    Actor* work;

    work = SELF(Actor);
    work->screen_y += 0x20;
    if (work->screen_y >= 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step = 1;
    }
    Area_BlockRoomDrawGate();
}

/* func_801F2FEC */
MATCH static void Area_BlockRoomGateWaitFlag(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 84) != 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        }
        SELF(Actor)->header.step = 2;
    }
    Area_BlockRoomDrawGate();
}

/* func_801F3050 */
MATCH static void Area_BlockRoomDrawGate(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       y;
    s32       x;
    s32       y1;
    s32       x1;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
        ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) + 0x40;
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy =
        ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7) + ((u16)SELF(Actor)->screen_y + 0x40);
    g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy =
        ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + (s16)(SELF(Actor)->screen_y - 0x40);
    x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
    y                         = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
    g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 + 0x40;
    g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 + 0x180;
    x1                        = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
    y1                        = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
    g_ScratchPadVectors[1].vz = -Area_HeightSample(x1, y1) / 2 + 0x40;
    g_ScratchPadVectors[3].vz = -Area_HeightSample(x1, y1) / 2 + 0x180;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad((0x178 << 16) | 0x119, prim, 1);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F32DC */
MATCH static void Area_BlockRoomLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlockRoomLiftStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3320 */
MATCH static void Area_BlockRoomLiftStart(void) {
    s32 i;

    i                             = COORD_INT(SELF(Actor)->pos.x);
    COORD_INT(SELF(Actor)->pos.x) = g_AreaBlockRoomLiftTriggers[i].x;
    COORD_INT(SELF(Actor)->pos.y) = g_AreaBlockRoomLiftTriggers[i].y;
    SELF(Actor)->direction        = g_AreaBlockRoomLiftTriggers[i].facing;
    SELF(Actor)->param.value      = g_AreaBlockRoomLiftTriggers[i].step;
    if (SELF(Actor)->direction == FACING_UP_LEFT) {
        COORD_INT(SELF(Actor)->pos.z) = 0;
        SELF(Actor)->header.step++;
    } else {
        COORD_INT(SELF(Actor)->pos.z) = 128;
        SELF(Actor)->header.step      = 4;
    }
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}

/* func_801F33FC */
MATCH static void Area_BlockRoomLiftWaitFlag(void) {
    u8 direction;

    direction = SELF(Actor)->direction;
    if (direction != SYS_TestFlag(g_SaveData.scene_event_flags, (s32)SELF(Actor)->param.scene_event_flag) &&
        (s8)Area_BlockRoomMemberNear(SELF(Actor)->pos.x.fixed | COORD_HALF, SELF(Actor)->pos.y.fixed | COORD_HALF) <
            0) {
        Area_CellSetPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                            (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step += 1;
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
        }
        Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
    }
}

/* func_801F34F4 */
MATCH static void Area_BlockRoomLiftRaise(void) {
    s16 height;

    height                        = (u16)COORD_INT(SELF(Actor)->pos.z) + 0x10;
    COORD_INT(SELF(Actor)->pos.z) = height;
    if (height >= 128) {
        Area_CellSetPalette((s32)COORD_INT(SELF(Actor)->pos.x), (s32)COORD_INT(SELF(Actor)->pos.y));
        Area_CellClearPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                              (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step += 1;
    }
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}

/* func_801F35B0 */
MATCH static void Area_BlockRoomLiftTileOverlay(void) {
    s32 column;
    s32 row;
    s32 id;
    s32 i;
    s32 offset;
    s32 row_adjustment;
    s32 prim;
    s32 row_id;
    s32 y;
    u8* entry;

    i = 0;
    do {
        column = COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction;
        if (SELF(Actor)->direction == 0) {
            column += i;
        }
        row_adjustment = 1;
        y              = COORD_INT(SELF(Actor)->pos.y);
        offset         = i * SELF(Actor)->direction;
        row            = y + (SELF(Actor)->direction != 0 ? offset : offset + row_adjustment);
        entry          = (u8*)&AREA_MAP_TILES[AREA_MAP_GRID_ROW(row)[column]];
        id             = Area_CellGetId(column, row);
        if (SELF(Actor)->direction != 0) {
            prim = g_AreaCellPrims[id][1].pad1;
            if (prim == 0) {
                prim                        = Area_CellAllocPrimSlot();
                g_AreaCellPrims[id][1].pad1 = prim;
                row_id                      = prim & HALF_MASK;
                Area_ApplyTileToQuad(*(u32*)(entry + 4), &g_AreaCellPrims[row_id][0], 2);
            }
        } else {
            prim = g_AreaCellPrims[id][1].pad2;
            if (prim == 0) {
                prim                        = Area_CellAllocPrimSlot();
                g_AreaCellPrims[id][1].pad2 = prim;
                row_id                      = prim & HALF_MASK;
                Area_ApplyTileToQuad(*(u32*)(entry + 4), &g_AreaCellPrims[row_id][0], 2);
            }
        }
        i++;
    } while (i < 2);
    g_AreaCameraRefreshCount = 2;
    SELF(Actor)->header.step++;
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}

/* func_801F37C4 */
MATCH static void Area_BlockRoomLiftWaitFlagBack(void) {
    u8 direction;

    direction = SELF(Actor)->direction;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, (s32)SELF(Actor)->param.scene_event_flag) == 0) {
        if ((direction ^ 0x1) != 0) {
            goto replay; /* FAKE: both flag branches enter the same block; an if/else duplicate changes the frame */
        }
    } else if (direction != FACING_UP_LEFT) {
    replay:
        Area_CellSetPalette((s32)COORD_INT(SELF(Actor)->pos.x), (s32)COORD_INT(SELF(Actor)->pos.y));
        Area_CellSetPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                            (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step += 1;
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
        }
        Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
    }
}

/* func_801F38C4 */
MATCH static void Area_BlockRoomLiftLower(void) {
    s16 z;

    z                             = (u16)COORD_INT(SELF(Actor)->pos.z) - 0x10;
    COORD_INT(SELF(Actor)->pos.z) = z;
    if ((z << 16) <= 0) {
        Area_CellClearPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                              (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step = 1;
    }
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}

/* Lays the six textured quads of the actor's facing over the neighbouring cells. */
/* func_801F3950 */
MATCH static void Area_BlockRoomDrawLift(s32 facing, s32 height) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       cell_x;
    s32       cell_y;
    s32       quad;
    s32       corner;

    for (quad = 0; quad < 6; quad++) {
        cell_x = TO_COORD(COORD_INT(SELF(Actor)->pos.x) + g_AreaBlockRoomLiftQuads[facing][quad][0]);
        cell_y = TO_COORD(COORD_INT(SELF(Actor)->pos.y) + g_AreaBlockRoomLiftQuads[facing][quad][1]);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
        Area_CellAddPrim(cell_x, cell_y, 1, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        for (corner = 0; corner < 4; corner++) {
            g_ScratchPadVectors[corner].vx =
                (((COORD_INT(SELF(Actor)->pos.x) + g_AreaBlockRoomLiftQuads[facing][quad][0]) - 0x80 +
                  g_AreaBlockRoomLiftCornerOffsets[g_AreaBlockRoomLiftQuads[facing][quad][2]][corner][0]) *
                 128) -
                0x40;
            g_ScratchPadVectors[corner].vy =
                (((COORD_INT(SELF(Actor)->pos.y) + g_AreaBlockRoomLiftQuads[facing][quad][1]) - 0x80 +
                  g_AreaBlockRoomLiftCornerOffsets[g_AreaBlockRoomLiftQuads[facing][quad][2]][corner][1]) *
                 128) -
                0x40;
            g_ScratchPadVectors[corner].vz =
                g_AreaBlockRoomLiftHeights[facing] +
                g_AreaBlockRoomLiftCornerOffsets[g_AreaBlockRoomLiftQuads[facing][quad][2]][corner][2] * 128 - height;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad((0x12 << 24) +
                                 (g_AreaBlockRoomLiftTileFlags[g_AreaBlockRoomLiftQuads[facing][quad][2]] << 16) +
                                 g_AreaBlockRoomLiftQuads[facing][quad][3],
                             prim, 1);
        Area_CellAddPrim(cell_x, cell_y, 1, sizeof(POLY_FT4));
    }
}

/* Returns the first party member whose offset position lies within its reach of (x, y), or -1. */
/* func_801F3C44 */
MATCH static s32 Area_BlockRoomMemberNear(s32 x, s32 y) {
    s32 i;
    s32 sx;
    s32 sy;
    s32 px;
    s32 py;
    s32 reach;

    for (i = 0; i < g_PartySize; i++) {
        if (g_Game.members[i].header.flags != 0) {
            sx    = g_Game.members[i].vars[0] * g_Game.members[i].arg.count;
            sy    = g_Game.members[i].vars[1] * g_Game.members[i].arg.count;
            px    = g_Game.members[i].pos.x.fixed + sx;
            py    = g_Game.members[i].pos.y.fixed + sy;
            reach = (g_Game.members[i].speed + 3) << 15;
            if (abs(px - x) < reach && abs(py - y) < reach) {
                return (s8)i;
            }
        }
    }
    return -1;
}

/* func_801F3D4C */
MATCH static void Area_BlockRoomAnswerControl(void) {
    s32 message;

    if (g_UIMessageChoice == 0) {
        message = 4;
    } else {
        if (g_UIMessageChoice == 1) {
            Scene_StartEvent(0x29, 0);
        }
        message = 0xFFFF;
    }
    g_UIMessageState.request = message;
}

/* func_801F3DAC */
MATCH static void Area_BlockRoomUnlockGateByMember(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO || g_Game.members[0].chr.character_id == CHAR_ID_PECO ||
        g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 84);
        Area_CellSetPalette(2, 7);
        SELF(Actor)->header.flags = 0;
    }
}

/* func_801F3E30 */
MATCH static void Area_BlockRoomControlCrane(void) {
    u8  shift_x;
    u8  shift_y;
    u16 x;
    u16 y;
    s32 index;

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x66) != 0) {
        SELF(Actor)->direction = g_Game.members[0].facing;
        shift_x                = g_FacingCellSteps[SELF(Actor)->direction].x;
        shift_y                = g_FacingCellSteps[SELF(Actor)->direction].y;
        x                      = COORD_INT(SELF(Actor)->pos.x) + (s8)shift_x;
        y                      = COORD_INT(SELF(Actor)->pos.y) + (s8)shift_y;
        if (g_Game.members[0].arg.count != 0 && g_Game.members[0].u.field.mode.unsigned_value == 1) {
            if ((Area_BlockRoomIsCellBlocked(x, y) & BYTE_MASK) == 0) {
                if (((u16)(x - 0x44) < 0xD) && ((u16)(y - 6) < 0xB)) {
                    g_ScriptState->steps = 2;
                    Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
                }
            }
        } else {
            Script_DispatchSelector(SELF(Actor)->direction);
        }
        index = (SELF(Actor)->direction & 0x7) >> 1;
        if ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_ACTION]) != 0) {
            g_ScriptState->flags |= 0x40;
            SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
            Script_Select(g_AreaBlockRoomMoveScripts[index].script_id);
            SELF(Actor)->mirror = g_AreaBlockRoomMoveScripts[index].mirror;
            Area_BlockRoomCellHook(x, y);
        } else {
            g_ScriptState->cursor += 4;
        }
    } else {
        g_ScriptState->cursor += 4;
    }
}

/* func_801F4058 */
MATCH static bool Area_BlockRoomIsCellBlocked(s16 x, s16 y) {
    if ((Actor_IsAheadBlocked(g_CurrentActor) != 0) && ((Area_CellGetCode(x, y) & BYTE_MASK) != 0x89)) {
        return 1;
    }
    return 0;
}

/* func_801F40C0 */
MATCH void Area_BlockRoomRunSceneEvent(void) {
    s32  active;
    u16  flags;
    u16* held;
    u16  input;
    u16  low_buttons;
    u8   button_index;

    switch (g_SaveData.scene_event.step) {
        case 0:
            active = 1;
            Game_ClearScriptActive();
            Scene_SetupParty(0);
            flags                        = g_GameFlags;
            g_Game.members[0].scale_flag = active;
            g_GameFlags                  = flags | 0x1270;
            SYS_SetFlag(g_SaveData.scene_event_flags, 102);
            g_SaveData.scene_event.step = active;
            break;
        case 1:
            if (g_AreaCameraOffsetZ != 1664) {
                g_AreaCameraOffsetZ += 64;
            } else {
                g_SaveData.scene_event.step = 2;
            }
            g_AreaCameraRefreshCount = 2;
            break;
        case 2:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                held                         = &g_PadStates[0].held;
                input                        = *held;
                low_buttons                  = input & (~INPUT_DIRECTIONAL & HALF_MASK);
                g_ScratchPad.cells.halves[0] = input;
                button_index                 = input >> 12;
                *held                        = low_buttons;
                low_buttons |= g_AreaBlockRoomPadRemap[button_index] << 12;
                *held = low_buttons;
            }
            break;
        case 5:
            g_ScriptVars[3]             = 1;
            g_SaveData.scene_event.step = 6;
            break;
        case 6:
            if (g_AreaCameraOffsetZ != 0) {
                g_AreaCameraOffsetZ -= 64;
            } else {
                g_SaveData.scene_event.step = 7;
            }
            Game_SetScriptActive();
            g_AreaCameraRefreshCount = 2;
            break;
        case 7:
            Game_ClearScriptActive();
            flags                        = g_GameFlags;
            g_Game.members[0].scale_flag = 0;
            g_GameFlags                  = flags & 0xED8F;
            SYS_ClearFlag(g_SaveData.scene_event_flags, 102);
            Area_EncounterRollThreshold(0);
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            break;
        case 10:
            MESSAGE_START_WAIT(MSG_AREA140_BLOCK_WARNING);
            g_SaveData.scene_event.step = 11;
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}

/* func_801F42F4 */
MATCH s32 Area_BlockRoomStepHook(s32 entry_x, s32 entry_y) {
    if (g_GameArea.cell_type == 0 && SYS_TestFlag(g_SaveData.scene_event_flags, 102)) {
        if (entry_x != TO_COORD(85) + COORD_HALF) {
            return 0;
        }
        if (FIX_INT(entry_y) >= 10 && FIX_INT(entry_y) <= 11) {
            Game_SetScriptActive();
            g_SaveData.scene_event.step = 5;
        }
    }
    return 0;
}

/* The party at (x, y) facing the leader's way stands on a trigger: sets its flag and recolours the cell, or starts
 * the scene event while a party member stands ahead on the trigger's cell. Returns 1 when the trigger fired. */
/* func_801F4380 */
MATCH static u8 Area_BlockRoomCellHook(s32 x, s32 y) {
    s32 i;
    s32 j;
    u8  actor_slot;
    s32 ahead_x;
    s32 ahead_y;

    for (i = 0; i < AREA140_TRIGGER_COUNT; i++) {
        if ((u8)x == g_AreaBlockRoomTriggers[i].x && (u8)y == g_AreaBlockRoomTriggers[i].y &&
            (g_AreaBlockRoomTriggers[i].facing & 0xF) == g_Game.members[0].facing) {
            break;
        }
    }
    if (i == AREA140_TRIGGER_COUNT) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, g_AreaBlockRoomTriggers[i].flag) != 0) {
        return 0;
    }
    if (g_AreaBlockRoomTriggers[i].type != 0) {
        for (j = 0; j < g_PartySize; j++) {
            ahead_x = g_Game.members[j].pos.x.fixed + g_Game.members[j].vars[0] * g_Game.members[j].arg.count;
            ahead_y = g_Game.members[j].pos.y.fixed + g_Game.members[j].vars[1] * g_Game.members[j].arg.count;
            if ((u16)(FIX_INT(ahead_y) - g_AreaBlockRoomSpawnCoords[g_AreaBlockRoomTriggers[i].type].y) < 2 &&
                (u16)(FIX_INT(ahead_x) - g_AreaBlockRoomSpawnCoords[g_AreaBlockRoomTriggers[i].type].x) < 2) {
                Game_SetScriptActive();
                g_SaveData.scene_event.mode = 0x29;
                g_SaveData.scene_event.step = 0xA;
                return 0;
            }
        }
    }
    SYS_SetFlag(g_SaveData.scene_event_flags, g_AreaBlockRoomTriggers[i].flag);
    Area_CellSetPalette(g_AreaBlockRoomTriggers[i].x, g_AreaBlockRoomTriggers[i].y);
    if (g_AreaBlockRoomTriggers[i].spawn != 0) {
        actor_slot = Actor_FindFreeSpawned();
        if (actor_slot != GAME_NONE) {
            g_SpawnedActors[actor_slot].type         = 0x71;
            g_SpawnedActors[actor_slot].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[actor_slot].pos.x.fixed  = TO_COORD(g_AreaBlockRoomTriggers[i].x);
            g_SpawnedActors[actor_slot].pos.y.fixed  = TO_COORD(g_AreaBlockRoomTriggers[i].y);
            g_SpawnedActors[actor_slot].link         = g_AreaBlockRoomTriggers[i].flag;
        }
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    return 1;
}

/* func_801F4674 */
MATCH void Area_BlockRoomEndCraneMode(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.step = 5;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F46A0 */
MATCH static void Area_BlockRoomCountdownUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlockRoomCountdownModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F46E4 */
MATCH static void Area_BlockRoomCountdownStart(void) {
    SELF(Actor)->timer       = 210;
    SELF(Actor)->header.mode = 1;
}

/* func_801F4708 */
MATCH static void Area_BlockRoomCountdownTick(void) {
    Actor* work;

    work = SELF(Actor);
    work->timer--;
    if (work->timer == 0) {
        SELF(Actor)->header.mode = 2;
    }
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F476C */
MATCH static void Area_BlockRoomCountdownEnd(void) {
    Actor* work;

    work = SELF(Actor);
    SYS_ClearFlag(g_SaveData.scene_event_flags, work->param.value);
    work = SELF(Actor);
    Area_CellSetPalette(COORD_INT(work->pos.x), COORD_INT(work->pos.y));
    Actor_Clear();
}

/* D_801F47C4 */
PORT(const)
Callback g_AreaBlockRoomGateStepHandlers[AREA140_BLOCK_ROOM_GATE_STEP_HANDLERS_COUNT] = {
    Area_BlockRoomGateStart,    Area_BlockRoomGateWaitNear, Area_BlockRoomGateOpen,
    Area_BlockRoomGateWaitAway, Area_BlockRoomGateClose,    Area_BlockRoomGateWaitFlag};

/* D_801F47DC */
PORT(const)
Callback g_AreaBlockRoomLiftStepHandlers[AREA140_BLOCK_ROOM_LIFT_STEP_HANDLERS_COUNT] = {
    Area_BlockRoomLiftStart,       Area_BlockRoomLiftWaitFlag,     Area_BlockRoomLiftRaise,
    Area_BlockRoomLiftTileOverlay, Area_BlockRoomLiftWaitFlagBack, Area_BlockRoomLiftLower};

/* D_801F47F4 */
SceneTrigger g_AreaBlockRoomLiftTriggers[AREA140_BLOCK_ROOM_LIFT_TRIGGERS_COUNT] = {
    {72, 29, 1, 95},
    {78, 29, 1, 94},
    {88, 10, 0, 98}
};

/* D_801F4800 */
s8 g_AreaBlockRoomLiftCornerOffsets[AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_ROWS]
                                   [AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_BYTES]
                                   [AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_DIM2] = {
                                       {{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {1, 1, 0}},
                                       {{1, 1, 0}, {1, 0, 0}, {1, 1, 1}, {1, 0, 1}},
                                       {{0, 1, 0}, {1, 1, 0}, {0, 1, 1}, {1, 1, 1}}
};

/* D_801F4824 */
u8 g_AreaBlockRoomLiftQuads
    [AREA140_BLOCK_ROOM_LIFT_QUADS_ROWS][AREA140_BLOCK_ROOM_LIFT_QUADS_BYTES][AREA140_BLOCK_ROOM_LIFT_QUADS_DIM2] = {
        {{0, 0, 0, 8}, {1, 0, 0, 9}, {0, 1, 0, 24}, {0, 1, 2, 40}, {1, 1, 0, 25}, {1, 1, 2, 41}},
        {{0, 0, 0, 6}, {1, 0, 0, 7}, {1, 0, 1, 39}, {0, 1, 0, 22}, {1, 1, 0, 23}, {1, 1, 1, 38}}
};

/* D_801F4854 */
u16 g_AreaBlockRoomLiftHeights[AREA140_BLOCK_ROOM_LIFT_HEIGHTS_COUNT] = {256, 128};

/* D_801F4858 */
u8 g_AreaBlockRoomLiftTileFlags[AREA140_BLOCK_ROOM_LIFT_TILE_FLAGS_BYTES] = {128, 96, 112, 0};

u8 g_AreaExits[AREA140_EXITS_BYTES] = {
    13,  70, 139, 0,  0,   89, 128, 11, 1,   2,  3,   0,  93,  39, 139, 0,  128, 63, 0,   65, 0,   2,  5,   0,  39,  6,
    140, 0,  0,   64, 128, 5,  1,   2,  3,   0,  63,  5,  140, 0,  0,   38, 128, 6,  1,   2,  23,  0,  67,  35, 140, 0,
    0,   49, 128, 74, 1,   2,  23,  0,  50,  74, 140, 0,  0,   68, 128, 35, 1,   2,  3,   0,  82,  21, 140, 0,  0,   67,
    128, 63, 1,   2,  23,  0,  68,  63, 140, 0,  0,   83, 128, 21, 1,   2,  3,   0,  92,  18, 140, 0,  0,   77, 128, 59,
    1,   2,  23,  0,  78,  59, 140, 0,  0,   93, 128, 18, 1,   2,  3,   0,  91,  71, 140, 0,  0,   3,  128, 70, 1,   2,
    3,   0,  2,   70, 140, 0,  0,   90, 128, 71, 1,   2,  7,   0,  2,   4,  151, 0,  0,   23, 0,   21, 1,   2,  4,   0};

u8 g_AreaUnk2C[AREA140_UNK_2_C_BYTES] = {81, 11,  135, 1, 0, 192, 2,   0, 2, 4,   135, 2,
                                         7,  128, 0,   0, 2, 7,   135, 1, 1, 128, 2,   0};

u8 g_AreaSetupStream[AREA140_SETUP_STREAM_BYTES] = {
    240, 8,   0,   241, 12,  84, 0,  0,   24, 0,  3,   3,  0,   2,  0,   7,   4,  2,   0,  9, 255, 255, 0,  254,
    5,   2,   98,  0,   1,   1,  0,  74,  0,  9,  4,   3,  0,   2,  0,   2,   1,  224, 24, 0, 2,   0,   4,  40,
    224, 24,  0,   0,   0,   0,  66, 224, 24, 0,  1,   0,  0,   66, 241, 12,  98, 224, 24, 0, 2,   0,   0,  66,
    254, 254, 144, 0,   75,  0,  0,  96,  0,  34, 123, 22, 2,   0,  0,   144, 0,  75,  0,  0, 75,  0,   24, 124,
    77,  1,   0,   0,   144, 0,  75, 0,   5,  91, 5,   3,  156, 32, 0,   0,   0,  255, 0,  0};

u8 g_AreaScript0[AREA140_SCRIPT_0_BYTES] = {244, 11, 128, 0, 202, 0, 255, 0};

u8 g_AreaScript1[AREA140_SCRIPT_1_BYTES] = {172, 0,  10, 0,  222, 1,   241, 253, 240, 228, 4, 1,  6,   64,
                                            1,   64, 0,  10, 1,   136, 13,  74,  0,   9,   0, 56, 135, 11};

u8* g_AreaScripts[AREA140_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaScript14_0[AREA140_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA140_SCRIPT_14_1_BYTES] = {172, 10, 130, 13, 82, 0, 11, 0, 40, 131, 133, 239};

u8 g_AreaScript14_2[AREA140_SCRIPT_14_2_BYTES] = {130, 13, 86, 0, 10, 128, 40, 173, 0, 131, 239, 0};

u8 g_AreaScript14_3[AREA140_SCRIPT_14_3_BYTES] = {130, 13, 86, 0, 10, 128, 40, 173, 0, 131, 239, 0};

u8* g_AreaScripts14[AREA140_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3};

u8 g_AreaSetupChain0[AREA140_SETUP_CHAIN_0_BYTES] = {240, 11,  2,   208, 0, 0, 5,   253, 241, 12, 102, 208, 0,   0,
                                                     3,   253, 208, 0,   0, 6, 208, 8,   128, 18, 254, 254, 255, 0};

u8 g_AreaSetupChain1[AREA140_SETUP_CHAIN_1_BYTES] = {241, 12, 84, 208, 0, 0, 8, 253, 208, 0, 0, 9, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA140_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1};

PORT(const)
Callback g_AreaAreaScripts[AREA140_AREA_SCRIPTS_COUNT] = {Area_BlockRoomUnlockGateByMember, Area_BlockRoomControlCrane};

PORT(const) Callback g_AreaSteps[AREA140_STEPS_COUNT] = {Area_BlockRoomAnswerControl};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       12,
                       2,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F4A6C */
ScriptSelectorSpec g_AreaBlockRoomMoveScripts[AREA140_BLOCK_ROOM_MOVE_SCRIPTS_COUNT] ALIGNED(4) = {
    {8, 0},
    {7, 0},
    {7, 1},
    {8, 1},
};
/* D_801F4A74 */
u8             g_AreaBlockRoomPadRemap[AREA140_BLOCK_ROOM_PAD_REMAP_BYTES] ALIGNED(4) = {0, 3, 6, 3, 12, 0, 6, 0,
                                                                                         9, 9, 0, 0, 12, 0, 0, 0};
/* g_AreaBlockRoomTriggers */
/* D_801F4A84 */
Area140Trigger g_AreaBlockRoomTriggers[AREA140_TRIGGER_COUNT] ALIGNED(4)              = {
    {83, 31, 7, 94,  1, 1},
    {74, 34, 7, 95,  1, 2},
    {80, 26, 7, 96,  0, 0},
    {92, 16, 7, 97,  0, 0},
    {85, 7,  7, 98,  0, 3},
    {72, 13, 7, 99,  0, 0},
    {70, 10, 7, 100, 0, 0},
    {70, 8,  7, 101, 0, 0},
};
/* g_AreaBlockRoomSpawnCoords */
/* D_801F4AB4 */
Vec2U16 g_AreaBlockRoomSpawnCoords[AREA140_BLOCK_ROOM_SPAWN_COORDS_COUNT] = {
    {0,  0 },
    {78, 29},
    {72, 29},
    {88, 10},
};

/* D_801F4AC4 */
PORT(const)
Callback g_AreaBlockRoomCountdownModeHandlers[AREA140_BLOCK_ROOM_COUNTDOWN_MODE_HANDLERS_COUNT] = {
    Area_BlockRoomCountdownStart, Area_BlockRoomCountdownTick, Area_BlockRoomCountdownEnd};
