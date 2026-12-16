/* The master menu steps: the offer, the farewell and the skill lessons. */
#include "sisyou_00.h"
#include "hooks/mods.h"

static MasterSkill s_MenuMasterSkills[MASTER_COUNT][MASTER_SKILL_COUNT];
static MasterStats s_MenuMasterStats[MASTER_COUNT];
static s16         s_MenuMasterMessageIds[MASTER_MENU_MESSAGE_ID_COUNT];
static PORT(const) Callback g_MasterGreetingStepHandlers[MASTER_MENU_SUBSTEP_COUNT];
static PORT(const) Callback s_MasterOfferSubStepHandlers[SISYOU_SUB2_HANDLER_COUNT];
static PORT(const) Callback s_MasterEnrollSubStepHandlers[SISYOU_SUB3_HANDLER_COUNT];
static PORT(const) Callback s_MasterQuitSubStepHandlers[SISYOU_SUB4_HANDLER_COUNT];
static PORT(const) Callback s_MasterLessonSubStepHandlers[SISYOU_SUB5_HANDLER_COUNT];
static u8 s_MenuMasterActorModes[MASTER_ACTOR_MODE_COUNT];

/* Request the active master's panel message once, then latch the UI state. */
static inline void Master_RunActivePanelMessage(u8* state) {
    if (*state == GAME_REQUEST_MESSAGE) {
        return;
    }
    UI_MessageStartArea((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
    *state           = GAME_REQUEST_MESSAGE;
    g_MenuMasterStep = MASTER_STEP_APPLY_MODE;
}

/* The caller passes the state pointer so its saved register matches the original. */
static inline void Master_RequestMasterMessage(u8* state, s32 offset) {
    if (*state == GAME_REQUEST_MESSAGE) {
        return;
    }
    UI_MessageStartArea((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + offset));
    *state = GAME_REQUEST_MESSAGE;
    g_MenuMasterSubStep++;
}

/* Sisyou step table: the seven step handlers Master_Start, Master_UpdateGreeting, Master_UpdateOffer, Master_UpdateEnroll, Master_UpdateQuit, Master_UpdateLesson and Menu_ApplyMasterMode, indexed by the step byte g_MenuMasterStep. */

/* func_801D25D8 */
MATCH void Menu_UpdateMaster(void) {
    SYS_DISPATCH_BYTE(g_MasterMenuStepHandlers, g_MenuMasterStep);
}

/* Panel-lock flag owned by the main executable. */

/* FAKE: retail materializes the byte address at each read; the record member reuses one. */
/* func_801D2614 */
MATCH static void Master_Start(void) {
    s32 step;

    if (SYS_TestFlag(g_MastersApprenticed, g_SceneEventSelection) != 0) {
        step = MASTER_STEP_LESSON;
    } else if (g_SceneEventSelection == MASTER_DEIS) {
        MESSAGE_START_WAIT(MASTER_MESSAGE_DEIS_UNAVAILABLE);
        step = MASTER_STEP_APPLY_MODE;
    } else {
        step = MASTER_STEP_GREETING;
    }
    g_MenuMasterStep = step;
}

/* Sub-handler table of sisyou step 1 (g_MasterMenuStepHandlers[1] is Master_UpdateGreeting); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D2688 */
MATCH static void Master_UpdateGreeting(void) {
    SYS_DISPATCH_BYTE(g_MasterGreetingStepHandlers, g_MenuMasterSubStep);
}

/* Bit-array base owned by the main executable; only its address is taken. */

/* Panel-lock flag owned by the main executable. */

/* FAKE: retail materializes the byte address at each read; the record member reuses one. */
/* func_801D26C4 */
MATCH static void Master_GreetingStart(void) {
    SYS_SetFlag(g_MastersMet, g_SceneEventSelection);
    MESSAGE_START_WAIT(s_MenuMasterMessageIds[g_SceneEventSelection]);
    g_MenuMasterSubStep++;
}

/* Panel-lock flag owned by the main executable. */

/* func_801D2738 */
MATCH static void Master_GreetingEnd(void) {
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    SYS_SetFlag(g_MastersApprenticed, g_SceneEventState.selection);
    g_MenuMasterStep    = MASTER_STEP_ENROLL;
    g_MenuMasterSubStep = MASTER_GREETING_STEP_START;
}

/* Sub-handler table of sisyou step 2 (g_MasterMenuStepHandlers[2] is Master_UpdateOffer); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D278C */
MATCH static void Master_UpdateOffer(void) {
    SYS_DISPATCH_BYTE(s_MasterOfferSubStepHandlers, g_MenuMasterSubStep);
}

/* Panel-lock flag owned by the main executable. */

/* func_801D27C8 */
MATCH static void Master_StartOffer(void) {
    MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_OFFER));
    g_MenuMasterSubStep++;
}

/* func_801D282C */
MATCH static void Master_WaitOfferReply(void) {
    u8* state = &g_GameRequest;

    Master_RequestMasterMessage(state, MASTER_MESSAGE_OFFER_REPLY);
}

/* Panel-lock flag owned by the main executable. */

/* Work-entry count and the two strided per-entry tables (0x140-byte work records, 0xA4-byte stock records); the 2-D form keeps the original's symbol+index addressing. */

/* func_801D28B0 */
MATCH static void Master_TestAllEnrolled(void) {
    s32 i;

    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Characters[g_Game.members[i].character_index].master_id != g_SceneEventState.selection) {
            break;
        }
    }
    if (i < g_Game.party_size) {
        g_MenuMasterStep    = MASTER_STEP_ENROLL;
        g_MenuMasterSubStep = 0;
        return;
    }
    MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_ALL_ENROLLED));
    g_MenuMasterSubStep++;
}

/* func_801D29C8 */
MATCH static void Master_WaitAllEnrolledReply(void) {
    u8* state = &g_GameRequest;

    Master_RequestMasterMessage(state, MASTER_MESSAGE_ALL_ENROLLED_QUERY);
}

/* Work-entry count and the two strided per-entry tables (0x140-byte work records, 0xA4-byte stock records); the 2-D form keeps the original's symbol+index addressing. */

/* func_801D2A4C */
MATCH static void Master_TestPupils(void) {
    s32 i;

    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Characters[g_Game.members[i].character_index].master_id == g_SceneEventState.selection) {
            break;
        }
    }
    if (i < g_Game.party_size) {
        g_MenuMasterStep    = MASTER_STEP_QUIT;
        g_MenuMasterSubStep = 0;
        return;
    }
    MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_NO_PUPILS));
    g_MenuMasterSubStep++;
}

/* func_801D2B64 */
MATCH static void Master_StartFarewell(void) {
    u8* state = &g_GameRequest;

    if (*state == GAME_REQUEST_MESSAGE) {
        return;
    }
    UI_MessageStartArea((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
    *state              = GAME_REQUEST_MESSAGE;
    g_MenuMasterStep    = MASTER_STEP_APPLY_MODE;
    g_MenuMasterSubStep = 0;
}

/* Sub-handler table of sisyou step 3 (g_MasterMenuStepHandlers[3] is Master_UpdateEnroll); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D2BE8 */
MATCH static void Master_UpdateEnroll(void) {
    SYS_DISPATCH_BYTE(s_MasterEnrollSubStepHandlers, g_MenuMasterSubStep);
}

/* func_801D2C24 */
MATCH static void Master_PickApprentice(void) {
    Menu_MasterSelectMember((u16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_PICK_APPRENTICE),
                            0);
}

/* func_801D2C64 */
MATCH static void Master_ConfirmEnroll(void) {
    Menu_MasterConfirmChoice((u16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_CONFIRM));
}

/* Main-RAM shop state, lookup tables, and working buffers. */

/* Overlay-local master stats: 6 signed stat-bonus bytes per master id. */

/* func_801D2CA4 */
MATCH static void Master_Enroll(void) {
    s32 i;
    u8* edp;

    if (g_MenuMasterBannerLock != 0) {
        MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
        g_MenuMasterStep    = MASTER_STEP_APPLY_MODE;
        g_MenuMasterSubStep = 0;
    } else {
        i = 0;
        do {
            /* FAKE: shift form avoids the phantom stack slot * 0x140 allocates. */
            g_TextVariables[0][i] = g_Characters[g_Game.members[g_MenuMasterCursor].character_index].name[i];
            i += 1;
        } while (i < 5);
        g_TextVariables[0][5]                                                      = 0;
        edp                                                                        = &g_SceneEventState.selection;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_id = *edp;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_level =
            g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[0] =
            s_MenuMasterStats[*edp].hp_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[1] =
            s_MenuMasterStats[*edp].ap_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[2] =
            s_MenuMasterStats[*edp].power_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[3] =
            s_MenuMasterStats[*edp].defense_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[4] =
            s_MenuMasterStats[*edp].agility_bonus;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[5] =
            s_MenuMasterStats[*edp].intelligence_bonus;
        MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[*edp] + MASTER_MESSAGE_ENROLLED));
        g_MenuMasterSubStep += 1;
    }
}

/* func_801D30C4 */
MATCH static void Master_WaitEnrollReply(void) {
    u8* state = &g_GameRequest;

    Master_RequestMasterMessage(state, MASTER_MESSAGE_ENROLLED_MORE_QUERY);
}

/* Panel-lock flag owned by the main executable. */

/* Stock count and the two strided per-entry tables (0x140-byte stock records, 0xA4-byte item records); the 2-D form keeps the original's symbol+index addressing. */

/* func_801D3148 */
MATCH static void Master_NextEnroll(void) {
    s32 i;

    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Characters[g_Game.members[i].character_index].master_id != g_SceneEventState.selection) {
            break;
        }
    }
    if (i < g_Game.party_size) {
        g_MenuMasterSubStep = 0;
        return;
    }
    MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_ALL_ENROLLED));
    g_MenuMasterSubStep++;
}

/* func_801D3258 */
MATCH static void Master_WaitEnrollMessage(void) {
    u8* state = &g_GameRequest;

    Master_RunActivePanelMessage(state);
}

/* Sub-handler table of sisyou step 4 (g_MasterMenuStepHandlers[4] is Master_UpdateQuit); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D32D4 */
MATCH static void Master_UpdateQuit(void) {
    SYS_DISPATCH_BYTE(s_MasterQuitSubStepHandlers, g_MenuMasterSubStep);
}

/* func_801D3310 */
MATCH void Master_PickQuitter(void) {
    Menu_MasterSelectMember((u16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_PICK_QUITTER),
                            1);
}

/* func_801D3350 */
MATCH static void Master_ConfirmQuit(void) {
    Menu_MasterConfirmChoice((u16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_CONFIRM));
}

/* Stock list (stride 0x140 per entry) and the character records' master id byte at +0x1B (stride 0xA4). */

/* Front-end phase byte owned by the main executable. */

/* func_801D3390 */
MATCH static void Master_Quit(void) {
    s32 i;

    if (g_MenuMasterBannerLock != 0) {
        MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_FAREWELL));
        g_MenuMasterStep    = MASTER_STEP_APPLY_MODE;
        g_MenuMasterSubStep = 0;
    } else {
        for (i = 0; i < 5; i++) {
            /* FAKE: shift form avoids the phantom stack slot * 0x140 allocates. */
            g_TextVariables[0][i] = g_Characters[g_Game.members[g_MenuMasterCursor].character_index].name[i];
        }
        g_TextVariables[0][5]                                                                  = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_id             = MASTER_ID_NONE;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].master_level          = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[0] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[1] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[2] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[3] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[4] = 0;
        g_Characters[g_Game.members[g_MenuMasterCursor].character_index].level_up_modifiers[5] = 0;
        MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_DISMISSED));
        g_MenuMasterSubStep += 1;
    }
}

/* func_801D3714 */
MATCH static void Master_WaitQuitReply(void) {
    u8* state = &g_GameRequest;

    Master_RequestMasterMessage(state, MASTER_MESSAGE_DISMISSED_MORE_QUERY);
}

/* Panel-lock flag owned by the main executable. */

/* Stock count and the two strided per-entry tables (0x140-byte stock records, 0xA4-byte item records); the 2-D form keeps the original's symbol+index addressing. */

/* func_801D3798 */
MATCH static void Master_NextQuit(void) {
    s32 i;

    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Characters[g_Game.members[i].character_index].master_id == g_SceneEventState.selection) {
            break;
        }
    }
    if (i < g_Game.party_size) {
        g_MenuMasterSubStep = 0;
        return;
    }
    MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_NO_PUPILS));
    g_MenuMasterSubStep++;
}

/* func_801D38A8 */
MATCH static void Master_WaitQuitMessage(void) {
    u8* state = &g_GameRequest;

    Master_RunActivePanelMessage(state);
}

/* Sub-handler table of sisyou step 5 (g_MasterMenuStepHandlers[5] is Master_UpdateLesson); the sub-step byte g_MenuMasterSubStep selects the entry. */

/* func_801D3924 */
MATCH static void Master_UpdateLesson(void) {
    SYS_DISPATCH_BYTE(s_MasterLessonSubStepHandlers, g_MenuMasterSubStep);
}

/* Panel-lock flag owned by the main executable. */

/* func_801D3960 */
MATCH static void Master_LessonStart(void) {
    MESSAGE_START_WAIT((s16)(s_MenuMasterMessageIds[g_SceneEventState.selection] + MASTER_MESSAGE_OFFER));
    g_MenuMasterCursor = 0;
    g_MenuMasterSubStep++;
}

/* func_801D39CC */
MATCH static void Master_SetNameVariable(u32 entry) {
    s32 i;
    u8* name;

    i    = 0;
    name = g_Characters[entry & BYTE_MASK].name;
    do {
        g_TextVariables[0][i] = name[i];
        i += 1;
    } while (i < 5);
    g_TextVariables[0][5] = 0;
}

/* Shared frontend phase byte. */

/* Active master id; the master bit buffers follow at +0x63B and +0x693. */

/* Master-menu step counter. */

/* Master-menu flags byte. */

/* Per-master skill-grant rows: level threshold and skill id. */

/* Queued-skill name copy buffer and its pending flag. */

/* func_801D3A24 */
/* The learned-ability bits (g_LearnedAbilities) are read as g_SaveData bytes 0x6A8.. so their base relates to the selection's address. */
/* func_801D3A24 */
MATCH static void Master_LessonGrant(void) {
    s32 rec;
    u8  chr_master;
    u8  diff;
    u8  done;
    s32 i;
    u8  skill;
    s32 k;

    done = 0;
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    rec        = g_Game.members[g_MenuMasterCursor].character_index;
    chr_master = g_Characters[rec].master_id;
    if (chr_master == g_SaveData.scene_event.selection) {
        diff = g_Characters[rec].level - g_Characters[rec].master_level;
        switch (chr_master) {
            case MASTER_BAIS:
                if (diff >= 3 && !(g_SaveData.party.menu_flags & (1 << CHAR_INDEX_TEEPO))) {
                    g_SaveData.party.menu_flags |= 1 << CHAR_INDEX_TEEPO;
                    Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                    done = 1;
                }
                break;
            case MASTER_LANG:
                if (diff >= 3) {
                    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x6C) == 0) {
                        if (Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_CUPIDS_LYRE,
                                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_MASTER, ITEM_CATEGORY_ACCESSORY,
                                                ACCESSORY_CUPIDS_LYRE),
                                     0) &
                            BYTE_MASK) {
                            SYS_SetFlag(g_SaveData.scene_event_flags, 0x6C);
                            Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                            done = 1;
                        }
                    }
                }
                break;
            case MASTER_LEE:
                if (diff >= 3 && !(g_SaveData.party.menu_flags & (1 << CHAR_INDEX_REI))) {
                    g_SaveData.party.menu_flags |= 1 << CHAR_INDEX_REI;
                    Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                    done = 1;
                }
                break;
            case MASTER_WYNN:
                if (diff >= 3 && !(g_SaveData.party.menu_flags & (1 << CHAR_INDEX_MOMO))) {
                    g_SaveData.party.menu_flags |= 1 << CHAR_INDEX_MOMO;
                    Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                    done = 1;
                }
                break;
            default:
                for (i = 0; i < MASTER_SKILL_COUNT; i++) {
                    if (diff < s_MenuMasterSkills[g_SaveData.scene_event.selection][i].level) {
                        continue;
                    }
                    skill = s_MenuMasterSkills[g_SaveData.scene_event.selection][i].ability;
                    if (BIT_ARRAY_TEST(g_SaveData.learned_abilities, skill)) {
                        continue;
                    }
                    if (!(Char_AbilityAdd(skill, g_Game.members[g_MenuMasterCursor].character_index, 0, 0) & 0xFF)) {
                        continue;
                    }
                    Master_SetNameVariable(g_Game.members[g_MenuMasterCursor].character_index);
                    for (k = 0; k < ABILITY_NAME_LENGTH; k++) {
                        g_TextVariable1[k] =
                            g_Abilities[s_MenuMasterSkills[g_SaveData.scene_event.selection][i].ability].name[k];
                    }
                    done                   = 1;
                    g_TextVariable1NameEnd = 0;
                    BIT_ARRAY_SET(g_SaveData.learned_abilities,
                                  s_MenuMasterSkills[g_SaveData.scene_event.selection][i].ability);
                    break;
                }
                break;
        }
    }
    if (done) {
        MESSAGE_START_WAIT(
            (s16)(s_MenuMasterMessageIds[g_SaveData.scene_event.selection] + MASTER_MESSAGE_SKILL_LEARNED));
    }
    g_MenuMasterSubStep += 1;
}

/* Panel-lock flag owned by the main executable. */

/* func_801D3E70 */
MATCH static void Master_LessonNext(void) {
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    g_MenuMasterCursor++;
    if ((g_MenuMasterCursor & BYTE_MASK) < g_Game.party_size) {
        g_MenuMasterSubStep = 1;
    } else {
        g_MenuMasterStep    = MASTER_STEP_OFFER;
        g_MenuMasterSubStep = 1;
    }
}

/* Shared state step owned by the main executable. */

/* Work-entry stock list, its selector, and the per-entry stock table. */

/* func_801D3ED0 */
MATCH static void Menu_ApplyMasterMode(void) {
    u8 value;

    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    value = s_MenuMasterActorModes[g_SceneEventState.selection];
    if (value != GAME_NONE) {
        g_Actors[g_ScriptVars[3]].header.mode = value;
    }
    g_MenuMasterStep = MASTER_STEP_START;
    g_SceneEventState.step++;
}

/* The overlay's data block, in retail address order. */

/* Panel sprite frames handed to UI_SpriteDrawRun. */
/* D_801D3F58 */
SpriteRunPart g_MenuCharacterFrameSprites[MENU_CHARACTER_FRAME_PART_COUNT] = {
    {0,  0, 0             },
    {0,  2, 2             },
    {3,  0, 1             },
    {3,  2, 3             },
    {3,  5, 4             },
    {4,  0, 1             },
    {4,  2, 3             },
    {4,  5, 4             },
    {5,  0, 1             },
    {5,  2, 3             },
    {5,  5, 4             },
    {6,  0, 1             },
    {6,  2, 3             },
    {6,  5, 4             },
    {7,  0, 1             },
    {7,  2, 3             },
    {7,  5, 4             },
    {8,  0, 1             },
    {8,  2, 3             },
    {8,  5, 4             },
    {9,  0, 1             },
    {9,  2, 5             },
    {9,  3, 6             },
    {9,  4, 6             },
    {9,  5, 7             },
    {10, 0, 8             },
    {11, 0, 9             },
    {11, 1, 10            },
    {11, 2, 10            },
    {11, 3, 10            },
    {11, 4, 10            },
    {11, 5, 11            },
    {11, 6, 12            },
    {12, 0, 13            },
    {12, 5, 14            },
    {13, 0, 13            },
    {13, 5, 14            },
    {14, 0, 13            },
    {14, 5, 14            },
    {15, 0, 18            },
    {15, 1, 16            },
    {15, 2, 16            },
    {15, 3, 16            },
    {15, 4, 16            },
    {15, 5, 19            },
    {16, 0, 49            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801D3FE8 */
SpriteRunPart g_MenuStatFrameLeft[MENU_STAT_FRAME_LEFT_PART_COUNT] = {
    {0, 0, 15            },
    {0, 1, 16            },
    {0, 2, 16            },
    {0, 3, 16            },
    {0, 4, 16            },
    {0, 5, 17            },
    {1, 0, 9             },
    {1, 1, 10            },
    {1, 2, 10            },
    {1, 3, 10            },
    {1, 4, 10            },
    {1, 5, 11            },
    {1, 6, 12            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801D4014 */
SpriteRunPart g_MenuStatFrameMiddle[MENU_STAT_FRAME_MID_PART_COUNT] = {
    {2, 0, 13            },
    {2, 5, 14            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801D4020 */
SpriteRunPart g_MenuStatFrameRight[MENU_STAT_FRAME_RIGHT_PART_COUNT] = {
    {18, 0, 18            },
    {18, 1, 16            },
    {18, 2, 16            },
    {18, 3, 16            },
    {18, 4, 16            },
    {18, 5, 19            },
    {19, 0, 49            },
    {0,  0, SPRITE_RUN_END},
};

/* Panel stat labels. */
/* D_801D4038 */
u8 g_MenuLabelPower[MASTER_MENU_LABEL_SIZE]          = "Pwr";
/* D_801D403C */
u8 g_MenuLabelDefense[MASTER_MENU_LABEL_SIZE]        = "Def";
/* D_801D4040 */
u8 g_MenuLabelIntelligence[MASTER_MENU_LABEL_SIZE]   = "Int";
/* D_801D4044 */
u8 g_MenuLabelAgility[MASTER_MENU_LABEL_SIZE]        = "Agl";
/* D_801D4048 */
u8 g_MenuLabelPoison[MASTER_MENU_LABEL_LONG_SIZE]    = "Pois";
/* D_801D4050 */
u8 g_MenuLabelConfusion[MASTER_MENU_LABEL_LONG_SIZE] = "Conf";

/* Panel atlas records. */
/* clang-format off */
/* D_801D4058 */
MenuPortraitSprite g_MenuPortraitAtlas[MASTER_MENU_ATLAS_COUNT] = {
    {120, 0, 176, 2},
    {40, 48, 240, 2},
    {80, 0, 32, 2},
    {160, 0, 192, 2},
    {200, 0, 208, 2},
    {40, 0, 0, 2},
    {80, 48, 208, 1},
    {0, 0, 16, 2},
    {120, 48, 224, 1},
    {120, 0, 176, 2},
    {0, 48, 224, 2},
    {160, 48, 240, 1},
};
/* clang-format on */

/* Master skill grants: {level threshold, ability id}; MASTER_SKILL_NONE marks an empty slot. */
/* D_801D4088 */
static MasterSkill s_MenuMasterSkills[MASTER_COUNT][MASTER_SKILL_COUNT] = {
    /* MASTER_BUNYAN */ {{2, ABILITY_RISKY_BLOW},
                         {5, ABILITY_FOCUS},
                         {8, ABILITY_SUPER_COMBO},
                         {10, ABILITY_DISEMBOWEL},
                         MASTER_SKILL_NONE,                                                 MASTER_SKILL_NONE},
    /* MASTER_MYGAS */
    {{1, ABILITY_FROST_SKILL},
                         {4, ABILITY_MEDITATION},
                         {6, ABILITY_MAGIC_BALL},
                         {8, ABILITY_TYPHOON_SKILL},
                         MASTER_SKILL_NONE,                                                 MASTER_SKILL_NONE},
    /* MASTER_YGGDRASIL */
    {{2, ABILITY_SANCTUARY},
                         {5, ABILITY_RECALL},
                         {8, ABILITY_SHIELD_SKILL},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_DLONZO */
    {{2, ABILITY_MONOPOLIZE},
                         {3, ABILITY_INTIMIDATE},
                         {4, ABILITY_STEAL},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_FAHL */
    {{2, ABILITY_CHARGE},
                         {4, ABILITY_COUNTER},
                         {6, ABILITY_RESIST},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_DURANDAL */
    {{1, ABILITY_UNMOTIVATE},
                         {2, ABILITY_FEIGN_SWING},
                         {3, ABILITY_BACKHAND},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_GIOTTO */
    {{2, ABILITY_TRUMP},
                         {5, ABILITY_BERSERK},
                         {8, ABILITY_SUDDENDEATH},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_HONDARA */
    {{2, ABILITY_PURIFY_SKILL},
                         {5, ABILITY_KYRIE_SKILL},
                         {8, ABILITY_BENEDICTION},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_EMITAI */
    {{2, ABILITY_BARRIER_SKILL},
                         {4, ABILITY_MIND_SWORD},
                         {6, ABILITY_ENLIGHTEN},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_DEIS */
    {{2, ABILITY_INFERNO_SKILL},
                         {5, ABILITY_BLIZZARD_SKILL},
                         {8, ABILITY_MYOLLNIR_SKILL},
                         {11, ABILITY_SIROCCO_SKILL},
                         {15, ABILITY_CELERITY},
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_HACHIO */
    {{2, ABILITY_MIGHTY_CHOP},
                         {4, ABILITY_DEMONBANE},
                         MASTER_SKILL_NONE,           MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE,                                                 MASTER_SKILL_NONE},
    /* MASTER_BAIS */
    {{5, ABILITY_RISKY_BLOW},
                         {8, ABILITY_FOCUS},
                         {12, ABILITY_SUPER_COMBO},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_LANG */
    {{5, ABILITY_RISKY_BLOW},
                         {8, ABILITY_FOCUS},
                         {12, ABILITY_SUPER_COMBO},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_LEE */
    {{5, ABILITY_RISKY_BLOW},
                         {8, ABILITY_FOCUS},
                         {12, ABILITY_SUPER_COMBO},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_WYNN */
    {{5, ABILITY_RISKY_BLOW},
                         {8, ABILITY_FOCUS},
                         {12, ABILITY_SUPER_COMBO},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
    /* MASTER_LADON */
    {{3, ABILITY_MIND_S_EYE},
                         {5, ABILITY_HOLY_STRIKE},
                         {7, ABILITY_WARDOFLIGHT},
                         {9, ABILITY_AURA},
                         MASTER_SKILL_NONE,                                                 MASTER_SKILL_NONE},
    /* MASTER_MERYLEEP */
    {{2, ABILITY_CHARM},
                         {5, ABILITY_SHADOWWALK},
                         {8, ABILITY_WAR_SHOUT},
                         MASTER_SKILL_NONE,                              MASTER_SKILL_NONE,
                         MASTER_SKILL_NONE                                                                   },
};

/* Master stat bonuses: hp, ap, power, defense, agility, intelligence. */
/* clang-format off */
/* D_801D4154 */
static MasterStats s_MenuMasterStats[MASTER_COUNT] = {
    /* MASTER_BUNYAN */ {2, -2, 2, 1, 0, -3},
    /* MASTER_MYGAS */ {0, 1, -1, -1, 0, 2},
    /* MASTER_YGGDRASIL */ {-1, 1, -2, 1, 0, 2},
    /* MASTER_DLONZO */ {-1, -2, 1, 0, 1, 0},
    /* MASTER_FAHL */ {4, 0, 1, 3, -3, -3},
    /* MASTER_DURANDAL */ {0, 0, 0, 0, 0, 0},
    /* MASTER_GIOTTO */ {4, 3, -1, -1, -1, -1},
    /* MASTER_HONDARA */ {0, 1, -2, 0, 0, 1},
    /* MASTER_EMITAI */ {0, 4, -2, -2, 0, 4},
    /* MASTER_DEIS */ {-3, 3, 1, -3, 1, 3},
    /* MASTER_HACHIO */ {2, -2, 2, 1, -1, -1},
    /* MASTER_BAIS */ {0, 0, 1, 0, 0, 0},
    /* MASTER_LANG */ {0, 0, 0, 1, 0, 0},
    /* MASTER_LEE */ {0, 0, 0, 0, 0, 1},
    /* MASTER_WYNN */ {1, 0, 0, 0, 0, 0},
    /* MASTER_LADON */ {-6, -6, 2, 2, 1, 2},
    /* MASTER_MERYLEEP */ {-1, 0, -1, -1, 2, 0},
};
/* clang-format on */

static u8 D_801D41BA = 0x00;
static u8 D_801D41BB = 0x00;

/* Message ids the panels queue. */
/* D_801D41BC */
static s16 s_MenuMasterMessageIds[MASTER_MENU_MESSAGE_ID_COUNT] = {
    64, 0, 32, 128, 128, 0, 0, 144, 0, 43, 96, 92, 112, 132, 152, 80, 3, 0,
};

/* Step and sub-step handlers. */
PORT(const)
Callback g_MasterMenuStepHandlers[MASTER_MENU_STEP_COUNT] = {
    Master_Start,      Master_UpdateGreeting, Master_UpdateOffer,   Master_UpdateEnroll,
    Master_UpdateQuit, Master_UpdateLesson,   Menu_ApplyMasterMode,
};

static PORT(const) Callback g_MasterGreetingStepHandlers[MASTER_MENU_SUBSTEP_COUNT] = {
    Master_GreetingStart,
    Master_GreetingEnd,
};

/* D_801D4204 */
static PORT(const) Callback s_MasterOfferSubStepHandlers[SISYOU_SUB2_HANDLER_COUNT] = {
    Master_StartOffer,           Master_WaitOfferReply, Master_TestAllEnrolled,
    Master_WaitAllEnrolledReply, Master_TestPupils,     Master_StartFarewell,
};

/* D_801D421C */
static PORT(const) Callback s_MasterEnrollSubStepHandlers[SISYOU_SUB3_HANDLER_COUNT] = {
    Master_PartyListOpen, Master_PartyListSlideIn, Master_PickApprentice, Master_ConfirmEnroll,     Menu_MasterSlideOut,
    Master_Enroll,        Master_WaitEnrollReply,  Master_NextEnroll,     Master_WaitEnrollMessage,
};

/* D_801D4240 */
static PORT(const) Callback s_MasterQuitSubStepHandlers[SISYOU_SUB4_HANDLER_COUNT] = {
    Master_PartyListOpen, Master_PartyListSlideIn, Master_PickQuitter, Master_ConfirmQuit,     Menu_MasterSlideOut,
    Master_Quit,          Master_WaitQuitReply,    Master_NextQuit,    Master_WaitQuitMessage,
};

/* D_801D4264 */
static PORT(const) Callback s_MasterLessonSubStepHandlers[SISYOU_SUB5_HANDLER_COUNT] = {
    Master_LessonStart,
    Master_LessonGrant,
    Master_LessonNext,
};

/* D_801D4270 */
static u8 s_MenuMasterActorModes[MASTER_ACTOR_MODE_COUNT] = {
    GAME_NONE, GAME_NONE, GAME_NONE, 3,         GAME_NONE, 3,         GAME_NONE, GAME_NONE, GAME_NONE, 6,
    GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, GAME_NONE, 0,         0,         0,
};

/* Shop panel state. */
/* D_801D4284 */
u8 g_MenuMasterBannerLock = 0;
/* D_801D4285 */
u8 g_MenuMasterStep       = 0;
/* D_801D4286 */
u8 g_MenuMasterSubStep    = 0;
/* D_801D4287 */
u8 g_MenuMasterPanelLock  = 0;

u8 D_801D4288               = 0;
/* D_801D4289 */
u8 g_MenuMasterScrollOffset = 0;
/* D_801D428A */
u8 g_MenuMasterCursor       = 0;
