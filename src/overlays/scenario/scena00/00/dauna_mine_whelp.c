/* scena00: dauna mine whelp. */
#include "scena00_00.h"

/* func_801FA7D8 */
MATCH void Scene_RunWhelpAwakening(void) {
    u32  bit;
    u8   id;
    u8   value;
    u16* accum;
    s32  distance;
    s32  delta;

    if (((g_ScenarioState.sub_step - 4) < 3U) && ((g_FrameCount & 0xFu) == 0u)) {
        bit             = (1 << (RANDOM_MOD(3)));
        g_ScriptVars[3] = bit;
        if ((bit & BYTE_MASK) >= 2u) {
            g_ScriptVar2 += 0x10;
        }
    }

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_GameFlags |= 0x80u;
            SYS_SetFlag(g_SceneFlags, 0u);
            SYS_SetFlag(g_SceneFlags, 1u);
            SYS_SetFlag(g_SceneFlags, 2u);
            SYS_SetFlag(g_SceneFlags, 3u);
            g_ScenarioState.timer    = 144u;
            g_ScenarioState.sub_step = 1u;
            return;

        case 1:
        case 2: {
            u16* counter;

            counter = &g_ScenarioState.timer;
            if (*counter != 0u) {
                g_AreaCameraOffsetZ = ((u32)*counter << 0x13 >> 0x10);
                (*counter)--;
                return;
            }
            g_AreaCameraRefreshCount = 2u;
            g_AreaCameraOffsetZ      = 0u;
            g_ScenarioState.sub_step = 3u;
            return;
        }

        case 3:
            if (g_ScriptVarsReq.byte == 0xCu) {
                g_ScenarioState.timer    = 60u;
                g_ScenarioState.sub_step = 4u;
                g_ScriptVar2             = 0u;
            }
            break;

        case 4: {
            u16* counter;
            u8*  fade;

            counter = &g_ScenarioState.timer;
            if (*counter != 0u) {
                (*counter)--;
            } else {
                u8* scene;

                g_ScenarioState.sub_step = 5u;
                scene                    = &g_ScriptVarsReq.byte;
                (*scene)++;
            }
            fade = &g_ScriptVar2;
            if (*fade == 0u) {
                break;
            }
            /* FAKE: table load after the fade decrement. */
            do {
                value = g_SceneQuakeOffsets[g_FrameCount & 0xFu];
            } while (0);
            (*fade)--;
            accum = &COORD_INT(g_AreaFocus.z);
            goto accumulate;
        }

        case 5: {
            /* FAKE: index copy stays in v0 across the schedule wall. */
            s32 index_raw;

            if (g_ScriptVarsReq.byte == 0x11u) {
                g_ScenarioState.timer    = 60u;
                g_ScenarioState.sub_step = 6u;
            }
            if (g_ScriptVar2 == 0u) {
                break;
            }
            /* FAKE: the index read gets its own statement and is locked, so the scheduler cannot hoist the accum address above it. */
            /* FAKE: the block holds the retail load order around the index read. */
            do {
                index_raw = g_FrameCount;
            } while (0);
            accum        = &COORD_INT(g_AreaFocus.z);
            g_ScriptVar2 = (g_ScriptVar2 - 1u);
            /* FAKE: the barrier is the schedule wall after the fade store. */
            FAKE_ORDER_FENCE();
            value = g_SceneQuakeOffsets[index_raw & 0xFu];
        }
        accumulate:
            {
                u16 acc;

                /* FAKE: accumulate load before the shift. */
                do {
                    acc = *accum;
                } while (0);
                delta  = (value << 0x18);
                *accum = (acc + (delta >> 0x16));
                return;
            }

        case 6: {
            u16* counter;
            u8*  scene;

            counter = &g_ScenarioState.timer;
            if (*counter != 0u) {
                (*counter)--;
                return;
            }
            id                          = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = id;
            if (id != 0xFFu) {
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x1Eu;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.x.fixed  = g_Game.members[0].pos.x.fixed;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.y.fixed  = g_Game.members[0].pos.y.fixed;
                distance = TO_COORD(Area_HeightSample(g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.x.fixed,
                                                      g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.y.fixed));
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.z.fixed = distance;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].draw_layer  = 0;
            }
            *counter                 = 0x84u;
            g_ScenarioState.sub_step = 7u;
            scene                    = &g_ScriptVarsReq.byte;
            (*scene)++;
            return;
        }

        case 7: {
            u16* counter;

            counter = &g_ScenarioState.timer;
            (*counter)--;
            if (*counter == 32u) {
                UI_ModeSet(UI_MODE_WHITE_OUT);
                g_ScenarioState.sub_step = 8u;
                return;
            }
            break;
        }

        case 8: {
            u16* counter;

            counter = &g_ScenarioState.timer;
            if (*counter != 0u) {
                (*counter)--;
                if (WINDOW_EFFECT_IDLE()) {
                    g_AreaDrawFlags = 0u;
                    return;
                }
            } else {
                g_ScriptVarsReq.byte     = 0x14u;
                *counter                 = 0x40u;
                g_ScenarioState.sub_step = 0xAu;
                return;
            }
            break;
        }

        case 9:
            if (g_ScriptVarsReq.byte == 0x14u) {
                SND_XAStreamNoop(0u, 1u);
                g_ScenarioState.timer    = 604u;
                g_ScenarioState.sub_step = 0xAu;
                return;
            }
            break;

        case 10: {
            u16* counter;

            counter = &g_ScenarioState.timer;
            if (*counter != 0u) {
                (*counter)--;
                return;
            }
            SYS_SetFlag(g_SceneFlags, 4u);
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_WHELP, TO_COORD(99), TO_COORD(17), FACING_RIGHT);
            g_GameRequestType        = UI_MODE_WHITE_IN;
            g_GameEntryMode          = GAME_NONE;
            g_ScenarioState.sub_step = 0xBu;
            return;
        }

        case 11:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVarsReq.byte     = 1u;
                g_ScenarioState.sub_step = 0xCu;
                return;
            }
            break;

        case 12:
            if ((g_ScriptVarsReq.byte == 4u) && (EMI_IsReady() != 0)) {
                SND_BGMPlay(3u, 0x69, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 0xDu;
                return;
            }
            break;

        case 13:
            if (g_ScriptVarsReq.byte == 5u) {
                g_ScenarioState.timer    = 32u;
                g_ScenarioState.sub_step = 0xEu;
                return;
            }
            break;

        case 14: {
            u16* counter;
            u16  count;
            s32* pos;

            counter = &g_ScenarioState.timer;
            count   = *counter;
            if (count != 0u) {
                pos = &g_Actors[2].pos.x.fixed;
                *pos += (s8)g_SceneQuakeOffsets[count & 0xFu] << 11;
                delta    = (((s8)g_SceneQuakeOffsets[count & 0xFu])) << 11;
                *counter = (count - 1u);
                g_Actors[2].pos.y.fixed -= delta;
                return;
            }
            g_ScenarioState.sub_step = 0xFu;
            return;
        }

        case 15:
            if (g_ScriptVarsReq.byte == 7u) {
                Game_BattleStartEncounter(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 1u);
                Game_BattleStartScripted(BATTLE_ENC_GARY_MOGU);
                SYS_SetFlag(g_SceneFlags, 5u);
                g_ScenarioState.sub_step = 0x10u;
                return;
            }
            break;

        case 17: {
            u8* scene;

            scene = &g_ScriptVarsReq.byte;
            (*scene)++;
            Game_ClearScriptActive();
            Scene_SetupParty(6u);
            g_ScenarioState.step     = 0u;
            g_ScenarioState.sub_step = 0u;
            break;
        }

        default:
            break;
    }
}

/* func_801FAF6C */
MATCH void Scene_RunWhelpEscape(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = g_SceneWhelpRoomSteps[g_GameArea.cell_type];
            break;

        case 10:
            Game_SetScriptActive();
            Scene_SetupParty(3);
            SYS_SetFlag(g_SceneFlags, 7);
            g_ScenarioState.sub_step = 0xB;
            break;

        case 11:
            if (g_ScriptVarsReq.byte == 0xB) {
                Game_BattleStartEncounter(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 4);
                Game_BattleStartScripted(BATTLE_ENC_MINER_ENGINEER);
                g_ScenarioState.sub_step = 0xC;
            }
            break;

        case 13:
            g_ScriptVarsReq.byte++;
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;

        case 20:
            if (g_PartyLeaderMode[0] != 2) {
                Game_SetScriptActive();
                Scene_SetupParty(4);
                SYS_SetFlag(g_SceneFlags, 8);
                g_ScenarioState.sub_step = 0x15;
            }
            break;

        case 21:
            if (g_ScriptVarsReq.byte == 5) {
                Game_BattleStartEncounter(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 5);
                Game_BattleStartScripted(BATTLE_ENC_ENGINEER_FOREMAN);
                g_ScenarioState.sub_step = 0x16;
            }
            break;

        case 30:
            if (g_PartyLeaderMode[0] != 2) {
                Game_SetScriptActive();
                Scene_SetupParty(5);
                SYS_SetFlag(g_SceneFlags, 9);
                g_ScenarioState.sub_step = 0x1F;
            }
            break;

        case 31:
            if (g_ScriptVarsReq.byte == 4) {
                Game_BattleStartEncounter(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 6);
                Game_BattleStartScripted(BATTLE_ENC_MINER_FOREMAN);
                g_ScenarioState.sub_step = 0x20;
            }
            break;

        case 23:
        case 33:
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            g_ScriptVarsReq.byte++;
            break;

        case 50:
            Game_RequestAreaChange(AREA_ID_TITLE_INTRO, TO_COORD(4), TO_COORD(36), FACING_UP);
            g_GamePrevSelection      = 4;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D6C[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
