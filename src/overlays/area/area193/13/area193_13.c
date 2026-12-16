/* area193: one source file; the bytes show no boundary inside this image. */
#include "area193_13.h"

/* func_801F2C70 */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* func_801F2C9C */
MATCH void Area_StartCampScript(void) {
    g_UIMessageState.request = g_CampScriptMessages[g_UIMessageChoice];
    if (g_UIMessageChoice == 1) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0;
    }
}

/* func_801F2CFC */
MATCH static void Area_RefillWaterJugs(void) {
    g_UIMessageState.request = g_WaterJugMessages[g_UIMessageChoice];
    if (g_UIMessageChoice == 1) {
        Item_Add(ITEM_CATEGORY_ITEM, ITEM_WATER_JUG,
                 WATER_JUG_CAPACITY - (u16)Item_Count(ITEM_CATEGORY_ITEM, ITEM_WATER_JUG, 0), 0);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    }
}

/* func_801F2D70 */
MATCH static void Area_AnswerPickRecordPair(void) {
    AREA_ANSWER_PICK_SPEC(g_AreaDesertCampAnswerArgs);
}

/* func_801F2DC8 */
MATCH static void Area_SelectDesertRoute(void) {
    DesertRoutes table;

    s32 selection;

    selection                   = g_UIMessageChoice;
    table                       = g_DesertRoutes;
    g_UIMessageState.request    = table.pair[selection].x;
    g_SaveData.scene_event.step = table.pair[selection].y;
}

/* func_801F2E38 */
MATCH static void Area_CheckAdultRyu(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
        Game_SetScriptActive();
        g_CurrentActor->script_cursor += 1;
    }
}

/* func_801F2EA0 */
MATCH void Area_RunDesertCampEvent(void) {
    switch (g_SaveData.scene_event.step) {
        case CAMP_IDLE:
            break;
        case CAMP_ASK_LEAVE:
            MESSAGE_START_WAIT(MSG_AREA193_ASK_LEAVE_DESERT);
            g_SaveData.scene_event.step = CAMP_WAIT_CHOICE;
            break;
        case CAMP_ENTER_DESERT:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                u8* flag;

                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x77);
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_DESERT_OF_DEATH_MAP, TO_COORD(0x1200), TO_COORD(0x17FF),
                                       FACING_UP_RIGHT);
                g_SaveData.return_point.facing = FACING_UP_RIGHT;
                g_SaveData.desert.reserve      = 0xF0;
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.desert.clock     = 0;
                g_SaveData.desert.days      = 0;
                g_AreaDesertThirstSteps     = 0;
                g_AreaDesertDrainCounter    = 0;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = CAMP_IDLE;
                flag                        = &g_ScenarioState.flags_01;
                *flag |= 1;
            }
            break;
        case CAMP_RETURN_TO_MAP:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x77);
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_KOMBINAT_WORLD_MAP, TO_COORD(0x16), TO_COORD(0x15), FACING_RIGHT);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = CAMP_IDLE;
            }
            break;
        case CAMP_STAY:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = CAMP_IDLE;
            }
            break;
        case CAMP_RETURN_MESSAGE:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                MESSAGE_START_WAIT(SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 3) ? 0x25 : 0x20);
                g_SaveData.scene_event.step = CAMP_REBUILD_PARTY;
            }
            break;
        case CAMP_REBUILD_PARTY:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Char_RebuildPartyStats();
                SND_XAStartStream(0, 1);
                g_SaveData.scene_event.step = CAMP_WAIT_AUDIO;
            }
            break;
        case CAMP_WAIT_AUDIO:
            if ((SND_XAIsIdle() & BYTE_MASK) != 0) {
                g_ScriptVars[0] = 1;
                SND_BGMStart(0x95, BGM_CUE_LEVEL_DEFAULT, 0x10);
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                SYS_ClearFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 3);
                SYS_ClearFlag(g_SaveData.scene_event_flags, DESERT_CAMP_RETURN_FLAG);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = CAMP_IDLE;
            }
            break;
    }
}

/* func_801F315C */
MATCH bool Area_CheckDesertCampBoundary(s32 entry_x, s32 entry_y) {
    if ((entry_x == TO_COORD(DESERT_CAMP_MIN_CELL) + COORD_HALF) ||
        (entry_y == TO_COORD(DESERT_CAMP_MIN_CELL) + COORD_HALF) ||
        (entry_x == TO_COORD(DESERT_CAMP_MAX_CELL) + COORD_HALF) ||
        (entry_y == TO_COORD(DESERT_CAMP_MAX_CELL) + COORD_HALF)) {
        Scene_StartEvent(DESERT_CAMP_EVENT, CAMP_ASK_LEAVE);
        return 1;
    }
    return 0;
}

/* func_801F31C0 */
MATCH static void Area_EnterDesertCamp(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, DESERT_CAMP_RETURN_FLAG)) {
        g_SaveData.scene_event.mode = DESERT_CAMP_EVENT;
        g_AreaDrawFlags             = 0;
        g_SaveData.scene_event.step = CAMP_RETURN_MESSAGE;
    } else {
        g_GameRequestType = UI_MODE_FADE_IN;
    }
}

u8 g_AreaExits[AREA193_EXITS_BYTES] = {9, 8, 23, 0, 0, 74, 128, 65, 0, 1, 7, 0};

u8 g_AreaUnk2C[AREA193_TILE_RUNS_BYTES] = {29, 24, 136, 1, 23, 128, 1, 0};

u8 g_AreaSetupStream[AREA193_SETUP_STREAM_BYTES] = {
    85, 0,   2, 3,   3,   0, 29,  0,   22,  4,  2,   0,   1,   0,  25, 3,   1, 0,   176, 1,   26,  1,   23,  6,
    0,  0,   0, 0,   0,   0, 255, 255, 179, 1,  30,  1,   25,  6,  0,  0,   0, 1,   0,   1,   255, 255, 240, 0,
    14, 241, 2, 0,   7,   2, 198, 0,   1,   1,  5,   26,  5,   25, 4,  2,   0, 24,  255, 255, 1,   253, 241, 2,
    3,  23,  2, 198, 0,   1, 1,   5,   26,  0,  26,  6,   0,   0,  24, 0,   8, 253, 7,   2,   198, 0,   1,   1,
    5,  26,  0, 26,  4,   2, 0,   24,  0,   8,  4,   254, 254, 3,  2,  209, 0, 1,   1,   0,   32,  0,   23,  4,
    2,  0,   2, 0,   26,  2, 254, 240, 0,   15, 249, 14,  241, 2,  3,  23,  2, 198, 0,   1,   1,   5,   26,  0,
    26, 6,   0, 0,   24,  0, 8,   253, 7,   2,  198, 0,   1,   1,  5,  26,  0, 26,  4,   2,   0,   24,  0,   8,
    4,  254, 3, 2,   209, 0, 1,   1,   0,   32, 0,   23,  4,   2,  0,  2,   0, 26,  2,   254, 255, 0,   0,   0};

u8 g_AreaScript0[AREA193_SCRIPT0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA193_SCRIPT1_BYTES] = {161, 5,  14, 9, 1, 0,  83,  14,  7, 1,  0,   83,  14, 10, 1,   0,
                                           83,  14, 7,  1, 0, 83, 162, 227, 5, 56, 228, 226, 0,  8,  255, 0};

u8 g_AreaScript2[AREA193_SCRIPT2_BYTES] = {202, 0, 255, 147, 0, 20, 159, 227, 27, 226, 0, 26, 240, 11, 0, 0};

u8 g_AreaScript3[AREA193_SCRIPT3_BYTES] = {244, 0, 192, 0, 255, 0, 0, 0};

u8 g_AreaScript4[AREA193_SCRIPT4_BYTES] = {161, 3,  14, 9, 1, 0,  83, 14,  7, 1,   0,  83,  14,  10, 1, 0,
                                           83,  14, 7,  1, 0, 83, 2,  236, 1, 162, 56, 228, 226, 0,  8, 255};

u8* g_AreaScripts[AREA193_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4};

u8 g_AreaScript14_0[AREA193_SCRIPT14_0_BYTES] = {51, 7, 4, 8, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA193_SCRIPT14_1_BYTES] = {195, 3, 4, 4};

u8 g_AreaScript14_2[AREA193_SCRIPT14_2_BYTES] = {195, 5, 6, 7};

u8 g_AreaScript14_3[AREA193_SCRIPT14_3_BYTES] = {3, 7, 128, 128, 8, 9, 10, 0};

u8 g_AreaScript14_4[AREA193_SCRIPT14_4_BYTES] = {3, 7, 128, 128, 11, 12, 13, 0};

u8 g_AreaScript14_5[AREA193_SCRIPT14_5_BYTES] = {
    160, 0,  13,  26,  128, 28,  0,   24, 161, 1,   227, 1, 162, 14, 29,  0, 0,   82, 14,  1, 0, 0,
    82,  95, 95,  227, 2,   162, 147, 0,  38,  159, 161, 7, 14,  29, 0,   0, 82,  14, 1,   0, 0, 82,
    217, 88, 227, 6,   14,  29,  0,   0,  82,  14,  1,   0, 0,   82, 227, 7, 160, 0,  216, 0};

u8 g_AreaScript14_6[AREA193_SCRIPT14_6_BYTES] = {
    13, 25, 128, 29, 128, 24,  161, 2, 14,  29, 0, 0,   82, 14, 1, 0, 0,  82, 161, 4, 228, 200, 3,   130, 14,  101,
    0,  0,  227, 4,  162, 228, 161, 6, 200, 1,  2, 162, 14, 29, 0, 0, 82, 14, 1,   0, 0,   82,  161, 0,   239, 0};

u8 g_AreaScript14_7[AREA193_SCRIPT14_7_BYTES] = {13,  27,  128, 29, 128, 24, 161, 2,   14, 29,  0, 0, 82,  14,  1, 0,
                                                 0,   82,  161, 3,  147, 0,  38,  159, 14, 101, 0, 0, 253, 227, 3, 228,
                                                 162, 161, 7,   14, 29,  0,  0,   82,  14, 1,   0, 0, 82,  161, 0, 239};

u8 g_AreaScript14_8[AREA193_SCRIPT14_8_BYTES] = {217, 98, 82, 228, 84, 162, 255, 0};

u8 g_AreaScript14_9[AREA193_SCRIPT14_9_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript14_10[AREA193_SCRIPT14_10_BYTES] = {13, 26,  128, 28, 0,  24,  218, 98,  82, 228, 84, 98,  82, 228,
                                                   84, 227, 21,  98, 82, 228, 84,  227, 22, 160, 0,  239, 0,  0};

u8 g_AreaScript14_11[AREA193_SCRIPT14_11_BYTES] = {13, 25, 128, 29, 128, 24, 161, 0, 239, 0, 0, 0};

u8 g_AreaScript14_12[AREA193_SCRIPT14_12_BYTES] = {13, 27, 128, 29, 128, 24, 161, 0, 239, 0, 0, 0};

u8 g_AreaScript14_13[AREA193_SCRIPT14_13_BYTES] = {160, 0,  13, 26,  128, 28,  0,   24,  161, 1,  218, 227,
                                                   33,  98, 82, 228, 84,  98,  82,  228, 84,  88, 227, 34,
                                                   162, 98, 82, 228, 84,  240, 160, 0,   239, 0,  0,   0};

u8 g_AreaScript14_14[AREA193_SCRIPT14_14_BYTES] = {13, 25, 128, 29, 128, 24, 161, 2, 98, 82, 228, 84, 161, 0, 239, 0};

u8 g_AreaScript14_15[AREA193_SCRIPT14_15_BYTES] = {13, 27, 128, 29, 128, 24, 161, 2, 98, 82, 228, 84, 161, 0, 239, 0};

u8 g_AreaScript14_16[AREA193_SCRIPT14_16_BYTES] = {
    160, 0,   13, 26,  128, 28, 0,   24, 161, 1,   218, 227, 38, 162, 148, 5,   35, 159, 98,  82, 228, 84, 162, 161,
    4,   227, 39, 147, 0,   35, 159, 98, 82,  228, 84,  227, 40, 98,  82,  228, 84, 240, 160, 0,  239, 0,  0,   0};

u8 g_AreaScript14_17[AREA193_SCRIPT14_17_BYTES] = {13, 25, 128, 29, 128, 24, 161, 2, 140, 148, 159, 161, 0, 239, 0, 0};

u8 g_AreaScript14_18[AREA193_SCRIPT14_18_BYTES] = {13, 27, 128, 29, 128, 24, 161, 2, 140, 148, 159, 161, 0, 239, 0, 0};

u8* g_AreaScripts14[AREA193_SCRIPTS14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14,
    g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18};

u8 g_AreaCameraScript0[AREA193_CAMERA_SCRIPT0_BYTES] = {244, 3, 96, 0, 244, 1, 96, 32, 162, 239, 0, 0};

u8* g_AreaCameraScripts[AREA193_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

PanelPiece g_AreaDefTarget0[AREA193_DEF_TARGET0_COUNT] = {
    {12,
     {{-16, -32, -448}, {16, -32, -448}, {-16, 32, -448}, {16, 32, -448}},
     {0, 0, -ONE},
     {0x5E23, 0x5E1B, 0x5023, 0x501B}},
    {12,
     {{-32, -16, -448}, {-16, -32, -448}, {-32, 16, -448}, {-16, 32, -448}},
     {0, 0, -ONE},
     {0x5B26, 0x5E23, 0x5326, 0x5023}},
    {12,
     {{32, -16, -448}, {32, 16, -448}, {16, -32, -448}, {16, 32, -448}},
     {0, 0, -ONE},
     {0x5B18, 0x5318, 0x5E1B, 0x501B}},
    {12,
     {{-16, 0, -512}, {-16, 0, -448}, {16, 0, -512}, {16, 0, -448}},
     {0, -ONE, 0},
     {0x5047, 0x5F47, 0x5040, 0x5F40}},
    {12,
     {{-48, -96, -272}, {48, -96, -272}, {-16, -32, -448}, {16, -32, -448}},
     {0, -3849, -1402},
     {0x6B17, 0x6B08, 0x5412, 0x540D}},
    {12,
     {{-80, -208, 0}, {80, -208, 0}, {-48, -96, -272}, {48, -96, -272}},
     {0, -3808, -1509},
     {0x8F1F, 0x8F00, 0x6C18, 0x6C07}},
    {12,
     {{-48, -96, -272}, {-16, -32, -448}, {-96, -48, -272}, {-32, -16, -448}},
     {-2568, -2843, -1450},
     {0x6B08, 0x540D, 0x6B17, 0x5412}},
    {12,
     {{48, -96, -272}, {96, -48, -272}, {16, -32, -448}, {32, -16, -448}},
     {2568, -2843, -1450},
     {0x6B37, 0x6B28, 0x5432, 0x542D}},
    {12,
     {{-80, -208, 0}, {-48, -96, -272}, {-208, -80, 0}, {-96, -48, -272}},
     {-2545, -2818, -1536},
     {0x8F00, 0x6C07, 0x8F1F, 0x6C18}},
    {12,
     {{80, -208, 0}, {208, -80, 0}, {48, -96, -272}, {96, -48, -272}},
     {2731, -2687, -1448},
     {0x8F3F, 0x8F20, 0x6C38, 0x6C27}},
    {12,
     {{-96, -48, -272}, {-32, -16, -448}, {-96, 48, -272}, {-32, 16, -448}},
     {-3799, 0, -1532},
     {0x6B08, 0x540D, 0x6B17, 0x5412}},
    {12,
     {{96, -48, -272}, {96, 48, -272}, {32, -16, -448}, {32, 16, -448}},
     {3799, 0, -1532},
     {0x6B17, 0x6B08, 0x5412, 0x540D}},
    {12,
     {{-208, -80, 0}, {-96, -48, -272}, {-208, 80, 0}, {-96, 48, -272}},
     {-3824, 0, -1468},
     {0x8F00, 0x6C07, 0x8F1F, 0x6C18}},
    {12,
     {{208, -80, 0}, {208, 80, 0}, {96, -48, -272}, {96, 48, -272}},
     {3824, 0, -1468},
     {0x8F1F, 0x8F00, 0x6C18, 0x6C07}},
    {12,
     {{-48, 96, -272}, {48, 96, -272}, {-80, 208, 0}, {80, 208, 0}},
     {0, 3808, -1509},
     {0x6C07, 0x6C18, 0x8F00, 0x8F1F}},
    {12,
     {{96, 48, -272}, {208, 80, 0}, {48, 96, -272}, {80, 208, 0}},
     {2731, 2687, -1448},
     {0x6C18, 0x8F1F, 0x6C07, 0x8F00}},
    {12,
     {{-96, 48, -272}, {-48, 96, -272}, {-208, 80, 0}, {-80, 208, 0}},
     {-2545, 2818, -1536},
     {0x6C07, 0x6C18, 0x8F00, 0x8F1F}},
    {12,
     {{-16, 32, -448}, {16, 32, -448}, {-48, 96, -272}, {48, 96, -272}},
     {0, 3849, -1402},
     {0x540D, 0x5412, 0x6B08, 0x6B17}},
    {12,
     {{32, 16, -448}, {96, 48, -272}, {16, 32, -448}, {48, 96, -272}},
     {2568, 2843, -1450},
     {0x5412, 0x6B17, 0x540D, 0x6B08}},
    {12,
     {{-32, 16, -448}, {-16, 32, -448}, {-96, 48, -272}, {-48, 96, -272}},
     {-2568, 2843, -1450},
     {0x540D, 0x5412, 0x6B08, 0x6B17}},
};

PanelPiece g_AreaDefTarget1[AREA193_DEF_TARGET1_COUNT] = {
    {13, {{-80, -32, 0}, {-80, 32, 0}, {-80, -32, -96}, {-80, 32, -96}},   {ONE, 0, 0}, {0xA72F, 0xA720, 0x962F, 0x9620}},
    {13, {{80, -32, 0}, {80, 32, 0}, {80, -32, -96}, {80, 32, -96}},       {ONE, 0, 0}, {0xA72F, 0xA720, 0x962F, 0x9620}},
    {13,
     {{-80, 32, -96}, {-80, -32, -96}, {80, 32, -96}, {80, -32, -96}},
     {0, 0, ONE},
     {0x901A, 0x9B1A, 0x9004, 0x9B04}                                                                                   },
    {13,
     {{-112, 32, -96}, {-112, -32, -96}, {-80, 32, -96}, {-80, -32, -96}},
     {0, 0, -ONE},
     {0x901F, 0x9B1F, 0x901A, 0x9B1A}                                                                                   },
    {13,
     {{-80, 32, -128}, {-80, -32, -128}, {-80, 32, -96}, {-80, -32, -96}},
     {-ONE, 0, 0},
     {0x9020, 0x902F, 0x9620, 0x962F}                                                                                   },
    {13,
     {{112, 32, -96}, {80, 32, -96}, {112, -32, -96}, {80, -32, -96}},
     {0, 0, ONE},
     {0x9000, 0x9004, 0x9B00, 0x9B04}                                                                                   },
    {13,
     {{80, 32, -128}, {80, -32, -128}, {80, 32, -96}, {80, -32, -96}},
     {-ONE, 0, 0},
     {0x9020, 0x902F, 0x9620, 0x962F}                                                                                   },
};

AreaDefRow g_AreaDefRows[AREA193_DEF_ROWS_COUNT] = {
    {{20, 0, 1, 128}, g_AreaDefTarget0},
    {{7, 1, 1, 0},    g_AreaDefTarget1}
};

PORT(const)
Callback g_AreaSteps[AREA193_STEPS_COUNT] = {UI_MessageAnswerSetFromAnswerMessages,
                                             Area_StartCampScript,
                                             Area_RefillWaterJugs,
                                             Area_AnswerPickRecordPair,
                                             Area_SelectDesertRoute,
                                             Area_CheckAdultRyu};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[5],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       0,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[5],
                       Area_EnterDesertCamp};

/* D_801F39FC */
u16 g_AreaAnswerMessages[AREA193_ANSWER_MESSAGES_COUNT] = {9, 10, 11, 12, 13, 14};

/* D_801F3A08 */
u16 g_CampScriptMessages[DESERT_CAMP_SCRIPT_MSG_COUNT] = {15, 16, 17, 14};

/* D_801F3A10 */
u16 g_WaterJugMessages[DESERT_WATER_JUG_MSG_COUNT] = {24, 35, 0xFFFF, 0};

ScriptSelectorSpec g_AreaDesertCampAnswerArgs[DESERT_CAMP_ANSWER_ARG_COUNT] = {
    {8, 0},
    {1, 0},
    {4, 0},
    {5, 0},
    {7, 0},
    {9, 0}
};
