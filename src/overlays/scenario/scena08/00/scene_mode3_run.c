#include "scena08_00.h"
#include "menu/save_data.h"

/* Runs the scene script one step per frame, keyed on g_ScenarioState.step. */
/* func_801FB270 */
MATCH void Scene_RunMineDragon(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            *(u32*)g_ScriptVars = 0;
            Scene_SetupParty(6);
            g_AreaScrollTargetX      = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY      = g_Game.members[0].pos.y.fixed;
            g_AreaCameraSpeed        = g_RouteSpeedScale[4] << 3;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_PartyPos.x.fixed      = g_AreaScrollTargetX;
            g_PartyPos.y.fixed      = g_AreaScrollTargetY;
            COORD_INT(g_PartyPos.z) = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
            Area_ScrollAdvance(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY));
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 2;
            break;
        case 2: {
            u8            slot;
            SpawnedActor* actor;

            if (g_ScriptVars[0] != 5) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if (slot != 0xFF) {
                actor               = &g_SpawnedActors[slot];
                actor->pos.x.fixed  = TO_COORD_HALF(21);
                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x51;
                actor->header.mode  = 0;
                actor->pos.y.fixed  = TO_COORD_HALF(65);
                actor->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, TO_COORD_HALF(65)));
            }
            g_ScenarioState.sub_step = 3;
            break;
        }
        case 3:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            g_ScenarioState.timer    = 32;
            g_ScenarioState.sub_step = 4;
            SND_StartDecrescendo(g_SelectionSepSlots[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                 ((u8*)g_SelectionSequences)[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                 BGM_CUE_LEVEL_DEFAULT, 0x20);
            break;
        case 4:
            if (g_ScenarioState.timer-- != 0) {
                break;
            }
            g_ScriptVars[0]++;
            Game_BattleStartEncounter(0x1C8000, 0x418000, 0x20);
            SND_SeqStop(g_SelectionSepSlots[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                        g_SelectionSequences[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE]);
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            g_ScenarioState.timer    = 97;
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScenarioState.timer-- == 0) {
                g_ScenarioState.timer = 32;
                g_ScriptVars[0]++;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScenarioState.timer-- == 0) {
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0A));
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (g_UIWindowEffectBusy != 0) {
                break;
            }
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (g_ScriptVars[0] != 0x17) {
                break;
            }
            g_AreaDrawFlags = 0;
            SND_BGMPause(0x6C);
            UI_MessageStartArea(MSG_SCENA08_018);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            SND_BGMResume(0x6C);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0B));
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] != 0x19) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_DRAGON_ZOMBIE);
            g_ScenarioState.sub_step = 13;
            break;
        case 14:
            EMI_ArchiveLoad(EMI_SLOT_A108SE2);
            while (EMI_IsReady() == 0) {
                Area_RunLoadingFrame();
                SYS_ThreadWait(1);
            }
            Scene_SetupParty(7);
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 15;
            break;
        case 15: {
            SpawnedActor* record;
            u8            slot;

            if (g_ScriptVars[0] != 0x23) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if (slot != 0xFF) {
                record               = &g_SpawnedActors[slot];
                record->header.flags = ACTOR_FLAG_IN_USE;
                record->type         = 0x63;
            }
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 16;
            break;
        }
        case 16:
            if (g_ScenarioState.timer-- != 0) {
                break;
            }
            SND_BGMPlay(0x6D, BGM_CUE_LEVEL_DEFAULT, 0x10);
            g_ScenarioState.timer = 10;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if (g_ScenarioState.timer-- == 0) {
                g_ScenarioState.sub_step = 18;
            }
            break;
        case 18:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            SYS_SetFlag((u8*)&g_SaveData.found_genes, 3);
            SYS_SetFlag((u8*)&g_SaveData.found_genes, 0x10);
            SYS_SetFlag(g_SceneFlags, 4);
            g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C88[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
