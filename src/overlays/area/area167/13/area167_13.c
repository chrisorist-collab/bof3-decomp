#include "area167_13.h"

/* area167: the overlay's own code, ahead of the first recurring or proven edge. */

/* func_801F2C88 */
MATCH static void Area_MyriaWorkersLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaWorkersLiftStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2CCC */
MATCH void Area_MyriaWorkersLiftStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    s32    height;

    work                          = SELF(Actor);
    entry                         = COORD_INT(work->pos.x);
    pair                          = entry * 2;
    work->direction               = COORD_INT(work->pos.y) == 0;
    cell                          = SELF(Actor);
    COORD_INT(cell->pos.x)        = AREA167_ENTRY_TABLE(u8, 0x18, pair);
    COORD_INT(cell->pos.y)        = AREA167_ENTRY_TABLE(u8, 0x19, pair);
    height                        = Area_HeightSample(cell->pos.x.fixed, cell->pos.y.fixed);
    COORD_INT(SELF(Actor)->pos.z) = -height / 2 - AREA167_ENTRY_TABLE(u16, 0x00, pair);
    SELF(Actor)->gravity          = AREA167_ENTRY_TABLE(s32, 0x08, entry * 4);
    SELF(Actor)->screen_y         = 0;
    SELF(Actor)->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(0x80, 1)
    Area_Update();
}

/* The party-triggered screen slide shared by the area overlays. */

/* func_801F2EA0 */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* The screen slide and area update shared by the area overlays. */

#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* Draws the area167 floor quad twice, once per sprite row: the four corner vectors the GTE
 * projects, the row's screen scale, and the cell primitive before and after each quad. */
/* func_801F31BC */
#include "overlays/area/shared/Area_UpdateTerrainPair.inc.c"

/* func_801F31BC */
MATCH void Area_Update(void) {
    AREA_UPDATE_TERRAIN_PAIR(g_AreaMyriaWorkersTerrainScales, (void)0);
}

/* area167: code that recurs in other area overlays. */

#define AREA167_MYRIA_WORKERS_TERRAIN_SCALES_BYTES 4
#define AREA167_EXITS_BYTES                        120
#define AREA167_UNK_2_C_BYTES                      48
#define AREA167_SETUP_STREAM_BYTES                 312
#define AREA167_SCRIPT_0_BYTES                     4
#define AREA167_SCRIPT_1_BYTES                     20
#define AREA167_SCRIPT_2_BYTES                     24
#define AREA167_SCRIPT_3_BYTES                     52
#define AREA167_SCRIPT_4_BYTES                     16
#define AREA167_SCRIPT_5_BYTES                     16
#define AREA167_SCRIPT_6_BYTES                     52
#define AREA167_SCRIPT_7_BYTES                     16
#define AREA167_SCRIPT_8_BYTES                     16
#define AREA167_SCRIPT_9_BYTES                     32
#define AREA167_SCRIPT_10_BYTES                    56
#define AREA167_SCRIPTS_COUNT                      11
#define AREA167_SCRIPT_14_0_BYTES                  8
#define AREA167_SCRIPT_14_1_BYTES                  8
#define AREA167_SCRIPT_14_2_BYTES                  4
#define AREA167_SCRIPT_14_3_BYTES                  4
#define AREA167_SCRIPT_14_4_BYTES                  4
#define AREA167_SCRIPT_14_5_BYTES                  4
#define AREA167_SCRIPT_14_6_BYTES                  4
#define AREA167_SCRIPT_14_7_BYTES                  4
#define AREA167_SCRIPT_14_8_BYTES                  4
#define AREA167_SCRIPT_14_9_BYTES                  4
#define AREA167_SCRIPT_14_10_BYTES                 8
#define AREA167_SCRIPT_14_11_BYTES                 16
#define AREA167_SCRIPT_14_12_BYTES                 12
#define AREA167_SCRIPT_14_13_BYTES                 12
#define AREA167_SCRIPT_14_14_BYTES                 24
#define AREA167_SCRIPT_14_15_BYTES                 20
#define AREA167_SCRIPT_14_16_BYTES                 20
#define AREA167_SCRIPT_14_17_BYTES                 16
#define AREA167_SCRIPT_14_18_BYTES                 12
#define AREA167_SCRIPT_14_19_BYTES                 12
#define AREA167_SCRIPT_14_20_BYTES                 24
#define AREA167_SCRIPT_14_21_BYTES                 20
#define AREA167_SCRIPT_14_22_BYTES                 20
#define AREA167_SCRIPT_14_23_BYTES                 24
#define AREA167_SCRIPT_14_24_BYTES                 20
#define AREA167_SCRIPT_14_25_BYTES                 20
#define AREA167_SCRIPT_14_26_BYTES                 16
#define AREA167_SCRIPT_14_27_BYTES                 12
#define AREA167_SCRIPT_14_28_BYTES                 12
#define AREA167_SCRIPT_14_29_BYTES                 24
#define AREA167_SCRIPT_14_30_BYTES                 20
#define AREA167_SCRIPT_14_31_BYTES                 20
#define AREA167_SCRIPT_14_32_BYTES                 24
#define AREA167_SCRIPT_14_33_BYTES                 20
#define AREA167_SCRIPT_14_34_BYTES                 20
#define AREA167_SCRIPT_14_35_BYTES                 8
#define AREA167_SCRIPT_14_36_BYTES                 4
#define AREA167_SCRIPT_14_37_BYTES                 8
#define AREA167_SCRIPT_14_38_BYTES                 32
#define AREA167_SCRIPT_14_39_BYTES                 20
#define AREA167_SCRIPT_14_40_BYTES                 20
#define AREA167_SCRIPT_14_41_BYTES                 20
#define AREA167_SCRIPT_14_42_BYTES                 20
#define AREA167_SCRIPTS_14_COUNT                   43
#define AREA167_SETUP_CHAIN_0_BYTES                16
#define AREA167_SETUP_CHAIN_1_BYTES                16
#define AREA167_SETUP_CHAIN_2_BYTES                16
#define AREA167_SETUP_CHAIN_3_BYTES                16
#define AREA167_SETUP_CHAIN_4_BYTES                16
#define AREA167_SETUP_LISTS_COUNT                  5
#define AREA167_DEF_TARGET_2_COUNT                 70
#define AREA167_DEF_TARGET_0_COUNT                 55
#define AREA167_DEF_TARGET_1_COUNT                 18
#define AREA167_DEF_ROWS_COUNT                     3
#define AREA167_ROUTE_POINTS_BYTES                 56
#define AREA167_STEPS_COUNT                        16

/* func_801F35E0 */
MATCH static void Area_MyriaWorkersCueLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaWorkersCueLiftStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3624 */
MATCH static void Area_MyriaWorkersCueLiftStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s32    quad;
    s32    z;

    work            = SELF(Actor);
    entry           = COORD_INT(work->pos.x);
    pair            = entry * 2;
    work->direction = COORD_INT(work->pos.y) == 0;

    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA167_ENTRY_TABLE(u8, 0x18, pair);
    COORD_INT(cell->pos.y) = AREA167_ENTRY_TABLE(u8, 0x19, pair);
    z     = -Area_HeightSample(cell->pos.x.fixed, cell->pos.y.fixed) / 2 - AREA167_ENTRY_TABLE(u16, 0x00, pair);
    quad  = entry * 4;
    actor = SELF(Actor);
    COORD_INT(actor->pos.z) = z;
    actor->gravity          = AREA167_ENTRY_TABLE(s32, 0x08, quad);
    actor->screen_y         = 0;

    actor->header.step += 1;
    Area_Update();
}

/* func_801F36FC */
MATCH static void Area_MyriaWorkersCueLiftWaitCue(void) {
    if (g_AreaSceneMode == 0x10) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        }
        SELF(Actor)->header.step += 1;
    }
    Area_Update();
}

/* func_801F3764 */
MATCH static void Area_MyriaWorkersCueFlagUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaWorkersCueFlagStepHandlers, SELF(Actor)->header.step);
}

/* func_801F37A8 */
MATCH static void Area_MyriaWorkersCueFlagWaitCue(void) {
    if (g_AreaSceneMode == 0x20) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        SELF(Actor)->header.step += 1;
    }

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 143)) {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <=
            COORD_HALF) {
            if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
                if (g_GameRequest == GAME_REQUEST_IDLE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
                }
                SELF(Actor)->header.step += 1;
            }
        }
    }

    Area_Update();
}

/* func_801F38F0 */
MATCH static void Area_MyriaWorkersCueFlagWaitAway(void) {
    Actor* work;

    if (g_AreaSceneMode == 0x20) {
        goto call;
    }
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
    Area_Update();
}

#define AREA167_EFFECT_PART_WORD ((0xBB50u << 16) | 0x9100u)

/* Draws the falling effect as three widening quads, one per layer step. */
/* func_801F39BC */
MATCH void Area_MyriaStationWorkersFallEffectDraw(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    s32       depth;
    s32       flag;
    s32       x;
    s32       y;
    s32       layer;
    s32       size;
    s32       x_high;
    s32       y_high;
    s32       row;
    s32       side;
    s32       z;
    s32       left;
    s32       top;

    layer = SELF(Actor)->param.value - 0x4B;
    if (SELF(Actor)->header.step == 0) {
        SELF(Actor)->vel.y    = ((layer * 3) << 9) + 0xC00 + RANDOM_MASK(0xFF);
        side                  = COORD_FRAC(SELF(Actor)->pos.x) == 0;
        SELF(Actor)->screen_x = g_AreaMyriaWorkersDoorYBounds[side].start;
        side                  = COORD_FRAC(SELF(Actor)->pos.x) == 0;
        SELF(Actor)->screen_y = g_AreaMyriaWorkersDoorYBounds[side].end;
        COORD_INT(SELF(Actor)->pos.y) += RANDOM_MASK(7);
        SELF(Actor)->header.step++;
    }
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }

    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    if (COORD_INT(SELF(Actor)->pos.y) > SELF(Actor)->screen_y) {
        COORD_INT(SELF(Actor)->pos.y) = SELF(Actor)->screen_x;
    }

    x    = (SELF(Actor)->pos.x.fixed >> 9) - 0x4EC0;
    y    = (SELF(Actor)->pos.y.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
    size = ((2 - layer) << 8) + abs(0xF - (g_FrameCount & 0x1F));

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));

    row    = 0;
    quad   = g_ScratchPadVectors;
    z      = 0xB00;
    y_high = 0;
    x_high = 0;
    top    = y - size;
    left   = x - size;
    do {
        prim = GFX_CURSOR(POLY_FT4);
        row++;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        quad[0].vx                = left;
        g_ScratchPadVectors[0].vy = top;
        g_ScratchPadVectors[0].vz = z;
        setVector(&quad[1], x + size + x_high, top, z);
        setVector(&quad[2], left, y + size + y_high, z);
        quad[3].vx = x + size + x_high;
        quad[3].vz = z;
        quad[3].vy = y + size + y_high;
        RotTransPers4(&quad[0], &quad[1], &quad[2], &quad[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, &depth, &flag);
        Area_ApplyTileToQuad(layer | AREA167_EFFECT_PART_WORD, prim, 1);
        GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
        top += 0x180;
        y_high += 0x180;
        left += 0xA00;
        x_high += 0xA00;
    } while (row < 3);
}

/* func_801F3CE0 */
MATCH static void Area_MyriaWorkersSelectLowerLiftFloor(void) {
    s8 variant;

    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice != 2) {
        variant = 2;
        if (g_UIMessageChoice == 0) {
            variant = 1;
        }
        g_ScriptVars[2] = variant;
        Game_SetScriptActive();
        g_ScriptVars[3]             = 0x40;
        g_SaveData.scene_event.mode = 0x20;
        g_SaveData.scene_event.step = 0x15;
    }
}

/* func_801F3D54 */
MATCH static void Area_MyriaWorkersSelectMidLiftFloor(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice != 2) {
        if (g_UIMessageChoice == 0) {
            g_ScriptVars[2] = 0;
        } else {
            g_ScriptVars[2] = 2;
        }
        Game_SetScriptActive();
        g_ScriptVars[3]             = 0x40;
        g_SaveData.scene_event.mode = 0x20;
        g_SaveData.scene_event.step = 0x14;
    }
}

/* func_801F3DD4 */
MATCH static void Area_MyriaWorkersSelectUpperLiftFloor(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice != 2) {
        if (g_UIMessageChoice == 0) {
            g_ScriptVars[2] = 0;
        } else {
            g_ScriptVars[2] = 1;
        }
        Game_SetScriptActive();
        g_ScriptVars[3]             = 0x40;
        g_SaveData.scene_event.mode = 0x20;
        g_SaveData.scene_event.step = 0x14;
    }
}

/* func_801F3E54 */
MATCH static void Area_AnswerStartScript(void) {
    AREA167_START_SCRIPT_ON_IDLE();
}

/* func_801F3EB4 */
MATCH static void Area_AnswerStartScript2(void) {
    AREA167_START_SCRIPT_ON_IDLE();
}

/* func_801F3F14 */
MATCH static void Area_MyriaWorkersSetSceneMode2(void) {
    g_AreaSceneMode = 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_EndCutscene.inc.c"

/* func_801F3F58 */
MATCH static void Area_MyriaWorkersPlaceTwoFloorLift(void) {
    if (g_GameCellType == 2) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 76)) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 76);
            g_ScriptState->script_index = 5;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (!SYS_TestFlag(g_SaveData.scene_event_flags, 75)) {
            COORD_INT(SELF(Actor)->pos.z) = -0x240;
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }
    if (g_GameCellType == 1) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 76)) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 76);
            g_ScriptState->script_index = 4;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 75)) {
            COORD_INT(SELF(Actor)->pos.z) = 2496;
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }
    COORD_INT(SELF(Actor)->pos.z) = 960;
}

/* func_801F4080 */
MATCH static void Area_MyriaWorkersRevealTwoFloorLift(void) {
    Actor* work;

    work = SELF(Actor);
    if (COORD_INT(work->pos.z) != 960) {
        work->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SYS_ToggleFlag(g_SaveData.scene_event_flags, 75);
    } else {
        g_ScriptState->cursor += 8;
    }
}

/* func_801F40F4 */
MATCH static void Area_MyriaWorkersSkipScriptUnlessFlag75(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 75) == 0) {
        g_ScriptState->cursor += 3;
    }
}

/* func_801F4140 */
MATCH void Area_MyriaWorkersPlaceThreeFloorLift(void) {
    if (g_GameCellType == 2) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 74)) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 74);
            g_ScriptState->cursor = 0xFFFE;
            if (g_GameLastCellType == 0) {
                g_ScriptState->script_index = 7;
                return;
            }
            g_ScriptState->script_index = 8;
            return;
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 72) == 0) {
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 73) == 0) {
                COORD_INT(SELF(Actor)->pos.z) = 2496;
            } else {
                COORD_INT(SELF(Actor)->pos.z) = -0x240;
            }
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }

    if (g_GameCellType == 1) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 74)) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 74);
            g_ScriptState->script_index = 7;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 73) == 0) {
            COORD_INT(SELF(Actor)->pos.z) = 2496;
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }

    COORD_INT(SELF(Actor)->pos.z) = 960;
}

/* func_801F42C4 */
MATCH static void Area_MyriaWorkersRevealThreeFloorLift(void) {
    if (COORD_INT(SELF(Actor)->pos.z) != 960) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        if (g_GameCellType == 1) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 72);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 73);
        } else if (g_GameCellType == 2) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 72);
            SYS_SetFlag(g_SaveData.scene_event_flags, 73);
        } else if (g_GameCellType == 3) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 72);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 73);
        }
    } else {
        g_ScriptState->cursor += 8;
    }
}

/* func_801F43B8 */
MATCH static void Area_MyriaStationWorkersSkipByCellType(void) {
    if ((g_GameCellType == 2) && (g_ScriptVars[2] == 0)) {
        g_ScriptState->cursor += 3;
    }
    if (g_GameCellType == 1) {
        g_ScriptState->cursor += 3;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorPlaceAtFocus.inc.c"

/* func_801F446C */
MATCH static void Area_SetSceneMode1(void) {
    g_AreaSceneMode = 1;
}

/* func_801F4480 */
MATCH static void Area_MyriaWorkersSetSceneMode16(void) {
    g_AreaSceneMode = 0x10;
}

/* func_801F4494 */
MATCH void Area_MyriaWorkersRunSceneEvent(void) {
    u8*  flag;
    u8*  mode;
    u16* countdown;

    switch (g_SaveData.scene_event.step) {
        case 0:
            Scene_SetupParty(0);
            g_SaveData.scene_event.step = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x18) {
                mode                        = &g_SaveData.scene_event.mode;
                *mode                       = 0;
                g_SaveData.scene_event.step = 0;
                /* FAKE: retail reaches g_SceneEventFlags as the mode byte plus 0x63D. */
                SYS_SetFlag(mode + 0x63D, 0x46);
                Game_RequestAreaChange(AREA_ID_CAER_XHAN_LIFT_RIDE, TO_COORD(8), TO_COORD(12),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 5:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            g_SaveData.scene_event.step  = 6;
            g_SaveData.scene_event_timer = 10;
            break;
        case 6:
            if (--LOHU(g_SaveData.scene_event_timer) == 0) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 10:
            if (g_ScriptVars[3] == 0x64) {
                Scene_SetupParty(5);
                g_SaveData.scene_event.step = 0xB;
            }
            break;
        case 11:
            if (g_ScriptVars[3] == 0x74) {
                if (g_GameCellType == 2) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(19), TO_COORD(154),
                                           AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                } else {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(10), TO_COORD(30),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                }
                SYS_ToggleFlag(g_SaveData.scene_event_flags, 0x4B);
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x4C);
                g_SaveData.scene_event.step = 0xC;
            }
            break;
        case 12:
            if (g_ScriptVars[3] == 0) {
                if (g_GameCellType == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
                }
                g_ScriptVars[2]             = 0;
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 20:
            if (g_ScriptVars[3] == 0x44) {
                Scene_SetupParty(2);
                g_SaveData.scene_event.step = 0x18;
            }
            break;
        case 21:
            Scene_SetupParty(8);
            g_SaveData.scene_event.step = 0x18;
            break;
        case 24:
            flag = &g_ScriptVars[3];
            if (*flag == 0x54) {
                if (g_ScriptVars[2] == 0) {
                    *flag = 0;
                    Game_ClearScriptActive();
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(26) + COORD_HALF, TO_COORD(86),
                                           FACING_DOWN);
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x48);
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x49);
                } else if (g_ScriptVars[2] == 1) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(32), TO_COORD(15),
                                           AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x48);
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x49);
                } else if (g_ScriptVars[2] == 2) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(41), TO_COORD(139),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x48);
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x49);
                }
                if (g_GameCellType == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                }
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x4A);
                g_SaveData.scene_event.step = 0xC;
            }
            break;
        case 30:
            g_SaveData.scene_event.step = 0x1F;
            break;
        case 31:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaSceneMode              = 0x20;
                g_SaveData.scene_event_timer = 30;
                g_SaveData.scene_event.step  = 0x20;
            }
            break;
        case 32:
            countdown = &g_SaveData.scene_event_timer;
            if (--*countdown == 0) {
                Game_ClearScriptActive();
                /* FAKE: retail reaches g_SceneEventFlags as the countdown halfword plus 0x31D. */
                SYS_SetFlag(countdown + 0x31D, 0x90);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MAIN_HALL, TO_COORD(21), TO_COORD(4), FACING_LEFT);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}

/* func_801F48B4 */
MATCH static u8 Area_TestEventTrigger(s32 x, s32 y) {
    if (FIX_INT(y) == 102 && (u32)(FIX_INT(x) - 20) < 3) {
        Scene_StartEvent(0x20, 0);
        return 1;
    }
    return 0;
}

/* Sets the flag bit of the trigger record that matches the two cell coordinates and starts scene event 0x20. */
/* func_801F4914 */
MATCH s32 Area_MyriaStationWorkersStartTrigger(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;

    i = 0;
    x &= BYTE_MASK;
    y &= BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i <= 0; i++, off += 4) {
        if (x == g_AreaMyriaWorkersSwitchTriggers[off] && y == g_AreaMyriaWorkersSwitchTriggers[off + 1] &&
            (g_AreaMyriaWorkersSwitchTriggers[off + 2] & 0xF) == *mode) {
            break;
        }
    }
    if (i == 1) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, g_AreaMyriaWorkersSwitchTriggers[i * 4 + 3]);
    Game_SetScriptActive();
    g_SaveData.scene_event.mode = 0x20;
    g_SaveData.scene_event.step = 5;
    return 1;
}

/* Area_MyriaWorkersInit */
/* func_801F49F0 */
MATCH static void Area_MyriaWorkersInit(void) {
    if ((g_GameCellType == 0) && (SYS_TestFlag(g_SaveData.scene_event_flags, 143) != 0) &&
        (SYS_TestFlag(g_SaveData.scene_event_flags, 144) == 0)) {
        g_AreaCameraOffsetZ         = 0x980;
        g_SaveData.scene_event.mode = 0x20;
        g_SaveData.scene_event.step = 0x1E;
    }
}

/* D_801F4A68 */
u8 g_AreaMyriaWorkersLiftSpawns[AREA167_MYRIA_WORKERS_LIFT_SPAWNS_BYTES] = {
    0,  254, 192, 253, 64, 254, 192, 255, 12, 1,  80, 20, 8,  1,   80, 20,
    48, 1,   80,  1,   50, 1,   80,  1,   8,  37, 26, 84, 10, 105, 35, 90};

/* D_801F4A88 */
PORT(const)
Callback g_AreaMyriaWorkersLiftStepHandlers[AREA167_MYRIA_WORKERS_LIFT_STEP_HANDLERS_COUNT] = {
    Area_MyriaWorkersLiftStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX, Area_ActorAdvanceWhenPartyAway,
    Area_SlideScreenDown16};

/* D_801F4A9C */
u8 g_AreaMyriaWorkersTerrainScales[AREA167_MYRIA_WORKERS_TERRAIN_SCALES_BYTES] = {1, 255, 0, 0};

/* D_801F4AA0 */
PORT(const)
Callback g_AreaMyriaWorkersCueLiftStepHandlers[AREA167_MYRIA_WORKERS_CUE_LIFT_STEP_HANDLERS_COUNT] = {
    Area_MyriaWorkersCueLiftStart, Area_MyriaWorkersCueLiftWaitCue, Area_SlideScreenX, Area_Update};

/* D_801F4AB0 */
PORT(const)
Callback g_AreaMyriaWorkersCueFlagStepHandlers[AREA167_MYRIA_WORKERS_CUE_FLAG_STEP_HANDLERS_COUNT] = {
    Area_MyriaWorkersLiftStart, Area_MyriaWorkersCueFlagWaitCue, Area_SlideScreenX, Area_MyriaWorkersCueFlagWaitAway,
    Area_SlideScreenDown16};

/* D_801F4AC4 */
RangeU8 g_AreaMyriaWorkersDoorYBounds[AREA167_MYRIA_WORKERS_DOOR_Y_BOUNDS_COUNT] = {
    {0,  115},
    {50, 170}
};

u8 g_AreaExits[AREA167_EXITS_BYTES] = {
    35, 90, 167, 0, 0,   46, 128, 27, 1, 2, 7, 0, 47, 27,  167, 0, 0,   36, 128, 90, 1, 2, 3, 0,
    24, 77, 167, 0, 0,   25, 128, 4,  1, 3, 3, 0, 24, 4,   167, 0, 0,   23, 0,   78, 1, 2, 7, 0,
    26, 13, 167, 0, 128, 35, 0,   50, 0, 2, 1, 0, 35, 51,  167, 0, 128, 26, 0,   14, 0, 2, 5, 0,
    11, 88, 167, 0, 0,   9,  128, 22, 1, 2, 3, 0, 8,  22,  167, 0, 0,   10, 128, 88, 1, 2, 7, 0,
    8,  37, 168, 0, 0,   78, 128, 34, 1, 3, 7, 0, 10, 105, 168, 0, 0,   50, 128, 16, 1, 2, 7, 0};

u8 g_AreaUnk2C[AREA167_UNK_2_C_BYTES] = {29, 85,  1, 1, 0, 128, 2, 0, 35, 13,  1,   1, 1, 128, 2, 0,
                                         44, 137, 1, 1, 2, 128, 2, 0, 9,  27,  7,   1, 3, 128, 2, 0,
                                         17, 151, 7, 1, 4, 128, 2, 0, 10, 105, 135, 2, 7, 128, 1, 0};

u8 g_AreaSetupStream[AREA167_SETUP_STREAM_BYTES] = {
    240, 8,   0,   241, 12, 70,  183, 0,   21,  0,   99,  4,   3,   0,   128, 0,   1,   0,   255, 255, 183, 0,   21,
    0,   99,  4,   3,   0,  128, 1,   9,   1,   255, 255, 253, 183, 0,   40,  0,   99,  4,   3,   0,   128, 0,   2,
    0,   255, 255, 183, 0,  40,  0,   99,  4,   3,   0,   128, 1,   10,  1,   255, 255, 254, 224, 24,  0,   1,   0,
    0,   72,  224, 24,  0,  2,   0,   1,   73,  224, 24,  0,   3,   0,   1,   41,  224, 24,  1,   0,   0,   50,  75,
    224, 24,  1,   5,   0,  0,   76,  224, 24,  1,   10,  0,   0,   75,  224, 24,  1,   25,  0,   45,  76,  224, 24,
    1,   30,  0,   70,  75, 224, 24,  1,   20,  0,   20,  76,  254, 240, 8,   1,   224, 24,  0,   0,   0,   90,  75,
    224, 24,  0,   10,  0,  80,  76,  224, 24,  0,   15,  0,   120, 75,  224, 24,  0,   25,  0,   100, 76,  224, 24,
    0,   20,  0,   110, 75, 224, 24,  0,   30,  0,   140, 76,  254, 240, 8,   1,   181, 0,   41,  0,   136, 4,   2,
    0,   0,   2,   6,   1,  255, 255, 179, 0,   16,  0,   154, 4,   2,   0,   0,   2,   3,   2,   255, 255, 254, 240,
    8,   2,   224, 24,  0,  0,   0,   1,   41,  181, 0,   32,  0,   12,  4,   2,   0,   0,   2,   6,   1,   255, 255,
    179, 0,   7,   0,   30, 4,   2,   0,   0,   2,   3,   2,   255, 255, 254, 240, 8,   3,   241, 12,  72,  241, 12,
    73,  181, 0,   40,  0,  55,  4,   2,   0,   0,   2,   6,   1,   255, 255, 254, 254, 254, 144, 0,   79,  0,   0,
    6,   0,   86,  126, 25, 0,   0,   1,   144, 0,   75,  0,   0,   26,  0,   94,  127, 8,   0,   0,   0,   144, 1,
    2,   0,   0,   39,  0,  92,  158, 79,  1,   0,   0,   255, 0};

u8 g_AreaScript0[AREA167_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA167_SCRIPT_1_BYTES] = {214, 172, 0,   173, 16, 222, 0,   178, 2,  242,
                                            3,   26,  174, 242, 3,  12,  172, 24,  46, 255};

u8 g_AreaScript2[AREA167_SCRIPT_2_BYTES] = {3, 9,   214, 242, 7,  8,   172, 40,  242, 7, 30, 178,
                                            3, 222, 1,   172, 48, 173, 0,   214, 134, 1, 0,  0};

u8 g_AreaScript3[AREA167_SCRIPT_3_BYTES] = {222, 2,   173, 96,  222, 3,   178, 5,   244, 3,   192, 32, 178,
                                            6,   172, 100, 173, 112, 178, 5,   222, 4,   1,   64,  0,  244,
                                            5,   192, 16,  172, 116, 244, 7,   192, 16,  255, 10,  0,  244,
                                            1,   192, 16,  172, 116, 244, 255, 192, 16,  255, 0,   0,  0};

u8 g_AreaScript4[AREA167_SCRIPT_4_BYTES] = {244, 7, 192, 0, 244, 3, 192, 32, 178, 6, 172, 120, 134, 3, 255, 0};

u8 g_AreaScript5[AREA167_SCRIPT_5_BYTES] = {244, 255, 192, 0, 244, 3, 192, 32, 178, 6, 172, 120, 134, 3, 255, 0};

u8 g_AreaScript6[AREA167_SCRIPT_6_BYTES] = {222, 5,   173, 64,  222, 6,   178, 5,   244, 3,   192, 32, 178,
                                            6,   172, 68,  173, 80,  178, 5,   222, 7,   1,   64,  0,  244,
                                            5,   192, 16,  172, 84,  244, 7,   192, 16,  255, 10,  0,  244,
                                            1,   192, 16,  172, 84,  244, 255, 192, 16,  255, 0,   0,  0};

u8 g_AreaScript7[AREA167_SCRIPT_7_BYTES] = {244, 7, 192, 0, 244, 3, 192, 32, 178, 6, 172, 88, 134, 6, 255, 0};

u8 g_AreaScript8[AREA167_SCRIPT_8_BYTES] = {244, 255, 192, 0, 244, 3, 192, 32, 178, 6, 172, 88, 134, 6, 255, 0};

u8 g_AreaScript9[AREA167_SCRIPT_9_BYTES] = {214, 10,  0,   3, 8, 4,  17,  6, 64, 1, 64, 2, 10, 1, 212, 0,
                                            0,   254, 128, 0, 0, 16, 174, 1, 64, 0, 10, 2, 80, 1, 64,  0};

u8 g_AreaScript10[AREA167_SCRIPT_10_BYTES] = {
    214, 212, 0, 0,   254, 128, 4, 0,   0, 10, 0,  4,   0, 6,  64, 4,  64, 3,  10, 3,  3, 8,  4, 40,  6,   64, 1, 64,
    2,   10,  1, 212, 0,   0,   1, 128, 0, 0,  16, 174, 1, 64, 0,  10, 2,  80, 1,  64, 0, 10, 4, 214, 134, 9,  0, 0};

u8* g_AreaScripts[AREA167_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6, g_AreaScript7,
                                            g_AreaScript8, g_AreaScript9, g_AreaScript10};

u8 g_AreaScript14_0[AREA167_SCRIPT_14_0_BYTES] = {243, 0, 1, 2, 0, 0, 0, 0};

u8 g_AreaScript14_1[AREA167_SCRIPT_14_1_BYTES] = {243, 3, 4, 5, 1, 0, 0, 0};

u8 g_AreaScript14_2[AREA167_SCRIPT_14_2_BYTES] = {195, 6, 7, 8};

u8 g_AreaScript14_3[AREA167_SCRIPT_14_3_BYTES] = {195, 9, 10, 11};

u8 g_AreaScript14_4[AREA167_SCRIPT_14_4_BYTES] = {195, 12, 13, 14};

u8 g_AreaScript14_5[AREA167_SCRIPT_14_5_BYTES] = {195, 15, 16, 17};

u8 g_AreaScript14_6[AREA167_SCRIPT_14_6_BYTES] = {195, 18, 19, 20};

u8 g_AreaScript14_7[AREA167_SCRIPT_14_7_BYTES] = {195, 21, 22, 23};

u8 g_AreaScript14_8[AREA167_SCRIPT_14_8_BYTES] = {195, 24, 25, 25};

u8 g_AreaScript14_9[AREA167_SCRIPT_14_9_BYTES] = {195, 26, 26, 26};

u8 g_AreaScript14_10[AREA167_SCRIPT_14_10_BYTES] = {243, 27, 28, 29, 1, 0, 0, 0};

u8 g_AreaScript14_11[AREA167_SCRIPT_14_11_BYTES] = {248, 7, 0, 3, 32, 40, 172, 8, 95, 95, 172, 16, 173, 24, 255, 0};

u8 g_AreaScript14_12[AREA167_SCRIPT_14_12_BYTES] = {130, 248, 7, 0, 4, 1, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_13[AREA167_SCRIPT_14_13_BYTES] = {130, 248, 7, 0, 5, 1, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_14[AREA167_SCRIPT_14_14_BYTES] = {248, 7,   0, 0,  1, 72,  173, 48,  248, 4,   247, 21,
                                                    0,   104, 0, 32, 5, 172, 0,   133, 219, 240, 216, 0};

u8 g_AreaScript14_15[AREA167_SCRIPT_14_15_BYTES] = {248, 7,  0, 1,   1, 72, 173, 48,  248, 4,
                                                    247, 21, 0, 104, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_16[AREA167_SCRIPT_14_16_BYTES] = {248, 7,  0, 2,   1, 72, 173, 48,  248, 4,
                                                    247, 21, 0, 104, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_17[AREA167_SCRIPT_14_17_BYTES] = {78, 24, 248, 7, 1, 6, 16, 56, 172, 72, 95, 95, 172, 80, 255, 0};

u8 g_AreaScript14_18[AREA167_SCRIPT_14_18_BYTES] = {130, 248, 7, 1, 7, 1, 56, 173, 72, 131, 255, 0};

u8 g_AreaScript14_19[AREA167_SCRIPT_14_19_BYTES] = {130, 248, 7, 1, 8, 1, 56, 173, 72, 131, 255, 0};

u8 g_AreaScript14_20[AREA167_SCRIPT_14_20_BYTES] = {248, 7,  1, 6,  1, 56,  173, 88,  248, 4,   247, 32,
                                                    0,   15, 0, 32, 5, 172, 0,   133, 219, 240, 216, 0};

u8 g_AreaScript14_21[AREA167_SCRIPT_14_21_BYTES] = {248, 7,  1, 7,  1, 56, 173, 88,  248, 4,
                                                    247, 32, 0, 15, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_22[AREA167_SCRIPT_14_22_BYTES] = {248, 7,  1, 8,  1, 56, 173, 88,  248, 4,
                                                    247, 32, 0, 15, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_23[AREA167_SCRIPT_14_23_BYTES] = {248, 7,   1, 6,  1, 56,  173, 88,  248, 4,   247, 41,
                                                    0,   139, 0, 32, 5, 172, 0,   133, 219, 240, 216, 0};

u8 g_AreaScript14_24[AREA167_SCRIPT_14_24_BYTES] = {248, 7,  1, 7,   1, 56, 173, 88,  248, 4,
                                                    247, 41, 0, 139, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_25[AREA167_SCRIPT_14_25_BYTES] = {248, 7,  1, 8,   1, 56, 173, 88,  248, 4,
                                                    247, 41, 0, 139, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_26[AREA167_SCRIPT_14_26_BYTES] = {62, 72, 248, 7, 2, 6, 16, 40, 172, 104, 95, 95, 172, 112, 255, 0};

u8 g_AreaScript14_27[AREA167_SCRIPT_14_27_BYTES] = {130, 248, 7, 2, 7, 16, 40, 173, 104, 131, 255, 0};

u8 g_AreaScript14_28[AREA167_SCRIPT_14_28_BYTES] = {130, 248, 7, 2, 8, 16, 40, 173, 104, 131, 255, 0};

u8 g_AreaScript14_29[AREA167_SCRIPT_14_29_BYTES] = {248, 7,  2, 6,  1, 40,  173, 120, 248, 4,   247, 10,
                                                    0,   30, 0, 32, 3, 172, 0,   133, 219, 240, 216, 0};

u8 g_AreaScript14_30[AREA167_SCRIPT_14_30_BYTES] = {248, 7,  2, 7,  1, 40, 173, 120, 248, 4,
                                                    247, 10, 0, 30, 0, 32, 3,   219, 239, 0};

u8 g_AreaScript14_31[AREA167_SCRIPT_14_31_BYTES] = {248, 7,  2, 8,  1, 40, 173, 120, 248, 4,
                                                    247, 10, 0, 30, 0, 32, 3,   219, 239, 0};

u8 g_AreaScript14_32[AREA167_SCRIPT_14_32_BYTES] = {248, 7,   2, 6,  1, 40,  173, 120, 248, 4,   247, 19,
                                                    0,   154, 0, 32, 3, 172, 0,   133, 219, 240, 216, 0};

u8 g_AreaScript14_33[AREA167_SCRIPT_14_33_BYTES] = {248, 7,  2, 7,   1, 40, 173, 120, 248, 4,
                                                    247, 19, 0, 154, 0, 32, 3,   219, 239, 0};

u8 g_AreaScript14_34[AREA167_SCRIPT_14_34_BYTES] = {248, 7,  2, 8,   1, 40, 173, 120, 248, 4,
                                                    247, 19, 0, 154, 0, 32, 3,   219, 239, 0};

u8 g_AreaScript14_35[AREA167_SCRIPT_14_35_BYTES] = {78, 25, 222, 10, 25, 172, 84, 255};

u8 g_AreaScript14_36[AREA167_SCRIPT_14_36_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_37[AREA167_SCRIPT_14_37_BYTES] = {13, 0, 0, 0, 0, 255, 0, 0};

u8 g_AreaScript14_38[AREA167_SCRIPT_14_38_BYTES] = {248, 7,   0,   0,  1,   72,  173, 48,  227, 10, 95,
                                                    95,  174, 173, 50, 180, 140, 248, 4,   247, 21, 0,
                                                    104, 0,   32,  5,  172, 0,   133, 219, 240, 216};

u8 g_AreaScript14_39[AREA167_SCRIPT_14_39_BYTES] = {248, 7,  0, 1,   1, 72, 173, 49,  248, 4,
                                                    247, 21, 0, 104, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_40[AREA167_SCRIPT_14_40_BYTES] = {248, 7,  0, 2,   1, 72, 173, 49,  248, 4,
                                                    247, 21, 0, 104, 0, 32, 5,   219, 239, 0};

u8 g_AreaScript14_41[AREA167_SCRIPT_14_41_BYTES] = {232, 3,  250, 1,   6,   3, 128, 173, 16,  250,
                                                    3,   28, 3,   128, 243, 3, 10,  253, 160, 239};

u8 g_AreaScript14_42[AREA167_SCRIPT_14_42_BYTES] = {244, 253, 160, 0,  232, 3,   243, 7, 10, 3,
                                                    128, 250, 7,   28, 3,   128, 239, 0, 0,  0};

u8* g_AreaScripts14[AREA167_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42};

u8 g_AreaSetupChain0[AREA167_SETUP_CHAIN_0_BYTES] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 2, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA167_SETUP_CHAIN_1_BYTES] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 3, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA167_SETUP_CHAIN_2_BYTES] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 4, 254, 255, 0, 0};

u8 g_AreaSetupChain3[AREA167_SETUP_CHAIN_3_BYTES] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 5, 254, 255, 0, 0};

u8 g_AreaSetupChain4[AREA167_SETUP_CHAIN_4_BYTES] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 6, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA167_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4};

PanelPiece g_AreaDefTarget2[AREA167_DEF_TARGET_2_COUNT] = {
    {3,
     {{-32, -96, -416}, {-32, -144, -416}, {32, -96, -416}, {32, -144, -416}},
     {0, 0, -ONE},
     {0xAACC, 0xA5CC, 0xAAD4, 0xA5D4}                                                                                               },
    {3,
     {{-64, -176, -384}, {64, -176, -384}, {-32, -144, -416}, {32, -144, -416}},
     {0, -2120, -3504},
     {0xA0C7, 0xA0D8, 0xA5CC, 0xA5D4}                                                                                               },
    {3,
     {{-64, -64, -384}, {-64, -176, -384}, {-32, -96, -416}, {-32, -144, -416}},
     {-2285, 0, -3399},
     {0xB0C7, 0xA0C7, 0xAACC, 0xA5CC}                                                                                               },
    {3,
     {{64, -64, -384}, {32, -96, -416}, {64, -176, -384}, {32, -144, -416}},
     {2285, 0, -3399},
     {0xB0D8, 0xAAD4, 0xA0D8, 0xA5D4}                                                                                               },
    {3,
     {{64, -64, -384}, {-64, -64, -384}, {32, -96, -416}, {-32, -96, -416}},
     {0, 2120, -3504},
     {0xB0D8, 0xB0C7, 0xAAD4, 0xAACC}                                                                                               },
    {3,
     {{-176, -144, -128}, {-176, -176, -128}, {-176, -144, -240}, {-176, -176, -240}},
     {-ONE, 0, 0},
     {0xC7B0, 0xC7B7, 0xB3B0, 0xB3B7}                                                                                               },
    {3,
     {{-176, -144, -368}, {-176, -144, -240}, {-176, -176, -368}, {-176, -176, -240}},
     {-ONE, 0, 0},
     {0xA0B0, 0xB3B0, 0xA0B7, 0xB3B7}                                                                                               },
    {3,
     {{176, -144, -128}, {176, -144, -240}, {176, -176, -128}, {176, -176, -240}},
     {ONE, 0, 0},
     {0xC7B0, 0xB3B0, 0xC7B7, 0xB3B7}                                                                                               },
    {3,
     {{176, -144, -368}, {176, -176, -368}, {176, -144, -240}, {176, -176, -240}},
     {ONE, 0, 0},
     {0xA0B0, 0xA0B7, 0xB3B0, 0xB3B7}                                                                                               },
    {3,
     {{-144, -144, -128}, {-176, -144, -128}, {-144, -144, -240}, {-176, -144, -240}},
     {0, ONE, 0},
     {0xC7AF, 0xC7A8, 0xB2AF, 0xB2A8}                                                                                               },
    {3,
     {{-144, -144, -368}, {-144, -144, -240}, {-176, -144, -368}, {-176, -144, -240}},
     {0, ONE, 0},
     {0xA0AF, 0xB2AF, 0xA0A8, 0xB2A8}                                                                                               },
    {3,
     {{144, -144, -128}, {144, -144, -240}, {176, -144, -128}, {176, -144, -240}},
     {0, ONE, 0},
     {0xC7A8, 0xB2A8, 0xC7AF, 0xB2AF}                                                                                               },
    {3,
     {{144, -144, -368}, {176, -144, -368}, {144, -144, -240}, {176, -144, -240}},
     {0, ONE, 0},
     {0xA0A8, 0xA0AF, 0xB2A8, 0xB2AF}                                                                                               },
    {3,
     {{-144, -176, -128}, {-144, -144, -128}, {-144, -176, -240}, {-144, -144, -240}},
     {ONE, 0, 0},
     {0xC7B7, 0xC7B0, 0xB3B7, 0xB3B0}                                                                                               },
    {3,
     {{-144, -176, -368}, {-144, -176, -240}, {-144, -144, -368}, {-144, -144, -240}},
     {ONE, 0, 0},
     {0xA0B7, 0xB3B7, 0xA0B0, 0xB3B0}                                                                                               },
    {3,
     {{144, -176, -128}, {144, -176, -240}, {144, -144, -128}, {144, -144, -240}},
     {-ONE, 0, 0},
     {0xC7B7, 0xB3B7, 0xC7B0, 0xB3B0}                                                                                               },
    {3,
     {{144, -176, -368}, {144, -144, -368}, {144, -176, -240}, {144, -144, -240}},
     {-ONE, 0, 0},
     {0xA0B7, 0xA0B0, 0xB3B7, 0xB3B0}                                                                                               },
    {3,
     {{64, -176, -368}, {144, -176, -368}, {64, -176, -240}, {144, -176, -240}},
     {0, ONE, 0},
     {0xC8D6, 0xC8DF, 0xDBD6, 0xDBDF}                                                                                               },
    {3,
     {{-64, -176, -368}, {-64, -176, -240}, {-144, -176, -368}, {-144, -176, -240}},
     {0, ONE, 0},
     {0xC8C2, 0xDBC2, 0xC8B8, 0xDBB8}                                                                                               },
    {3,
     {{-64, -176, -368}, {64, -176, -368}, {-64, -176, -240}, {64, -176, -240}},
     {0, ONE, 0},
     {0xC8C2, 0xC8D6, 0xDBC2, 0xDBD6}                                                                                               },
    {3,
     {{144, -176, -128}, {144, -176, -32}, {64, -176, -128}, {64, -176, -32}},
     {0, ONE, 0},
     {0xEFDF, 0xFFDF, 0xEFD6, 0xFFD6}                                                                                               },
    {3,
     {{-64, -176, -128}, {64, -176, -128}, {-64, -176, -32}, {64, -176, -32}},
     {0, ONE, 0},
     {0xEFC2, 0xEFD6, 0xFFC2, 0xFFD6}                                                                                               },
    {3,
     {{-144, -176, -128}, {-64, -176, -128}, {-144, -176, -32}, {-64, -176, -32}},
     {0, ONE, 0},
     {0xEFB8, 0xEFC2, 0xFFB8, 0xFFC2}                                                                                               },
    {3,
     {{144, -176, -240}, {144, -176, -128}, {64, -176, -240}, {64, -176, -128}},
     {0, ONE, 0},
     {0xDBDF, 0xEFDF, 0xDBD6, 0xEFD6}                                                                                               },
    {3,
     {{-144, -176, -240}, {-64, -176, -240}, {-144, -176, -128}, {-64, -176, -128}},
     {0, ONE, 0},
     {0xDBB8, 0xDBC2, 0xEFB8, 0xEFC2}                                                                                               },
    {3,
     {{-64, -176, -240}, {64, -176, -240}, {-64, -176, -128}, {64, -176, -128}},
     {0, ONE, 0},
     {0xDBC2, 0xDBD6, 0xEFC2, 0xEFD6}                                                                                               },
    {3,
     {{64, 96, -384}, {64, -64, -384}, {176, 16, -384}, {176, -64, -384}},
     {0, 0, -ONE},
     {0xC7D9, 0xB1D9, 0xB9E7, 0xB1E7}                                                                                               },
    {3,
     {{64, -176, -384}, {176, -176, -384}, {64, -64, -384}, {176, -64, -384}},
     {0, 0, -ONE},
     {0xA0D9, 0xA0E7, 0xB0D9, 0xB0E7}                                                                                               },
    {3,
     {{-64, 96, -384}, {-176, 16, -384}, {-64, -64, -384}, {-176, -64, -384}},
     {0, 0, -ONE},
     {0xC7C6, 0xB9B8, 0xB1C6, 0xB1B8}                                                                                               },
    {3,
     {{-64, -176, -384}, {-64, -64, -384}, {-176, -176, -384}, {-176, -64, -384}},
     {0, 0, -ONE},
     {0xA0C6, 0xB0C6, 0xA0B8, 0xB0B8}                                                                                               },
    {3,
     {{-64, 96, -384}, {-64, -64, -384}, {64, 96, -384}, {64, -64, -384}},
     {0, 0, -ONE},
     {0xC7C7, 0xB1C7, 0xC7D8, 0xB1D8}                                                                                               },
    {3,
     {{176, 16, -368}, {64, 96, -368}, {176, 16, -384}, {64, 96, -384}},
     {2438, 3291, 0},
     {0xADFF, 0xADE8, 0xA8FF, 0xA8E8}                                                                                               },
    {3,
     {{-176, 16, -368}, {-176, 16, -384}, {-64, 96, -368}, {-64, 96, -384}},
     {-2438, 3291, 0},
     {0xADFF, 0xA8FF, 0xADE8, 0xA8E8}                                                                                               },
    {3,
     {{176, -64, -368}, {176, 16, -368}, {176, -64, -384}, {176, 16, -384}},
     {ONE, 0, 0},
     {0xB5F1, 0xB5E8, 0xB0F1, 0xB0E8}                                                                                               },
    {3,
     {{-176, -64, -368}, {-176, -64, -384}, {-176, 16, -368}, {-176, 16, -384}},
     {-ONE, 0, 0},
     {0xB5F1, 0xB0F1, 0xB5E8, 0xB0E8}                                                                                               },
    {3,
     {{-64, 96, -368}, {-64, 96, -384}, {64, 96, -368}, {64, 96, -384}},
     {0, ONE, 0},
     {0xA5E8, 0xA0E8, 0xA5FF, 0xA0FF}                                                                                               },
    {3,
     {{176, -176, -368}, {176, -64, -368}, {176, -176, -384}, {176, -64, -384}},
     {ONE, 0, 0},
     {0xB5FF, 0xB5F1, 0xB0FF, 0xB0F1}                                                                                               },
    {3,
     {{-176, -176, -368}, {-176, -176, -384}, {-176, -64, -368}, {-176, -64, -384}},
     {-ONE, 0, 0},
     {0xB5FF, 0xB0FF, 0xB5F1, 0xB0F1}                                                                                               },
    {3,
     {{-144, 64, -32}, {-176, 64, -32}, {-144, 64, -48}, {-176, 64, -48}},
     {0, ONE, 0},
     {0xC757, 0xC753, 0xC257, 0xC253}                                                                                               },
    {3,
     {{144, 64, -32}, {144, 64, -48}, {176, 64, -32}, {176, 64, -48}},
     {0, ONE, 0},
     {0xC753, 0xC253, 0xC757, 0xC257}                                                                                               },
    {3,
     {{-176, -64, -128}, {-144, -64, -128}, {-176, 64, -48}, {-144, 64, -48}},
     {0, 2120, -3504},
     {0xB367, 0xB767, 0xB353, 0xB753}                                                                                               },
    {3,
     {{-144, 64, -32}, {-144, 64, -48}, {-144, -64, -32}, {-144, -64, -128}},
     {ONE, 0, 0},
     {0xC778, 0xC278, 0xC787, 0xB887}                                                                                               },
    {3,
     {{176, -64, -128}, {176, 64, -48}, {144, -64, -128}, {144, 64, -48}},
     {0, 2120, -3504},
     {0xB767, 0xB753, 0xB367, 0xB353}                                                                                               },
    {3,
     {{144, 64, -32}, {144, -64, -32}, {144, 64, -48}, {144, -64, -128}},
     {-ONE, 0, 0},
     {0xC778, 0xC787, 0xC278, 0xB887}                                                                                               },
    {3,
     {{-176, -176, -128}, {-144, -176, -128}, {-176, -64, -128}, {-144, -64, -128}},
     {0, 0, -ONE},
     {0xB377, 0xB777, 0xB368, 0xB768}                                                                                               },
    {3,
     {{176, -176, -128}, {176, -64, -128}, {144, -176, -128}, {144, -64, -128}},
     {0, 0, -ONE},
     {0xB777, 0xB768, 0xB377, 0xB368}                                                                                               },
    {3,
     {{-176, 64, -32}, {-176, -64, -32}, {-176, 64, -48}, {-176, -64, -128}},
     {-ONE, 0, 0},
     {0xC758, 0xC767, 0xC258, 0xB867}                                                                                               },
    {3,
     {{176, 64, -32}, {176, 64, -48}, {176, -64, -32}, {176, -64, -128}},
     {ONE, 0, 0},
     {0xC758, 0xC258, 0xC767, 0xB867}                                                                                               },
    {3,
     {{-144, -176, -32}, {-144, -64, -32}, {-144, -176, -128}, {-144, -64, -128}},
     {ONE, 0, 0},
     {0xC797, 0xC788, 0xB897, 0xB888}                                                                                               },
    {3,
     {{144, -176, -32}, {144, -176, -128}, {144, -64, -32}, {144, -64, -128}},
     {-ONE, 0, 0},
     {0xC797, 0xB897, 0xC788, 0xB888}                                                                                               },
    {3,
     {{-176, -64, -32}, {-176, -176, -32}, {-176, -64, -128}, {-176, -176, -128}},
     {-ONE, 0, 0},
     {0xC768, 0xC777, 0xB868, 0xB877}                                                                                               },
    {3,
     {{176, -64, -32}, {176, -64, -128}, {176, -176, -32}, {176, -176, -128}},
     {ONE, 0, 0},
     {0xC768, 0xB868, 0xC777, 0xB877}                                                                                               },
    {3,
     {{176, -64, -32}, {64, -64, -32}, {176, -176, -32}, {64, -176, -32}},
     {0, 0, -ONE},
     {0xD8AF, 0xD8A0, 0xC8AF, 0xC8A0}                                                                                               },
    {3,
     {{-64, -64, -32}, {-64, -176, -32}, {64, -64, -32}, {64, -176, -32}},
     {0, 0, -ONE},
     {0xD88E, 0xC88E, 0xD8A0, 0xC8A0}                                                                                               },
    {3,
     {{-176, -64, -32}, {-176, -176, -32}, {-64, -64, -32}, {-64, -176, -32}},
     {0, 0, -ONE},
     {0xD880, 0xC880, 0xD88E, 0xC88E}                                                                                               },
    {3,
     {{176, 64, -32}, {64, 64, -32}, {176, -64, -32}, {64, -64, -32}},
     {0, 0, -ONE},
     {0xE7AF, 0xE7A0, 0xD8AF, 0xD8A0}                                                                                               },
    {3,
     {{-176, 64, -32}, {-176, -64, -32}, {-64, 64, -32}, {-64, -64, -32}},
     {0, 0, -ONE},
     {0xE780, 0xD880, 0xE78E, 0xD88E}                                                                                               },
    {3,
     {{176, -176, 0}, {176, -64, 0}, {176, -176, -32}, {176, -64, -32}},
     {ONE, 0, 0},
     {0xC8B5, 0xD8B5, 0xC8B0, 0xD8B0}                                                                                               },
    {3,
     {{-176, -176, 0}, {-176, -176, -32}, {-176, -64, 0}, {-176, -64, -32}},
     {-ONE, 0, 0},
     {0xC8B5, 0xC8B0, 0xD7B5, 0xD7B0}                                                                                               },
    {3,
     {{-64, 64, -32}, {-64, -64, -32}, {64, 64, -32}, {64, -64, -32}},
     {0, 0, -ONE},
     {0xE78E, 0xD88E, 0xE7A0, 0xD8A0}                                                                                               },
    {3,
     {{176, 176, -32}, {64, 176, -32}, {176, 64, -32}, {64, 64, -32}},
     {0, 0, -ONE},
     {0xF7AF, 0xF7A0, 0xE7AF, 0xE7A0}                                                                                               },
    {3,
     {{-176, 176, -32}, {-176, 64, -32}, {-64, 176, -32}, {-64, 64, -32}},
     {0, 0, -ONE},
     {0xF780, 0xE780, 0xF78E, 0xE78E}                                                                                               },
    {3, {{176, -64, 0}, {176, 64, 0}, {176, -64, -32}, {176, 64, -32}},                {ONE, 0, 0}, {0xD8B5, 0xE7B5, 0xD8B0, 0xE7B0}},
    {3,
     {{-176, -64, 0}, {-176, -64, -32}, {-176, 64, 0}, {-176, 64, -32}},
     {-ONE, 0, 0},
     {0xD7B5, 0xD7B0, 0xE6B5, 0xE6B0}                                                                                               },
    {3,
     {{-64, 176, -32}, {-64, 64, -32}, {64, 176, -32}, {64, 64, -32}},
     {0, 0, -ONE},
     {0xF78E, 0xE78E, 0xF7A0, 0xE7A0}                                                                                               },
    {3, {{176, 176, 0}, {176, 176, -32}, {176, 64, 0}, {176, 64, -32}},                {ONE, 0, 0}, {0xF7B5, 0xF7B0, 0xE7B5, 0xE7B0}},
    {3,
     {{-176, 176, 0}, {-176, 64, 0}, {-176, 176, -32}, {-176, 64, -32}},
     {-ONE, 0, 0},
     {0xF7B5, 0xE6B5, 0xF7B0, 0xE6B0}                                                                                               },
    {3, {{64, 176, 0}, {64, 176, -32}, {176, 176, 0}, {176, 176, -32}},                {0, ONE, 0}, {0xFDA0, 0xF8A0, 0xFDAF, 0xF8AF}},
    {3,
     {{-64, 176, 0}, {-176, 176, 0}, {-64, 176, -32}, {-176, 176, -32}},
     {0, ONE, 0},
     {0xFD8E, 0xFD80, 0xF88E, 0xF880}                                                                                               },
    {3, {{-64, 176, 0}, {-64, 176, -32}, {64, 176, 0}, {64, 176, -32}},                {0, ONE, 0}, {0xFD8E, 0xF88E, 0xFDA0, 0xF8A0}},
};

PanelPiece g_AreaDefTarget0[AREA167_DEF_TARGET_0_COUNT] = {
    {2,
     {{-96, 224, -240}, {-96, 208, -272}, {96, 224, -240}, {96, 208, -272}},
     {0, 2767, -3020},
     {0x503F, 0x573F, 0x501F, 0x571F}                                                                                             },
    {2,
     {{-96, 64, -272}, {96, 64, -272}, {-96, 208, -272}, {96, 208, -272}},
     {0, 0, -ONE},
     {0x6D3E, 0x6D20, 0x583E, 0x5820}                                                                                             },
    {2,
     {{-288, 224, -240}, {-256, 208, -272}, {-96, 224, -240}, {-96, 208, -272}},
     {0, 2767, -3020},
     {0x505E, 0x5757, 0x503F, 0x573F}                                                                                             },
    {2,
     {{288, 224, -240}, {96, 224, -240}, {256, 208, -272}, {96, 208, -272}},
     {0, 2767, -3020},
     {0x5001, 0x501F, 0x5708, 0x571F}                                                                                             },
    {2,
     {{-288, 224, -240}, {-288, 64, -240}, {-256, 208, -272}, {-256, 64, -272}},
     {-2572, 0, -3188},
     {0x505F, 0x6B5F, 0x5758, 0x6B58}                                                                                             },
    {2,
     {{288, 224, -240}, {256, 208, -272}, {288, 64, -240}, {256, 64, -272}},
     {2572, 0, -3188},
     {0x5000, 0x5707, 0x6D00, 0x6D07}                                                                                             },
    {2,
     {{-96, 208, -272}, {-256, 208, -272}, {-96, 64, -272}, {-256, 64, -272}},
     {0, 0, -ONE},
     {0x583E, 0x5857, 0x6D3E, 0x6D57}                                                                                             },
    {2,
     {{96, 208, -272}, {96, 64, -272}, {256, 208, -272}, {256, 64, -272}},
     {0, 0, -ONE},
     {0x5820, 0x6D20, 0x5808, 0x6D08}                                                                                             },
    {2,
     {{-288, 64, -240}, {-288, -64, -240}, {-256, 64, -272}, {-256, -64, -272}},
     {-2572, 0, -3188},
     {0x6B5F, 0x7F5F, 0x6B58, 0x7F58}                                                                                             },
    {2,
     {{288, 64, -240}, {256, 64, -272}, {288, -64, -240}, {256, -64, -272}},
     {2572, 0, -3188},
     {0x6D00, 0x6D07, 0x8000, 0x8007}                                                                                             },
    {2,
     {{-96, 64, -272}, {-96, -64, -272}, {96, 64, -272}, {96, -64, -272}},
     {0, 0, -ONE},
     {0x6D3E, 0x7E3E, 0x6D20, 0x7E20}                                                                                             },
    {2,
     {{-96, -208, -240}, {96, -208, -240}, {-96, -176, -272}, {96, -176, -272}},
     {0, -2767, -3020},
     {0x973E, 0x971F, 0x903E, 0x901F}                                                                                             },
    {2,
     {{-288, -208, -240}, {-96, -208, -240}, {-256, -176, -272}, {-96, -176, -272}},
     {0, -2767, -3020},
     {0x975F, 0x973E, 0x9058, 0x903E}                                                                                             },
    {2,
     {{288, -208, -240}, {256, -176, -272}, {96, -208, -240}, {96, -176, -272}},
     {0, -2767, -3020},
     {0x9700, 0x9007, 0x971F, 0x901F}                                                                                             },
    {2,
     {{-288, -208, -240}, {-256, -176, -272}, {-288, -64, -240}, {-256, -64, -272}},
     {-2572, 0, -3188},
     {0x975F, 0x8F58, 0x7F5F, 0x7F58}                                                                                             },
    {2,
     {{288, -208, -240}, {288, -64, -240}, {256, -176, -272}, {256, -64, -272}},
     {2572, 0, -3188},
     {0x9600, 0x8000, 0x8F07, 0x8007}                                                                                             },
    {2,
     {{-256, 64, -272}, {-256, -64, -272}, {-96, 64, -272}, {-96, -64, -272}},
     {0, 0, -ONE},
     {0x6D57, 0x7E57, 0x6D3E, 0x7E3E}                                                                                             },
    {2,
     {{256, 64, -272}, {96, 64, -272}, {256, -64, -272}, {96, -64, -272}},
     {0, 0, -ONE},
     {0x6D08, 0x6D20, 0x7E08, 0x7E20}                                                                                             },
    {2,
     {{-256, -64, -272}, {-256, -176, -272}, {-96, -64, -272}, {-96, -176, -272}},
     {0, 0, -ONE},
     {0x7E57, 0x8F57, 0x7E3E, 0x8F3E}                                                                                             },
    {2,
     {{-96, -64, -272}, {-96, -176, -272}, {96, -64, -272}, {96, -176, -272}},
     {0, 0, -ONE},
     {0x7E3E, 0x8F3E, 0x7E20, 0x8F20}                                                                                             },
    {2,
     {{256, -64, -272}, {96, -64, -272}, {256, -176, -272}, {96, -176, -272}},
     {0, 0, -ONE},
     {0x7E08, 0x7E20, 0x8F08, 0x8F20}                                                                                             },
    {2,
     {{64, -112, -144}, {64, 32, -144}, {64, -112, -224}, {64, 32, -224}},
     {ONE, 0, 0},
     {0x718E, 0x7177, 0x618E, 0x6177}                                                                                             },
    {2,
     {{64, 32, -144}, {64, 176, -144}, {64, 32, -224}, {64, 176, -224}},
     {ONE, 0, 0},
     {0x7177, 0x7160, 0x6177, 0x6160}                                                                                             },
    {2,
     {{-64, -112, -144}, {64, -112, -144}, {-64, -112, -224}, {64, -112, -224}},
     {0, -ONE, 0},
     {0x72A7, 0x7290, 0x60A7, 0x6090}                                                                                             },
    {2,
     {{64, -112, 0}, {64, -112, -144}, {-64, -112, 0}, {-64, -112, -144}},
     {0, -ONE, 0},
     {0x8F90, 0x7290, 0x8FA7, 0x72A7}                                                                                             },
    {2, {{64, -112, 0}, {64, 32, 0}, {64, -112, -144}, {64, 32, -144}},              {ONE, 0, 0}, {0x8E8E, 0x8E77, 0x718E, 0x7177}},
    {2, {{64, 32, 0}, {64, 176, -112}, {64, 32, -144}, {64, 176, -144}},             {ONE, 0, 0}, {0x8E77, 0x7760, 0x7177, 0x7160}},
    {2,
     {{192, 0, -112}, {192, 112, -112}, {192, 0, -144}, {192, 112, -144}},
     {ONE, 0, 0},
     {0x85D5, 0x85C4, 0x80D5, 0x80C4}                                                                                             },
    {2,
     {{96, 112, -144}, {96, 0, -144}, {192, 112, -144}, {192, 0, -144}},
     {0, 0, -ONE},
     {0x70C4, 0x70D4, 0x7FC4, 0x7FD4}                                                                                             },
    {2,
     {{-96, 112, -144}, {-192, 112, -144}, {-96, 0, -144}, {-192, 0, -144}},
     {0, 0, -ONE},
     {0x70C4, 0x7FC4, 0x70D5, 0x7FD5}                                                                                             },
    {2,
     {{192, 0, -112}, {192, 0, -144}, {192, -80, -112}, {192, -80, -144}},
     {ONE, 0, 0},
     {0x85D5, 0x80D5, 0x85E1, 0x80E1}                                                                                             },
    {2,
     {{192, -80, -112}, {192, -80, -144}, {96, -80, -112}, {96, -80, -144}},
     {0, -ONE, 0},
     {0x7FE7, 0x7FE2, 0x70E7, 0x70E2}                                                                                             },
    {2,
     {{192, 0, -144}, {96, 0, -144}, {192, -80, -144}, {96, -80, -144}},
     {0, 0, -ONE},
     {0x7FD4, 0x70D4, 0x7FE1, 0x70E1}                                                                                             },
    {2,
     {{-192, -80, -112}, {-96, -80, -112}, {-192, -80, -144}, {-96, -80, -144}},
     {0, -ONE, 0},
     {0x70E7, 0x7FE7, 0x70E2, 0x7FE2}                                                                                             },
    {2,
     {{-192, 0, -144}, {-192, -80, -144}, {-96, 0, -144}, {-96, -80, -144}},
     {0, 0, -ONE},
     {0x7FD5, 0x7FE1, 0x70D5, 0x70E1}                                                                                             },
    {2,
     {{192, 0, -144}, {160, 0, -224}, {192, -64, -144}, {160, -64, -224}},
     {3759, 0, -1627},
     {0x4F00, 0x4000, 0x4F0B, 0x400B}                                                                                             },
    {2,
     {{192, -64, -144}, {160, -64, -224}, {128, -64, -144}, {128, -64, -224}},
     {0, -ONE, 0},
     {0x4F0E, 0x4015, 0x4F1B, 0x401B}                                                                                             },
    {2,
     {{-192, -64, -144}, {-128, -64, -144}, {-160, -64, -224}, {-128, -64, -224}},
     {0, -ONE, 0},
     {0x4F0E, 0x4F1B, 0x4015, 0x401B}                                                                                             },
    {2,
     {{192, 112, -144}, {160, 112, -224}, {192, 64, -144}, {160, 64, -224}},
     {3757, -29, -1631},
     {0x4F00, 0x4000, 0x4F0B, 0x400B}                                                                                             },
    {2,
     {{192, 64, -144}, {160, 64, -224}, {128, 64, -144}, {128, 64, -224}},
     {0, -ONE, 0},
     {0x4F0E, 0x4015, 0x4F1B, 0x401B}                                                                                             },
    {2,
     {{-32, -176, -32}, {32, -176, -32}, {-32, -224, -144}, {32, -224, -144}},
     {0, -3596, 1962},
     {0x60FF, 0x6BFF, 0x60EA, 0x6BEA}                                                                                             },
    {2,
     {{32, -112, 0}, {32, -112, -144}, {32, -176, -32}, {32, -224, -144}},
     {ONE, 0, 0},
     {0x8EA8, 0x72A8, 0x88B5, 0x72C2}                                                                                             },
    {2,
     {{-32, -224, -144}, {32, -224, -144}, {-32, -224, -224}, {32, -224, -224}},
     {0, -ONE, 0},
     {0x60E9, 0x6BE9, 0x60D8, 0x6BD8}                                                                                             },
    {2,
     {{32, -112, -144}, {32, -112, -224}, {32, -224, -144}, {32, -224, -224}},
     {ONE, 0, 0},
     {0x72A8, 0x61A8, 0x72C2, 0x61C2}                                                                                             },
    {2,
     {{-32, -112, -224}, {-32, -224, -224}, {32, -112, -224}, {32, -224, -224}},
     {0, 0, -ONE},
     {0x60C4, 0x60D7, 0x6BC4, 0x6BD7}                                                                                             },
    {2,
     {{-256, 208, -368}, {-256, 208, -272}, {-96, 208, -368}, {-96, 208, -272}},
     {0, -ONE, 0},
     {0x50AF, 0x5FAF, 0x5097, 0x5F97}                                                                                             },
    {2,
     {{-96, 208, -368}, {-96, 208, -272}, {96, 208, -368}, {96, 208, -272}},
     {0, -ONE, -17},
     {0x5097, 0x5F97, 0x5078, 0x5F78}                                                                                             },
    {2,
     {{256, 208, -368}, {96, 208, -368}, {256, 208, -272}, {96, 208, -272}},
     {10, -ONE, 0},
     {0x5060, 0x5078, 0x5F60, 0x5F78}                                                                                             },
    {2,
     {{-64, -208, -32}, {-64, -144, -32}, {-64, -208, -144}, {-64, -144, -144}},
     {ONE, 0, 0},
     {0x97FF, 0x97F4, 0x81FF, 0x81F4}                                                                                             },
    {2,
     {{64, -208, -32}, {64, -144, -32}, {64, -208, -144}, {64, -144, -144}},
     {ONE, 0, 0},
     {0x97F3, 0x97E8, 0x81F3, 0x81E8}                                                                                             },
    {2,
     {{-32, -224, 0}, {32, -224, 0}, {-32, -176, -32}, {32, -176, -32}},
     {0, -1706, -3724},
     {0x5FE7, 0x5FD8, 0x50E7, 0x50D8}                                                                                             },
    {2,
     {{-256, 64, -272}, {-256, 208, -272}, {-256, 64, -368}, {-256, 208, -368}},
     {ONE, 0, 0},
     {0x5FC5, 0x5FB0, 0x50C5, 0x50B0}                                                                                             },
    {2,
     {{-256, -64, -272}, {-256, 64, -272}, {-256, -64, -368}, {-256, 64, -368}},
     {ONE, 0, 0},
     {0x5FD7, 0x5FC5, 0x50D7, 0x50C5}                                                                                             },
    {2,
     {{-64, -144, -240}, {-64, -208, -240}, {-64, -144, -144}, {-64, -208, -144}},
     {ONE, 0, 0},
     {0x6CF4, 0x6CFF, 0x81F4, 0x81FF}                                                                                             },
    {2,
     {{64, -144, -240}, {64, -208, -240}, {64, -144, -144}, {64, -208, -144}},
     {ONE, 0, 0},
     {0x6CE8, 0x6CF3, 0x81E8, 0x81F3}                                                                                             },
};

PanelPiece g_AreaDefTarget1[AREA167_DEF_TARGET_1_COUNT] = {
    {2,
     {{192, -112, 0}, {192, -112, -32}, {160, -208, 0}, {160, -208, -32}},
     {3831, -1450, 0},
     {0x9560, 0x9060, 0x9577, 0x9077}                                                                                           },
    {2,
     {{160, -208, 0}, {160, -208, -32}, {96, -176, 0}, {96, -176, -32}},
     {-1650, -3749, 0},
     {0x9578, 0x9078, 0x9587, 0x9087}                                                                                           },
    {2,
     {{-160, -208, 0}, {-96, -176, 0}, {-160, -208, -32}, {-96, -176, -32}},
     {1650, -3749, 0},
     {0x3587, 0x3578, 0x3087, 0x3078}                                                                                           },
    {2, {{192, 0, 0}, {192, 112, 0}, {192, 0, -32}, {192, 112, -32}},             {ONE, 0, 0},  {0xAD77, 0xAD60, 0xA877, 0xA860}},
    {2,
     {{128, 112, -32}, {128, 0, -32}, {192, 112, -32}, {192, 0, -32}},
     {0, 0, -ONE},
     {0x9860, 0x9878, 0xA760, 0xA778}                                                                                           },
    {2,
     {{-128, 112, -32}, {-192, 112, -32}, {-128, 0, -32}, {-192, 0, -32}},
     {0, 0, -ONE},
     {0x4760, 0x3860, 0x4776, 0x3876}                                                                                           },
    {2, {{192, 0, 0}, {192, 0, -32}, {192, -112, 0}, {192, -112, -32}},           {ONE, 0, 0},  {0xAD77, 0xA877, 0xAD8F, 0xA88F}},
    {2,
     {{96, -176, -32}, {160, -208, -32}, {128, -112, -32}, {192, -112, -32}},
     {0, 0, -ONE},
     {0x909F, 0x9CA5, 0x9790, 0xA790}                                                                                           },
    {2,
     {{192, 0, -32}, {128, 0, -32}, {192, -112, -32}, {128, -112, -32}},
     {0, 0, -ONE},
     {0xA778, 0x9878, 0xA78F, 0x988F}                                                                                           },
    {2,
     {{-96, -176, -32}, {-128, -112, -32}, {-160, -208, -32}, {-192, -112, -32}},
     {0, 0, -ONE},
     {0x4F9F, 0x4890, 0x42A5, 0x3890}                                                                                           },
    {2,
     {{-192, 0, -32}, {-192, -112, -32}, {-128, 0, -32}, {-128, -112, -32}},
     {0, 0, -ONE},
     {0x3876, 0x388F, 0x4776, 0x478F}                                                                                           },
    {2,
     {{-96, -176, 0}, {-128, -112, 0}, {-96, -176, -32}, {-128, -112, -32}},
     {3562, 2023, 0},
     {0x3577, 0x3560, 0x3077, 0x3060}                                                                                           },
    {2,
     {{-128, 112, 0}, {-128, 112, -32}, {-128, 0, 0}, {-128, 0, -32}},
     {ONE, 0, 0},
     {0x4D60, 0x4D60, 0x4B78, 0x4878}                                                                                           },
    {2,
     {{-128, -112, 0}, {-128, 0, 0}, {-128, -112, -32}, {-128, 0, -32}},
     {ONE, 0, 0},
     {0x4D8F, 0x4D78, 0x488F, 0x4878}                                                                                           },
    {2,
     {{192, 112, -32}, {160, 112, -80}, {192, 0, -32}, {160, 0, -80}},
     {3482, 0, -2157},
     {0x9CA8, 0x90A8, 0x9CBF, 0x90BF}                                                                                           },
    {2, {{192, 0, -32}, {160, 0, -80}, {128, 0, -32}, {128, 0, -80}},             {0, -ONE, 0}, {0x9CC0, 0x90C6, 0x9CCB, 0x90CB}},
    {2,
     {{192, 0, -32}, {160, 0, -80}, {192, -112, -32}, {160, -112, -80}},
     {3482, 0, -2157},
     {0x4F20, 0x4020, 0x4F3F, 0x403F}                                                                                           },
    {2,
     {{-192, 0, -32}, {-160, 0, -80}, {-192, -112, -32}, {-160, -112, -80}},
     {-3482, 0, -2157},
     {0x4F20, 0x4020, 0x4F3F, 0x403F}                                                                                           },
};

AreaDefRow g_AreaDefRows[AREA167_DEF_ROWS_COUNT] = {
    {{55, 1, 1, 8},  g_AreaDefTarget0},
    {{18, 1, 1, 16}, g_AreaDefTarget1},
    {{70, 0, 1, 8},  g_AreaDefTarget2}
};

u8 g_AreaRoutePoints[AREA167_ROUTE_POINTS_BYTES] = {
    0,   0,   96,  0,   240, 254, 160, 255, 240, 255, 240, 254, 96, 0,  240, 255, 240, 254, 0,
    0,   192, 255, 240, 254, 160, 255, 96,  0,   240, 254, 96,  0,  96, 0,   240, 254, 0,   0,
    192, 255, 224, 255, 176, 255, 96,  0,   224, 255, 80,  0,   96, 0,  224, 255, 0,   0};

PORT(const)
Callback g_AreaSteps[AREA167_STEPS_COUNT] = {Area_MyriaWorkersSelectLowerLiftFloor,
                                             Area_MyriaWorkersSelectMidLiftFloor,
                                             Area_MyriaWorkersSelectUpperLiftFloor,
                                             Area_AnswerStartScript,
                                             Area_AnswerStartScript2,
                                             Area_MyriaWorkersSetSceneMode2,
                                             Area_EndCutscene,
                                             Area_MyriaWorkersPlaceTwoFloorLift,
                                             Area_MyriaWorkersRevealTwoFloorLift,
                                             Area_MyriaWorkersSkipScriptUnlessFlag75,
                                             Area_MyriaWorkersPlaceThreeFloorLift,
                                             Area_MyriaWorkersRevealThreeFloorLift,
                                             Area_MyriaStationWorkersSkipByCellType,
                                             Area_ActorPlaceAtFocus,
                                             Area_SetSceneMode1,
                                             Area_MyriaWorkersSetSceneMode16};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[11],
                       &g_AreaScripts14[41],
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       9,
                       5,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[5],
                       Area_MyriaWorkersInit};

/* D_801F68B4 */
u8 g_AreaMyriaWorkersSwitchTriggers[AREA167_MYRIA_WORKERS_SWITCH_TRIGGERS_BYTES] = {42, 52, 7, 71};
