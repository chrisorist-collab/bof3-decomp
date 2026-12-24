/* The scroll to the party, the return from battle and the camera look. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

static void Game_CameraLookEnd(void);

/* func_80197EFC */
MATCH void Game_ScrollToParty(void) {
    u16* state;

    Game_BattleScrollToLeader();
    Game_BattleRunPartyAnims();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    state = &g_GameEntrySubstate;
    (*state)++;
}

/* func_80197F48 */
MATCH void Game_ReturnFromBattle(void) {
    u8  changed;
    u8* flags;
    u8* sel;
    u32 i;

    changed = 0;
    if (g_AreaCameraMoving == 0 && EMI_IsReady() != 0) {
        g_AreaDrawMode = GFX_LAYER_FIELD_SCENE;
        HOOK_ONLINE_RESTORE_SAVE();
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        Game_BattlePlaceFieldMembers();
        flags            = &g_Battle.outcome.options;
        g_EncounterSteps = 0;
        if ((*flags & BATTLE_OPT_KEEP_SCROLL) == 0) {
            Area_ScrollAdvance(Area_HeightSample(g_AreaCamera.scroll_x.fixed, g_AreaCamera.scroll_y.fixed));
        }
        if ((*flags & BATTLE_OPT_KEEP_BGM) == 0 && (g_Battle.outcome.result & BATTLE_RESULT_NO_BGM) == 0 &&
            g_SaveData.snd_bgm_id != BGM_NONE) {
            for (i = 0; i < SND_SEQ_STATE_SIZE; i++) {
                D_80148A50[i] = D_8018E268[i];
            }
            sel = &g_SaveData.snd_bgm_id;
            SsSepReplay(g_SelectionEffectVoices[g_BGMTracks[*sel].sep_slot], g_BGMTracks[*sel].sequence);
            SND_SeqSetVolume((u16)(s8)(u8)g_SelectionEffectVoices[g_BGMTracks[*sel].sep_slot],
                             g_BGMTracks[*sel].sequence, 0, 0);
            SND_SeqFadeIn((u16)(s8)(u8)g_SelectionEffectVoices[g_BGMTracks[*sel].sep_slot], g_BGMTracks[*sel].sequence,
                          0x64, 8);
        }
        g_Battle.outcome.options = 0;
        g_Battle.encounter       = BATTLE_ENC_RANDOM;
        Area_EncounterRollThreshold(0);
        if (!HOOK_ONLINE_BATTLE_USED_GUEST()) Game_UpdatePostBattleProgress();
        changed = 1;
    }
    Game_BattleRunPartyAnims();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    if (changed != 0) {
        g_GameMode          = GAME_MODE_FIELD;
        g_GameEntrySubstate = 0;
        g_GameRequest       = GAME_REQUEST_IDLE;
        HOOK_ONLINE_BATTLE_RETURN();
    }
}

/* func_80198170 */
MATCH void Game_CameraLookUpdate(void) {
    if (g_GameEntrySubstate == 0) {
        Game_CameraOrbitByPad();
    } else {
        Game_CameraLookEnd();
    }
    Area_RunLoadingFrame();
}

/* func_801981B4 */
MATCH static void Game_CameraLookStep(void) {
    Game_CameraOrbitByPad();
}

/* func_801981D4 */
MATCH static void Game_CameraLookEnd(void) {
    Game_EaseCameraToRest();
    if (g_AreaCameraAngle.vx == -682 && g_AreaCameraAngle.vz == ANGLE_45) {
        g_SysThreads[0].tail.game_entry.request  = GAME_REQUEST_IDLE;
        g_SysThreads[0].tail.game_entry.state    = GAME_MODE_FIELD;
        g_SysThreads[0].tail.game_entry.substate = 0;
    }
}
