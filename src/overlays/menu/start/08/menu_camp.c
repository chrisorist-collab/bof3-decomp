/* The camp steps: set up, choose a command, update. */
#include "start_08.h"
#include "hooks/online.h"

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
    g_TitleChoiceCursor           = 1;
    *hint                         = 0xFF;
    g_TitleChoiceTopBrightness    = 0x80;
    D_80148694                    = 0;
    g_TitleChoiceBottomBrightness = 0x40;
    g_MenuCampStep                = 0;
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
    UI_TextDraw(70, 190, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_CHECKING_CARD));
    flag_word = (u16*)&g_UIMessageState.flags;
    *flag_word |= 2;
    packed = Menu_ScanSaveCards();

    if ((((u16)packed >> 8) == 0) || ((packed & 0xF) == 0)) {
        g_TitleHasSaveFile = 1;
    } else if ((((u16)packed >> 8) == 2) && ((packed & 0xF) == ((u16)packed >> 8))) {
        g_TitleHasSaveFile = 0;
        UI_MessageRequest(MSG_SYSTEM_NO_MEMORY_CARD);
    } else if ((((((u16)packed >> 8) - 2) < 2U) && ((packed & 0xF) == 3)) ||
               ((((u16)packed >> 8) == 3) && ((packed & 0xF) == 2))) {
        g_TitleHasSaveFile = 0;
        UI_MessageRequest(MSG_SYSTEM_MEMORY_CARD_FULL);
    } else if (((((u16)packed >> 8) == 1) && (((packed & 0xF) == 1) || ((packed & 0xF) != 0))) ||
               ((((u16)packed >> 8) != 0) && ((packed & 0xF) == 1))) {
        g_TitleHasSaveFile = 0;
    }
    next_state          = g_MenuCampStep + 1;
    g_TitleChoiceCursor = g_TitleHasSaveFile - 1;
    g_MenuCampStep      = next_state;
}

/* func_801E4288 */
MATCH void Menu_CampChoiceSetupSlide(void) {
    u8* state;

    state                         = &g_MenuSelectValue;
    *state                        = 0;
    g_TitleChoiceTopBrightness    = 0;
    g_TitleChoiceBottomBrightness = 0;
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
    g_TitleChoiceTopBrightness += 8;
    g_TitleChoiceBottomBrightness += 8;
    if (g_TitleHasSaveFile == 0) {
        if (g_TitleChoiceBottomBrightness >= 0x41) {
            g_TitleChoiceBottomBrightness = 0x40;
        }
    } else if (g_TitleChoiceTopBrightness >= 0x41) {
        g_TitleChoiceTopBrightness = 0x40;
    }
    if (g_MenuSelectValue == 0) {
        g_MenuCampStep += 1;
    }
}

/* func_801E441C */
MATCH void Menu_CampChoicePick(void) {
    Menu_DrawBackdrop();
    Menu_DrawTitleChoices(0);
    PORT(if (HOOK_ONLINE_PICK()) return;)
    if (g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM) {
        if ((g_TitleHasSaveFile != 0) && (g_PadStates[0].pressed & (PADLup | PADLdown))) {
            g_TitleChoiceCursor ^= 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
        if (g_TitleChoiceCursor != 0) {
            g_TitleChoiceTopBrightness += 8;
            if (g_TitleChoiceTopBrightness >= 0x81) {
                g_TitleChoiceTopBrightness = 0x80;
            }
            g_TitleChoiceBottomBrightness -= 8;
            CLAMP_MIN(g_TitleChoiceBottomBrightness, 0x40);
        } else {
            g_TitleChoiceTopBrightness -= 8;
            CLAMP_MIN(g_TitleChoiceTopBrightness, 0x40);
            g_TitleChoiceBottomBrightness += 8;
            if (g_TitleChoiceBottomBrightness >= 0x81) {
                g_TitleChoiceBottomBrightness = 0x80;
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
    PORT(if (HOOK_ONLINE_MENU_END()) return;)
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = g_TitleChoiceCursor ? 2 : 3;
    } else {
        Menu_DrawBackdrop();
        Menu_DrawTitleChoices(0);
    }
}

#ifdef BOF3_GODOT_ONLINE
void Online_LoginWindowFrame(s16 x,s16 y,u8 w,u8 h){Menu_DrawWindowFrame(x,y,w,h);}
/* The title menu owns its audio and UI assets. Preview the decoded local
 * PL character section without remounting field archives on every input. */
static void Menu_OnlinePreview(int character, int x, int y) {
    Actor* actor;
    g_Game.current = g_BattlePartyBattlers;
    SELF_SET(g_BattlePartyBattlers);
    actor = SELF(Actor);
    if (!Online_SetupPreviewSprite(character)) {
        /* Keep the original loader as a fallback for missing cached data. */
        Online_SetupPreviewLoad(1);
        EMI_PartyLoadArchives((u8)character, GAME_NONE, GAME_NONE, EMI_FAMILY_PL);
        Online_SetupPreviewLoad(0);
        SELF_SET(g_BattlePartyBattlers);
        Party_MemberLoadSprite(character, 0);
    }
    actor->header.flags = ACTOR_FLAG_IN_USE;
    g_Game.current->chr.character_id = character;
    actor->draw_layer = 0;
    actor->screen_x = x;
    actor->screen_y = y;
    actor->scale_flag = 0;
    actor->timer = 0;
    actor->active_flags = 0x81;
    actor->vars[3] = 4;
    actor->script_record = GAME_NONE;
    Script_Select((actor->vars[3] + 8) & BYTE_MASK);
}

static void Menu_OnlineSelect(void) {
    static u8 title[] = "Select" T_SP "a" T_SP "character";
    int i, name_length, id = Online_SetupCharacter();
    u8* name;
    u16 pressed, direction;
    Actor* actor;
    if (g_MenuCampStep == 0) {
        Party_InitDefaults();
        Menu_OnlinePreview(id, 230, 174);
        g_AreaDrawFlags = AREA_DRAW_SORTED_RECORDS;
        UI_ModeSet(UI_MODE_FADE_IN);
        g_MenuCampStep = 1;
    }
    Online_SetupInput();
    if (g_MenuCampStep == 1 && WINDOW_EFFECT_IDLE()) g_MenuCampStep = 2;
    if (g_MenuCampStep == 2) {
        pressed = g_PadStates[0].pressed;
        direction = INPUT_REPEATED(pressed, INPUT_DIRECTIONAL);
        if (direction & (PADLup | PADLdown)) {
            id = (id + ((direction & PADLdown) ? 1 : 6)) % 7;
            Online_SetupChoose(id, SETUP_SELECT);
            Menu_OnlinePreview(id, 230, 174);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        } else if (pressed & (g_InputMasks[MENU_INPUT_CONFIRM] | PADstart)) {
            g_MenuCampStep = 3;
            UI_ModeSet(UI_MODE_FADE_OUT);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
        } else if (pressed & g_InputMasks[INPUT_SLOT_CANCEL]) {
            g_MenuCampStep = 4;
            UI_ModeSet(UI_MODE_FADE_OUT);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        }
    }
    if (g_MenuCampStep == 3 && WINDOW_EFFECT_IDLE()) {
        Menu_OnlinePreview(id, 0x10A, id == CHAR_ID_RYU_YOUNG ? 0x51 : 0x59);
        Online_SetupChoose(id, SETUP_NAME);
        g_MenuCampStep = 0;
        return;
    }
    if (g_MenuCampStep == 4 && WINDOW_EFFECT_IDLE()) {
        Menu_OnlinePreview(CHAR_ID_RYU_YOUNG, 0x10A, 0x51);
        Online_SetupChoose(0, SETUP_NONE);
        g_GameEntrySubstate = 1;
        g_MenuCampStep = 5;
        g_TitleChoiceCursor = 2;
        UI_ModeSet(UI_MODE_FADE_IN);
        return;
    }
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
    UI_TextDraw(28, 21, UI_TEXT_NORMAL, sizeof(title) - 1, title);
    /* The original name/config menus use this textured 8-pixel frame.
     * Keep the interior fills inset from the native corner/edge tiles. */
    Menu_DrawWindowFrame(18, 38, 17, 22);
    Menu_DrawWindowFrame(158, 38, 18, 22);
    UI_WindowDraw(24, 44, 124, 164, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    UI_WindowDraw(164, 44, 132, 164, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    for (i = 0; i < 7; i++)
        UI_TextDraw(57, 57 + i * 19, i == id ? UI_TEXT_NORMAL : UI_TEXT_DIM,
                    CHARACTER_NAME_LENGTH, g_SaveData.characters[g_CharSlot[i]].name);
    UI_CursorDraw(46, 57 + id * 19, 0);
    Menu_DrawPortrait(206, 57, id, 0);
    name = g_SaveData.characters[g_CharSlot[id]].name;
    for (name_length = 0; name_length < CHARACTER_NAME_LENGTH && name[name_length] && name[name_length] != 0xff; ++name_length) {}
    UI_TextDraw(230 - name_length * 4, 112, UI_TEXT_NORMAL, CHARACTER_NAME_LENGTH, name);
    SELF_SET(g_BattlePartyBattlers);
    actor = SELF(Actor);
    actor->timer++;
    if (actor->timer >= 10) {
        actor->timer = 0;
        actor->vars[3] = (actor->vars[3] + 1) & 7;
        Script_Select((actor->vars[3] + 8) & BYTE_MASK);
    }
    Area_AddActor();
    Script_AnimStepLoop();
    Area_SceneDraw();
}
#endif

/* func_801E462C */
MATCH void Menu_UpdateCamp(void) {
#ifdef BOF3_GODOT_ONLINE
    if (Online_SetupStage() == SETUP_SELECT) { Menu_OnlineSelect(); return; }
#endif
    g_MenuNameEntryStepHandlers[g_MenuCampStep]();
    Area_SceneDraw();
}
