/* area155: one source file; the bytes show no boundary inside this image. */
#include "area155_13.h"
#include "hooks/mods.h"

#define AREA155_EXITS_BYTES         168
#define AREA155_SETUP_STREAM_BYTES  540
#define AREA155_SCRIPTS_COUNT       1
#define AREA155_SETUP_CHAIN_0_BYTES 16
#define AREA155_SETUP_LISTS_COUNT   1
#define AREA155_STEPS_COUNT         1

/* area155's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_AnswerKombinatRobotGift(void) {
    u8* record;
    u8  i;

    if (g_UIMessageChoice == 2) {
        record = Item_GetRecord(ITEM_CATEGORY_WEAPON, WEAPON_HOMING_BOMB);
        for (i = 0; i < 12; i++) {
            g_TextVariables[0][i] = record[i];
        }
        g_TextVariableNameEnd[0] = 0;
        if (Item_Add(ITEM_CATEGORY_WEAPON, WEAPON_HOMING_BOMB,
                     HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_WEAPON, WEAPON_HOMING_BOMB), 0) &
            BYTE_MASK) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x06));
            g_UIMessageState.request = MSG_AREA155_ROBOT_GIVES_ITEM;
        } else {
            g_UIMessageState.request = MSG_AREA155_010;
        }
    } else {
        g_UIMessageState.request = MSG_AREA155_010;
    }
    SYS_SetFlag(g_Scenario13Flags, 1);
}

u8 g_AreaExits[AREA155_EXITS_BYTES] = {
    16, 34, 155, 0, 0,   96, 128, 5,  1, 2, 7,  0, 16, 37, 155, 0, 0,   96, 128, 11, 1, 2, 7, 0,
    16, 40, 155, 0, 0,   96, 128, 17, 1, 2, 7,  0, 97, 5,  155, 0, 0,   17, 128, 34, 1, 2, 3, 0,
    97, 11, 155, 0, 0,   17, 128, 37, 1, 2, 3,  0, 97, 17, 155, 0, 0,   17, 128, 40, 1, 2, 3, 0,
    16, 21, 155, 0, 0,   96, 128, 59, 1, 2, 7,  0, 97, 59, 155, 0, 0,   17, 128, 21, 1, 2, 3, 0,
    23, 21, 155, 0, 128, 61, 0,   11, 0, 2, 17, 0, 61, 12, 155, 0, 128, 23, 0,   22, 0, 2, 5, 0,
    30, 21, 155, 0, 128, 59, 0,   76, 0, 2, 17, 0, 59, 77, 155, 0, 128, 30, 0,   22, 0, 2, 5, 0,
    43, 46, 126, 0, 0,   16, 128, 43, 1, 2, 3,  0, 2,  48, 151, 0, 0,   55, 0,   56, 1, 2, 4, 0};

u8 g_AreaSetupStream[AREA155_SETUP_STREAM_BYTES] = {
    244, 0,  246, 13,  246, 14,  246, 15,  240, 8,  0,  19,  2,  127, 0,  1,   1,   0,   26,  0,  51, 6,   0,   0,
    0,   0,  1,   21,  2,   128, 0,   1,   1,   0,  17, 0,   54, 6,   0,  0,   0,   0,   2,   19, 2,  130, 0,   3,
    3,   0,  10,  0,   53,  3,   2,   0,   0,   0,  3,  19,  2,  131, 0,  1,   1,   0,   23,  0,  41, 6,   0,   0,
    0,   0,  4,   21,  2,   99,  0,   3,   3,   0,  18, 0,   56, 3,   2,  0,   0,   0,   5,   17, 2,  109, 0,   3,
    3,   0,  21,  0,   36,  3,   2,   0,   0,   0,  6,  19,  2,  100, 0,  1,   1,   0,   20,  0,  27, 6,   0,   0,
    0,   0,  7,   19,  2,   108, 0,   1,   1,   5,  10, 5,   44, 6,   0,  0,   0,   0,   9,   17, 2,  111, 0,   1,
    1,   5,  13,  0,   62,  6,   0,   0,   0,   0,  10, 240, 0,  13,  17, 2,   110, 0,   1,   1,  0,  11,  0,   19,
    6,   0,  0,   0,   128, 0,   254, 254, 240, 8,  1,  85,  2,  131, 1,  1,   5,   64,  0,   8,  6,  0,   0,   64,
    0,   12, 0,   1,   20,  254, 240, 8,   2,   83, 2,  129, 1,  1,   0,  90,  5,   17,  6,   0,  0,  64,  0,   13,
    0,   0,  29,  83,  2,   127, 1,   1,   0,   90, 5,  5,   6,  0,   0,  64,  0,   14,  0,   0,  30, 254, 240, 8,
    3,   17, 2,   128, 0,   1,   1,   0,   63,  0,  71, 6,   0,  0,   0,  0,   15,  254, 240, 8,  4,  23,  2,   132,
    0,   1,  1,   0,   91,  0,   68,  6,   0,   0,  64, 0,   16, 19,  2,  99,  0,   1,   1,   5,  83, 5,   63,  6,
    0,   0,  66,  0,   17,  19,  2,   108, 0,   1,  1,  5,   83, 0,   65, 6,   0,   0,   66,  0,  17, 19,  2,   100,
    0,   1,  1,   5,   83,  5,   66,  6,   0,   0,  66, 0,   17, 19,  2,  99,  0,   1,   1,   5,  83, 0,   68,  6,
    0,   0,  66,  0,   17,  19,  2,   109, 0,   1,  1,  0,   85, 0,   64, 6,   0,   0,   66,  0,  17, 19,  2,   110,
    0,   1,  1,   0,   85,  5,   65,  6,   0,   0,  66, 0,   17, 19,  2,  111, 0,   1,   1,   0,  85, 0,   67,  6,
    0,   0,  66,  0,   17,  19,  2,   109, 0,   1,  1,  0,   85, 5,   68, 6,   0,   0,   66,  0,  17, 19,  2,   100,
    0,   1,  1,   5,   86,  5,   63,  6,   0,   0,  66, 0,   17, 19,  2,  99,  0,   1,   1,   5,  86, 0,   65,  6,
    0,   0,  66,  0,   17,  19,  2,   108, 0,   1,  1,  5,   86, 5,   66, 6,   0,   0,   66,  0,  17, 19,  2,   100,
    0,   1,  1,   5,   86,  0,   68,  6,   0,   0,  66, 0,   17, 19,  2,  110, 0,   1,   1,   0,  88, 0,   64,  6,
    0,   0,  66,  0,   17,  19,  2,   109, 0,   1,  1,  0,   88, 5,   65, 6,   0,   0,   66,  0,  17, 19,  2,   111,
    0,   1,  1,   0,   88,  0,   67,  6,   0,   0,  66, 0,   17, 19,  2,  110, 0,   1,   1,   0,  88, 5,   68,  6,
    0,   0,  66,  0,   17,  254, 248, 245, 255, 0,  0,  0};

void* g_AreaScripts[AREA155_SCRIPTS_COUNT] = {g_AreaScripts};

u8 g_AreaSetupChain0[AREA155_SETUP_CHAIN_0_BYTES] = {249, 13, 241, 2, 1, 208, 0, 0, 8, 253, 208, 0, 0, 9, 254, 255};

u8* g_AreaSetupLists[AREA155_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PORT(const) Callback g_AreaSteps[AREA155_STEPS_COUNT] = {Area_AnswerKombinatRobotGift};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSteps,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       13,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       NULL,
                       NULL};
