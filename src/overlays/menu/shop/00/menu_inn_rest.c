/* The inn steps after the save: the wait for the message and the answer, closing the inn and the camp rest. */
#include "shop_00.h"

/* func_801D5E88 */
MATCH void Menu_SaveWaitMessage(void) {
    volatile u8* p;
    u8           val;

    switch (g_SavePromptMessage) {
        case SAVE_WAIT_CARD_CHECK:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x9C);
            break;
        default:
        case SAVE_WAIT_OVERWRITE:
        case SAVE_WAIT_CREATE:
        case 24:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, g_SavePromptMessage + 0x85);
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
            break;
        case SAVE_WAIT_FORMAT:
        case SAVE_WAIT_SCAN:
            MENU_DRAW_HEADER();
            WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, g_SavePromptMessage + 0x85);
            SAVE_DrawPortTabs(98, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
            break;
    }
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    p   = &g_MenuSelectValue;
    val = *p - 1;
    *p  = val;
    if (val == 0) {
        g_MenuStep.state = g_SaveNextState;
    }
}

/* func_801D6018 */
MATCH void Menu_SaveWaitAnswer(void) {
    u8 count;

    MENU_DRAW_HEADER();
    if (g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM) {
        if (g_MenuYesNoCursor == 0) {
            count              = g_MenuPhaseSubStep;
            g_MenuSelectValue  = 0;
            g_MenuPhaseSubStep = count + 1;
        } else {
            g_MenuPhaseSubStep = 3;
            g_MenuPhaseState   = 0;
        }
    }
}

/* func_801D60B0 */
MATCH void Menu_InnClose(void) {
    u8* counter;
    u8  cursor;
    u8  count;

    counter = &g_MenuSelectValue;
    cursor  = *counter;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x12 - cursor * 20) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    count = *counter;
    count++;
    *counter = count;
    if (count == 5) {
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
        if (g_GameRequestFlags == AREA_LOAD_FLAG_SHOP || g_GameAreaId == AREA_ID_BLACK_SHIP ||
            g_GameAreaId == AREA_ID_BOAT_AFTER_BLACK_SHIP || g_GameAreaId == AREA_ID_DESERT_ENTRANCE_CAMP) {
            g_MenuFontParam = D_8014865F;
        }
    }
}

/* func_801D6184 */
MATCH void Shop_UpdateCampRest(void) {
    SYS_DISPATCH_BYTE(g_ShopCampRestSubStepHandlers, g_MenuStep.sub_step);
}

/* File-local declarations: frontend flag word, party-size byte, party pointer table, and helpers owned by this target or the executable overlay. */

/* func_801D61C0 */
MATCH void Shop_CampRestPauseMusic(void) {
    s16 value;
    s16 i;
    s16 next;

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 119) != 0) {
        g_MenuStep.sub_step = 6;
        UI_MessageStartArea(MSG_AREA175_PICK_NICKNAME_TARGET);
        return;
    }
    if (g_ScenarioState.scenario_id != SCENARIO_DESERT_OF_DEATH || SYS_TestFlag((u8*)g_SceneFlags, 5) == 0) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 119);
    }
    i = 0;
    do {
        value                    = SsIsEos(0, i);
        g_CampPausedSeqTracks[i] = value;
        if (value != 0) {
            SsSepPause(0, i);
            /* FAKE: the new block keeps the next-value increment in the cue call's delay slot. */
            FAKE_ORDER_FENCE();
        }
        next = i + 1;
        i    = next;
    } while (next < 4);
    UI_ModeSet(UI_MODE_FADE_OUT);
    {
        u8* state;

        state = &g_MenuStep.sub_step;
        *state += 1;
    }
}

/* func_801D62DC */
MATCH void Shop_CampRestRestoreArea(void) {
    u8  selection;
    u8  i;
    u8  track;
    u8* selection_ptr;

    if (WINDOW_EFFECT_BUSY()) {
        return;
    }
    Shop_ClearScreenTile();
    if (g_GameAreaId == AREA_ID_ADULT_CAMP || g_GameAreaId == AREA_ID_DESERT_ENTRANCE_CAMP ||
        (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST && g_ScenarioState.scenario_id == SCENARIO_DESERT_OF_DEATH &&
         SYS_TestFlag((u8*)g_SceneFlags, 5) != 0)) {
        for (track = 0; track < 4; track++) {
            if (g_CampPausedSeqTracks[track] != 0) {
                SsSepReplay(0, track);
            }
        }
    } else {
        selection_ptr  = &g_SaveData.snd_bgm_id;
        *selection_ptr = 0xFF;
        selection      = 0;
        if (g_GameAreaId == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
            SYS_ClearFlag(selection_ptr - 0x101, 119);
            selection = 1;
        }
        if (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST) {
            selection = 2;
        }
        g_AreaWalkFlags &= ~AREA_WALK_BUSY_ALL;
        g_PartySize = Party_CountOrder(PARTY_ORDER_FIELD);
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        i = 0;
        if (g_Game.party_size != 0) {
            do {
                SELF_SET(&g_Game.members[i]);
                Party_MemberLoadSprite(g_Game.members[i].chr.character_id, i);
                Script_Select(SELF(Actor)->direction);
                SELF(ShopSelection)->x   = g_CampPartySpawnPositions[selection][i].x;
                SELF(ShopSelection)->y   = g_CampPartySpawnPositions[selection][i].y;
                SELF(ShopSelection)->z   = g_CampPartySpawnPositions[selection][i].z;
                SELF(Actor)->header.mode = 0;
                SELF(Actor)->header.step = 0;
                SELF(Actor)->vars[0]     = 0;
                SELF(Actor)->vars[1]     = 0;
                i++;
            } while (i < g_PartySize);
        }
        g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
        g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
        Area_InitMapRenderer();
        Area_RunSetupStream(((AreaLoad*)g_AreaLoads[g_GameAreaId])->setup_stream);
    }
    (LOB(g_MenuStep.sub_step))++;
}

/* func_801D65A0 */
MATCH void Shop_CampRestPlayJingle(void) {
    u8 count;

    Shop_ClearScreenTile();
    SND_XAStartStream(0, 1);
    count              = g_MenuPhaseSubStep;
    g_MenuSelectValue  = 0x96;
    g_MenuPhaseSubStep = count + 1;
}

/* func_801D65EC */
MATCH void Shop_CampRestWaitJingle(void) {
    ETC_ADVANCE_CUE_AFTER_COUNTDOWN(g_MenuPhaseSubStep);
}

/* func_801D6668 */
MATCH void Shop_CampRestWaitFade(void) {
    volatile u8* state;

    if (WINDOW_EFFECT_IDLE()) {
        Shop_RestoreParty(0);
        state = &g_MenuStep.sub_step;
        *state += 1;
    }
}

/* func_801D66AC */
MATCH void Shop_CampRestDone(void) {
    g_MenuStep.step     = 1;
    g_MenuStep.sub_step = 0;
}

/* func_801D66C8 */
MATCH void Shop_CampRestWaitMessage(void) {
    if (g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM) {
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
    }
}
