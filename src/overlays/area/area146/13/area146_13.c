/* area146: one source file; the bytes show no boundary inside this image. */
#include "area146_13.h"

#define AREA146_EXITS_BYTES         36
#define AREA146_SETUP_STREAM_BYTES  68
#define AREA146_SCRIPT_0_BYTES      4
#define AREA146_SCRIPTS_COUNT       1
#define AREA146_SCRIPT_14_0_BYTES   4
#define AREA146_SCRIPT_14_1_BYTES   4
#define AREA146_SCRIPT_14_2_BYTES   56
#define AREA146_SCRIPT_14_3_BYTES   52
#define AREA146_SCRIPT_14_4_BYTES   52
#define AREA146_SCRIPT_14_5_BYTES   56
#define AREA146_SCRIPT_14_6_BYTES   52
#define AREA146_SCRIPT_14_7_BYTES   52
#define AREA146_SCRIPTS_14_COUNT    8
#define AREA146_SETUP_CHAIN_0_BYTES 32
#define AREA146_SETUP_LISTS_COUNT   1
#define AREA146_DEF_TARGET_0_COUNT  34
#define AREA146_DEF_TARGET_1_COUNT  12
#define AREA146_DEF_ROWS_COUNT      2
#define AREA146_AREA_SCRIPTS_COUNT  3

/* area146's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_EnterRelayPointPortal(void) {
    Game_RequestAreaChange(AREA_ID_RELAY_POINT_A_PORTAL, TO_COORD(12) + COORD_HALF, TO_COORD(88),
                           AREA_ENTRY_MAP_LOADING | FACING_UP);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

/* func_801F2C68 */
MATCH void Area_ContainerYardResetDrawLayer(void) {
    g_Game.current->status.field.flags.unsigned_value &= 0xFE;
    SELF(Actor)->draw_layer = g_AreaDrawMode;
}

/* Script condition: g_GameCellType is 1, scene flag 0x33 is set, the high halves of
 * x and y fall in 0x44..0x46 and 0x2A..0x2C and g_Game.members[0].facing is 0, 6 or 7; the
 * match clears the first script variable and calls Scene_SetupParty(0). */
/* func_801F2C9C */
MATCH s32 Area_ContainerYardCheckTrigger(s32 x, s32 y) {
    if (g_GameArea.cell_type == 1 && SYS_TestFlag(g_SaveData.scene_event_flags, 51) != 0 && (FIX_INT(x) - 68) < 3U) {
        if ((FIX_INT(y) - 42) < 3U &&
            (g_Game.members[0].facing == FACING_UP_LEFT || (g_Game.members[0].facing - 6) < 2U)) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0);
            return 1;
        }
    }
    return 0;
}

/* func_801F2D50 */
MATCH static void Area_ContainerYardStartEvent2CSelection4(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 4;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2D90 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

static void Area_DrawLightPillar(s32* pos);

#include "overlays/area/shared/Area_DrawActorLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"

u8 g_AreaExits[AREA146_EXITS_BYTES] = {20, 15, 146, 0, 0, 70, 0,  56, 0,   2, 1, 0,  69, 57, 146, 0, 128, 20,
                                       0,  16, 0,   3, 5, 0,  25, 46, 152, 0, 0, 36, 0,  25, 0,   9, 4,   0};

u8 g_AreaSetupStream[AREA146_SETUP_STREAM_BYTES] = {
    240, 8,   0,  177, 5,   17, 5, 23, 6,   0,  0, 128, 0,   0,   0,   255, 255, 254, 240, 8,   1, 241, 12,
    68,  241, 12, 146, 224, 48, 1, 75, 1,   40, 1, 254, 254, 254, 241, 16,  4,   0,   2,   121, 0, 3,   3,
    0,   75,  0,  37,  4,   2,  0, 72, 192, 0,  0, 254, 224, 180, 0,   69,  0,   43,  0,   255, 0, 0};

u8 g_AreaScript0[AREA146_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8* g_AreaScripts[AREA146_SCRIPTS_COUNT] = {g_AreaScript0};

u8 g_AreaScript14_0[AREA146_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA146_SCRIPT_14_1_BYTES] = {195, 3, 4, 5};

u8 g_AreaScript14_2[AREA146_SCRIPT_14_2_BYTES] = {
    130, 40, 3, 2, 13,  69, 128, 43, 0, 131, 95, 95, 95, 192, 0, 0,   0, 1,   193, 2,   2, 2, 2, 252, 15,  196, 2,   0,
    32,  0,  0, 2, 250, 4,  195, 2,  0, 0,   0,  32, 2,  250, 4, 178, 0, 178, 1,   244, 8, 0, 8, 235, 222, 0,   239, 0};

u8 g_AreaScript14_3[AREA146_SCRIPT_14_3_BYTES] = {
    130, 40, 3, 2,  13, 68, 128, 42,  0, 131, 95, 95, 95, 87, 192, 0, 0,   0, 1,   193, 2, 2, 2,   2,   252, 15,
    196, 2,  0, 32, 0,  0,  2,   250, 4, 195, 2,  0,  0,  0,  32,  2, 250, 4, 244, 8,   0, 8, 235, 239, 0,   0};

u8 g_AreaScript14_4[AREA146_SCRIPT_14_4_BYTES] = {
    130, 40, 3, 2,  13, 68, 128, 44,  0, 131, 95, 95, 95, 95, 192, 0, 0,   0, 1,   193, 2, 2, 2,   2,   252, 15,
    196, 2,  0, 32, 0,  0,  2,   250, 4, 195, 2,  0,  0,  0,  32,  2, 250, 4, 244, 8,   0, 8, 235, 239, 0,   0};

u8 g_AreaScript14_5[AREA146_SCRIPT_14_5_BYTES] = {13, 69,  128, 43,  0,   244, 8,   0,   0,   40, 192, 0,   0, 0,
                                                  1,  193, 32,  32,  32,  178, 0,   244, 4,   0,  8,   196, 2, 0,
                                                  0,  0,   32,  2,   250, 4,   195, 2,   0,   32, 0,   0,   2, 250,
                                                  4,  193, 254, 254, 254, 2,   252, 15,  222, 1,  239, 0,   0, 0};

u8 g_AreaScript14_6[AREA146_SCRIPT_14_6_BYTES] = {
    13, 68, 128, 42, 0, 244, 8, 0,   0, 40, 192, 0, 0, 0, 1,   193, 32,  32,  32,  84,  244, 4,   0,  8,   196, 2,
    0,  0,  0,   32, 2, 250, 4, 195, 2, 0,  32,  0, 0, 2, 250, 4,   193, 254, 254, 254, 2,   252, 15, 222, 1,   239};

u8 g_AreaScript14_7[AREA146_SCRIPT_14_7_BYTES] = {
    13, 68, 128, 44, 0, 244, 8, 0,   0, 40, 192, 0, 0, 0, 1,   193, 32,  32,  32,  88,  244, 4,   0,  8,   196, 2,
    0,  0,  0,   32, 2, 250, 4, 195, 2, 0,  32,  0, 0, 2, 250, 4,   193, 254, 254, 254, 2,   252, 15, 222, 1,   239};

u8* g_AreaScripts14[AREA146_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3, g_AreaScript14_4, g_AreaScript14_5,
                                                 g_AreaScript14_6, g_AreaScript14_7};

u8 g_AreaSetupChain0[AREA146_SETUP_CHAIN_0_BYTES] = {241, 11, 7,   241, 11,  0,   208, 0,   32,  248, 253,
                                                     208, 0,  32,  249, 208, 8,   128, 32,  254, 253, 208,
                                                     0,   32, 249, 208, 8,   128, 32,  254, 255, 0};

u8* g_AreaSetupLists[AREA146_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PanelPiece g_AreaDefTarget0[AREA146_DEF_TARGET_0_COUNT] = {
    {3,
     {{0, 80, -240}, {0, 80, -384}, {0, 160, -240}, {0, 160, -384}},
     {-ONE, -45, 0},
     {0xB3FF, 0x98FF, 0xB3F0, 0x98F0}                                                                                              },
    {3,
     {{0, 80, -128}, {0, 80, -240}, {0, 160, -128}, {0, 160, -240}},
     {-ONE, 0, -28},
     {0xCBFF, 0xB3FF, 0xCBF0, 0xB3F0}                                                                                              },
    {3, {{0, 80, 0}, {0, 80, -128}, {0, 160, 0}, {0, 160, -128}},                {-ONE, 45, 0},    {0xE3FF, 0xCBFF, 0xE3F0, 0xCBF0}},
    {3,
     {{-16, 0, -464}, {16, 0, -464}, {-16, 64, -464}, {16, 64, -464}},
     {0, 0, -ONE},
     {0xA52F, 0x9A2F, 0xA540, 0x9A40}                                                                                              },
    {3,
     {{16, -96, -464}, {16, 0, -464}, {-16, -96, -464}, {-16, 0, -464}},
     {0, 0, -ONE},
     {0x9A19, 0x9A2F, 0xA519, 0xA52F}                                                                                              },
    {3,
     {{-16, -208, -464}, {16, -208, -464}, {-16, -96, -464}, {16, -96, -464}},
     {0, 0, -ONE},
     {0xA500, 0x9A00, 0xA519, 0x9A19}                                                                                              },
    {3,
     {{-32, -96, -496}, {-16, -224, -480}, {32, -96, -496}, {16, -224, -480}},
     {0, -380, -4078},
     {0x8B1F, 0x8800, 0x7C1F, 0x7F00}                                                                                              },
    {3,
     {{16, -224, -416}, {16, -224, -480}, {32, -96, -416}, {32, -96, -496}},
     {4078, -382, 0},
     {0x6D40, 0x6140, 0x705F, 0x5E5F}                                                                                              },
    {3,
     {{-16, -224, -416}, {-16, -224, -480}, {-32, -96, -416}, {-32, -96, -496}},
     {-4078, -382, 0},
     {0x6D00, 0x6200, 0x701F, 0x5F1F}                                                                                              },
    {3,
     {{-48, 64, -512}, {-32, -96, -496}, {48, 64, -512}, {32, -96, -496}},
     {0, -520, -4063},
     {0x8F3F, 0x8C20, 0x783F, 0x7B20}                                                                                              },
    {3,
     {{16, -224, -416}, {16, -224, -480}, {-16, -224, -416}, {-16, -224, -480}},
     {0, -ONE, 0},
     {0x9900, 0x9000, 0x990A, 0x900A}                                                                                              },
    {3,
     {{-32, -96, -416}, {-16, -224, -416}, {32, -96, -416}, {16, -224, -416}},
     {0, 0, ONE},
     {0x8B5F, 0x8840, 0x7C5F, 0x7F40}                                                                                              },
    {3,
     {{48, 64, -512}, {48, 64, -416}, {32, -96, -496}, {32, -96, -416}},
     {4088, -263, 0},
     {0x587F, 0x767F, 0x5D60, 0x7160}                                                                                              },
    {3,
     {{-48, 64, -512}, {-48, 64, -416}, {-32, -96, -496}, {-32, -96, -416}},
     {-4088, -263, 0},
     {0x593F, 0x753F, 0x5D20, 0x7120}                                                                                              },
    {3,
     {{-48, 64, -416}, {48, 64, -416}, {-48, 64, -512}, {48, 64, -512}},
     {0, -ONE, 0},
     {0x6F93, 0x6F80, 0x5893, 0x5880}                                                                                              },
    {3,
     {{-48, 176, -512}, {-48, 64, -512}, {48, 176, -512}, {48, 64, -512}},
     {0, 0, -ONE},
     {0x6BAC, 0x6B94, 0x58AC, 0x5894}                                                                                              },
    {3,
     {{-48, 64, -416}, {-32, -96, -416}, {48, 64, -416}, {32, -96, -416}},
     {0, -262, 4088},
     {0x8F7F, 0x8C60, 0x787F, 0x7B60}                                                                                              },
    {3,
     {{-48, 176, -512}, {-48, 176, -416}, {-48, 64, -512}, {-48, 64, -416}},
     {-ONE, 0, 0},
     {0x6CAC, 0x83AC, 0x6C94, 0x8394}                                                                                              },
    {3,
     {{-32, 256, -432}, {-48, 176, -416}, {-32, 256, -480}, {-48, 176, -512}},
     {-4062, 524, 0},
     {0x7FC0, 0x83AD, 0x70C0, 0x6CAD}                                                                                              },
    {3,
     {{-32, 256, -480}, {-48, 176, -512}, {32, 256, -480}, {48, 176, -512}},
     {0, 1469, -3823},
     {0x67C0, 0x6BAD, 0x5CC0, 0x58AD}                                                                                              },
    {3,
     {{48, 64, -384}, {48, 176, -384}, {-48, 64, -384}, {-48, 176, -384}},
     {0, 0, -ONE},
     {0x44D7, 0x44EA, 0x57D7, 0x57EA}                                                                                              },
    {3,
     {{-48, 64, -208}, {-48, 64, -384}, {-48, 176, -208}, {-48, 176, -384}},
     {-ONE, 0, 0},
     {0x7CD7, 0x58D7, 0x7CEA, 0x58EA}                                                                                              },
    {3,
     {{48, 64, -208}, {48, 64, -384}, {48, 176, -208}, {48, 176, -384}},
     {ONE, 0, 0},
     {0x7CFF, 0x58FF, 0x7CEC, 0x58EC}                                                                                              },
    {3,
     {{48, 64, -208}, {48, 64, -384}, {-48, 64, -208}, {-48, 64, -384}},
     {0, -ONE, 0},
     {0x7DC2, 0x58C2, 0x7DD5, 0x58D5}                                                                                              },
    {3,
     {{-48, 176, -208}, {48, 176, -208}, {-48, 176, -384}, {48, 176, -384}},
     {0, ONE, 0},
     {0x7CEC, 0x7CFF, 0x58EC, 0x58FF}                                                                                              },
    {3,
     {{-48, 64, -80}, {-48, 64, -208}, {-48, 176, -80}, {-48, 176, -208}},
     {-ONE, 0, 0},
     {0x97D7, 0x7CD7, 0x97EA, 0x7CEA}                                                                                              },
    {3,
     {{48, 64, -80}, {48, 64, -208}, {48, 176, -80}, {48, 176, -208}},
     {ONE, 0, 0},
     {0x97FF, 0x7CFF, 0x97EC, 0x7CEC}                                                                                              },
    {3,
     {{-48, 64, -80}, {48, 64, -80}, {-48, 64, -208}, {48, 64, -208}},
     {0, -ONE, 0},
     {0x97D5, 0x97C2, 0x7DD5, 0x7DC2}                                                                                              },
    {3,
     {{-48, 176, -80}, {48, 176, -80}, {-48, 176, -208}, {48, 176, -208}},
     {0, ONE, 0},
     {0x97EC, 0x97FF, 0x7CEC, 0x7CFF}                                                                                              },
    {3,
     {{-96, 32, 0}, {96, 32, 0}, {-48, 64, -80}, {48, 64, -80}},
     {0, -3577, -1995},
     {0xAF6C, 0xAF4B, 0xA065, 0xA052}                                                                                              },
    {3, {{96, 208, 0}, {48, 176, -80}, {96, 32, 0}, {48, 64, -80}},              {3551, 0, -2042}, {0xAFC3, 0xA0CA, 0xAFE4, 0xA0DD}},
    {3,
     {{-96, 208, 0}, {-96, 32, 0}, {-48, 176, -80}, {-48, 64, -80}},
     {-3551, 0, -2042},
     {0xAF94, 0xAF73, 0xA08D, 0xA07A}                                                                                              },
    {3,
     {{-96, 208, 0}, {-48, 176, -80}, {96, 208, 0}, {48, 176, -80}},
     {0, 3577, -1995},
     {0xAF9B, 0xA0A2, 0xAFBC, 0xA0B5}                                                                                              },
    {3,
     {{0, -256, -272}, {0, -256, -416}, {0, -160, -272}, {0, -160, -416}},
     {-ONE, -36, -22},
     {0xE6C9, 0xB1C9, 0xE6E2, 0xB1E2}                                                                                              },
};

PanelPiece g_AreaDefTarget1[AREA146_DEF_TARGET_1_COUNT] = {
    {4,
     {{128, -128, -256}, {128, 0, -256}, {0, -128, -256}, {0, 0, -256}},
     {0, 0, -ONE},
     {0xDF00, 0xCF00, 0xDF10, 0xCF10}},
    {4,
     {{-128, -128, -256}, {-128, -128, -128}, {0, -128, -256}, {0, -128, -128}},
     {0, -ONE, 0},
     {0xE01F, 0xEF1F, 0xE010, 0xEF10}},
    {5,
     {{-128, 128, -256}, {-128, 128, -128}, {-128, 0, -256}, {-128, 0, -128}},
     {-ONE, 0, 0},
     {0xE03F, 0xEF3F, 0xE02F, 0xEF2F}},
    {4,
     {{128, 128, -256}, {0, 128, -256}, {128, 0, -256}, {0, 0, -256}},
     {0, 0, -ONE},
     {0xC000, 0xC010, 0xCF00, 0xCF10}},
    {4,
     {{-128, 128, -256}, {-128, 0, -256}, {0, 128, -256}, {0, 0, -256}},
     {0, 0, -ONE},
     {0xC01F, 0xCF1F, 0xC010, 0xCF10}},
    {4,
     {{0, 0, -256}, {-128, 0, -256}, {0, -128, -256}, {-128, -128, -256}},
     {0, 0, -ONE},
     {0xCF10, 0xCF1F, 0xDF10, 0xDF1F}},
    {5,
     {{-128, 0, -128}, {-128, -128, -128}, {-128, 0, -256}, {-128, -128, -256}},
     {-ONE, 0, 0},
     {0xEF2F, 0xEF20, 0xE02F, 0xE020}},
    {4,
     {{-128, -128, 0}, {0, -128, 0}, {-128, -128, -128}, {0, -128, -128}},
     {0, -ONE, 0},
     {0xFF1F, 0xFF10, 0xEF1F, 0xEF10}},
    {4,
     {{128, -128, 0}, {128, -128, -128}, {0, -128, 0}, {0, -128, -128}},
     {0, -ONE, 0},
     {0xFF00, 0xEF00, 0xFF10, 0xEF10}},
    {4,
     {{0, -128, -128}, {128, -128, -128}, {0, -128, -256}, {128, -128, -256}},
     {0, -ONE, 0},
     {0xEF10, 0xEF00, 0xE010, 0xE000}},
    {5,
     {{-128, 128, 0}, {-128, 0, 0}, {-128, 128, -128}, {-128, 0, -128}},
     {-ONE, 0, 0},
     {0xFF3F, 0xFF2F, 0xEF3F, 0xEF2F}},
    {5,
     {{-128, 0, -128}, {-128, 0, 0}, {-128, -128, -128}, {-128, -128, 0}},
     {-ONE, 0, 0},
     {0xEF2F, 0xFF2F, 0xEF20, 0xFF20}},
};

AreaDefRow g_AreaDefRows[AREA146_DEF_ROWS_COUNT] = {
    {{34, 0, 0, 0}, g_AreaDefTarget0},
    {{12, 0, 0, 0}, g_AreaDefTarget1}
};

PORT(const)
Callback g_AreaAreaScripts[AREA146_AREA_SCRIPTS_COUNT] = {Area_EnterRelayPointPortal, Area_ActorRunAreaStep,
                                                          Area_ContainerYardResetDrawLayer};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[2],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       2,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F3B00 */
PORT(const)
Callback g_AreaModeHandlers[AREA146_MODE_HANDLERS_COUNT] = {Area_ActorSnapToGround, Area_DrawActorLightPillar};
