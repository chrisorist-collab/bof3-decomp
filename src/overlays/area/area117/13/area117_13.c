/* area117: one source file; the bytes show no boundary inside this image. */
#include "area117_13.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"

#define AREA117_EXITS_BYTES           180
#define AREA117_UNK_2_C_BYTES         16
#define AREA117_SETUP_STREAM_BYTES    152
#define AREA117_SCRIPT_0_BYTES        4
#define AREA117_SCRIPTS_COUNT         1
#define AREA117_SCRIPT_14_0_BYTES     8
#define AREA117_SCRIPT_14_1_BYTES     8
#define AREA117_SCRIPT_14_2_BYTES     8
#define AREA117_SCRIPT_14_3_BYTES     8
#define AREA117_SCRIPT_14_4_BYTES     8
#define AREA117_SCRIPT_14_5_BYTES     8
#define AREA117_SCRIPT_14_6_BYTES     8
#define AREA117_SCRIPT_14_7_BYTES     8
#define AREA117_SCRIPT_14_8_BYTES     8
#define AREA117_SCRIPT_14_9_BYTES     8
#define AREA117_SCRIPT_14_10_BYTES    8
#define AREA117_SCRIPT_14_11_BYTES    8
#define AREA117_SCRIPT_14_12_BYTES    8
#define AREA117_SCRIPT_14_13_BYTES    8
#define AREA117_SCRIPT_14_14_BYTES    8
#define AREA117_SCRIPT_14_15_BYTES    8
#define AREA117_SCRIPT_14_16_BYTES    52
#define AREA117_SCRIPT_14_17_BYTES    48
#define AREA117_SCRIPT_14_18_BYTES    48
#define AREA117_SCRIPT_14_19_BYTES    168
#define AREA117_SCRIPT_14_20_BYTES    84
#define AREA117_SCRIPT_14_21_BYTES    80
#define AREA117_SCRIPT_14_22_BYTES    52
#define AREA117_SCRIPT_14_24_BYTES    96
#define AREA117_SCRIPT_14_25_BYTES    20
#define AREA117_SCRIPT_14_26_BYTES    4
#define AREA117_SCRIPT_14_27_BYTES    4
#define AREA117_SCRIPT_14_28_BYTES    16
#define AREA117_SCRIPT_14_29_BYTES    12
#define AREA117_SCRIPT_14_30_BYTES    12
#define AREA117_SCRIPT_14_31_BYTES    152
#define AREA117_SCRIPT_14_32_BYTES    76
#define AREA117_SCRIPT_14_33_BYTES    76
#define AREA117_SCRIPT_14_34_BYTES    20
#define AREA117_SCRIPT_14_35_BYTES    12
#define AREA117_SCRIPT_14_36_BYTES    12
#define AREA117_SCRIPT_14_37_BYTES    80
#define AREA117_SCRIPT_14_38_BYTES    32
#define AREA117_SCRIPT_14_39_BYTES    16
#define AREA117_SCRIPT_14_40_BYTES    52
#define AREA117_SCRIPT_14_41_BYTES    4
#define AREA117_SCRIPT_14_42_BYTES    4
#define AREA117_SCRIPT_14_43_BYTES    124
#define AREA117_SCRIPT_14_44_BYTES    60
#define AREA117_SCRIPT_14_45_BYTES    64
#define AREA117_SCRIPT_14_46_BYTES    12
#define AREA117_SCRIPT_14_47_BYTES    4
#define AREA117_SCRIPT_14_48_BYTES    4
#define AREA117_SCRIPT_14_49_BYTES    100
#define AREA117_SCRIPT_14_50_BYTES    88
#define AREA117_SCRIPT_14_51_BYTES    20
#define AREA117_SCRIPT_14_52_BYTES    20
#define AREA117_SCRIPT_14_53_BYTES    4
#define AREA117_SCRIPT_14_54_BYTES    4
#define AREA117_SCRIPT_14_55_BYTES    48
#define AREA117_SCRIPT_14_56_BYTES    64
#define AREA117_SCRIPT_14_57_BYTES    12
#define AREA117_SCRIPT_14_58_BYTES    4
#define AREA117_SCRIPT_14_59_BYTES    4
#define AREA117_SCRIPT_14_60_BYTES    4
#define AREA117_SCRIPT_14_61_BYTES    4
#define AREA117_SCRIPT_14_62_BYTES    4
#define AREA117_SCRIPT_14_63_BYTES    4
#define AREA117_SCRIPTS_14_COUNT      64
#define AREA117_CAMERA_SCRIPT_0_BYTES 12
#define AREA117_CAMERA_SCRIPTS_COUNT  1
#define AREA117_SETUP_CHAIN_0_BYTES   32
#define AREA117_SETUP_CHAIN_1_BYTES   8
#define AREA117_SETUP_LISTS_COUNT     2
#define AREA117_DEF_TARGET_0_COUNT    28
#define AREA117_DEF_ROWS_COUNT        1
#define AREA117_AREA_SCRIPTS_COUNT    4
#define AREA117_STEPS_COUNT           4

static void Area_FactoryEntranceDrawGate(void);

/* func_801F2C1C */
MATCH static void Area_FactoryEntranceGateUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHiddenFactoryEntranceGateStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C60 */
MATCH static void Area_FactoryEntranceGateStart(void) {
    s16 screen_y;

    SELF(Actor)->screen_y = 0;
    if (!SYS_TestFlag(g_Scenario9Flags, 0xC)) {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 21 + 1] = 0x50;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 22 + 1] = 0x50;
        SELF(Actor)->header.step                         = 5;
    } else {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 21 + 1] = 0xA1;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 22 + 1] = 0xA1;
        SELF(Actor)->header.step += 1;
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) <= COORD_HALF) {
            if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(21)) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.y.fixed - TO_COORD(22)) <= TO_COORD(1)) {
                screen_y                 = -0x100;
                SELF(Actor)->screen_y    = screen_y;
                SELF(Actor)->header.step = 3;
            }
        }
    }
    Area_FactoryEntranceDrawGate();
}

/* func_801F2E08 */
MATCH static void Area_FactoryEntranceGateWait(void) {
    if (g_AreaSceneMode != 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        SELF(Actor)->header.step = 2;
    }

    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x15)) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x16)) <= TO_COORD(1)) {
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
            }
            SELF(Actor)->header.step = 2;
        }
    }

    Area_FactoryEntranceDrawGate();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlideUpStep.inc.c"

/* func_801F2F00 */
MATCH static void Area_FactoryEntranceGateSlideOut(void) {
    AREA_SCREEN_SLIDE_UP_STEP(Area_FactoryEntranceDrawGate);
}

/* func_801F2F5C */
MATCH static void Area_FactoryEntranceGateOpen(void) {
    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(2)) > TO_COORD_HALF(1)) {
        goto set;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x15)) <= TO_COORD_HALF(1)) {
        goto done;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x16)) <= TO_COORD_HALF(1)) {
        goto done;
    }
set:
    SELF(Actor)->header.step = 4;
done:
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step = 3;
    }
    Area_FactoryEntranceDrawGate();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlideDownStep.inc.c"

static void Area_FactoryEntrancePanelShown(void);
static void Area_FactoryEntrancePanelHidden(void);
static void Area_FactoryEntranceDrawPanel(s32 tile, s32 offset);
static void Area_FactoryEntranceDrawPanelLine(void);

/* func_801F3024 */
MATCH static void Area_FactoryEntranceGateRaise(void) {
    AREA_SCREEN_SLIDE_DOWN_STEP(Area_FactoryEntranceGateWait, Area_FactoryEntranceDrawGate);
}

/* func_801F30AC */
MATCH static void Area_FactoryEntranceGateClosed(void) {
    if (SYS_TestFlag(g_Scenario9Flags, 12) != 0) {
        /* The map bundle's width byte, include/area/area.h. */
        *(g_AreaCellCodes + AREA_MAP_BUNDLE->width * 21 + 1) = 0xA1;
        *(g_AreaCellCodes + AREA_MAP_BUNDLE->width * 22 + 1) = 0xA1;
        SELF(Actor)->header.step                             = 1;
    }
    Area_FactoryEntranceDrawGate();
}

#include "overlays/area/shared/Area_DrawSlideGate.inc.c"

/* func_801F314C */
MATCH static void Area_FactoryEntranceDrawGate(void) {
    AREA_DRAW_SLIDE_GATE(-0x3F40, 0x34C0, 0x35C0, (0x2550 << 16) | 0x123);
}

/* func_801F33B4 */
MATCH static void Area_FactoryEntrancePanelUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHiddenFactoryEntrancePanelStepHandlers, SELF(Actor)->header.step);
}

/* func_801F33F8 */
MATCH static void Area_FactoryEntrancePanelStart(void) {
    SELF(Actor)->param.value = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->pos.x.fixed = TO_COORD(g_AreaHiddenFactoryPanelCells[SELF(Actor)->param.value].x);
    SELF(Actor)->pos.y.fixed = TO_COORD(g_AreaHiddenFactoryPanelCells[SELF(Actor)->param.value].y);
    if (SYS_TestFlag(g_Scenario9Flags, g_AreaHiddenFactoryPanelShowFlags[SELF(Actor)->param.value])) {
        SELF(Actor)->header.step++;
        Area_FactoryEntrancePanelShown();
    } else {
        SELF(Actor)->header.step = 3;
        Area_FactoryEntrancePanelHidden();
    }
}

/* func_801F34C8 */
MATCH static void Area_FactoryEntrancePanelShown(void) {
    u8* flags;

    flags = g_Scenario9Flags;
    if (!SYS_TestFlag(flags, g_AreaHiddenFactoryPanelShowFlags[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(
        SELF(Actor)->param.value +
            SYS_TestFlag(flags, g_AreaHiddenFactoryPanelStateFlags[SELF(Actor)->param.value]) * 4 + 1,
        0x40);
    Area_FactoryEntranceDrawPanelLine();
}

/* func_801F3590 */
MATCH static void Area_FactoryEntrancePanelFall(void) {
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(0, 0x40);
    Area_FactoryEntranceDrawPanel(
        SELF(Actor)->param.value +
            SYS_TestFlag(g_Scenario9Flags, g_AreaHiddenFactoryPanelStateFlags[SELF(Actor)->param.value]) * 4 + 1,
        SELF(Actor)->timer << 3);
    Area_FactoryEntranceDrawPanelLine();
}

/* func_801F364C */
MATCH static void Area_FactoryEntrancePanelHidden(void) {
    if (SYS_TestFlag(g_Scenario9Flags, g_AreaHiddenFactoryPanelShowFlags[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryEntranceDrawPanel(0, 64);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FadingCellStep.inc.c"

/* func_801F36CC */
MATCH static void Area_FactoryEntrancePanelRise(void) {
    AREA_FADING_CELL_STEP(g_AreaHiddenFactoryPanelStateFlags, Area_FactoryEntranceDrawPanel,
                          Area_FactoryEntranceDrawPanelLine);
}

/* Lays the textured quad over the neighbouring cells at the actor's position. */
/* func_801F3884 */
MATCH static void Area_FactoryEntranceDrawPanel(s32 tile, s32 offset) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       x;
    s32       y;
    s32       x1;
    s32       y1;
    s32       lower;
    s32       upper;
    SVECTOR*  vectors;

    vectors       = g_ScratchPadVectors;
    vectors[0].vx = vectors[1].vx = vectors[2].vx = vectors[3].vx =
        ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) + 0x40;
    vectors[0].vy = vectors[2].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + offset - 8;
    vectors[1].vy = vectors[3].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) - offset + 8;
    x                             = (vectors[0].vx + 0x4000) << 9;
    y                             = (vectors[0].vy + 0x4000) << 9;
    vectors[0].vz                 = -Area_HeightSample(x, y) / 2 - (lower = offset - 0x40) + 8;
    vectors[2].vz                 = -Area_HeightSample(x, y) / 2 + (upper = offset + 0x40);
    x1                            = (vectors[1].vx + 0x4000) << 9;
    y1                            = (vectors[1].vy + 0x4000) << 9;
    vectors[1].vz                 = -Area_HeightSample(x1, y1) / 2 - lower + 8;
    vectors[3].vz                 = -Area_HeightSample(x1, y1) / 2 + upper;
    prim                          = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    RotTransPers4(&vectors[0], &vectors[1], &vectors[2], &vectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                  (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(((0x2750 << 16) | 0xF3) + tile, prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
}

/* Draws the actor's cell outline with a projected line and resets its draw mode. */
/* func_801F3AF8 */
MATCH static void Area_FactoryEntranceDrawPanelLine(void) {
    LINE_F2* prim;
    s32      depth;
    s32      flag;
    s32      shade;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    shade    = (g_FrameCount & 1) << 7;
    prim->b0 = shade;
    prim->g0 = shade;
    prim->r0 = shade;
    g_ScratchPadVectors[0].vz =
        -Area_HeightSample((g_ScratchPadVectors[0].vx + 0x4000) << 9, (g_ScratchPadVectors[0].vy + 0x4000) << 9) / 2 +
        4 + (g_FrameCount % 48) * 2;
    g_ScratchPadVectors[1].vz =
        -Area_HeightSample((g_ScratchPadVectors[1].vx + 0x4000) << 9, (g_ScratchPadVectors[1].vy + 0x4000) << 9) / 2 +
        4 + (g_FrameCount % 48) * 2;
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                  (s32*)&prim->x1, (s32*)g_ScratchPad.screen, &depth, &flag);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(LINE_F2));

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

/* func_801F3D70 */
MATCH static void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, g_AreaHiddenFactoryPartySpawnType3, 3);
}

/* func_801F3DF0 */
MATCH static void Area_ClaimPartySlot2Type4(void) {
    Area_ClaimPartyActor(2, g_AreaHiddenFactoryPartySpawnType45, 4);
}

/* func_801F3E70 */
MATCH static void Area_ClaimPartySlot2Type5(void) {
    Area_ClaimPartyActor(2, g_AreaHiddenFactoryPartySpawnType45, 5);
}

/* func_801F3EF0 */
MATCH static void Area_ClaimPartySlot2Type2(void) {
    Area_ClaimPartyActor(2, g_AreaHiddenFactoryPartySpawnType2, 2);
}

/* func_801F3F70 */
MATCH static void Area_HiddenFactoryStartEvent2CSelection5(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 5;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F3FF0 */
MATCH static void Area_AnswerPickMessageScript(void) {
    s8 choice;

    choice                   = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaHiddenFactoryAnswerMessages[choice];
    if (choice >= 0) {
        if (choice < 5) {
            g_ScriptVars[0] = 10;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
        }
    }
}

/* func_801F4048 */
MATCH static void Area_AnswerFactoryPanelChoice(void) {
    s8 choice = g_UIMessageChoice;

    g_UIMessageState.request = g_AreaHiddenFactoryPanelChoices[choice];
    switch (choice) {
        case 0:
        case 1:
        case 3:
        case 4:
            g_ScriptVars[0] = 10;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
            break;
        case 2:
            g_ScriptVars[0] = 20;
            break;
        case 5:
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClear.inc.c"

/* func_801F4110 */
MATCH static u8 Area_FindTriggerBox(u8 member) {
    AREA_FIND_FLAGGED_TRIGGER_BOX_DO(member, g_AreaHiddenFactoryTriggerBoxes, 0);
}

#include "overlays/area/shared/Area_TriggerWalkSync.inc.c"

/* func_801F41D8 */
MATCH void Area_SyncTriggerWalk(void) {
    AREA_TRIGGER_WALK_SYNC_FLAGGED_BOX(Area_FindTriggerBox, g_AreaHiddenFactoryTriggerBoxes);
}

/* func_801F4534 */
MATCH s32 Area_ToggleTriggerSwitch(s32 x, s32 y) {
    AREA_TOGGLE_SWITCH_TRIGGER(x, y, g_AreaHiddenFactorySwitchTriggers);
}

/* D_801F4624 */
PORT(const)
Callback g_AreaHiddenFactoryEntranceGateStepHandlers[AREA117_GATE_STEP_COUNT] = {
    Area_FactoryEntranceGateStart, Area_FactoryEntranceGateWait,  Area_FactoryEntranceGateSlideOut,
    Area_FactoryEntranceGateOpen,  Area_FactoryEntranceGateRaise, Area_FactoryEntranceGateClosed};

/* D_801F463C */
u8 g_AreaHiddenFactoryPanelShowFlags[AREA117_PANEL_COUNT] ALIGNED(4)  = {0, 12, 13, 15};
/* D_801F4640 */
u8 g_AreaHiddenFactoryPanelStateFlags[AREA117_PANEL_COUNT] ALIGNED(4) = {12, 13, 15, 17};

/* D_801F4644 */
PORT(const)
Callback g_AreaHiddenFactoryEntrancePanelStepHandlers[AREA117_PANEL_STEP_COUNT] = {
    Area_FactoryEntrancePanelStart, Area_FactoryEntrancePanelShown, Area_FactoryEntrancePanelFall,
    Area_FactoryEntrancePanelHidden, Area_FactoryEntrancePanelRise};

/* D_801F4658 */
Cell2 g_AreaHiddenFactoryPanelCells[AREA117_PANEL_COUNT] ALIGNED(4) = {
    {84, 46},
    {84, 43},
    {81, 48},
    {81, 41},
};

/* D_801F4660 */
u8 g_AreaHiddenFactoryPartySpawnType3[AREA117_PARTY_SPAWN_BYTES] ALIGNED(4) = {0,  0,  40, 0, 40, 48,
                                                                               28, 38, 38, 0, 0,  0};

/* D_801F466C */
u8 g_AreaHiddenFactoryPartySpawnType45[AREA117_PARTY_SPAWN_BYTES] ALIGNED(4) = {0,  0,  40, 0, 38, 38,
                                                                                18, 38, 38, 0, 0,  0};

/* D_801F4678 */
u8 g_AreaHiddenFactoryPartySpawnType2[AREA117_PARTY_SPAWN_BYTES] ALIGNED(4) = {0,  0,  40, 0, 38, 38,
                                                                               18, 38, 38, 0, 0,  0};

u8 g_AreaExits[AREA117_EXITS_BYTES] = {
    64,  9,  49,  0,  128, 11, 0,   85, 0,   2,  5,   0,  64,  5,  117, 0,  0,   14, 128, 20, 1,   2,  3,   0,  13,  20,
    117, 0,  0,   63, 128, 5,  1,   2,  7,   0,  1,   21, 118, 0,  0,   14, 128, 8,  1,   2,  7,   0,  33,  19, 117, 0,
    0,   10, 128, 70, 1,   2,  7,   0,  11,  70, 117, 0,  0,   34, 128, 19, 1,   2,  3,   0,  41,  6,  117, 0,  128, 94,
    0,   42, 0,   2,  17,  0,  33,  36, 118, 0,  0,   17, 128, 66, 1,   2,  23,  0,  21,  30, 118, 0,  0,   7,  0,   59,
    0,   3,  5,   0,  94,  43, 117, 0,  128, 41, 0,   7,  0,   2,  5,   0,  78,  44, 117, 0,  0,   92, 128, 9,  1,   2,
    23,  0,  93,  9,  117, 0,  0,   79, 128, 44, 1,   2,  3,   0,  89,  7,  117, 0,  128, 94, 0,   76, 0,   2,  17,  0,
    94,  77, 117, 0,  128, 89, 0,   8,  0,   2,  5,   0,  67,  75, 118, 0,  0,   11, 128, 3,  1,   2,  7,   0};

u8 g_AreaUnk2C[AREA117_UNK_2_C_BYTES] = {85, 9, 135, 2, 75, 3, 0, 0, 1, 21, 135, 2, 14, 128, 1, 0};

u8 g_AreaSetupStream[AREA117_SETUP_STREAM_BYTES] = {
    181, 1,  15,  1,   69, 6,   0,   0, 0,  0,   0,   0,   255, 255, 240, 8,   0,   224, 24, 0,   1,   0,
    21,  14, 224, 112, 0,  0,   0,   0, 0,  254, 240, 8,   4,   224, 24,  0,   0,   0,   0,  19,  224, 24,
    0,   1,  0,   0,   19, 224, 24,  0, 2,  0,   0,   19,  224, 24,  0,   3,   0,   0,   19, 254, 240, 8,
    3,   54, 0,   2,   0,  3,   3,   1, 86, 1,   13,  6,   0,   0,   1,   128, 1,   0,   1,  54,  0,   2,
    0,   3,  3,   1,   89, 1,   13,  6, 0,  0,   1,   128, 1,   0,   1,   254, 241, 16,  5,  0,   2,   121,
    0,   3,  3,   0,   22, 0,   4,   4, 2,  0,   72,  192, 0,   0,   254, 144, 0,   79,  0,  0,   2,   0,
    74,  79, 88,  0,   0,  1,   144, 0, 75, 0,   0,   34,  0,   29,  80,  74,  1,   0,   0,  255};

u8 g_AreaScript0[AREA117_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8* g_AreaScripts[AREA117_SCRIPTS_COUNT] = {g_AreaScript0};

u8 g_AreaScript14_0[AREA117_SCRIPT_14_0_BYTES] = {3, 5, 7, 128, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA117_SCRIPT_14_1_BYTES] = {3, 5, 7, 128, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA117_SCRIPT_14_2_BYTES] = {3, 5, 7, 128, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA117_SCRIPT_14_3_BYTES] = {3, 5, 7, 128, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA117_SCRIPT_14_4_BYTES] = {3, 5, 7, 128, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA117_SCRIPT_14_5_BYTES] = {3, 5, 7, 128, 15, 16, 17, 0};

u8 g_AreaScript14_6[AREA117_SCRIPT_14_6_BYTES] = {3, 5, 7, 128, 18, 19, 20, 0};

u8 g_AreaScript14_7[AREA117_SCRIPT_14_7_BYTES] = {3, 5, 7, 128, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA117_SCRIPT_14_8_BYTES] = {3, 5, 7, 128, 24, 25, 26, 0};

u8 g_AreaScript14_9[AREA117_SCRIPT_14_9_BYTES] = {3, 5, 7, 128, 27, 28, 29, 0};

u8 g_AreaScript14_10[AREA117_SCRIPT_14_10_BYTES] = {3, 5, 7, 128, 30, 31, 32, 0};

u8 g_AreaScript14_11[AREA117_SCRIPT_14_11_BYTES] = {3, 5, 7, 128, 33, 34, 35, 0};

u8 g_AreaScript14_12[AREA117_SCRIPT_14_12_BYTES] = {3, 5, 7, 128, 36, 37, 37, 0};

u8 g_AreaScript14_13[AREA117_SCRIPT_14_13_BYTES] = {3, 5, 7, 128, 39, 40, 41, 0};

u8 g_AreaScript14_14[AREA117_SCRIPT_14_14_BYTES] = {3, 5, 7, 128, 42, 43, 44, 0};

u8 g_AreaScript14_15[AREA117_SCRIPT_14_15_BYTES] = {3, 5, 7, 128, 45, 46, 47, 0};

u8 g_AreaScript14_16[AREA117_SCRIPT_14_16_BYTES] = {
    13, 64, 5,  9, 0, 24,  160, 0,   26, 162, 26, 161, 2,  146, 0, 38, 159, 227, 6, 75, 27,  40,  250, 3,  2, 1, 0, 48,
    56, 14, 55, 0, 0, 253, 238, 244, 0,  128, 10, 162, 14, 60,  0, 1,  244, 253, 0, 30, 245, 161, 99,  239};

u8 g_AreaScript14_17[AREA117_SCRIPT_14_17_BYTES] = {
    13, 65, 0, 9,   0,   24,  235, 161, 1,  235, 26, 161, 4, 76,  29,  40, 250, 3,   2,   1,   0,  48,  56, 14,
    55, 0,  0, 253, 238, 244, 0,   128, 10, 14,  60, 0,   1, 244, 253, 0,  30,  245, 162, 161, 99, 239, 0,  0};

u8 g_AreaScript14_18[AREA117_SCRIPT_14_18_BYTES] = {
    13, 64, 0, 9, 0,   24,  235, 161, 1,   235, 26,  162, 161, 3, 74, 29,  40,  250, 3,  2,   1,   0,  48,  56,
    14, 55, 0, 0, 253, 238, 244, 0,   128, 10,  162, 14,  60,  0, 1,  244, 253, 0,   30, 245, 161, 99, 239, 0};

u8 g_AreaScript14_19[AREA117_SCRIPT_14_19_BYTES] = {
    13,  14,  0,   20, 5,   72,  160, 0,   244, 5,   128, 0,   14,  60,  0,   1,   244, 3,  0,   30,  14,  7,   0,  0,
    245, 228, 72,  80, 64,  80,  62,  162, 161, 3,   145, 0,   42,  159, 64,  72,  14,  27, 0,   0,   145, 0,   42, 159,
    228, 64,  56,  14, 54,  0,   0,   253, 145, 252, 32,  159, 228, 48,  40,  14,  104, 0,  0,   253, 145, 0,   40, 159,
    14,  83,  0,   0,  253, 227, 0,   228, 26,  227, 1,   162, 161, 5,   32,  40,  14,  17, 0,   0,   253, 227, 2,  162,
    161, 7,   228, 48, 56,  14,  104, 0,   0,   253, 227, 3,   162, 161, 9,   145, 0,   40, 159, 14,  5,   0,   0,  162,
    161, 11,  14,  33, 0,   0,   88,  14,  78,  0,   0,   253, 227, 4,   162, 161, 13,  14, 5,   0,   0,   148, 0,  38,
    159, 228, 48,  40, 32,  24,  227, 5,   14,  29,  0,   0,   84,  14,  1,   0,   0,   82, 162, 161, 17,  239, 0,  0};

u8 g_AreaScript14_20[AREA117_SCRIPT_14_20_BYTES] = {
    13,  14,  0,   20, 5,  72,  244, 5,   128, 0,   14,  60, 0,   1,   235, 161, 2,   235, 14,  60, 0,
    1,   244, 3,   0,  30, 14,  7,   0,   0,   245, 228, 72, 80,  64,  80,  56,  80,  48,  80,  40, 162,
    161, 4,   147, 0,  40, 159, 162, 161, 12,  146, 0,   34, 159, 162, 161, 14,  14,  31,  0,   0,  84,
    14,  3,   0,   0,  82, 14,  31,  0,   0,   84,  14,  3,  0,   0,   82,  162, 161, 17,  239, 0,  0};

u8 g_AreaScript14_21[AREA117_SCRIPT_14_21_BYTES] = {
    13,  14,  0,   20, 5,   72, 244, 5,   128, 0,  14,  60,  0,  1,   235, 161, 1,   235, 14, 60,
    0,   1,   244, 3,  0,   30, 14,  7,   0,   0,  245, 228, 72, 80,  64,  80,  56,  80,  48, 80,
    44,  162, 161, 6,  222, 0,  162, 161, 8,   32, 24,  16,  72, 162, 161, 10,  16,  24,  32, 40,
    162, 161, 15,  14, 31,  0,  0,   84,  14,  3,  0,   0,   82, 162, 161, 17,  239, 0,   0,  0};

u8 g_AreaScript14_22[AREA117_SCRIPT_14_22_BYTES] = {
    13, 64, 5,  9, 0, 24,  160, 0,   26, 162, 26, 161, 2,  146, 0, 38, 159, 227, 6, 75, 27,  40,  250, 3,  2, 1, 0, 48,
    56, 14, 55, 0, 0, 253, 238, 244, 0,  128, 10, 162, 14, 60,  0, 1,  244, 253, 0, 30, 245, 161, 99,  239};

u8 g_AreaScript14_24[AREA117_SCRIPT_14_24_BYTES] = {
    13, 65, 0, 9,   0,   24,  235, 161, 1,   235, 26,  161, 4,   76,  29,  40,  250, 3,   2,   1,   0,   48,  56,  14,
    55, 0,  0, 253, 238, 244, 0,   128, 10,  14,  60,  0,   1,   244, 253, 0,   30,  245, 162, 161, 99,  239, 0,   0,
    13, 64, 0, 9,   0,   24,  235, 161, 1,   235, 26,  162, 161, 3,   74,  29,  40,  250, 3,   2,   1,   0,   48,  56,
    14, 55, 0, 0,   253, 238, 244, 0,   128, 10,  162, 14,  60,  0,   1,   244, 253, 0,   30,  245, 161, 99,  239, 0};

u8 g_AreaScript14_25[AREA117_SCRIPT_14_25_BYTES] = {160, 0, 148, 0, 38,  159, 227, 16, 14, 27,
                                                    0,   0, 160, 1, 161, 99,  239, 0,  0,  0};

u8 g_AreaScript14_26[AREA117_SCRIPT_14_26_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_27[AREA117_SCRIPT_14_27_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_28[AREA117_SCRIPT_14_28_BYTES] = {13, 0, 0, 0, 0, 40, 95, 95, 227, 17, 160, 2, 161, 99, 239, 0};

u8 g_AreaScript14_29[AREA117_SCRIPT_14_29_BYTES] = {13, 0, 0, 0, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_30[AREA117_SCRIPT_14_30_BYTES] = {13, 0, 0, 0, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_31[AREA117_SCRIPT_14_31_BYTES] = {
    13,  86,  0,   46,  0,  40,  95,  95, 160, 0,  14,  31,  0,   0,   84,  14,  3,   0,   0,   82, 227, 18,
    162, 161, 2,   228, 48, 56,  14,  80, 0,   0,  253, 227, 19,  228, 56,  48,  40,  162, 161, 7,  14,  82,
    0,   0,   253, 227, 21, 162, 14,  3,  0,   0,  161, 9,   14,  47,  0,   0,   84,  14,  3,   0,  0,   82,
    14,  39,  0,   0,   84, 14,  3,   0,  0,   82, 14,  47,  0,   0,   84,  14,  3,   0,   0,   82, 14,  39,
    0,   0,   84,  14,  3,  0,   0,   82, 227, 22, 228, 48,  56,  64,  72,  14,  35,  0,   0,   84, 14,  7,
    0,   0,   82,  14,  35, 0,   0,   84, 14,  7,  0,   0,   82,  227, 23,  228, 64,  56,  48,  40, 14,  82,
    0,   0,   253, 227, 24, 162, 161, 11, 145, 0,  40,  159, 160, 15,  161, 99,  239, 0,   0,   0};

u8 g_AreaScript14_32[AREA117_SCRIPT_14_32_BYTES] = {
    13,  88, 5,  46, 5,  72, 161, 1,   14,  35, 0,   0, 84, 14,  7,   0,  0,   82, 161, 3,   14,  35, 0,   0, 84, 14,
    7,   0,  0,  82, 14, 35, 0,   0,   84,  14, 7,   0, 0,  82,  161, 4,  148, 0,  34,  159, 162, 14, 43,  0, 0,  84,
    161, 6,  14, 7,  0,  0,  82,  162, 161, 8,  147, 0, 38, 159, 161, 10, 149, 0,  38,  159, 161, 99, 239, 0};

u8 g_AreaScript14_33[AREA117_SCRIPT_14_33_BYTES] = {
    13, 88, 5,  44,  5,  72, 161, 1, 14, 35,  0,  0,   84, 14,  7,   0,   0,   82,  162, 161, 3,   14,  35, 0,  0, 84,
    14, 7,  0,  0,   82, 14, 35,  0, 0,  84,  14, 7,   0,  0,   82,  227, 20,  162, 222, 1,   161, 5,   14, 51, 0, 0,
    84, 95, 95, 162, 14, 7,  0,   0, 82, 161, 8,  222, 0,  162, 161, 10,  222, 2,   95,  95,  162, 161, 99, 239};

u8 g_AreaScript14_34[AREA117_SCRIPT_14_34_BYTES] = {13, 86, 0,   46, 0,   40, 160, 0, 95, 95,
                                                    95, 95, 160, 1,  161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_35[AREA117_SCRIPT_14_35_BYTES] = {13, 88, 5, 46, 5, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_36[AREA117_SCRIPT_14_36_BYTES] = {13, 88, 5, 44, 5, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_37[AREA117_SCRIPT_14_37_BYTES] = {
    13, 86, 0,  46, 0,  72, 95, 95, 64, 56, 48, 40, 14, 83, 0,   0,  253, 227, 25,  162, 161, 2,   14, 3,   0,  0,  82,
    14, 47, 0,  0,  84, 14, 3,  0,  0,  82, 14, 39, 0,  0,  84,  14, 3,   0,   0,   82,  14,  47,  0,  0,   84, 14, 3,
    0,  0,  82, 14, 39, 0,  0,  84, 14, 3,  0,  0,  82, 14, 103, 0,  0,   253, 227, 26,  162, 161, 4,  239, 0,  0};

u8 g_AreaScript14_38[AREA117_SCRIPT_14_38_BYTES] = {13, 88, 5,  46, 5, 72, 161, 1,  147, 0, 38,  159, 161, 3, 14, 35,
                                                    0,  0,  84, 14, 7, 0,  0,   82, 160, 4, 161, 4,   239, 0, 0,  0};

u8 g_AreaScript14_39[AREA117_SCRIPT_14_39_BYTES] = {13, 88, 5, 44, 5, 72, 161, 1, 222, 0, 162, 161, 4, 239, 0, 0};

u8 g_AreaScript14_40[AREA117_SCRIPT_14_40_BYTES] = {
    160, 0,  14, 51, 0, 0,  84, 14, 7, 0, 0,  82, 14, 43, 0, 0,  84, 14, 7,   0,  0,   82, 14,  51, 0,   0,
    84,  14, 7,  0,  0, 82, 14, 43, 0, 0, 84, 14, 7,  0,  0, 82, 95, 95, 227, 32, 160, 1,  161, 99, 239, 0};

u8 g_AreaScript14_41[AREA117_SCRIPT_14_41_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_42[AREA117_SCRIPT_14_42_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_43[AREA117_SCRIPT_14_43_BYTES] = {
    13, 86, 0,  43, 0,  40,  95,  95,  88, 14, 47, 0,  0,   84,  14,  3,   0,  0,   82,  14, 39,  0,   0,  84,  14,
    3,  0,  0,  82, 14, 47,  0,   0,   84, 14, 3,  0,  0,   82,  14,  39,  0,  0,   84,  14, 3,   0,   0,  82,  227,
    33, 14, 31, 0,  0,  84,  162, 161, 3,  14, 3,  0,  0,   162, 161, 6,   14, 31,  0,   0,  84,  14,  3,  0,   0,
    82, 14, 80, 0,  0,  253, 227, 35,  14, 3,  0,  0,  228, 48,  56,  64,  72, 14,  35,  0,  0,   227, 36, 162, 161,
    8,  14, 7,  0,  0,  228, 64,  56,  48, 40, 14, 82, 0,   0,   253, 227, 37, 162, 161, 9,  239, 0,   0,  0};

u8 g_AreaScript14_44[AREA117_SCRIPT_14_44_BYTES] = {13, 87, 0,  43, 5,   72, 161, 1,   146, 0, 38,  159, 161, 2,   14,
                                                    43, 0,  0,  82, 161, 4,  14,  7,   0,   0, 161, 5,   14,  35,  0,
                                                    0,  84, 14, 7,  0,   0,  82,  162, 161, 7, 147, 0,   38,  159, 161,
                                                    9,  14, 35, 0,  0,   84, 14,  7,   0,   0, 82,  161, 9,   239, 0};

u8 g_AreaScript14_45[AREA117_SCRIPT_14_45_BYTES] = {
    13,  87,  5,  41, 5,   72,  161, 1,   222, 3,   95, 95, 162, 161, 2,  14, 51, 0,   0, 82, 95,  95,
    162, 161, 4,  14, 7,   0,   0,   227, 34,  162, 14, 35, 0,   0,   84, 14, 7,  0,   0, 82, 161, 7,
    222, 0,   95, 95, 162, 161, 9,   14,  35,  0,   0,  84, 14,  7,   0,  0,  82, 161, 9, 239};

u8 g_AreaScript14_46[AREA117_SCRIPT_14_46_BYTES] = {160, 0, 227, 38, 160, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_47[AREA117_SCRIPT_14_47_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_48[AREA117_SCRIPT_14_48_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_49[AREA117_SCRIPT_14_49_BYTES] = {
    13, 83, 0, 48,  0,   40, 95, 95, 95, 14, 31, 0,   0,   84, 14, 3,  0, 0, 82,  227, 39,  162, 161, 2,   14,
    82, 0,  0, 253, 227, 40, 14, 3,  0,  0,  82, 162, 161, 4,  14, 47, 0, 0, 84,  14,  3,   0,   0,   82,  14,
    39, 0,  0, 84,  14,  3,  0,  0,  82, 14, 47, 0,   0,   84, 14, 3,  0, 0, 82,  14,  39,  0,   0,   84,  14,
    3,  0,  0, 82,  227, 41, 14, 31, 0,  0,  82, 162, 161, 6,  14, 3,  0, 0, 227, 42,  162, 161, 8,   239, 0};

u8 g_AreaScript14_50[AREA117_SCRIPT_14_50_BYTES] = {
    13, 85,  0,  49, 0,   72,  161, 1,  14, 35, 0,  0,  84, 14, 7,  0,  0,  82,  162, 161, 3,   147,
    0,  38,  14, 51, 0,   0,   84,  14, 7,  0,  0,  82, 14, 43, 0,  0,  84, 14,  7,   0,   0,   82,
    14, 51,  0,  0,  84,  14,  7,   0,  0,  82, 14, 43, 0,  0,  84, 14, 7,  0,   0,   82,  162, 161,
    5,  148, 0,  30, 159, 161, 7,   14, 35, 0,  0,  84, 14, 7,  0,  0,  82, 160, 8,   161, 8,   239};

u8 g_AreaScript14_51[AREA117_SCRIPT_14_51_BYTES] = {13, 86, 5,  49,  0,   72, 161, 5, 222, 1,
                                                    95, 95, 88, 162, 161, 8,  239, 0, 0,   0};

u8 g_AreaScript14_52[AREA117_SCRIPT_14_52_BYTES] = {147, 0, 40,  159, 64, 56,  48, 40,  14, 82,
                                                    0,   0, 253, 160, 1,  161, 1,  239, 0,  0};

u8 g_AreaScript14_53[AREA117_SCRIPT_14_53_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_54[AREA117_SCRIPT_14_54_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_55[AREA117_SCRIPT_14_55_BYTES] = {
    13,  83, 0,   41,  0, 40,  95, 95, 88, 227, 45, 162, 161, 2,   14, 31,  0,   0, 84,  14, 3,  0,   0, 82,
    227, 46, 162, 161, 4, 228, 48, 56, 14, 80,  0,  0,   253, 227, 47, 162, 161, 6, 228, 48, 40, 161, 7, 239};

u8 g_AreaScript14_56[AREA117_SCRIPT_14_56_BYTES] = {
    13,  84, 5,  40,  5,   72, 161, 1,   14, 35, 0,  0, 84, 14, 7,  0,   0, 82,  14, 35,  0,   0,
    84,  14, 7,  0,   0,   82, 162, 161, 3,  14, 35, 0, 0,  84, 14, 7,   0, 0,   82, 162, 161, 5,
    148, 0,  30, 159, 162, 14, 35,  0,   0,  84, 14, 7, 0,  0,  82, 160, 7, 161, 7,  239};

u8 g_AreaScript14_57[AREA117_SCRIPT_14_57_BYTES] = {13, 86, 0, 40, 5, 72, 161, 7, 239, 0, 0, 0};

u8 g_AreaScript14_58[AREA117_SCRIPT_14_58_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_59[AREA117_SCRIPT_14_59_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_60[AREA117_SCRIPT_14_60_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_61[AREA117_SCRIPT_14_61_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_62[AREA117_SCRIPT_14_62_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_63[AREA117_SCRIPT_14_63_BYTES] = {161, 99, 239, 0};

u8* g_AreaScripts14[AREA117_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_22,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51, g_AreaScript14_52, g_AreaScript14_53,
    g_AreaScript14_54, g_AreaScript14_55, g_AreaScript14_56, g_AreaScript14_57, g_AreaScript14_58, g_AreaScript14_59,
    g_AreaScript14_60, g_AreaScript14_61, g_AreaScript14_62, g_AreaScript14_63};

u8 g_AreaCameraScript0[AREA117_CAMERA_SCRIPT_0_BYTES] = {161, 16, 13, 14, 0, 22, 5, 131, 160, 17, 239, 0};

u8* g_AreaCameraScripts[AREA117_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA117_SETUP_CHAIN_0_BYTES] = {241, 11, 7,   241, 11,  0,   208, 0,   32,  248, 253,
                                                     208, 0,  32,  249, 208, 8,   128, 33,  254, 253, 208,
                                                     0,   32, 249, 208, 8,   128, 33,  254, 255, 0};

u8 g_AreaSetupChain1[AREA117_SETUP_CHAIN_1_BYTES] = {208, 0, 0, 27, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA117_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1};

PanelPiece g_AreaDefTarget0[AREA117_DEF_TARGET_0_COUNT] = {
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

AreaDefRow g_AreaDefRows[AREA117_DEF_ROWS_COUNT] = {
    {{28, 0, 1, 128}, g_AreaDefTarget0}
};

PORT(const)
Callback g_AreaAreaScripts[AREA117_AREA_SCRIPTS_COUNT] = {Area_ClaimPartySlot2Type3, Area_ClaimPartySlot2Type4,
                                                          Area_ClaimPartySlot2Type5, Area_ClaimPartySlot2Type2};

PORT(const)
Callback g_AreaSteps[AREA117_STEPS_COUNT] = {UI_MessageClearRequest, Area_AnswerPickMessageScript,
                                             Area_AnswerFactoryPanelChoice, UI_MessageClear};

/* D_801F558C */
FlaggedTriggerBox g_AreaHiddenFactoryTriggerBoxes[AREA117_TRIGGER_BOX_COUNT] ALIGNED(4) = {
    {38, 25, 39, 36, 1, 133},
};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[16],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       14,
                       1,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F55D8 */
u16 g_AreaHiddenFactoryAnswerMessages[AREA117_ANSWER_COUNT] ALIGNED(4) = {65535, 65535, 65535, 65535, 65535, 44};

/* D_801F55E4 */
u16 g_AreaHiddenFactoryPanelChoices[AREA117_ANSWER_COUNT] ALIGNED(4) = {65535, 65535, 65535, 65535, 65535, 43};

/* D_801F55F0 */
AreaSwitchTrigger g_AreaHiddenFactorySwitchTriggers[AREA117_SWITCH_COUNT] ALIGNED(4) = {
    {34, 34, 7, 133},
};
