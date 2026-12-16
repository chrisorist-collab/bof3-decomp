/* The update, overlay load and return of the shop, fishing, ability menu and shisu modes. */
#include "engine/game/00/game_00.h"

static inline void Game_RunMapLoadHandshake(void) {
    SYS_ThreadWait(1U);
    SYS_ThreadWait(1U);
    g_EmiStreamFlags = 0x20;
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    while (EMI_IsReady() == 0) {
        SYS_ThreadWait(1U);
    }
    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    if (WINDOW_EFFECT_BUSY()) {
        do {
            Area_RunLoadingFrame();
            SYS_ThreadWait(1U);
        } while (WINDOW_EFFECT_BUSY());
    }
    g_GameMode          = GAME_MODE_FIELD;
    g_GameEntrySubstate = 0;
    g_GameRequest       = GAME_REQUEST_IDLE;
    Area_RunFrame();
}

/* func_80198234 */
MATCH void Game_ShopUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_GameShopStepHandlers;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_80198270 */
MATCH void Game_ShopLoadOverlay(void) {
    Actor* work;
    u16*   substate;

    if (g_MenuFontParam >= 0) {
        work = &g_Actors[g_MenuFontParam];
        SELF_SET(work);
        if (work->args[0] == 9) {
            g_GameMode          = GAME_MODE_FIELD;
            g_GameEntrySubstate = 0u;
            g_GameRequest       = GAME_REQUEST_IDLE;
            if (!(work->option_flags & ACTOR_OPT_ROUTE_LOCKED)) {
                work->direction = work->target_direction;
                Script_DispatchSelector(SELF(Actor)->direction);
                work->interaction_flags = (work->interaction_flags | ACTOR_INTERACTION_MOVING);
            }
            work->interaction_flags = (work->interaction_flags & ~ACTOR_INTERACTION_SCRIPT_PENDING);
            g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            Area_RunFrame();
            return;
        }
    }
    EMI_ArchiveLoad(EMI_SLOT_SHOP);
    while (EMI_IsReady() == 0) {
        Area_RunLoadingFrame();
        SYS_ThreadWait(1u);
    }
    GFX_PaletteCopy(1u);
    GFX_PaletteCopy(2u);
    g_GfxPalettePending = 1u;
    Area_RunFrame();
    substate = &g_GameEntrySubstate;
    *substate += 1;
}

/* func_801983D8 */
MATCH void Game_ShopReturn(void) {
    g_EmiStreamFlags = 0x20;
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    while (EMI_IsReady() == 0) {
        Area_RunLoadingFrame();
        SYS_ThreadWait(1u);
    }
    if (g_GameRequestFlags & AREA_LOAD_FLAG_FAIRY_VILLAGE) {
        EMI_ArchiveLoad(EMI_SLOT_COMMU00);
        while (EMI_IsReady() == 0) {
            Area_RunLoadingFrame();
            SYS_ThreadWait(1u);
        }
        Fairy_RollType8Labels();
    }
    g_GameMode          = GAME_MODE_FIELD;
    g_GameEntrySubstate = 0u;
    g_GameRequest       = GAME_REQUEST_IDLE;
    Area_RunFrame();
}

/* func_801984AC */
MATCH void Game_FishingUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_GameFishingStepHandlers;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_801984E8 */
MATCH void Game_FishingEnd(void) {
    RECT rect;
    u32* fishing_sessions = &g_FishingSessions;

    *fishing_sessions = *fishing_sessions + 1;
    Fishing_SpawnFish();
    UI_ModeSet(UI_MODE_FADE_IN);
    Camera_Update();
    Area_SceneDraw();
    rect.w = 64;
    rect.x = 0;
    rect.h = 120;
    rect.y = (g_GfxBufferIndex * SCREEN_HEIGHT) + 80;
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 0x340, 0x100);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(DR_MOVE));
    Fishing_RunFrame();
    g_EncounterSteps = 0;
    g_GameRequest    = GAME_REQUEST_IDLE;
    {
        u16 substate   = g_GameEntrySubstate;
        u16 walk_flags = g_AreaWalkFlags;
        substate += 1;
        walk_flags &= 0xFFBF;
        g_Game.walk_flags   = walk_flags;
        g_GameEntrySubstate = substate;
    }
}

/* func_801985C8 */
MATCH void Game_FishingReturn(void) {
    u8 selection;

    g_EmiStreamFlags = 0x20;
    g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    while (EMI_IsReady() == 0) {
        Fishing_RunSceneFrame();
        SYS_ThreadWait(1);
    }
    selection = g_SaveData.snd_bgm_id;
    if (selection != GAME_NONE && g_GamePrevSelection != selection) {
        SND_StartDecrescendo(g_BGMTracks[selection].sep_slot, g_BGMTracks[selection].sequence, BGM_CUE_LEVEL_DEFAULT,
                             16);
    }
    UI_ModeSet(UI_MODE_FADE_OUT);
    while (WINDOW_EFFECT_BUSY()) {
        Fishing_RunSceneFrame();
        SYS_ThreadWait(1);
    }
    Game_RequestAreaChange(LOHU(g_GameLastAreaId), LOWU(g_GameLastX), LOWU(g_GameLastY), FACING_DOWN_RIGHT);
    selection = g_SaveData.snd_bgm_id;
    if (selection != GAME_NONE && g_GamePrevSelection != selection) {
        SND_SeqStop(g_BGMTracks[selection].sep_slot, g_BGMTracks[selection].sequence);
    }
    g_GameMode          = GAME_MODE_AREA_LOAD;
    g_GameEntrySubstate = 0;
}

/* func_80198744 */
MATCH void Game_AbilityMenuUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_MenuAbilityOpen;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_80198780 */
MATCH void Game_AbilityMenuLoad(void) {
    u16* ent;
    u16  ev;

    GAME_START_STREAM_AND_STAGE_PALETTE(EMI_SLOT_BATE);
}

/* func_8019883C */
MATCH void Game_AbilityMenuReturn(void) {
    Game_RunMapLoadHandshake();
}

/* func_80198904 */
MATCH void Game_ShisuUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_GameShisuStepHandlers;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_80198940 */
MATCH void Game_ShisuLoad(void) {
    u16* ent;
    u16  ev;

    GAME_START_STREAM_AND_STAGE_PALETTE(EMI_SLOT_SHISU);
}

/* func_801989FC */
MATCH void Game_ShisuReturn(void) {
    Game_RunMapLoadHandshake();
}
