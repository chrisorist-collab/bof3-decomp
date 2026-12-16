/* The walk into a battle: encounter turn, party sprites, archive load and entrance. */
#include "engine/game/00/game_00.h"

/* func_80197A60 */
MATCH void Game_BattleTurnToEncounter(void) {
    u16* state;

    Game_BattleQueueEncounterTurns();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    state = &g_GameEntrySubstate;
    (*state)++;
}

/* func_80197AA4 */
MATCH void Game_BattleLoadPartySprites(void) {
    u8            ready;
    volatile u16* coord_a;
    s32           sum;
    volatile u16* coord_b;
    s32           index;
    volatile u8*  flags;
    u16*          state;
    u16           count;
    s8            dy;
    s32           span;

    ready = Game_BattleLoadPartyScripts();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    if (ready != 0) {
        SND_SetBankLayout(1);
        flags = &g_Battle.outcome.options;
        if ((*flags & BATTLE_OPT_KEEP_CAMERA) == 0) {
            coord_a  = (u16*)&COORD_INT(g_AreaScrollTargetCoordX);
            index    = g_Battle.scroll_dir;
            *coord_a = *coord_a + s_BattleScrollCellSteps[index].x;
            dy       = s_BattleScrollCellSteps[index].y;
            FAKE_ORDER_FENCE(); /* FAKE: keeps the delta load before the span math. */
            span                    = g_EncounterAverageHeight;
            g_AreaCameraSpeed       = 0x40;
            span                    = span - g_AreaCameraHeight;
            g_AreaCameraHeightDelta = span >> 4;
            coord_b                 = (u16*)&COORD_INT(g_AreaScrollTargetCoordY);
            sum                     = *coord_b + dy;
            *coord_b                = sum;
        }
        if ((*flags & BATTLE_OPT_SKIP_SPRITES) == 0) {
            if (g_Battle.scroll_dir & 0x2) {
                EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_BPLU);
            } else {
                EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_BPLD);
            }
        }
        state                    = &g_GameEntrySubstate;
        count                    = *state;
        g_AreaDrawMode           = GFX_LAYER_BATTLE_SCENE;
        g_AreaCameraRefreshCount = 2;
        g_AreaBattleSortX        = g_Battle.scroll_dir & 0x1;
        count++;
        *state = count;
    }
}

/* func_80197C1C */
MATCH void Game_BattleWalkToEncounter(void) {
    u8   local_ready;
    u16* state;

    local_ready = Game_BattleWalkMembersIn();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    if (EMI_IsReady() && local_ready && g_AreaCameraMoving == 0) {
        state = &g_GameEntrySubstate;
        (*state)++;
    }
}

/* func_80197C94 */
MATCH void Game_BattleLoadArchive(void) {
    u16* state;
    u16  counter;
    u32  arg;
    u32  i;

    Party_BattlersBuild(PARTY_ORDER_BATTLE);
    Game_BattlePlaceMembers();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    if ((g_Battle.outcome.options & BATTLE_OPT_KEEP_BGM) == 0) {
        if (g_SaveData.snd_bgm_id != GAME_NONE) {
            SsSepPause(g_SelectionEffectVoices[g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot],
                       g_BGMTracks[g_SaveData.snd_bgm_id].sequence);
            for (i = 0; i < SND_SEQ_STATE_SIZE; i++) {
                D_8018E268[i] = D_80148A50[i];
            }
            SND_SeqStop(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot, g_BGMTracks[g_SaveData.snd_bgm_id].sequence);
        }
        g_EmiStreamFlags |= 0x40;
    }
    g_EmiPendingSequence = 0;
    g_EmiPendingSepSlot  = 0;
    if (BATTLE_IS_SCRIPTED()) {
        arg = g_BossArchiveSlots[s_BattleEncounters[g_Battle.encounter].boss_slot];
    } else if (g_ScenarioState.scenario_id < SCENARIO_ADULT_DAUNA) {
        arg = 6;
    } else {
        arg = 7;
    }
    EMI_ArchiveLoad(arg);
    UI_PanelResetTasks();
    state                        = &g_GameEntrySubstate;
    counter                      = *state;
    g_Battle.outcome.event_flags = 0;
    g_Battle.flags               = 0;
    g_Battle.phase.mode          = BATTLE_MODE_ENTRANCE;
    g_Battle.phase.step          = 0;
    g_Battle.phase.sub_step      = 0;
    g_Battle.ui_step             = 0;
    g_Battle.ui_mode             = 0;
    *state                       = counter + 1;
}

/* func_80197E54 */
MATCH void Game_BattleBeginEntrance(void) {
    u8   local_ready;
    u16* state;

    local_ready = Game_BattleIsPartyInPlace();
    Actor_RunInteractions();
    Area_RunLoadingFrame();
    if (EMI_IsReady() && local_ready) {
        g_AreaCameraSpeed            = 0;
        g_Battle.outcome.event_flags = 0;
        g_Battle.phase.mode          = BATTLE_MODE_ENTRANCE;
        g_Battle.phase.step          = 0;
        g_Battle.phase.sub_step      = 0;
        g_Battle.ui_step             = 0;
        g_Battle.ui_mode             = 0;
        g_Battle.party_count         = Party_CountOrder(PARTY_ORDER_BATTLE);
        state                        = &g_GameEntrySubstate;
        (*state)++;
    }
}
