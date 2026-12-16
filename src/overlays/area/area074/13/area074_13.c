/* area074: one source file; the bytes show no boundary inside this image. */
#include "area074_13.h"

#define AREA074_EXITS_BYTES          300
#define AREA074_SETUP_STREAM_BYTES   1376
#define AREA074_SCRIPT_0_BYTES       4
#define AREA074_SCRIPT_1_BYTES       92
#define AREA074_SCRIPT_2_BYTES       4
#define AREA074_SCRIPT_3_BYTES       12
#define AREA074_SCRIPT_4_BYTES       68
#define AREA074_SCRIPTS_COUNT        5
#define AREA074_SCRIPT_14_0_BYTES    8
#define AREA074_SCRIPT_14_1_BYTES    8
#define AREA074_SCRIPT_14_2_BYTES    8
#define AREA074_SCRIPT_14_3_BYTES    80
#define AREA074_SCRIPT_14_4_BYTES    24
#define AREA074_SCRIPT_14_5_BYTES    24
#define AREA074_SCRIPT_14_6_BYTES    12
#define AREA074_SCRIPT_14_7_BYTES    4
#define AREA074_SCRIPT_14_8_BYTES    64
#define AREA074_SCRIPT_14_9_BYTES    8
#define AREA074_SCRIPTS_14_COUNT     10
#define AREA074_SETUP_CHAIN_0_BYTES  16
#define AREA074_SETUP_CHAIN_1_BYTES  16
#define AREA074_SETUP_CHAIN_2_BYTES  16
#define AREA074_SETUP_CHAIN_3_BYTES  16
#define AREA074_SETUP_CHAIN_4_BYTES  16
#define AREA074_SETUP_CHAIN_5_BYTES  16
#define AREA074_SETUP_CHAIN_6_BYTES  16
#define AREA074_SETUP_CHAIN_7_BYTES  16
#define AREA074_SETUP_CHAIN_8_BYTES  16
#define AREA074_SETUP_CHAIN_9_BYTES  16
#define AREA074_SETUP_CHAIN_10_BYTES 16
#define AREA074_SETUP_CHAIN_11_BYTES 16
#define AREA074_SETUP_CHAIN_12_BYTES 16
#define AREA074_SETUP_CHAIN_13_BYTES 16
#define AREA074_SETUP_CHAIN_14_BYTES 16
#define AREA074_SETUP_CHAIN_15_BYTES 16
#define AREA074_SETUP_CHAIN_16_BYTES 16
#define AREA074_SETUP_CHAIN_17_BYTES 16
#define AREA074_SETUP_CHAIN_18_BYTES 16
#define AREA074_SETUP_CHAIN_19_BYTES 16
#define AREA074_SETUP_CHAIN_20_BYTES 16
#define AREA074_SETUP_CHAIN_21_BYTES 16
#define AREA074_SETUP_CHAIN_22_BYTES 16
#define AREA074_SETUP_CHAIN_23_BYTES 16
#define AREA074_SETUP_CHAIN_24_BYTES 16
#define AREA074_SETUP_CHAIN_25_BYTES 16
#define AREA074_SETUP_CHAIN_26_BYTES 16
#define AREA074_SETUP_CHAIN_27_BYTES 100
#define AREA074_SETUP_CHAIN_28_BYTES 16
#define AREA074_SETUP_CHAIN_29_BYTES 16
#define AREA074_SETUP_CHAIN_30_BYTES 12
#define AREA074_SETUP_LISTS_COUNT    31
#define AREA074_DEF_TARGET_0_COUNT   14
#define AREA074_DEF_ROWS_COUNT       1
#define AREA074_AREA_SCRIPTS_COUNT   2
#define AREA074_STEPS_COUNT          5

/* func_801F2C04 */
MATCH static void Area_AnswerMasterApprentice(void) {
    s8  sel;
    s32 request;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        if (g_LearnedAbilitiesWord5 & 0x20) {
            g_UIMessageState.request = MSG_AREA074_MASTER_ACCEPT_APPRENTICE;
            return;
        }
        request = MSG_AREA074_MASTER_REFUSE_APPRENTICE;
    } else {
        request = MSG_AREA074_MASTER_FAREWELL;
    }
    g_UIMessageState.request = request;
    g_MenuMasterStep         = MASTER_STEP_APPLY_MODE;
}

/* Area_AnswerMasterSubStep3 */
/* func_801F2C60 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
/* func_801F2C90 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CC0 */
MATCH static void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA074_MASTER_FAREWELL);
}

/* func_801F2D04 */
MATCH static void Area_AnswerFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA074_MASTER_FAREWELL);
}

/* func_801F2D48 */
MATCH void Area_UrkanTapaPushBlock(void) {
    u8 dir;

    g_CurrentActor->interaction_flags &= 0xFE;
    if (g_Game.members[0].chr.character_id != CHAR_ID_GARR) {
        return;
    }
    dir = g_Game.members[0].facing & 0x7;
    if (SELF(Actor)->timer != 0) {
        return;
    }
    if (dir != 5 && dir != 1) {
        return;
    }
    SELF(Actor)->direction = dir;
    if (Actor_IsAheadBlocked(g_CurrentActor)) {
        return;
    }
    g_CurrentActor->move_timer = 3;
    Area_MoveActorRoute(g_ScriptState, dir);
    if (dir == 5) {
        if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_ANGEL_TOWER], 6) != 0) {
            SYS_ClearFlag(g_SaveData.scene_flag_rows[SCENARIO_ANGEL_TOWER], 6);
        } else {
            SYS_SetFlag(g_SaveData.scene_flag_rows[SCENARIO_ANGEL_TOWER], 5);
        }
    } else {
        SYS_SetFlag(g_SaveData.scene_flag_rows[SCENARIO_ANGEL_TOWER], 6);
    }
    SND_PlaySectionSE(g_Game.members[0].script_section.value);
}

/* func_801F2E74 */
MATCH static void Area_ClearInteractionPending(void) {
    g_CurrentActor->interaction_flags = (u8)(g_CurrentActor->interaction_flags & 0xFE);
}

/* func_801F2E94 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 7;
    return 0;
}

u8 g_AreaExits[AREA074_EXITS_BYTES] = {
    10, 27, 74, 0, 128, 133, 0,   6,  0, 2, 5, 0, 133, 5,  74, 0, 128, 10, 0,   26, 0, 2, 1, 0,
    12, 34, 74, 0, 0,   139, 0,   15, 1, 2, 7, 0, 140, 14, 74, 0, 0,   13, 128, 34, 1, 3, 3, 0,
    13, 16, 74, 0, 0,   117, 0,   13, 1, 2, 7, 0, 118, 12, 74, 0, 0,   14, 128, 16, 1, 3, 3, 0,
    27, 25, 74, 0, 0,   92,  0,   38, 1, 2, 7, 0, 93,  37, 74, 0, 0,   28, 128, 25, 1, 3, 3, 0,
    34, 27, 74, 0, 0,   117, 128, 37, 1, 2, 3, 0, 116, 37, 74, 0, 0,   33, 128, 27, 1, 2, 7, 0,
    39, 26, 74, 0, 0,   122, 0,   36, 1, 2, 7, 0, 123, 35, 74, 0, 0,   40, 128, 26, 1, 3, 3, 0,
    30, 5,  74, 0, 0,   91,  128, 3,  1, 2, 3, 0, 90,  3,  74, 0, 0,   29, 128, 5,  1, 2, 7, 0,
    30, 12, 74, 0, 0,   92,  0,   15, 0, 2, 1, 0, 91,  16, 74, 0, 128, 30, 0,   13, 0, 3, 5, 0,
    32, 9,  74, 0, 0,   95,  0,   12, 1, 2, 7, 0, 96,  11, 74, 0, 0,   33, 128, 9,  1, 3, 3, 0,
    39, 5,  74, 0, 0,   164, 128, 3,  1, 2, 3, 0, 163, 3,  74, 0, 0,   38, 128, 5,  1, 2, 7, 0,
    44, 7,  74, 0, 0,   173, 0,   6,  1, 2, 7, 0, 174, 5,  74, 0, 0,   45, 128, 7,  1, 3, 3, 0,
    38, 14, 74, 0, 0,   163, 0,   16, 0, 2, 1, 0, 162, 17, 74, 0, 128, 38, 0,   15, 0, 3, 5, 0,
    53, 19, 88, 0, 0,   53,  0,   35, 1, 4, 4, 0};

u8 g_AreaSetupStream[AREA074_SETUP_STREAM_BYTES] = {
    244, 0,   246, 7,   244, 8,   246, 0,   19,  1,   119, 0,   3,   3,   0,   47,  0,   14,  6,   0,   0,   0,   128,
    0,   21,  1,   172, 0,   3,   3,   0,   45,  0,   5,   6,   0,   0,   0,   128, 1,   19,  1,   174, 0,   3,   3,
    0,   43,  0,   29,  6,   0,   0,   0,   128, 2,   23,  1,   173, 0,   3,   3,   0,   44,  0,   29,  6,   0,   0,
    0,   128, 3,   16,  1,   110, 0,   3,   3,   0,   46,  0,   34,  6,   0,   0,   8,   128, 4,   17,  0,   110, 0,
    3,   3,   0,   46,  0,   35,  3,   2,   0,   0,   0,   11,  19,  1,   120, 0,   3,   3,   0,   37,  0,   11,  6,
    0,   0,   0,   128, 5,   19,  1,   122, 0,   3,   3,   0,   34,  0,   6,   6,   0,   0,   24,  128, 6,   19,  1,
    172, 0,   3,   3,   0,   28,  0,   29,  3,   2,   0,   0,   128, 7,   16,  1,   101, 0,   3,   3,   0,   17,  0,
    23,  6,   0,   0,   8,   128, 8,   16,  1,   121, 0,   3,   3,   0,   18,  0,   30,  6,   0,   0,   8,   0,   20,
    16,  1,   108, 0,   3,   3,   0,   20,  0,   31,  6,   0,   0,   8,   0,   21,  16,  1,   109, 0,   3,   3,   0,
    20,  0,   29,  6,   0,   0,   8,   0,   22,  16,  1,   110, 0,   3,   3,   0,   19,  0,   28,  6,   0,   0,   8,
    0,   23,  16,  1,   102, 0,   3,   3,   0,   19,  0,   8,   6,   0,   0,   24,  128, 9,   19,  1,   174, 0,   3,
    3,   0,   16,  0,   28,  6,   0,   0,   0,   128, 10,  16,  1,   102, 0,   3,   3,   0,   27,  0,   24,  6,   0,
    0,   8,   128, 11,  16,  1,   103, 0,   3,   3,   0,   19,  0,   7,   6,   0,   0,   24,  128, 12,  17,  1,   119,
    0,   3,   3,   0,   11,  0,   4,   6,   0,   0,   0,   128, 13,  16,  1,   123, 0,   3,   3,   0,   10,  0,   15,
    6,   0,   0,   8,   0,   34,  23,  1,   172, 0,   3,   3,   0,   11,  0,   15,  6,   0,   0,   0,   0,   35,  248,
    246, 1,   249, 7,   241, 2,   4,   1,   1,   144, 0,   3,   3,   1,   88,  1,   9,   4,   2,   0,   72,  255, 255,
    1,   253, 17,  1,   144, 0,   3,   3,   1,   88,  1,   9,   6,   0,   0,   8,   255, 255, 254, 250, 248, 246, 2,
    16,  1,   107, 0,   3,   3,   0,   112, 0,   13,  6,   0,   0,   8,   0,   51,  16,  1,   145, 0,   3,   3,   1,
    114, 1,   9,   6,   0,   0,   8,   255, 255, 17,  1,   145, 0,   3,   3,   1,   114, 1,   3,   6,   0,   0,   8,
    255, 255, 248, 246, 3,   16,  1,   106, 0,   3,   3,   0,   135, 0,   12,  6,   0,   0,   8,   128, 17,  248, 246,
    4,   18,  1,   123, 0,   3,   3,   0,   166, 0,   5,   6,   0,   0,   8,   128, 15,  16,  1,   104, 0,   3,   3,
    0,   171, 0,   7,   6,   0,   0,   24,  0,   39,  16,  1,   104, 0,   3,   3,   0,   172, 0,   4,   6,   0,   0,
    24,  0,   40,  16,  1,   105, 0,   3,   3,   0,   171, 0,   5,   6,   0,   0,   24,  0,   41,  85,  1,   174, 3,
    3,   0,   160, 0,   12,  6,   0,   0,   64,  0,   42,  0,   0,   15,  85,  1,   173, 3,   3,   0,   164, 0,   12,
    6,   0,   0,   64,  0,   43,  0,   0,   16,  248, 246, 5,   80,  1,   122, 3,   3,   0,   88,  0,   37,  6,   0,
    0,   72,  0,   45,  0,   3,   0,   19,  1,   174, 0,   3,   3,   0,   90,  0,   39,  3,   2,   0,   0,   0,   46,
    19,  1,   119, 0,   3,   3,   0,   90,  0,   35,  6,   0,   0,   0,   128, 16,  248, 246, 6,   80,  1,   123, 3,
    3,   0,   117, 0,   35,  6,   0,   0,   88,  0,   44,  0,   1,   10,  248, 245, 248, 246, 9,   246, 10,  246, 11,
    246, 12,  246, 13,  246, 14,  246, 15,  244, 8,   246, 0,   19,  1,   119, 0,   3,   3,   0,   47,  0,   14,  6,
    0,   0,   0,   128, 14,  21,  1,   173, 0,   3,   3,   0,   45,  0,   5,   6,   0,   0,   0,   128, 18,  19,  1,
    122, 0,   3,   3,   5,   36,  0,   16,  6,   0,   0,   24,  0,   66,  16,  1,   122, 0,   3,   3,   0,   35,  5,
    16,  6,   0,   0,   8,   128, 19,  19,  1,   183, 0,   3,   3,   0,   42,  0,   27,  3,   3,   0,   0,   0,   68,
    16,  1,   102, 0,   3,   3,   0,   40,  5,   29,  6,   0,   0,   8,   128, 20,  21,  1,   172, 0,   3,   3,   0,
    47,  0,   31,  3,   2,   0,   0,   0,   70,  16,  1,   121, 0,   3,   3,   0,   18,  0,   27,  6,   0,   0,   24,
    0,   71,  16,  1,   108, 0,   3,   3,   0,   18,  0,   29,  6,   0,   0,   24,  0,   72,  16,  1,   109, 0,   3,
    3,   0,   20,  0,   29,  6,   0,   0,   24,  0,   73,  17,  1,   120, 0,   3,   3,   0,   19,  0,   30,  6,   0,
    0,   0,   128, 21,  16,  1,   102, 0,   3,   3,   0,   17,  5,   22,  6,   0,   0,   8,   0,   75,  16,  1,   101,
    0,   3,   3,   0,   17,  5,   20,  6,   0,   0,   8,   0,   76,  16,  0,   33,  0,   3,   3,   0,   17,  5,   18,
    6,   0,   0,   8,   0,   77,  19,  1,   174, 0,   3,   3,   0,   13,  0,   27,  6,   0,   0,   0,   128, 22,  23,
    1,   173, 0,   3,   3,   0,   14,  0,   27,  6,   0,   0,   0,   128, 23,  16,  1,   122, 0,   3,   3,   0,   9,
    0,   20,  6,   0,   0,   8,   128, 24,  23,  1,   119, 0,   3,   3,   0,   10,  5,   20,  6,   0,   0,   0,   128,
    25,  16,  1,   103, 0,   3,   3,   0,   14,  5,   14,  6,   0,   0,   24,  0,   82,  21,  1,   172, 0,   3,   3,
    0,   10,  0,   10,  3,   2,   0,   0,   128, 26,  17,  0,   56,  0,   1,   1,   5,   27,  5,   35,  6,   0,   0,
    8,   0,   84,  16,  2,   115, 0,   3,   3,   0,   33,  0,   6,   6,   0,   0,   24,  0,   85,  16,  2,   115, 0,
    3,   3,   5,   31,  5,   9,   6,   0,   0,   24,  0,   86,  19,  1,   120, 0,   3,   3,   0,   37,  5,   11,  6,
    0,   0,   0,   0,   87,  248, 246, 1,   0,   1,   144, 0,   3,   3,   0,   89,  1,   9,   4,   2,   0,   73,  128,
    27,  3,   1,   1,   144, 0,   3,   3,   1,   88,  1,   9,   4,   2,   0,   72,  255, 255, 4,   16,  1,   122, 0,
    3,   3,   5,   90,  0,   8,   6,   0,   0,   72,  128, 28,  248, 246, 2,   16,  1,   107, 0,   3,   3,   0,   112,
    0,   13,  6,   0,   0,   72,  0,   90,  16,  1,   145, 0,   3,   3,   1,   114, 1,   9,   6,   0,   0,   72,  255,
    255, 248, 246, 3,   16,  1,   106, 0,   3,   3,   0,   135, 5,   12,  6,   0,   0,   72,  128, 29,  16,  1,   104,
    0,   3,   3,   0,   137, 5,   12,  6,   0,   0,   88,  0,   92,  248, 246, 4,   85,  1,   174, 3,   3,   0,   160,
    0,   12,  6,   0,   0,   64,  0,   93,  0,   0,   15,  85,  1,   173, 3,   3,   0,   164, 0,   12,  6,   0,   0,
    64,  0,   94,  0,   0,   16,  16,  1,   104, 0,   3,   3,   0,   171, 0,   7,   6,   0,   0,   88,  0,   95,  16,
    1,   105, 0,   3,   3,   0,   171, 0,   5,   6,   0,   0,   88,  0,   96,  248, 246, 5,   80,  1,   122, 3,   3,
    0,   88,  5,   36,  6,   0,   0,   72,  0,   98,  0,   3,   0,   17,  0,   87,  0,   3,   3,   0,   90,  0,   40,
    3,   2,   0,   64,  0,   99,  248, 246, 6,   83,  1,   173, 3,   3,   0,   117, 0,   35,  6,   0,   0,   64,  0,
    100, 0,   1,   10,  248, 245, 248, 245, 240, 8,   0,   249, 7,   240, 2,   5,   179, 1,   33,  1,   11,  4,   2,
    0,   0,   0,   2,   0,   0,   52,  253, 240, 2,   6,   179, 1,   33,  1,   7,   4,   2,   0,   0,   0,   2,   0,
    0,   52,  253, 179, 1,   33,  1,   9,   4,   2,   0,   0,   0,   2,   0,   0,   52,  254, 254, 250, 254, 240, 8,
    4,   16,  1,   124, 0,   3,   3,   1,   168, 1,   5,   6,   0,   0,   72,  192, 30,  254, 255};

u8 g_AreaScript0[AREA074_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA074_SCRIPT_1_BYTES] = {
    161, 1,  95, 95, 227, 53,  162, 161, 3,   87,  14,  0,  0,  0, 227, 54, 162, 161, 5,   14,  2,  0,  0,
    95,  14, 0,  0,  0,   227, 56,  162, 161, 7,   14,  3,  0,  0, 86,  14, 0,   0,   0,   86,  14, 4,  0,
    0,   86, 14, 0,  0,   0,   86,  227, 57,  162, 161, 9,  14, 2, 0,   0,  84,  14,  0,   0,   0,  84, 14,
    2,   0,  0,  84, 14,  0,   0,   0,   84,  227, 58,  14, 1,  0, 0,   95, 227, 59,  162, 255, 0,  0,  0};

u8 g_AreaScript2[AREA074_SCRIPT_2_BYTES] = {214, 202, 0, 255};

u8 g_AreaScript3[AREA074_SCRIPT_3_BYTES] = {160, 0, 202, 1, 244, 254, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript4[AREA074_SCRIPT_4_BYTES] = {
    161, 10, 149, 0,  30, 159, 14,  1,   0,  0,   227, 117, 162, 161, 12, 14, 0,   0, 0,   162, 161, 16,  14,
    3,   0,  0,   86, 14, 0,   0,   0,   86, 14,  4,   0,   0,   86,  14, 0,  0,   0, 86,  227, 120, 162, 161,
    18,  14, 0,   0,  0,  84,  227, 121, 95, 162, 161, 20,  14,  1,   0,  0,  160, 0, 255, 0,   0,   0};

u8* g_AreaScripts[AREA074_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4};

u8 g_AreaScript14_0[AREA074_SCRIPT_14_0_BYTES] = {35, 2, 128, 128, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA074_SCRIPT_14_1_BYTES] = {3, 2, 128, 128, 3, 4, 4, 0};

u8 g_AreaScript14_2[AREA074_SCRIPT_14_2_BYTES] = {3, 2, 128, 128, 5, 6, 6, 0};

u8 g_AreaScript14_3[AREA074_SCRIPT_14_3_BYTES] = {
    160, 0,  13, 0,   0,  0,   0,   72, 130, 13, 96,  128, 11, 128, 131, 77, 21, 72,  161, 2,
    14,  35, 0,  0,   86, 14,  7,   0,  0,   86, 162, 161, 4,  14,  35,  0,  0,  86,  14,  7,
    0,   0,  86, 227, 55, 162, 161, 6,  14,  35, 0,   0,   86, 14,  7,   0,  0,  86,  95,  162,
    161, 8,  14, 35,  0,  0,   86,  14, 7,   0,  0,   86,  95, 162, 161, 10, 95, 160, 0,   216};

u8 g_AreaScript14_4[AREA074_SCRIPT_14_4_BYTES] = {13, 0,   0,   0,  0,  72, 130, 95,  95, 13,  96, 128,
                                                  11, 128, 131, 73, 20, 20, 72,  161, 10, 239, 0,  0};

u8 g_AreaScript14_5[AREA074_SCRIPT_14_5_BYTES] = {13, 0,   0,  0,   0,   72, 130, 95, 95,  95,  95, 13,
                                                  96, 128, 11, 128, 131, 78, 19,  72, 162, 161, 10, 239};

u8 g_AreaScript14_6[AREA074_SCRIPT_14_6_BYTES] = {95, 95, 98, 82, 228, 82, 227, 114, 240, 239, 0, 0};

u8 g_AreaScript14_7[AREA074_SCRIPT_14_7_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_8[AREA074_SCRIPT_14_8_BYTES] = {
    95,  95,  98, 82,  228, 82, 227, 115, 100, 82,  228, 82,  99,  82, 228, 82,  2,  248, 1,   227, 116, 160,
    10,  161, 11, 145, 0,   45, 159, 95,  95,  227, 118, 162, 161, 13, 148, 0,   45, 159, 227, 119, 95,  95,
    162, 161, 17, 145, 0,   45, 159, 162, 161, 19,  98,  82,  228, 82, 162, 161, 0,  240, 239, 0};

u8 g_AreaScript14_9[AREA074_SCRIPT_14_9_BYTES] = {72, 161, 14, 140, 147, 159, 162, 239};

u8* g_AreaScripts14[AREA074_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3,
                                                 g_AreaScript14_4, g_AreaScript14_5, g_AreaScript14_6, g_AreaScript14_7,
                                                 g_AreaScript14_8, g_AreaScript14_9};

u8 g_AreaSetupChain0[AREA074_SETUP_CHAIN_0_BYTES] = {240, 11, 2, 208, 0, 0, 2, 253, 208, 0, 0, 1, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA074_SETUP_CHAIN_1_BYTES] = {240, 11, 2, 208, 0, 0, 4, 253, 208, 0, 0, 3, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA074_SETUP_CHAIN_2_BYTES] = {240, 11, 2, 208, 0, 0, 6, 253, 208, 0, 0, 5, 254, 255, 0, 0};

u8 g_AreaSetupChain3[AREA074_SETUP_CHAIN_3_BYTES] = {240, 11, 2, 208, 0, 0, 8, 253, 208, 0, 0, 7, 254, 255, 0, 0};

u8 g_AreaSetupChain4[AREA074_SETUP_CHAIN_4_BYTES] = {240, 11, 2, 208, 0, 0, 10, 253, 208, 0, 0, 9, 254, 255, 0, 0};

u8 g_AreaSetupChain5[AREA074_SETUP_CHAIN_5_BYTES] = {240, 11, 2, 208, 0, 0, 13, 253, 208, 0, 0, 12, 254, 255, 0, 0};

u8 g_AreaSetupChain6[AREA074_SETUP_CHAIN_6_BYTES] = {240, 11, 2, 208, 0, 0, 15, 253, 208, 0, 0, 14, 254, 255, 0, 0};

u8 g_AreaSetupChain7[AREA074_SETUP_CHAIN_7_BYTES] = {240, 11, 2, 208, 0, 0, 17, 253, 208, 0, 0, 16, 254, 255, 0, 0};

u8 g_AreaSetupChain8[AREA074_SETUP_CHAIN_8_BYTES] = {240, 11, 2, 208, 0, 0, 19, 253, 208, 0, 0, 18, 254, 255, 0, 0};

u8 g_AreaSetupChain9[AREA074_SETUP_CHAIN_9_BYTES] = {240, 11, 2, 208, 0, 0, 25, 253, 208, 0, 0, 24, 254, 255, 0, 0};

u8 g_AreaSetupChain10[AREA074_SETUP_CHAIN_10_BYTES] = {240, 11, 2, 208, 0, 0, 27, 253, 208, 0, 0, 26, 254, 255, 0, 0};

u8 g_AreaSetupChain11[AREA074_SETUP_CHAIN_11_BYTES] = {240, 11, 2, 208, 0, 0, 29, 253, 208, 0, 0, 28, 254, 255, 0, 0};

u8 g_AreaSetupChain12[AREA074_SETUP_CHAIN_12_BYTES] = {240, 11, 2, 208, 0, 0, 31, 253, 208, 0, 0, 30, 254, 255, 0, 0};

u8 g_AreaSetupChain13[AREA074_SETUP_CHAIN_13_BYTES] = {240, 11, 2, 208, 0, 0, 33, 253, 208, 0, 0, 32, 254, 255, 0, 0};

u8 g_AreaSetupChain14[AREA074_SETUP_CHAIN_14_BYTES] = {240, 11, 2, 208, 0, 0, 101, 253, 208, 0, 0, 64, 254, 255, 0, 0};

u8 g_AreaSetupChain15[AREA074_SETUP_CHAIN_15_BYTES] = {240, 11, 2, 208, 0, 0, 38, 253, 208, 0, 0, 37, 254, 255, 0, 0};

u8 g_AreaSetupChain16[AREA074_SETUP_CHAIN_16_BYTES] = {240, 11, 2, 208, 0, 0, 48, 253, 208, 0, 0, 47, 254, 255, 0, 0};

u8 g_AreaSetupChain17[AREA074_SETUP_CHAIN_17_BYTES] = {240, 11, 2, 208, 0, 0, 50, 253, 208, 0, 0, 49, 254, 255, 0, 0};

u8 g_AreaSetupChain18[AREA074_SETUP_CHAIN_18_BYTES] = {240, 11, 2, 208, 0, 0, 102, 253, 208, 0, 0, 65, 254, 255, 0, 0};

u8 g_AreaSetupChain19[AREA074_SETUP_CHAIN_19_BYTES] = {240, 11, 2, 208, 0, 0, 103, 253, 208, 0, 0, 67, 254, 255, 0, 0};

u8 g_AreaSetupChain20[AREA074_SETUP_CHAIN_20_BYTES] = {240, 11, 2, 208, 0, 0, 104, 253, 208, 0, 0, 69, 254, 255, 0, 0};

u8 g_AreaSetupChain21[AREA074_SETUP_CHAIN_21_BYTES] = {240, 11, 2, 208, 0, 0, 105, 253, 208, 0, 0, 74, 254, 255, 0, 0};

u8 g_AreaSetupChain22[AREA074_SETUP_CHAIN_22_BYTES] = {240, 11, 2, 208, 0, 0, 106, 253, 208, 0, 0, 78, 254, 255, 0, 0};

u8 g_AreaSetupChain23[AREA074_SETUP_CHAIN_23_BYTES] = {240, 11, 2, 208, 0, 0, 107, 253, 208, 0, 0, 79, 254, 255, 0, 0};

u8 g_AreaSetupChain24[AREA074_SETUP_CHAIN_24_BYTES] = {240, 11, 2, 208, 0, 0, 108, 253, 208, 0, 0, 80, 254, 255, 0, 0};

u8 g_AreaSetupChain25[AREA074_SETUP_CHAIN_25_BYTES] = {240, 11, 2, 208, 0, 0, 109, 253, 208, 0, 0, 81, 254, 255, 0, 0};

u8 g_AreaSetupChain26[AREA074_SETUP_CHAIN_26_BYTES] = {240, 11, 2, 208, 0, 0, 110, 253, 208, 0, 0, 83, 254, 255, 0, 0};

u8 g_AreaSetupChain27[AREA074_SETUP_CHAIN_27_BYTES] = {
    240, 0,   9,   240, 11,  2,   241, 2,   32,  208, 0,   0,   113, 208, 8,   128, 4,   254, 253, 208,
    0,   0,   88,  254, 253, 240, 0,   10,  241, 2,   55,  240, 11,  2,   241, 2,   52,  208, 0,   0,
    113, 208, 8,   128, 11,  253, 208, 0,   0,   122, 254, 253, 208, 0,   0,   88,  254, 253, 240, 2,
    61,  240, 11,  2,   208, 0,   0,   123, 253, 208, 0,   0,   88,  254, 253, 208, 0,   0,   88,  254,
    254, 253, 240, 11,  2,   208, 0,   0,   123, 253, 208, 0,   0,   88,  254, 254, 254, 255, 0,   0};

u8 g_AreaSetupChain28[AREA074_SETUP_CHAIN_28_BYTES] = {240, 11, 2, 208, 0, 0, 111, 253, 208, 0, 0, 89, 254, 255, 0, 0};

u8 g_AreaSetupChain29[AREA074_SETUP_CHAIN_29_BYTES] = {240, 11, 2, 208, 0, 0, 112, 253, 208, 0, 0, 91, 254, 255, 0, 0};

u8 g_AreaSetupChain30[AREA074_SETUP_CHAIN_30_BYTES] = {208, 0, 255, 255, 208, 8, 128, 28, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA074_SETUP_LISTS_COUNT] = {
    g_AreaSetupChain0,  g_AreaSetupChain1,  g_AreaSetupChain2,  g_AreaSetupChain3,  g_AreaSetupChain4,
    g_AreaSetupChain5,  g_AreaSetupChain6,  g_AreaSetupChain7,  g_AreaSetupChain8,  g_AreaSetupChain9,
    g_AreaSetupChain10, g_AreaSetupChain11, g_AreaSetupChain12, g_AreaSetupChain13, g_AreaSetupChain14,
    g_AreaSetupChain15, g_AreaSetupChain16, g_AreaSetupChain17, g_AreaSetupChain18, g_AreaSetupChain19,
    g_AreaSetupChain20, g_AreaSetupChain21, g_AreaSetupChain22, g_AreaSetupChain23, g_AreaSetupChain24,
    g_AreaSetupChain25, g_AreaSetupChain26, g_AreaSetupChain27, g_AreaSetupChain28, g_AreaSetupChain29,
    g_AreaSetupChain30};

PanelPiece g_AreaDefTarget0[AREA074_DEF_TARGET_0_COUNT] = {
    {3,
     {{-96, -128, -160}, {-16, -128, -240}, {-80, -32, -144}, {0, -16, -208}},
     {-2701, 932, -2934},
     {0x8701, 0x7000, 0x8715, 0x7215}                                                                                               },
    {3,
     {{-96, -128, -160}, {-80, -32, -144}, {-112, -128, -112}, {-112, 32, -96}},
     {-2560, 1015, -3032},
     {0x8D00, 0x8F0E, 0x9701, 0x9716}                                                                                               },
    {3,
     {{-16, -128, -240}, {96, -128, -224}, {0, -16, -208}, {96, -32, -192}},
     {656, 1154, -3875},
     {0x8620, 0x7021, 0x8636, 0x7234}                                                                                               },
    {3,
     {{96, -128, -224}, {112, -128, -144}, {96, -32, -192}, {128, 0, -128}},
     {4012, -44, -825},
     {0x71BB, 0x86B9, 0x75B0, 0x86AC}                                                                                               },
    {3, {{128, 80, 0}, {0, 112, 0}, {112, 64, -64}, {0, 96, -96}},               {846, 3936, -757}, {0x7EA6, 0x7E94, 0x76A4, 0x7095}},
    {3,
     {{0, -16, -208}, {96, -32, -192}, {0, 32, -128}, {128, 0, -128}},
     {801, 3564, -1853},
     {0x707A, 0x768C, 0x8979, 0x898E}                                                                                               },
    {3,
     {{0, -16, -208}, {0, 32, -128}, {-80, -32, -144}, {-112, 32, -96}},
     {-744, 3342, -2248},
     {0x7056, 0x8656, 0x7A44, 0x8A40}                                                                                               },
    {3,
     {{-112, 96, 0}, {-96, 80, -64}, {0, 112, 0}, {0, 96, -96}},
     {-1204, 3649, -1418},
     {0x9A5D, 0x8B60, 0x9A72, 0x8371}                                                                                               },
    {3,
     {{112, 64, -64}, {0, 96, -96}, {128, 0, -128}, {0, 32, -128}},
     {1591, 2102, -3135},
     {0x9F8C, 0x9B79, 0x908E, 0x907B}                                                                                               },
    {3,
     {{-96, 80, -64}, {-112, 32, -96}, {0, 96, -96}, {0, 32, -128}},
     {-886, 2925, -2727},
     {0x7D5D, 0x715D, 0x7F70, 0x7172}                                                                                               },
    {3,
     {{128, 80, 0}, {112, 64, -64}, {128, 32, 0}, {128, 0, -128}},
     {3588, 1565, -1205},
     {0x9E95, 0x9297, 0x9E9B, 0x849F}                                                                                               },
    {3,
     {{128, 32, 0}, {128, 0, -128}, {128, -128, 0}, {112, -128, -144}},
     {4089, -118, -217},
     {0x8EC1, 0x73C5, 0x8ED4, 0x70D4}                                                                                               },
    {3,
     {{-112, 96, 0}, {-128, 0, 0}, {-96, 80, -64}, {-112, 32, -96}},
     {-3996, 723, -536},
     {0xA24E, 0xA23D, 0x964A, 0x9040}                                                                                               },
    {3,
     {{-112, 32, -96}, {-128, 0, 0}, {-112, -128, -112}, {-128, -128, 0}},
     {-4023, 0, -772},
     {0x8D36, 0xA631, 0x8D19, 0xA61A}                                                                                               },
};

AreaDefRow g_AreaDefRows[AREA074_DEF_ROWS_COUNT] = {
    {{14, 0, 1, 128}, g_AreaDefTarget0}
};

PORT(const)
Callback g_AreaAreaScripts[AREA074_AREA_SCRIPTS_COUNT] = {Area_UrkanTapaPushBlock, Area_ClearInteractionPending};

PORT(const)
Callback g_AreaSteps[AREA074_STEPS_COUNT] = {Area_AnswerMasterApprentice, Area_AnswerMasterSubStep3,
                                             Area_AnswerMasterSubStep5, Area_AnswerMasterFarewell, Area_AnswerFarewell};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[3],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       24,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
