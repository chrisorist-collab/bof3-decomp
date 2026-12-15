/* func_801F386C, func_801F2C18 */
MATCH void Fairy_AnswerWaitForNightfall(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScenarioState.sub_step = 2;
    } else {
        g_ScenarioState.sub_step = 3;
    }
}

/* func_801F389C, func_801F2C48 */
MATCH void Fairy_AnswerReplayScene(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        g_ScriptVars[0]          = 0x28;
        g_ScenarioState.sub_step = 0x15;
    } else {
        g_ScriptVars[0]          = 0x32;
        g_ScenarioState.sub_step = 0x19;
    }
}

/* func_801F38E8, func_801F2C94 */
MATCH void FairyMusician_AnswerPlaySongs(void) {
    if (g_UIMessageChoice == 1) {
        g_UIMessageState.request      = MSG_AREA175_THANKS_COME_BACK;
        g_ScriptActor->callback_index = GAME_NONE;
    } else {
        MESSAGE_REQUEST_CLEAR();
    }
}

/* func_801F392C, func_801F2CD8 */
MATCH void FairyCopyShop_AnswerGiveItem(void) {
    if (g_UIMessageChoice == 1) {
        g_UIMessageState.request    = MSG_AREA175_SEE_YOU_LATER;
        g_SaveData.scene_event.step = 1;
    } else {
        MESSAGE_REQUEST_CLEAR();
    }
}

/* func_801F3970, func_801F2D1C */
MATCH void FairyCopyShop_AnswerConfirmItem(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_ASK_CHOOSE_OTHER, MSG_AREA175_COPY_SHOP_WORKING);
}

/* func_801F3998, func_801F2D44 */
MATCH void FairyCopyShop_AnswerChooseOther(void) {
    if (MENU_SELECTION_IDLE()) {
        MESSAGE_REQUEST_CLEAR();
        g_CommuSubStep = 0;
    } else {
        g_UIMessageState.request = MSG_AREA175_SEE_YOU_LATER;
        g_CommuStep++;
    }
}

/* func_801F39EC, func_801F2D98 */
MATCH void FairyCasino_AnswerPlayGames(void) {
    if (MENU_SELECTION_IDLE()) {
        g_UIMessageState.request = MSG_AREA175_ASK_WHICH_GAME;
    } else {
        g_UIMessageState.request      = MSG_AREA175_DECLINE_GAME;
        g_ScriptActor->callback_index = GAME_NONE;
    }
}

/* func_801F3A34, func_801F2DE0 */
MATCH void FairyCasino_AnswerHighLowRulesKnown(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_EXPLAIN_HIGH_LOW_RULES, MESSAGE_NONE);
}

/* func_801F3A5C, func_801F2E08 */
MATCH void FairyCasino_AnswerHighLowRulesUnderstood(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_EXPLAIN_HIGH_LOW_RULES, MESSAGE_NONE);
}

/* func_801F3A84, func_801F2E30 */
MATCH void FairyCasino_AnswerHighLowKeepPlaying(void) {
    if (MENU_SELECTION_IDLE()) {
        MESSAGE_REQUEST_CLEAR();
    } else {
        g_UIMessageState.request = MSG_AREA175_HIGH_LOW_QUIT_PAYOUT;
        g_CommuSubStep           = 0xA;
    }
}

/* func_801F3AC8, func_801F2E74 */
MATCH void FairyCasino_AnswerGameChoice(void) {
    if (MENU_SELECTION_IDLE()) {
        g_UIMessageState.request         = MSG_AREA175_ASK_RULES_KNOWN;
        g_SaveData.scene_event.selection = 0;
    } else if (g_SaveData.zenny >= 500u) {
        g_UIMessageState.request         = MSG_AREA175_ASK_NEED_RULES;
        g_SaveData.scene_event.selection = 1;
    } else {
        g_UIMessageState.request      = MSG_AREA175_NOT_ENOUGH_ZENNY;
        g_ScriptActor->callback_index = GAME_NONE;
    }
}

/* func_801F3B4C, func_801F2EF8 */
MATCH void FairyCasino_AnswerNumbersRulesNeeded(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_EXPLAIN_NUMBERS_RULES, MESSAGE_NONE);
}

/* func_801F3B74, func_801F2F20 */
MATCH void FairyCasino_AnswerNumbersRulesUnderstood(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_EXPLAIN_NUMBERS_RULES, MESSAGE_NONE);
}

/* func_801F3B9C, func_801F2F48 */
MATCH void FairyCasino_AnswerNumbersGiveUp(void) {
}

/* func_801F3BA4, func_801F2F50 */
MATCH void FairyCasino_AnswerNumbersPlayAgain(void) {
    u16 value;

    if (MENU_SELECTION_ARMED()) {
        value = MSG_AREA175_DECLINE_NUMBERS;
    } else if (g_SaveData.zenny < 500u) {
        value = MSG_AREA175_NOT_ENOUGH_ZENNY;
    } else {
        g_UIMessageState.request = MSG_AREA175_NUMBERS_START;
        g_CommuExitFlag          = 0;
        return;
    }
    g_UIMessageState.request = value;
    g_CommuExitFlag          = 1;
}

/* func_801F3C08, func_801F2FB4 */
MATCH void FairyCasino_AnswerPickNumbersInvite(void) {
    if (MENU_SELECTION_IDLE()) {
        g_UIMessageState.request = MSG_AREA175_ASK_RULES_REMEMBERED;
    } else {
        g_UIMessageState.request = MSG_AREA175_DECLINE_PICK_NUMBERS;
        g_CommuStep              = 2;
    }
}

/* func_801F3C4C, func_801F2FF8 */
MATCH void FairyCasino_AnswerPickNumbersRulesRemembered(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_EXPLAIN_NUMBERS_DEMO, MESSAGE_NONE);
}

/* func_801F3C74, func_801F3020 */
MATCH void FairyCasino_AnswerPickNumbersRulesUnderstood(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_EXPLAIN_NUMBERS_DEMO, MESSAGE_NONE);
}

/* func_801F3C9C, func_801F3048 */
MATCH void FairyCasino_AnswerPickNumbersTryAgain(void) {
}

/* func_801F3CA4, func_801F3050 */
MATCH void FairyFortuneTeller_AnswerPreviousLifeName(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_FORTUNE_NAME_WRONG, MSG_AREA175_FORTUNE_NAME_RIGHT);
}

/* func_801F3CCC, func_801F3078 */
MATCH void FairyCasino_AnswerHighLowPlayAgain(void) {
    if (MENU_SELECTION_IDLE()) {
        g_UIMessageState.request = MSG_AREA175_HIGH_LOW_START;
        g_CommuSubStep           = 0xB;
    } else {
        g_UIMessageState.request = MSG_AREA175_DECLINE_HIGH_LOW;
        g_CommuSubStep           = 0xC;
    }
    g_CommuSubSubStep = 0;
}

/* func_801F3D18, func_801F30C4 */
MATCH void FairyNickname_AnswerHelpNicknames(void) {
    if (MENU_SELECTION_IDLE()) {
        MESSAGE_REQUEST_CLEAR();
    } else {
        g_UIMessageState.request      = MSG_AREA175_BYE_SEE_YOU;
        g_ScriptActor->callback_index = GAME_NONE;
    }
}

/* func_801F3D60, func_801F310C */
MATCH void FairyNickname_AnswerWhoGivesNicknames(void) {
    if (MENU_SELECTION_IDLE()) {
        g_CommuStep = 1;
    } else {
        g_CommuStep = 2;
    }
    g_UIMessageState.request = MSG_AREA175_PICK_NICKNAME_TARGET;
}

/* func_801F3D94, func_801F3140 */
MATCH void FairyNickname_AnswerThinkNewNickname(void) {
    UI_MessageAnswerCopy(&g_CommuChoicePrimary);
}

/* func_801F3DB8, func_801F3164 */
MATCH void FairyNickname_AnswerLikeNickname(void) {
    UI_MessageAnswerCopy(&g_CommuChoiceSecondary);
}

/* func_801F3DDC, func_801F3188 */
MATCH void FairyNickname_AnswerKeepMakingNicknames(void) {
    if (MENU_SELECTION_IDLE()) {
        MESSAGE_REQUEST_CLEAR();
        g_CommuStep = 0;
    } else {
        g_UIMessageState.request = MSG_AREA175_BYE_SEE_YOU;
        g_CommuStep              = 4;
    }
}

/* func_801F3E28, func_801F31D4 */
MATCH void Fairy_AnswerKnowsWhatToDo(void) {
    WORLD_SELECT_ANSWER_MESSAGE(MSG_AREA175_ASK_HELP_TOPIC, MSG_AREA175_HELP_UP_TO_YOU);
}

/* Stores the message id the menu choice g_UIMessageChoice selects in g_UIMessageRequest. */
/* func_801F31FC (area176, area177, area178, area179, area180, area181, area182, area183, area184, area185), func_801F3E50 (area175) */
MATCH void UI_MessageAnswerSet(void) {
    switch (g_UIMessageChoice) {
        case 0:
            g_UIMessageState.request = MSG_AREA175_HELP_WHICH_JOBS;
            break;
        case 1:
            g_UIMessageState.request = MSG_AREA175_HELP_ASSIGN_JOBS;
            break;
        case 2:
            g_UIMessageState.request = MSG_AREA175_HELP_ABILITIES;
            break;
        case 3:
            g_UIMessageState.request = MSG_AREA175_HELP_HOUSING;
            break;
        case 4:
            g_UIMessageState.request = MSG_AREA175_HELP_UP_TO_YOU;
            break;
    }
}

/* func_801F3EB4, func_801F3260 */
MATCH void FairySinger_AnswerHearSong(void) {
    if (MENU_SELECTION_IDLE()) {
        MESSAGE_REQUEST_CLEAR();
        g_CommuChoicePrimary = 0;
    } else if (g_UIMessageChoice == 1) {
        MESSAGE_REQUEST_CLEAR();
        g_CommuChoicePrimary = 1;
    } else {
        g_UIMessageState.request      = MSG_AREA175_SEE_YOU_LATER_END;
        g_ScriptActor->callback_index = GAME_NONE;
    }
}
