/* area056: one source file; the bytes show no boundary inside this image. */
#include "area056_13.h"

#define AREA056_EXITS_BYTES         420
#define AREA056_UNK_2_C_BYTES       112
#define AREA056_SETUP_STREAM_BYTES  96
#define AREA056_SCRIPTS_COUNT       1
#define AREA056_SCRIPT_14_0_BYTES   8
#define AREA056_SCRIPT_14_1_BYTES   108
#define AREA056_SCRIPT_14_2_BYTES   48
#define AREA056_SCRIPTS_14_COUNT    3
#define AREA056_STEPS_COUNT         16
#define AREA056_SETUP_CHAIN_0_BYTES 12
#define AREA056_SETUP_LISTS_COUNT   1

static inline void Area_ChoiceSetFlag(u32 flag_bit) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        D_80145E91[0]           = 2;
        D_80145E92[0]           = 7;
        g_PartyLeaderSubStep[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 1) {
        SYS_SetFlag(D_80144EA0, flag_bit);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* func_801F2C04 */
MATCH static void Area_ChoiceSetFlag8(void) {
    Area_ChoiceSetFlag(8);
}

/* func_801F2CAC */
MATCH static void Area_ChoiceSetFlag9(void) {
    Area_ChoiceSetFlag(9);
}

/* func_801F2D54 */
MATCH static void Area_ChoiceSetFlag10(void) {
    Area_ChoiceSetFlag(10);
}

/* The Area_ChoiceSetFlag8 request entry with the palette and flag guards
 * swapped (scene flag 11). */
/* func_801F2DFC */
MATCH static void Area_ChoiceSetFlag11(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        D_80145E91[0]           = 2;
        D_80145E92[0]           = 7;
        g_PartyLeaderSubStep[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 0) {
        SYS_SetFlag(D_80144EA0, 11);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* func_801F2EA8 */
MATCH static void Area_ChoiceSetFlag12(void) {
    Area_ChoiceSetFlag(12);
}

/* The Area_ChoiceSetFlag8 request entry with the palette and flag guards
 * swapped (scene flag 13). */
/* func_801F2F50 */
MATCH static void Area_ChoiceSetFlag13(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        D_80145E91[0]           = 2;
        D_80145E92[0]           = 7;
        g_PartyLeaderSubStep[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 0) {
        SYS_SetFlag(D_80144EA0, 13);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* Twin of Area_ChoiceSetFlag8 in this image (scene flag 14 instead of 8);
 * consolidate the bodies in the polish pass. */
/* func_801F2FFC */
MATCH static void Area_ChoiceSetFlag14(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        D_80145E91[0]           = 2;
        D_80145E92[0]           = 7;
        g_PartyLeaderSubStep[0] = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
    if (g_UIMessageChoice == 1) {
        SYS_SetFlag(D_80144EA0, 14);
    }
    if (g_UIMessageChoice != 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* func_801F30A4 */
MATCH static void Area_AnswerSelectMessage(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 9);
}

/* func_801F30CC */
MATCH static void Area_AnswerMessage10(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0xA);
}

/* func_801F30F4 */
MATCH static void Area_AnswerMessage11(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0xFFFF, 0xB);
}

/* func_801F311C */
MATCH static void Area_AnswerMessage12(void) {
    WORLD_SELECT_ANSWER_MESSAGE_ON_VALUE(2, 0xC);
}

/* func_801F3144 */
MATCH static void Area_AnswerMessage13(void) {
    WORLD_SELECT_ANSWER_MESSAGE_ON_VALUE(1, 0xD);
}

/* func_801F316C */
MATCH static void Area_AnswerMessage14(void) {
    WORLD_SELECT_ANSWER_MESSAGE_ON_VALUE(1, 0xE);
}

/* func_801F3194 */
MATCH void Area_AnswerSetCellPalette(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        *D_80145E91           = 2;
        *D_80145E92           = 7;
        *g_PartyLeaderSubStep = 0;
        Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
    }
}

/* The cell's palette step: clears the pending message, plays the change sound, and applies the
 * cell palette once the counter byte has run to 0x7F. */
/* func_801F3200 */
MATCH static void Area_AnswerConfirmAllFlags(void) {
    u8* type;

    MESSAGE_REQUEST_CLEAR();
    type = D_80145E92;
    if (g_UIMessageChoice != 0) {
        return;
    }

    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
    if ((D_80144EA1 & 0x7F) != 0x7F) {
        return;
    }

    D_80145E91[0]           = 2;
    *type                   = 7;
    g_PartyLeaderSubStep[0] = 0;
    Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x), COORD_INT(g_Game.members[0].pos.y));
}

/* func_801F3284 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* func_801F32C8 */
MATCH static void Area_CatacombsDropStart(void) {
    Actor* actor;
    s16    height;

    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    height                  = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    actor                   = SELF(Actor);
    COORD_INT(actor->pos.z) = height + 0x7D0;
    actor->vars[1]          = 1;
    actor->vel.x            = 0;
    actor->vel.y            = 0;
    actor->vel.z            = 0;
    actor->gravity          = -8;
    g_GameState->u.field.slide_counter -= 2;
}

/* func_801F3354 */
MATCH static void Area_CatacombsDropFall(void) {
    s16 height;
    s16 landing_height;

    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    Actor_MovementUpdate();
    height         = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    landing_height = height;
    FAKE_OPAQUE(height); /* FAKE: keeps the compare's sign extension on the call result in v0. */
    if (COORD_INT(SELF(Actor)->pos.z) < height) {
        COORD_INT(SELF(Actor)->pos.z) = landing_height;
        SELF(Actor)->vel.z            = 0;
        SELF(Actor)->gravity          = 0;
        SELF(Actor)->vars[1]          = 2;
    }
    if ((SELF(Actor)->vars[2] == 0) &&
        (((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE)) == 0)) {
        Area_ScrollAdvance(COORD_INT(SELF(Actor)->pos.z));
    }
    g_Game.current->u.field.slide_counter -= 2;
}

/* func_801F3440 */
MATCH void Area_CatacombsDropLand(void) {
    g_AreaWalkFlags &= 0xFDFF;
    SELF(Actor)->vars[1] = 0;
}

/* func_801F3464 */
MATCH static void Area_DoNothing(void) {
}

/* func_801F346C */
MATCH static s32 Area_PressSwitch(void) {
    s32 bit;

    SYS_SetFlag(g_SaveData.scene_event_flags, 110);
    for (bit = 109; bit < 113; bit++) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, bit) == 0) {
            return 0;
        }
    }
    SYS_SetFlag(g_SaveData.scene_event_flags, 113);
    return 0;
}

u8 g_AreaExits[AREA056_EXITS_BYTES] = {
    16, 5,  41,  0,   128, 109, 0,  4,   0,   2,   1,   0,   16, 12, 56,  0,   128, 92,  0,  11, 0,   2,   5,   0,   92,
    10, 56, 0,   128, 16,  0,   11, 0,   2,   1,   0,   67,  40, 56, 0,   128, 142, 0,   5,  0,  2,   5,   0,   142, 4,
    56, 0,  128, 67,  0,   39,  0,  2,   1,   0,   152, 54,  37, 0,  128, 6,   0,   55,  0,  2,  5,   0,   7,   50,  56,
    0,  0,  83,  0,   51,  1,   3,  3,   0,   7,   51,  56,  0,  0,  83,  0,   51,  1,   3,  3,  0,   7,   52,  56,  0,
    0,  83, 0,   51,  1,   3,   3,  0,   7,   53,  56,  0,   0,  83, 0,   51,  1,   3,   3,  0,  22,  47,  56,  0,   0,
    98, 0,  47,  1,   2,   3,   0,  22,  48,  56,  0,   0,   98, 0,  47,  1,   2,   3,   0,  22, 49,  56,  0,   0,   98,
    0,  47, 1,   2,   3,   0,   27, 37,  56,  0,   0,   103, 0,  36, 1,   2,   3,   0,   28, 37, 56,  0,   0,   103, 0,
    36, 1,  2,   3,   0,   29,  37, 56,  0,   0,   103, 0,   36, 1,  2,   3,   0,   44,  36, 56, 0,   0,   122, 0,   36,
    1,  2,  3,   0,   44,  37,  56, 0,   0,   122, 0,   36,  1,  2,  3,   0,   44,  38,  56, 0,  0,   122, 0,   36,  1,
    2,  3,  0,   37,  32,  56,  0,  0,   113, 0,   31,  1,   2,  5,  0,   38,  32,  56,  0,  0,  113, 0,   31,  1,   2,
    5,  0,  39,  32,  56,  0,   0,  113, 0,   31,  1,   2,   5,  0,  20,  19,  56,  0,   0,  96, 0,   18,  1,   2,   3,
    0,  21, 19,  56,  0,   0,   96, 0,   18,  1,   2,   3,   0,  22, 19,  56,  0,   0,   96, 0,  18,  1,   2,   3,   0,
    27, 17, 56,  0,   0,   103, 0,  16,  1,   2,   3,   0,   28, 17, 56,  0,   0,   103, 0,  16, 1,   2,   3,   0,   29,
    17, 56, 0,   0,   103, 0,   16, 1,   2,   3,   0,   31,  17, 56, 0,   0,   107, 0,   16, 1,  2,   5,   0,   32,  17,
    56, 0,  0,   107, 0,   16,  1,  2,   5,   0,   33,  17,  56, 0,  0,   107, 0,   16,  1,  2,  5,   0,   29,  8,   56,
    0,  0,  104, 0,   7,   1,   2,  3,   0,   30,  8,   56,  0,  0,  104, 0,   7,   1,   2,  3,  0,   123, 39,  56,  0,
    0,  67, 0,   9,   1,   2,   5,  0,   124, 39,  56,  0,   0,  67, 0,   9,   1,   2,   5,  0};

u8 g_AreaUnk2C[AREA056_UNK_2_C_BYTES] = {
    29,  7,   1,  2,  1,  128, 1,   0,   32,  16,  1,  2,   2,   128, 1,   0,   28,  16,  1,  2,  3,   128, 1,
    0,   21,  18, 1,  2,  4,   128, 1,   0,   21,  48, 135, 2,   5,   128, 1,   0,   28,  36, 1,  2,   6,   128,
    1,   0,   38, 31, 1,  2,   7,   128, 1,   0,   43, 37,  135, 2,   8,   128, 1,   0,   6,  51, 135, 3,   15,
    128, 1,   0,  61, 23, 135, 2,   0,   128, 0,   0,  61,  13,  135, 2,   0,   128, 0,   0,  66, 7,   1,   3,
    0,   128, 0,  0,  75, 23,  131, 2,   0,   128, 0,  0,   75,  13,  131, 2,   0,   128, 0,  0};

u8 g_AreaSetupStream[AREA056_SETUP_STREAM_BYTES] = {
    240, 12, 114, 241, 12, 110, 16, 2,   163, 0,  3,  3, 0,  60, 0,  13, 6,   0, 0,   88, 192, 0,  254, 254,
    16,  0,  144, 0,   3,  3,   0,  151, 0,   52, 6,  0, 0,  8,  0,  20, 144, 0, 75,  0,  0,   34, 0,   50,
    22,  13, 0,   16,  0,  144, 0,  75,  0,   0,  15, 0, 9,  24, 38, 2,  16,  0, 144, 0,  75,  0,  0,   84,
    0,   51, 23,  16,  3,  16,  0,  144, 0,   75, 0,  0, 60, 0,  23, 25, 8,   0, 0,   0,  255, 0,  0,   0};

void* g_AreaScripts[AREA056_SCRIPTS_COUNT] = {g_AreaScripts};

u8 g_AreaScript14_0[AREA056_SCRIPT_14_0_BYTES] = {34, 0, 1, 0, 1, 0, 0, 0};

u8 g_AreaScript14_1[AREA056_SCRIPT_14_1_BYTES] = {
    14,  59, 0,  1,  244, 8,  0,   0,   245, 161, 1,  222, 0,   14,  57,  0,  0,   253, 228, 162, 56, 161,
    3,   14, 41, 0,  0,   82, 14,  5,   0,   0,   82, 14,  49,  0,   0,   82, 14,  5,   0,   0,   82, 2,
    236, 1,  95, 14, 33,  0,  0,   82,  14,  5,   0,  0,   82,  227, 17,  14, 33,  0,   0,   82,  14, 5,
    0,   0,  82, 2,  246, 2,  162, 161, 5,   147, 0,  28,  159, 14,  41,  0,  0,   82,  14,  5,   0,  0,
    82,  14, 49, 0,  0,   82, 14,  5,   0,   0,   82, 2,   236, 2,   227, 19, 162, 216, 0,   0};

u8 g_AreaScript14_2[AREA056_SCRIPT_14_2_BYTES] = {
    14,  59,  0,  1,   222, 0, 14, 57, 0, 0, 162, 253, 228, 60,  64, 72,  16,  24, 14,  21, 0,   0, 161, 2,
    228, 227, 16, 162, 161, 4, 14, 89, 0, 0, 95,  95,  228, 227, 18, 162, 161, 6,  160, 0,  239, 0, 0,   0};

u8* g_AreaScripts14[AREA056_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2};

Callback g_AreaSteps[AREA056_STEPS_COUNT] = {
    Area_ChoiceSetFlag8,  Area_ChoiceSetFlag9,       Area_ChoiceSetFlag10,       Area_ChoiceSetFlag11,
    Area_ChoiceSetFlag12, Area_ChoiceSetFlag13,      Area_ChoiceSetFlag14,       Area_AnswerSelectMessage,
    Area_AnswerMessage10, Area_AnswerMessage11,      Area_AnswerMessage12,       Area_AnswerMessage13,
    Area_AnswerMessage14, Area_AnswerSetCellPalette, Area_AnswerConfirmAllFlags, Area_RunSubStep};

u8 g_AreaSetupChain0[AREA056_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 22, 208, 8, 128, 52, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA056_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSteps,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       34,
                       13,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[15],
                       Area_DoNothing};

/* D_801F3898 */
Callback g_AreaSubStepHandlers[AREA056_SUB_STEP_HANDLERS_COUNT] = {Area_CatacombsDropStart, Area_CatacombsDropFall,
                                                                   Area_CatacombsDropLand};
