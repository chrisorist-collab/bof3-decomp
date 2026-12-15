/* The camp steps: set up, choose a command, update. */
#include "start_08.h"

/* func_801E3E88 */
MATCH void Menu_UpdateCampStep(void) {
    g_MenuCampStepHandlers[g_GameEntrySubstate]();
}

/* func_801E3EC4 */
MATCH void Menu_CampInit(void) {
    u8*    hint;
    Actor* work;
    Actor* tail;

    hint              = &g_SaveData.emi_loaded_character_index;
    g_Game.flags      = 0;
    g_Game.walk_flags = 0;
    *hint             = 0;
    g_Game.current    = g_BattlePartyBattlers;
    SELF_SET(g_BattlePartyBattlers);
    Party_MemberLoadSprite(CHAR_ID_RYU_YOUNG, 0);
    SELF(Actor)->header.flags        = ACTOR_FLAG_IN_USE;
    g_Game.current->chr.character_id = CHAR_ID_RYU_YOUNG;
    work                             = SELF(Actor);
    work->draw_layer                 = 0;
    tail                             = SELF(Actor);
    work->screen_x                   = 0x10A;
    work->screen_y                   = 0x51;
    tail->scale_flag                 = 0;
    SELF(Actor)->timer               = 1;
    SELF(Actor)->active_flags        = 0x81;
    SELF(Actor)->vars[3]             = 4;
    SELF(Actor)->timer               = 0;
    Script_Select((SELF(Actor)->vars[3] + 8) & BYTE_MASK);
    D_801ED7EC     = 1;
    *hint          = 0xFF;
    D_801ED864     = 0x80;
    D_80148694     = 0;
    D_801ED868     = 0x40;
    g_MenuCampStep = 0;
    /* FAKE: retail takes the step counter's address before the increment. */
    (*(CampMenuStepCounter*)&g_GameEntrySubstate).rows[0] += 1;
}

/* func_801E4024 */
MATCH void Menu_UpdateCampChoice(void) {
    SYS_DISPATCH_BYTE(g_MenuCampChoiceStepHandlers, g_MenuCampStep);
}

/* func_801E4060 */
MATCH void Menu_CampChoiceBegin(void) {
    Menu_DrawBackdrop();
    g_MenuSelectValue = 2;
    g_MenuCampStep += 1;
}

/* func_801E40A0 */
MATCH void Menu_CampChoiceDelay(void) {
    u8* timer;

    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        g_MenuCampStep++;
    }
}

/* func_801E411C */
MATCH void Menu_CampChoiceScanCards(void) {
    u16* flag_word;
    s32  packed;
    u8   next_state;

    Menu_DrawBackdrop();
    UI_TextDraw(70, 190, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(0xA8));
    flag_word = (u16*)&g_UIMessageState.flags;
    *flag_word |= 2;
    packed = Menu_ScanSaveCards();

    if ((((u16)packed >> 8) == 0) || ((packed & 0xF) == 0)) {
        D_801ED86C = 1;
    } else if ((((u16)packed >> 8) == 2) && ((packed & 0xF) == ((u16)packed >> 8))) {
        D_801ED86C = 0;
        UI_MessageRequest(MSG_SYSTEM_NO_MEMORY_CARD);
    } else if ((((((u16)packed >> 8) - 2) < 2U) && ((packed & 0xF) == 3)) ||
               ((((u16)packed >> 8) == 3) && ((packed & 0xF) == 2))) {
        D_801ED86C = 0;
        UI_MessageRequest(MSG_SYSTEM_MEMORY_CARD_FULL);
    } else if (((((u16)packed >> 8) == 1) && (((packed & 0xF) == 1) || ((packed & 0xF) != 0))) ||
               ((((u16)packed >> 8) != 0) && ((packed & 0xF) == 1))) {
        D_801ED86C = 0;
    }
    next_state     = g_MenuCampStep + 1;
    D_801ED7EC     = D_801ED86C - 1;
    g_MenuCampStep = next_state;
}

/* func_801E4288 */
MATCH void Menu_CampChoiceSetupSlide(void) {
    u8* state;

    state      = &g_MenuSelectValue;
    *state     = 0;
    D_801ED864 = 0;
    D_801ED868 = 0;
    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    Menu_DrawShadowBand(0xBE, *state);
    Menu_DrawTitleChoices(1);
    g_MenuCampStep += 1;
}

/* func_801E4318 */
MATCH void Menu_CampChoiceSlideIn(void) {
    u8* step;

    Menu_DrawBackdrop();
    WinDrawCueText(70, 190, 0xA8);
    step = &g_MenuSelectValue;
    Menu_DrawShadowBand(0xBE, *step);
    Menu_DrawTitleChoices(1);
    *step += 0x10;
    D_801ED864 += 8;
    D_801ED868 += 8;
    if (D_801ED86C == 0) {
        if (D_801ED868 >= 0x41) {
            D_801ED868 = 0x40;
        }
    } else if (D_801ED864 >= 0x41) {
        D_801ED864 = 0x40;
    }
    if (g_MenuSelectValue == 0) {
        g_MenuCampStep += 1;
    }
}

/* func_801E441C */
MATCH void Menu_CampChoicePick(void) {
    Menu_DrawBackdrop();
    Menu_DrawTitleChoices(0);
    if (g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM) {
        if ((D_801ED86C != 0) && (g_PadStates[0].pressed & (PADLup | PADLdown))) {
            D_801ED7EC ^= 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
        if (D_801ED7EC != 0) {
            D_801ED864 += 8;
            if (D_801ED864 >= 0x81) {
                D_801ED864 = 0x80;
            }
            D_801ED868 -= 8;
            CLAMP_MIN(D_801ED868, 0x40);
        } else {
            D_801ED864 -= 8;
            CLAMP_MIN(D_801ED864, 0x40);
            D_801ED868 += 8;
            if (D_801ED868 >= 0x81) {
                D_801ED868 = 0x80;
            }
        }
        if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) || (g_PadStates[0].pressed & PADstart)) {
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_MenuCampStep += 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
        }
    }
}

/* func_801E45CC */
MATCH void Menu_CampChoiceEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = D_801ED7EC ? 2 : 3;
    } else {
        Menu_DrawBackdrop();
        Menu_DrawTitleChoices(0);
    }
}

/* func_801E462C */
MATCH void Menu_UpdateCamp(void) {
    D_801ED138[g_MenuCampStep]();
    Area_SceneDraw();
}
