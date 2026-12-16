/* area034: one source file; the bytes show no boundary inside this image. */
#include "area034_13.h"

#define AREA034_EXITS_BYTES         12
#define AREA034_UNK_2_C_BYTES       8
#define AREA034_SETUP_STREAM_BYTES  100
#define AREA034_SCRIPT_0_BYTES      4
#define AREA034_SCRIPT_1_BYTES      20
#define AREA034_SCRIPT_2_BYTES      16
#define AREA034_SCRIPT_3_BYTES      16
#define AREA034_SCRIPTS_COUNT       4
#define AREA034_SCRIPT_14_0_BYTES   4
#define AREA034_SCRIPT_14_1_BYTES   4
#define AREA034_SCRIPT_14_2_BYTES   4
#define AREA034_SCRIPT_14_3_BYTES   20
#define AREA034_SCRIPT_14_4_BYTES   12
#define AREA034_SCRIPT_14_5_BYTES   12
#define AREA034_SCRIPT_14_6_BYTES   24
#define AREA034_SCRIPT_14_7_BYTES   24
#define AREA034_SCRIPT_14_8_BYTES   24
#define AREA034_SCRIPT_14_9_BYTES   60
#define AREA034_SCRIPT_14_10_BYTES  36
#define AREA034_SCRIPTS_14_COUNT    11
#define AREA034_DEF_TARGET_0_COUNT  28
#define AREA034_DEF_TARGET_1_COUNT  28
#define AREA034_DEF_ROWS_COUNT      2
#define AREA034_ROUTE_POINTS_BYTES  36
#define AREA034_STEPS_COUNT         3
#define AREA034_SETUP_CHAIN_0_BYTES 12
#define AREA034_SETUP_LISTS_COUNT   1

/* func_801F2C04 */
MATCH void Area_AnswerMineCartChoice(void) {
    u8* step;

    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_SaveData.scene_event.selection = 5;
            break;
        case 1:
            g_SaveData.scene_event.selection = 4;
            break;
        default:
            goto resume;
    }
    step  = &g_SaveData.scene_event.mode;
    *step = 5;
    SYS_SetFlag(step + 0x63D, 30);
resume:
    if (g_UIMessageChoice != 2 && g_ScenarioState.scenario_id == SCENARIO_ADULT_DAUNA &&
        SYS_TestFlag(g_SceneFlags, 3) == 0) {
        g_SaveData.scene_event.mode = 0;
        Game_SetScriptActive();
        Scene_SetupParty(2);
        g_ScenarioState.step     = 2;
        g_ScenarioState.sub_step = 0;
    }
}

/* func_801F2CDC */
MATCH static void Area_SkipScriptUnlessRyu(void) {
    if (g_Game.current->chr.character_id != CHAR_ID_RYU_ADULT) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 0x15);
    }
}

/* func_801F2D1C */
MATCH static void Area_MineSpawnEffectActor(void) {
    SpawnedActor* slot;
    u8            index;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    index                         = SELF(Actor)->param.actor_slot;
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x51;
        slot->header.mode  = 6;
        slot->pos.x.fixed  = TO_COORD(54);
        slot->pos.y.fixed  = TO_COORD(66);
        slot->pos.z.fixed  = Area_HeightSample(slot->pos.x.fixed, TO_COORD(66)) << 0x10;
    }
}

/* func_801F2DC4 */
MATCH static s32 Area_PressSwitch(void) {
    s32 bit;

    SYS_SetFlag(g_SaveData.scene_event_flags, 109);
    for (bit = 109; bit < 113; bit++) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, bit) == 0) {
            return 0;
        }
    }
    SYS_SetFlag(g_SaveData.scene_event_flags, 113);
    return 0;
}

u8 g_AreaExits[AREA034_EXITS_BYTES] = {37, 26, 32, 0, 0, 67, 0, 28, 0, 3, 1, 0};

u8 g_AreaUnk2C[AREA034_UNK_2_C_BYTES] = {51, 65, 135, 1, 1, 128, 1, 0};

u8 g_AreaSetupStream[AREA034_SETUP_STREAM_BYTES] = {
    240, 12, 114, 241, 12,  109, 16,  2,   161, 0,  3,   3, 0,  30, 0,   31,  6,   0,   0,  88, 192, 0,   254, 254, 240,
    12,  31, 179, 0,   49,  0,   67,  4,   2,   0,  128, 0, 2,  0,  255, 255, 253, 179, 0,  49, 0,   67,  4,   2,   0,
    128, 0,  1,   0,   255, 255, 254, 144, 0,   75, 0,   0, 10, 0,  29,  15,  25,  0,   16, 0,  144, 0,   75,  0,   0,
    10,  0,  30,  16,  26,  0,   16,  0,   144, 0,  75,  0, 0,  22, 0,   28,  17,  4,   0,  0,  0,   255, 0,   0,   0};

u8 g_AreaScript0[AREA034_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA034_SCRIPT_1_BYTES] = {244, 0,  0,   0,  173, 16, 176, 0,  244, 2,
                                            0,   32, 172, 32, 244, 4,  0,   32, 255, 0};

u8 g_AreaScript2[AREA034_SCRIPT_2_BYTES] = {244, 2, 0, 0, 244, 0, 0, 32, 178, 1, 172, 48, 134, 1, 0, 0};

u8 g_AreaScript3[AREA034_SCRIPT_3_BYTES] = {173, 16, 176, 0, 244, 1, 0, 16, 174, 244, 6, 0, 80, 255, 0, 0};

u8* g_AreaScripts[AREA034_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3};

u8 g_AreaScript14_0[AREA034_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA034_SCRIPT_14_1_BYTES] = {195, 3, 4, 5};

u8 g_AreaScript14_2[AREA034_SCRIPT_14_2_BYTES] = {194, 6, 7, 0};

u8 g_AreaScript14_3[AREA034_SCRIPT_14_3_BYTES] = {60, 74,  248, 7,  0,  3,   16, 16,  24, 40,
                                                  40, 172, 8,   95, 85, 172, 16, 255, 0,  0};

u8 g_AreaScript14_4[AREA034_SCRIPT_14_4_BYTES] = {130, 248, 7, 0, 4, 16, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_5[AREA034_SCRIPT_14_5_BYTES] = {130, 248, 7, 0, 5, 16, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_6[AREA034_SCRIPT_14_6_BYTES] = {248, 7, 0,   3,  0, 40, 173, 48, 248, 4,   14,  11,
                                                  0,   1, 247, 52, 0, 67, 0,   32, 3,   174, 219, 239};

u8 g_AreaScript14_7[AREA034_SCRIPT_14_7_BYTES] = {248, 7, 0,   4,  0, 40, 173, 48, 248, 4,   14,  11,
                                                  0,   1, 247, 52, 0, 67, 0,   32, 3,   219, 239, 0};

u8 g_AreaScript14_8[AREA034_SCRIPT_14_8_BYTES] = {248, 7, 0,   5,  0, 40, 173, 48, 248, 4,   14,  11,
                                                  0,   1, 247, 52, 0, 67, 0,   32, 3,   219, 239, 0};

u8 g_AreaScript14_9[AREA034_SCRIPT_14_9_BYTES] = {60,  74, 248, 7,   0,   3,  16, 16,  24, 40, 40,  172, 8,  95,  95,
                                                  227, 2,  174, 222, 0,   14, 39, 0,   0,  88, 14,  3,   0,  0,   88,
                                                  14,  47, 0,   0,   88,  14, 3,  0,   0,  88, 174, 173, 10, 172, 16,
                                                  227, 3,  173, 17,  222, 1,  95, 227, 4,  95, 227, 5,   95, 174, 255};

u8 g_AreaScript14_10[AREA034_SCRIPT_14_10_BYTES] = {130, 248, 7,  0,  4,  16, 40, 173, 8, 131, 173, 9,
                                                    222, 0,   14, 39, 0,  0,  88, 14,  3, 0,   0,   88,
                                                    14,  47,  0,  0,  88, 14, 3,  0,   0, 88,  174, 255};

u8* g_AreaScripts14[AREA034_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3,
                                                 g_AreaScript14_4, g_AreaScript14_5, g_AreaScript14_6, g_AreaScript14_7,
                                                 g_AreaScript14_8, g_AreaScript14_9, g_AreaScript14_10};

PanelPiece g_AreaDefTarget0[AREA034_DEF_TARGET_0_COUNT] = {
    {15,
     {{-112, 64, -448}, {112, 64, -448}, {-112, 192, -448}, {112, 192, -448}},
     {0, 0, -ONE},
     {0x8EBA, 0x70BA, 0x8EC7, 0x70C7}                                                                                              },
    {15,
     {{-192, 64, -416}, {-112, 64, -448}, {-192, 192, -416}, {-112, 192, -448}},
     {-2018, 0, -3564},
     {0x9EBA, 0x8EBA, 0x9EC7, 0x8EC7}                                                                                              },
    {15,
     {{192, 64, -416}, {192, 192, -416}, {112, 64, -448}, {112, 192, -448}},
     {2018, 0, -3564},
     {0x9EAC, 0x9EA0, 0x90AC, 0x90A0}                                                                                              },
    {15,
     {{-192, -64, -416}, {-192, -192, -416}, {-112, -64, -448}, {-112, -192, -448}},
     {-2018, 0, -3564},
     {0x9EAE, 0x9EA1, 0x8EAE, 0x8EA1}                                                                                              },
    {15,
     {{-112, -64, -448}, {-112, -192, -448}, {112, -64, -448}, {112, -192, -448}},
     {0, 0, -ONE},
     {0x8EAC, 0x8EA0, 0x70AC, 0x70A0}                                                                                              },
    {15,
     {{112, -64, -448}, {112, -192, -448}, {192, -64, -416}, {192, -192, -416}},
     {2018, 0, -3564},
     {0x90BA, 0x90C7, 0x9EBA, 0x9EC7}                                                                                              },
    {15,
     {{-192, -64, -416}, {-192, -64, 0}, {-192, -192, -416}, {-192, -192, 0}},
     {-ONE, 0, 0},
     {0x807D, 0xB67D, 0x8070, 0xB670}                                                                                              },
    {11,
     {{192, -64, -416}, {192, -64, 0}, {192, -192, -416}, {192, -192, 0}},
     {-ONE, 0, 0},
     {0x7FF2, 0xB7F2, 0x7FFF, 0xB7FF}                                                                                              },
    {15,
     {{-192, 64, -416}, {-192, 192, -416}, {-192, 64, 0}, {-192, 192, 0}},
     {-ONE, 0, 0},
     {0x808A, 0x8097, 0xB68A, 0xB697}                                                                                              },
    {11,
     {{192, 64, -416}, {192, 192, -416}, {192, 64, 0}, {192, 192, 0}},
     {-ONE, 0, 0},
     {0x7FE5, 0x7FD9, 0xB7E5, 0xB7D9}                                                                                              },
    {11, {{-192, 64, 0}, {192, 64, 0}, {-192, 192, 0}, {192, 192, 0}},               {0, 0, -ONE}, {0xD1FF, 0xD1D8, 0xDFFF, 0xDFD8}},
    {11,
     {{-192, -64, 0}, {-192, -192, 0}, {192, -64, 0}, {192, -192, 0}},
     {0, 0, -ONE},
     {0xC4FF, 0xB7FF, 0xC4D8, 0xB7D8}                                                                                              },
    {15,
     {{192, 64, -416}, {112, 64, -448}, {192, -64, -416}, {112, -64, -448}},
     {2018, 0, -3564},
     {0x9EAC, 0x90AC, 0x9EBA, 0x90BA}                                                                                              },
    {15,
     {{-192, 64, -416}, {-192, -64, -416}, {-112, 64, -448}, {-112, -64, -448}},
     {-2018, 0, -3564},
     {0x9EBA, 0x9EAE, 0x8EBA, 0x8EAE}                                                                                              },
    {15,
     {{-112, 64, -448}, {-112, -64, -448}, {112, 64, -448}, {112, -64, -448}},
     {0, 0, -ONE},
     {0x8EBA, 0x8EAC, 0x70BA, 0x70AC}                                                                                              },
    {11,
     {{192, -64, 0}, {192, -64, -416}, {192, 64, 0}, {192, 64, -416}},
     {-ONE, 0, 0},
     {0xB7F2, 0x7FF2, 0xB7E5, 0x7FE5}                                                                                              },
    {15,
     {{-192, -64, 0}, {-192, -64, -416}, {-192, 64, 0}, {-192, 64, -416}},
     {-ONE, 0, 0},
     {0xB67D, 0x807D, 0xB68A, 0x808A}                                                                                              },
    {11, {{192, 64, 0}, {-192, 64, 0}, {192, -64, 0}, {-192, -64, 0}},               {0, 0, -ONE}, {0xD1D8, 0xD1FF, 0xC4D8, 0xC4FF}},
    {15,
     {{32, 48, -512}, {32, -32, -512}, {32, 48, -448}, {32, -32, -448}},
     {ONE, 0, 0},
     {0x80C8, 0x80D7, 0x8FC8, 0x8FD7}                                                                                              },
    {15,
     {{-32, -32, -512}, {-32, -32, -448}, {32, -32, -512}, {32, -32, -448}},
     {0, -ONE, 0},
     {0x70E7, 0x7FE7, 0x70D8, 0x7FD8}                                                                                              },
    {15,
     {{-32, 48, -512}, {-32, 48, -448}, {-32, -32, -512}, {-32, -32, -448}},
     {-ONE, 0, 0},
     {0x80D7, 0x8FD7, 0x80C8, 0x8FC8}                                                                                              },
    {15,
     {{-32, 48, -512}, {-32, -32, -512}, {32, 48, -512}, {32, -32, -512}},
     {0, 0, -ONE},
     {0x6FC7, 0x6FD8, 0x7FC7, 0x7FD8}                                                                                              },
    {15,
     {{-32, 48, -448}, {-32, 48, -512}, {32, 48, -448}, {32, 48, -512}},
     {0, ONE, 0},
     {0x7ED7, 0x6FD7, 0x7EE7, 0x6FE7}                                                                                              },
    {15,
     {{112, 192, -448}, {192, 192, -416}, {112, 192, 0}, {192, 192, 0}},
     {0, ONE, 0},
     {0x7E98, 0x839F, 0xB698, 0xB69F}                                                                                              },
    {15,
     {{-112, 192, -448}, {-112, 192, 0}, {-192, 192, -416}, {-192, 192, 0}},
     {0, ONE, 0},
     {0x7E9F, 0xB69F, 0x8398, 0xB698}                                                                                              },
    {15,
     {{112, 192, -448}, {112, 192, -368}, {-112, 192, -448}, {-112, 192, -368}},
     {0, ONE, 0},
     {0x9FBF, 0xAFBF, 0x9FA0, 0xAFA0}                                                                                              },
    {15,
     {{192, -192, -416}, {112, -192, -448}, {-192, -192, -416}, {-112, -192, -448}},
     {0, -ONE, 0},
     {0xB7A8, 0xB0B1, 0xB7D6, 0xB0CD}                                                                                              },
    {11,
     {{-192, -192, 0}, {-192, -192, -416}, {192, -192, 0}, {192, -192, -416}},
     {0, ONE, 0},
     {0xB7FF, 0x7FFF, 0xB7D9, 0x7FD9}                                                                                              },
};

PanelPiece g_AreaDefTarget1[AREA034_DEF_TARGET_1_COUNT] = {
    {9, {{64, 112, 0}, {64, -48, 0}, {64, 64, -112}, {64, 0, -112}},           {-ONE, 10, -10},    {0xF65E, 0xF640, 0xD753, 0xD747}},
    {9, {{-48, 112, 0}, {-48, 64, -112}, {-48, -48, 0}, {-48, 0, -112}},       {ONE, 0, 0},        {0xF65E, 0xD753, 0xF640, 0xD747}},
    {9, {{64, -96, 0}, {64, -48, 0}, {-48, -96, 0}, {-48, -48, 0}},            {0, 0, -ONE},       {0xD478, 0xD483, 0xF078, 0xF083}},
    {9, {{-48, -96, 0}, {-48, -48, 0}, {-64, -96, 0}, {-96, -16, 0}},          {0, 0, -ONE},       {0xF078, 0xF083, 0xF378, 0xFD86}},
    {9, {{64, -96, 0}, {64, -96, 0}, {64, -48, 0}, {96, -16, 0}},              {-188, 111, -4090}, {0xD478, 0xD178, 0xD483, 0xC886}},
    {9,
     {{64, -48, 0}, {96, -16, 0}, {64, 0, -112}, {96, 16, -112}},
     {1537, -3617, -1155},
     {0xAD30, 0xAD21, 0x8C30, 0x8C21}                                                                                              },
    {9,
     {{-48, -48, 0}, {-48, 0, -112}, {-96, -16, 0}, {-96, 16, -112}},
     {-1544, -3612, -1160},
     {0xAD1F, 0x8C1F, 0xAD2E, 0x8C2E}                                                                                              },
    {9,
     {{-48, -48, 0}, {64, -48, 0}, {-48, 0, -112}, {64, 0, -112}},
     {0, -3902, -1246},
     {0xFC76, 0xFC60, 0xD876, 0xD860}                                                                                              },
    {9,
     {{-48, 32, -112}, {-48, 0, -112}, {64, 32, -112}, {64, 0, -112}},
     {0, 0, -ONE},
     {0x9E6F, 0x9E67, 0x7F6F, 0x7F67}                                                                                              },
    {9,
     {{-16, 352, -160}, {-16, 352, -176}, {16, 352, -160}, {16, 352, -176}},
     {0, 4095, -91},
     {0xBE5E, 0xBE56, 0xAF5E, 0xAF56}                                                                                              },
    {9,
     {{96, 64, -112}, {64, 64, -112}, {96, 16, -112}, {64, 0, -112}},
     {0, 0, -ONE},
     {0xC79E, 0xD69E, 0xC794, 0xD690}                                                                                              },
    {9,
     {{-96, 64, -112}, {-96, 16, -112}, {-48, 64, -112}, {-48, 0, -112}},
     {0, 0, -ONE},
     {0xD69E, 0xD695, 0xC79E, 0xC791}                                                                                              },
    {9,
     {{96, 112, 0}, {64, 112, 0}, {96, 64, -112}, {64, 64, -112}},
     {0, 3717, -1721},
     {0xDDAF, 0xDDA0, 0xB7AF, 0xB7A0}                                                                                              },
    {9,
     {{-96, 112, 0}, {-96, 64, -112}, {-48, 112, 0}, {-48, 64, -112}},
     {15, 3712, -1731},
     {0xDDA0, 0xB7A0, 0xDDAF, 0xB7AF}                                                                                              },
    {9, {{96, 112, 0}, {96, 64, -112}, {96, -16, 0}, {96, 16, -112}},          {ONE, 0, 0},        {0xAE1F, 0x9012, 0xAE01, 0x900A}},
    {9,
     {{-96, 112, 0}, {-96, -16, 0}, {-96, 64, -112}, {-96, 16, -112}},
     {-ONE, -12, -4},
     {0xAD1F, 0xAD00, 0x8E13, 0x8E0A}                                                                                              },
    {9,
     {{-16, 288, -192}, {-32, 32, -112}, {16, 288, -192}, {48, 32, -112}},
     {0, -1185, -3921},
     {0x915E, 0x9630, 0x845E, 0x7F30}                                                                                              },
    {9,
     {{-32, 64, -64}, {-32, 32, -112}, {-16, 288, -160}, {-16, 288, -192}},
     {-4083, 292, -140},
     {0xA631, 0x9730, 0x9F5D, 0x975E}                                                                                              },
    {9,
     {{48, 64, -64}, {16, 288, -160}, {48, 32, -112}, {16, 288, -192}},
     {4079, 372, 0},
     {0xA632, 0x9F5D, 0x9830, 0x985E}                                                                                              },
    {9,
     {{16, 352, -176}, {-16, 352, -176}, {16, 288, -192}, {-16, 288, -192}},
     {0, 769, -4023},
     {0xAF56, 0xBE56, 0xAF47, 0xBE47}                                                                                              },
    {9,
     {{-16, 352, -176}, {-16, 352, -160}, {-16, 288, -192}, {-16, 288, -160}},
     {-ONE, 0, 0},
     {0xC356, 0xC956, 0xBF47, 0xC947}                                                                                              },
    {9,
     {{16, 352, -176}, {16, 288, -192}, {16, 352, -160}, {16, 288, -160}},
     {ONE, 0, 0},
     {0xC356, 0xBF47, 0xC956, 0xC947}                                                                                              },
    {9,
     {{0, 352, -48}, {0, 288, -48}, {0, 352, -160}, {0, 288, -160}},
     {-ONE, -8, 0},
     {0xCE6F, 0xCE60, 0xAF6F, 0xAF60}                                                                                              },
    {9,
     {{64, -96, -48}, {96, -16, -48}, {64, -96, 0}, {96, -16, 0}},
     {3695, -1768, 14},
     {0xE09F, 0xE088, 0xEF9F, 0xEF88}                                                                                              },
    {9,
     {{-64, -96, -32}, {-96, -16, -48}, {-64, -96, 0}, {-96, -16, 0}},
     {-3709, -1737, 29},
     {0xE088, 0xE09F, 0xEE88, 0xEE9F}                                                                                              },
    {9,
     {{-48, 96, 0}, {-48, 32, -112}, {64, 96, 0}, {64, 32, -112}},
     {0, 3685, -1788},
     {0xF528, 0xCF28, 0xF53E, 0xCF3E}                                                                                              },
    {9, {{-48, 112, 0}, {-48, 96, 0}, {64, 112, 0}, {64, 96, 0}},              {0, 0, -ONE},       {0xD657, 0xCF57, 0xD640, 0xCF40}},
    {9,
     {{-48, -96, -32}, {48, -96, -32}, {-48, -96, 0}, {64, -96, 0}},
     {0, -ONE, 36},
     {0xE0CF, 0xE0A8, 0xEFCF, 0xEFA8}                                                                                              },
};

AreaDefRow g_AreaDefRows[AREA034_DEF_ROWS_COUNT] = {
    {{28, 1, 2, 128}, g_AreaDefTarget0},
    {{28, 0, 2, 128}, g_AreaDefTarget1}
};

u8 g_AreaRoutePoints[AREA034_ROUTE_POINTS_BYTES] = {192, 255, 64, 0, 0,   0,   64,  0,   64,  0, 0, 0,
                                                    0,   0,   0,  0, 192, 253, 0,   0,   128, 0, 0, 0,
                                                    96,  0,   0,  0, 0,   0,   160, 255, 0,   0, 0, 0};

Callback g_AreaSteps[AREA034_STEPS_COUNT] = {Area_AnswerMineCartChoice, Area_SkipScriptUnlessRyu,
                                             Area_MineSpawnEffectActor};

u8 g_AreaSetupChain0[AREA034_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 7, 208, 8, 128, 51, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA034_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[3],
                       NULL,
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
                       &g_AreaSteps[1],
                       NULL};
