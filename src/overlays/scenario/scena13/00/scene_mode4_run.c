#include "scena13_00.h"
#include "engine/game/00/game_00.h"

static void Scene_PulseVoiceVolume(u16 phase);

/* func_801F9570 */
MATCH void Scene_RunFreighterArrival(void) {
    u8* state;

    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA13_018, 1);
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 0x10) {
                g_SceneActorSlot = Actor_SpawnAt(4, 5, g_CharIndicatorHeights[g_Game.members[0].chr.character_id],
                                                 g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed,
                                                 g_Game.members[0].pos.z.fixed);
                g_ScenarioState.sub_step = 11;
            }
            break;
        case 11:
            if (!(g_SpawnedActors[g_SceneActorSlot].header.flags & 1)) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0xD);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 20:
            g_ScriptVars[0] = 0;
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH_FREIGHTER, TO_COORD(12), TO_COORD(9) + COORD_HALF, FACING_RIGHT);
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (WINDOW_EFFECT_IDLE()) {
                Area_CellSetPalette(0xC, 9);
                SCENARIO_MESSAGE_WAIT(MSG_SCENA13_002, 22);
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 7) {
                g_ScenarioState.sub_step = 23;
                g_AreaTileRemainderY -= 0x400;
            }
            break;
        case 23:
            if (g_ScriptVars[0] == 8) {
                SYS_SetFlag(g_SceneFlags, 0xE);
                Game_RequestAreaChange(AREA_ID_URKAN_TAPA_WORLD_MAP, TO_COORD(36), TO_COORD(32),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GamePrevSelection      = GAME_NONE;
                g_GameRequestType        = UI_MODE_FADE_IN;
                g_ScenarioState.sub_step = 24;
            }
            break;
        case 24:
            if (WINDOW_EFFECT_IDLE()) {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA13_010, 25);
            }
            break;
        case 25:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[0] = 0;
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH_FREIGHTER, TO_COORD(16), TO_COORD(9) + COORD_HALF,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GamePrevSelection      = 0x5C;
                g_GameEntryMode          = UI_MODE_FADE_OUT;
                g_ScenarioState.sub_step = 26;
            }
            break;
        case 26:
            if (g_ScriptVars[0] == 0x18) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                SND_StartDecrescendo(0, 1, BGM_CUE_LEVEL_DEFAULT, 0x20);
                g_ScenarioState.sub_step = 27;
            }
            break;
        case 27:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                MESSAGE_START_WAIT(MSG_SCENA13_020);
                SND_SeqStop(0, 1);
                g_ScenarioState.sub_step = 28;
            }
            break;
        case 28:
            state = &g_GameRequest;
            if (*state != GAME_REQUEST_MESSAGE) {
                SYS_ThreadWait(1);
                *state                   = 6;
                g_ScenarioState.sub_step = 29;
            }
            break;
        case 29:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVars[0] = 0;
                SYS_SetFlag(g_SceneFlags, 0xF);
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH_FREIGHTER, TO_COORD(16), TO_COORD(9) + COORD_HALF,
                                       FACING_RIGHT);
                g_GameRequestType        = GAME_NONE;
                g_GameEntryMode          = GAME_NONE;
                g_ScenarioState.sub_step = 30;
            }
            break;
        case 30:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 31;
            }
            break;
        case 31:
            if (WINDOW_EFFECT_IDLE()) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            }
            break;
    }
}

/* func_801F9A44 */
MATCH void Scene_RunRadioTuning(void) {
    u8   index;
    u32  angle;
    u32* angle_cell;
    u8*  progress;
    u16* countdown;

    switch (g_ScenarioState.sub_step) {
        case 0:
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            Scene_PulseVoiceVolume(g_PartyActor1AngleZ & 0xFFF);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            angle_cell                    = &g_PartyActor1AngleZ;
            angle                         = *angle_cell;
            LOH(g_ScratchPad.cells.bytes) = angle & 0xFFF;
            if (g_PadStates[0].held & PADLright) {
                angle += 0x10;
                *angle_cell = angle;
                Scene_PulseVoiceVolume(angle & ANGLE_MASK);
            } else if (g_PadStates[0].held & PADLleft) {
                angle -= 0x10;
                *angle_cell = angle;
                Scene_PulseVoiceVolume(angle & ANGLE_MASK);
            }
            if (g_PadStates[0].pressed & PADRdown) {
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3: {
            u32 turn = g_PartyActor1AngleZ & ANGLE_MASK;

            LOH(g_ScratchPad.cells.bytes) = turn;
            if (turn - 0x4A0 < 0x41) {
                g_ScenarioState.sub_step = 0xA;
            } else {
                g_ScenarioState.sub_step = 5;
            }
            break;
        }
        case 5:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 10));
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
            SND_BGMPlay(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_BOOST, 0x20);
            g_ScenarioState.timer    = 48;
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            countdown  = &g_ScenarioState.timer;
            *countdown = *countdown - 1;
            if (*countdown != 0) {
                break;
            }
            Game_ClearScriptActive();
            Scene_SetupParty(1);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 10:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 10));
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            countdown  = &g_ScenarioState.timer;
            *countdown = *countdown - 1;
            if (*countdown != 0) {
                break;
            }
            Scene_SetupParty(2);
            Area_CellSetPalette(0xA, 8);
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            index = Actor_FindFreeSpawned();
            if (index != GAME_NONE) {
                g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[index].type         = 0x7F;
                g_SpawnedActors[index].pos.x.fixed  = 0x98000;
                g_SpawnedActors[index].pos.y.fixed  = 0x68000;
                COORD_SET_INT(g_SpawnedActors[index].pos.z, 3840);
            }
            g_ScenarioState.timer    = 40;
            g_ScenarioState.sub_step = 0xD;
            break;
        case 13:
            countdown  = &g_ScenarioState.timer;
            *countdown = *countdown - 1;
            if (*countdown != 0) {
                break;
            }
            g_ScriptVars[0]          = 3;
            g_ScenarioState.sub_step = 0xE;
            break;
        case 14:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            SND_XAStartStream(5, 1);
            UI_MessageStartArea(MSG_SCENA13_005);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (SND_XAIsIdle() == 0) {
                break;
            }
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SND_BGMPlay(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_BOOST, 0x20);
            progress                 = &g_ScriptVars[0];
            g_ScenarioState.sub_step = 0x10;
            *progress                = *progress + 1;
            break;
        case 16:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x10);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801F9E70 */
MATCH static void Scene_PulseVoiceVolume(u16 phase) {
    s16 volume;
    s32 wave;

    wave   = rsin((phase - 0x4C0) >> 1);
    volume = ABS(wave) << 1;
    SpuSetVoiceVolume(0x11, volume, volume);
    SpuSetVoiceVolume(0x12, volume, volume);
    SpuSetVoiceVolume(0x13, volume, volume);
    wave   = rsin((phase - 0xCC0) >> 1);
    volume = ABS(wave) << 1;
    SpuSetVoiceVolume(0x10, volume, volume);
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D78[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
