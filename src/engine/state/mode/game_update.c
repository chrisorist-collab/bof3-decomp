/* The game mode updates: field, area load, camp menu, menu and battle. */
#include "engine/game/00/game_00.h"
#include "hooks/runtime.h"
#include "hooks/online.h"

/* func_80196F78 */
MATCH void Game_UpdateCampMenu(void) {
    const Callback* callbacks;

    g_GameMode          = GAME_MODE_NEW_GAME;
    g_GameEntrySubstate = 0u;
    SYS_ClearCurrentThread();
    UI_PanelResetTasks();

    while (1) {
        callbacks = g_GameCampMenuLoad;
        SYS_ThreadWait(1u);
        callbacks[g_GameMode]();
        UI_PanelUpdateTasks();
    }
}

/* func_80196FFC */
MATCH void Game_LoadCampMenu(void) {
    u16* ent;
    u16  ev;
    u8   pv;

    EMI_ArchiveLoad(EMI_SLOT_START);

    while (!EMI_IsReady()) {
        SYS_ThreadWait(1u);
    }

    GFX_PaletteReset();

    ent = (u16*)&g_GameMode;
    ev  = g_GfxPalettePending;
    pv  = ev;
    ev  = *ent;
    pv++;
    ev++;
    g_GfxPalettePending = pv;
    *ent                = ev;
}

/* func_80197068 */
MATCH void Game_UpdateMain(void) {
    const Callback* callbacks;

    g_GameMode          = 0u;
    g_GameEntrySubstate = 0u;
    SYS_ClearCurrentThread();
    UI_PanelResetTasks();

    while (1) {
        HOOK_ONLINE_DEBUG_TRAVEL_BOUNDARY();
        callbacks = g_GameModeHandlers;
        callbacks[g_GameMode]();
        Game_UpdateClock();
        HOOK_RESUME_SITE(HOOK_RESUME_GAME_LOOP);
        SYS_ThreadWait(1u);
    }
}

/* func_801970EC */
MATCH void Game_NewGame(void) {
    u16 area_id;
    u16 world_flags;
    u32 entry_x;
    u32 entry_y;
    u8  entry_facing;

    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    g_AreaDrawMode  = GFX_LAYER_FIELD_SCENE;
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    area_id                    = g_SaveAreaId;
    g_GameAreaId               = 0xFFFFu;
    world_flags                = g_AreaWalkFlags;
    entry_x                    = g_SaveEntryX;
    entry_y                    = g_SaveEntryY;
    entry_facing               = g_SaveEntryFacing;
    g_Game.action_cooldown     = 0u;
    g_AreaScrollMode           = 0u;
    g_AreaScrollStep           = 0u;
    g_ScrollActor.base.vars[0] = 0u;
    g_Battle.outcome.options   = 0u;
    g_Battle.encounter         = BATTLE_ENC_RANDOM;
    g_AreaDesertThirstSteps    = 0u;
    g_AreaDesertDrainCounter   = 0u;
    g_Game.walk_flags          = world_flags | (0x4000u | AREA_WALK_ENTRY_PENDING);
    Game_RequestAreaChange(area_id, entry_x, entry_y, entry_facing);

    /* ONLINE resumes have deliberately invalidated the previous runtime's
     * BGM. Keep the destination's native Area_SelectEntryMusic result rather
     * than replacing it with that invalidated (or stale) saved selection.
     * Offline save loading retains its original selection behavior. */
    if (LOWU(g_SaveData.play_clock) != 0u PORT(&& !HOOK_ONLINE_ACTIVE())) {
        g_GamePrevSelection = g_SaveData.snd_bgm_id;
    }

    g_SaveData.snd_bgm_id = BGM_NONE;
    g_GameMode            = GAME_MODE_AREA_LOAD;
}

/* func_801971E8 */
MATCH void Game_UpdateAreaLoad(void) {
    u16 area_id;
    u32 entry_x;
    u32 entry_y;
    u8  entry_facing;
    u16 world_flags;
    u16 final_world_flags;
    u8  ui_mode;
    s32 pending_world;

    area_id           = g_GameEntryAreaId;
    entry_x           = g_GameEntryPosX;
    world_flags       = g_AreaWalkFlags;
    entry_y           = g_GameEntryPosY;
    entry_facing      = g_GameEntryFacing;
    g_Game.walk_flags = world_flags & ~AREA_WALK_ENTRY_ACTIVE;
    PORT(if (HOOK_ONLINE_SPAWN_FAILED()) return;)
    Game_EnterArea(area_id, entry_x, entry_y, entry_facing);
    PORT(if (HOOK_ONLINE_SPAWN_FAILED()) return;)

    if (g_GameRequestFlags & AREA_LOAD_FLAG_FISHING) {
        g_GameMode = GAME_MODE_FISHING;
        return;
    }

    ui_mode = g_GameRequestType;
    if ((u8)(ui_mode + 2u) >= 2u) {
        UI_ModeSet(ui_mode);
        Area_WaitWindowEffect(1u);
        if (LOBU(g_GameRequestFlags) & 0x1u) {
            Area_RequestLinkAtCell(COORD_INT(g_AreaCamera.scroll_x), COORD_INT(g_AreaCamera.scroll_y));
        }
    } else if (ui_mode == 0xFEu) {
        g_AreaDrawFlags = 0u;
    }

    if (LOBU(g_GameRequestFlags) & 0x1u) {
        g_GameEntryMode = 10u;
    } else if (LOHU(g_GameAreaId) == AREA_ID_DESERT_OF_DEATH_MAP) {
        g_GameEntryMode = 20u;
    } else {
        g_GameEntryMode = UI_MODE_FADE_OUT;
    }

    pending_world = LOHU(g_GameAreaId);
    if (pending_world != AREA_ID_DESERT_OF_DEATH_MAP) {
        Area_EncounterRollThreshold(1u);
    }

    final_world_flags = g_AreaWalkFlags;
    g_GameRequest     = GAME_REQUEST_IDLE;
    g_GameMode        = GAME_MODE_FIELD;
    g_Game.walk_flags = final_world_flags & ~AREA_WALK_ENTRY_PENDING;
}

/* func_80197378 */
MATCH void Game_UpdateField(void) {
    u32* counter;

    Game_ScenarioUpdate();
    HOOK_ONLINE_BEFORE_FIELD();
    Area_RunFrame();
    HOOK_ONLINE_FIELD_REQUEST();

    switch (g_GameRequest) {
        case GAME_REQUEST_IDLE:
            break;
        case GAME_REQUEST_MENU:
            UI_ModeSet(UI_MODE_FAST_FADE_OUT);
            Area_WaitWindowEffect(0);
            g_GameMode          = GAME_MODE_MENU;
            g_GameEntrySubstate = 0;
            break;
        case GAME_REQUEST_MESSAGE:
            g_GameMode = GAME_MODE_MESSAGE;
            break;
        case GAME_REQUEST_BATTLE:
            g_Battle.phase.mode          = BATTLE_MODE_ENTRANCE;
            g_Battle.phase.step          = 0;
            g_Battle.phase.sub_step      = 0;
            g_Game.members[0].param.vars = 0;
            g_Game.members[1].param.vars = 0;
            g_Game.members[2].param.vars = 0;
            counter                      = &g_SaveData.battle_count;
            g_GameMode                   = GAME_MODE_BATTLE;
            g_GameEntrySubstate          = 0;
            (*counter)++;
            break;
        case GAME_REQUEST_CAMERA_LOOK:
            g_GameMode = GAME_MODE_CAMERA_LOOK;
            break;
        case GAME_REQUEST_AREA_CHANGE: {
            u8 selection;

            g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
            selection = g_SaveData.snd_bgm_id;
            if (selection != GAME_NONE && g_GamePrevSelection != selection) {
                SND_StartDecrescendo(g_BGMTracks[selection].sep_slot, g_BGMTracks[selection].sequence,
                                     BGM_CUE_LEVEL_DEFAULT, 16);
            }
            if (g_GameEntryMode != GAME_NONE) {
                UI_ModeSet(g_GameEntryMode);
                Area_WaitWindowEffect(0);
            }
            selection = g_SaveData.snd_bgm_id;
            if (selection != GAME_NONE && g_GamePrevSelection != selection) {
                SND_SeqStop(g_BGMTracks[selection].sep_slot, g_BGMTracks[selection].sequence);
            }
            g_GameMode = GAME_MODE_AREA_LOAD;
            break;
        }
        case GAME_REQUEST_SHOP:
            g_MenuStep.step     = 6;
            g_MenuFontParam     = -1;
            g_MenuStep.sub_step = 0;
            g_MenuStep.state    = 0;
            g_GameMode          = GAME_MODE_SHOP;
            g_GameEntrySubstate = 0;
            break;
        case GAME_REQUEST_ABILITY_MENU:
            g_GameMode          = GAME_MODE_ABILITY_MENU;
            g_GameEntrySubstate = 0;
            g_MenuStep.step     = 0;
            g_MenuStep.sub_step = 0;
            g_MenuStep.state    = 0;
            break;
        case GAME_REQUEST_SHISU:
            g_GameMode          = GAME_MODE_SHISU;
            g_GameEntrySubstate = 0;
            g_MenuStep.step     = 0;
            g_MenuStep.sub_step = 0;
            g_MenuStep.state    = 0;
            break;
        case GAME_REQUEST_SCENE_CAMERA:
            g_Game.indicator.header.flags = 1;
            g_Game.indicator.header.mode  = 0;
            g_Game.indicator.header.step  = 0;
            g_Game.indicator.vars[0]      = 0;
            g_Game.indicator.vars[1]      = 0;
            g_GameMode                    = GAME_MODE_SCENE_CAMERA;
            break;
    }
}

/* func_801975E4 */
MATCH void Game_MenuUpdate(void) {
    Callback* handlers;
    u16       state;

    handlers = (Callback*)g_GameMenuStepHandlers;
    state    = g_GameEntrySubstate;
    handlers[state]();
}

/* func_80197620 */
MATCH void Game_MenuLoad(void) {
    u8 sep_index;
    u8 seq_index;

    EMI_ArchiveLoad(EMI_SLOT_STATUS);
    while (EMI_IsReady() == 0) {
        SYS_ThreadWait(1u);
    }
    GFX_PaletteCopy(1u);
    GFX_PaletteCopy(2u);
    g_GfxPalettePending = 1u;
    g_MenuStep.step     = 0u;
    g_MenuSelectValue   = 3;
    /* FAKE: keep the mode argument in the call delay slot. */
    do {
        UI_ModeSet(UI_MODE_FAST_FADE_IN);
    } while (0);
    UI_WindowWaitEffect(1u);
    if ((g_SndBGMCueLevel == BGM_CUE_LEVEL_BOOST) && !(SND_VoiceTestEffectsBusy(&sep_index, &seq_index) & BYTE_MASK)) {
        SND_StartDecrescendo(sep_index, seq_index, 0x14, 0x10);
    }
    {
        u16* counter;

        counter = &g_GameEntrySubstate;
        *counter += 1u;
    }
}

/* func_801976EC */
MATCH void Game_MenuReturn(void) {
    u8  sep_index;
    u8  seq_index;
    u8* request;
    u8* pending;

    Game_MenuUpdateFrame();
    UI_ModeSet(UI_MODE_FAST_FADE_OUT);
    UI_WindowWaitEffect(0u);
    SYS_ThreadWait(1u);
    if (g_MenuPartyChanged != 0u) {
        EMI_PartyLoadArchives(g_PartyFieldOrder[0], g_PartyFieldOrder[1], g_PartyFieldOrder[2], EMI_FAMILY_PL);
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1u);
        }
        g_MenuPartyChanged = 0u;
    }
    g_EmiStreamFlags = 0x20;
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    while (EMI_IsReady() == 0) {
        SYS_ThreadWait(1u);
    }
    if (g_GameRequestFlags & AREA_LOAD_FLAG_FAIRY_VILLAGE) {
        EMI_ArchiveLoad(EMI_SLOT_COMMU00);
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1u);
        }
        Fairy_RollType8Labels();
    }
    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    Area_WaitWindowEffect(1u);
    if ((g_SndBGMCueLevel == BGM_CUE_LEVEL_BOOST) && !(SND_VoiceTestEffectsBusy(&sep_index, &seq_index) & BYTE_MASK)) {
        SND_SeqFadeIn(sep_index, seq_index, 0x14, 0x10);
    }
    request = &g_MenuCampRequest;
    if (*request != 0u) {
        pending  = &g_SaveData.return_point.pending;
        *request = 0u;
        if ((*pending == 0u) &&
            ((g_GameRequestFlags & AREA_LOAD_FLAG_WORLD_MAP) || (LOHU(g_GameAreaId) == AREA_ID_DESERT_OF_DEATH_MAP))) {
            *pending                        = 1u;
            g_SaveData.return_point.x       = g_Game.members[0].pos.x.fixed;
            g_SaveData.return_point.y       = g_Game.members[0].pos.y.fixed;
            g_SaveData.return_point.area_id = g_GameAreaId;
            g_SaveData.return_point.facing  = (g_Game.members[0].facing + s_DirectionJitters[RANDOM_MASK(3)]) & 0xF;
            Game_RequestAreaChange(g_GameEntryAreaId, g_GameEntryPosX, g_GameEntryPosY, g_GameEntryFacing);
        } else {
            g_SaveData.return_point.pending = 0u;
            SYS_ClearFlag(g_SaveData.scene_event_flags, 119u);
            Game_RequestAreaChange(g_SaveData.return_point.area_id, g_SaveData.return_point.x,
                                   g_SaveData.return_point.y, FACING_DOWN_RIGHT);
        }
    } else if (g_MenuWarpAreaId != 0u) {
        Game_RequestAreaChange(g_MenuWarpAreaId, TO_COORD(67), TO_COORD(22), FACING_DOWN_RIGHT);
        g_MenuWarpAreaId = 0u;
    } else {
        g_GameRequest = GAME_REQUEST_IDLE;
    }
    UI_PanelResetTasks();
    g_GameMode          = GAME_MODE_FIELD;
    g_GameEntrySubstate = 0u;
}

/* func_801979D4 */
MATCH void Game_MessageUpdate(void) {
    if ((g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM) != 0u) {
        g_Game.action_cooldown                  = 16u;
        g_SysThreads[0].tail.game_entry.request = GAME_REQUEST_IDLE;
        g_SysThreads[0].tail.game_entry.state   = GAME_MODE_FIELD;
    }

    Area_RunScenarioFrame();
}

/* func_80197A24 */
MATCH void Game_UpdateBattle(void) {
    Callback* handlers;
    u16       state;

    PORT(if (HOOK_ONLINE_BATTLE_RESTORE_FIELD()) return;)
    handlers = (Callback*)g_GameBattleStepHandlers;
    state    = g_GameEntrySubstate;
    handlers[state]();
}
