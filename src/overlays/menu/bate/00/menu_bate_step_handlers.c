#include "bate_00.h"

/* func_801D0E04 */

/* D_801D86E0 */
PORT(const)
Callback g_MenuBateStepHandlers[MENU_BATE_STEP_COUNT] = {Menu_BateStep0, Menu_ResetPanels, Menu_UpdateBateStep2,
                                                         Menu_RunBateStep3};

/* D_801D86F0 */
s8 g_BateWhelpName[BATE_CHARACTER_NAME_SIZE] = "Whelp";
/* D_801D86F8 */
s8 g_BateBeydName[BATE_CHARACTER_NAME_SIZE]  = "Beyd";

/* D_801D8700 */
PORT(const)
Callback g_MenuBateStep2SubStepHandlers[MENU_BATE_STEP2_COUNT] = {Menu_UpdateBateStep2Sub0, Menu_UpdateBateStep2Sub1,
                                                                  Menu_RunBateStep2Sub2};
/* D_801D870C */
PORT(const)
Callback g_MenuBateStep2Sub0StepHandlers[MENU_BATE_STEP2_SUB0_COUNT] = {Menu_StartFadeIn, Menu_BateOpenEquipPanels,
                                                                        Menu_BateWaitPanelsOpen};
/* D_801D8718 */
PORT(const)
Callback g_MenuBateStep2Sub1StepHandlers[MENU_BATE_STEP2_SUB1_COUNT] = {Menu_BateSelectEquipSlot,
                                                                        Menu_BateEquipChooseItem};

/* D_801D8720 */
Callback g_MenuBateStep2Sub2StepHandlers[MENU_BATE_STEP2_SUB2_COUNT] ALIGNED(4) = {Menu_BateFadeOutCountdown,
                                                                                   Menu_BateFadeOutEnd};
/* D_801D8728 */
u8  g_BatePreviewLabelPower[BATE_PREVIEW_STAT_LABEL_LONG] ALIGNED(4) = {0x12, 0x27, 0x12, 0x30, 0x00, 0x00, 0x00, 0x00};
/* D_801D8730 */
u8  g_BatePreviewLabelDefense[BATE_PREVIEW_STAT_LABEL_LONG] ALIGNED(4)       = {0x12, 0x6F, 0x12, 0xB3,
                                                                                0x00, 0x00, 0x00, 0x00};
/* D_801D8738 */
u8  g_BatePreviewLabelIntelligence[BATE_PREVIEW_STAT_LABEL_SHORT] ALIGNED(4) = {0x12, 0x20, 0x65, 0x00};
/* D_801D873C */
u8  g_BatePreviewLabelAgility[BATE_PREVIEW_STAT_LABEL_LONG] ALIGNED(4)       = {0x12, 0x81, 0x12, 0x47,
                                                                                0x65, 0x00, 0x00, 0x00};
/* D_801D8744 */
u8* g_BatePreviewStatLabels[EQUIP_PREVIEW_STAT_COUNT] = {(u8*)g_BatePreviewLabelPower, (u8*)g_BatePreviewLabelDefense,
                                                         (u8*)g_BatePreviewLabelIntelligence,
                                                         (u8*)g_BatePreviewLabelAgility};
/* D_801D8754 */
u8  g_BateEquipSlotIcons[BATE_EQUIP_SLOT_COUNT] ALIGNED(4)      = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};
/* D_801D875C */
u8  g_BateEquipSlotCategories[BATE_EQUIP_SLOT_COUNT] ALIGNED(4) = {0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x39, 0x66};

/* D_801D8764 */
PORT(const)
Callback g_MenuBateStep3StepHandlers[MENU_BATE_STEP3_COUNT] = {Menu_RunBateStep3Sub0, Menu_BateStatsCount,
                                                               Menu_BateStatsEnd};

/* D_801D8770 */
Callback g_MenuBateStep3Sub0StepHandlers[MENU_BATE_STEP3_SUB0_COUNT] ALIGNED(4) = {Menu_BateStartFadeIn,
                                                                                   Menu_BateStatsOpen};
/* D_801D8778 */
u8       g_BateStatCountSteps[BATE_STAT_COUNT_STEP_BYTES] ALIGNED(4) = {0x01, 0x03, 0x03, 0x01, 0x01, 0x01, 0x39, 0x66};
/* D_801D8780 */
SpriteRunPart g_MenuCharacterFrameSprites[MENU_CHARACTER_FRAME_PART_COUNT] ALIGNED(4) = {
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
/* D_801D8810 */
SpriteRunPart g_MenuStatFrameLeft[MENU_STAT_FRAME_LEFT_PART_COUNT] ALIGNED(4) = {
    {0, 0, 0x0F},
    {0, 1, 0x10},
    {0, 2, 0x10},
    {0, 3, 0x10},
    {0, 4, 0x10},
    {0, 5, 0x11},
    {1, 0, 0x09},
    {1, 1, 0x0A},
    {1, 2, 0x0A},
    {1, 3, 0x0A},
    {1, 4, 0x0A},
    {1, 5, 0x0B},
    {1, 6, 0x0C},
    {0, 0, 0xFF}
};
/* D_801D883C */
SpriteRunPart g_MenuStatFrameMiddle[MENU_STAT_FRAME_MID_PART_COUNT] ALIGNED(4) = {
    {2, 0, 0x0D},
    {2, 5, 0x0E},
    {0, 0, 0xFF}
};
/* D_801D8848 */
SpriteRunPart g_MenuStatFrameRight[MENU_STAT_FRAME_RIGHT_PART_COUNT] ALIGNED(4) = {
    {18, 0, 0x12},
    {18, 1, 0x10},
    {18, 2, 0x10},
    {18, 3, 0x10},
    {18, 4, 0x10},
    {18, 5, 0x13},
    {19, 0, 0x31},
    {0,  0, 0xFF}
};
/* D_801D8860 */
SpriteRunPart g_MenuCaptionLeft[MENU_CAPTION_SIDE_PART_COUNT] ALIGNED(4) = {
    {0, 0, 0x28},
    {0, 1, 0x2B},
    {0, 2, 0x2D},
    {0, 0, 0xFF}
};
/* D_801D886C */
SpriteRunPart g_MenuCaptionMiddle[MENU_CAPTION_MID_PART_COUNT] ALIGNED(4) = {
    {1, 0, 0x29},
    {1, 2, 0x2E},
    {0, 0, 0xFF}
};
/* D_801D8878 */
SpriteRunPart g_MenuCaptionRight[MENU_CAPTION_SIDE_PART_COUNT] ALIGNED(4) = {
    {12, 0, 0x2A},
    {12, 1, 0x2C},
    {12, 2, 0x2F},
    {0,  0, 0xFF}
};
/* D_801D8884 */
SpriteRunPart g_MenuClockCaption[MENU_CLOCK_CAPTION_PART_COUNT] ALIGNED(4) = {
    {0, 0, 0x30},
    {0, 2, 0x2D},
    {1, 2, 0x2E},
    {2, 2, 0x2E},
    {3, 2, 0x2E},
    {0, 0, 0xFF}
};
/* D_801D8898 */
SpriteRunPart g_MenuFormationFrameLeft[MENU_FORMATION_FRAME_LEFT_PARTS] ALIGNED(4) = {
    {0, 0, 0x1C},
    {0, 1, 0x1D},
    {0, 2, 0x1D},
    {0, 3, 0x1D},
    {0, 4, 0x24},
    {1, 0, 0x09},
    {1, 1, 0x0A},
    {1, 2, 0x0A},
    {1, 3, 0x0A},
    {1, 4, 0x25},
    {0, 0, 0xFF}
};
/* D_801D88BC */
SpriteRunPart g_MenuFormationFrameMiddle[MENU_FORMATION_FRAME_MID_PARTS] ALIGNED(4) = {
    {2, 0, 0x0D},
    {2, 4, 0x26},
    {0, 0, 0xFF}
};
/* D_801D88C8 */
SpriteRunPart g_MenuFormationFrameRight[MENU_FORMATION_FRAME_RIGHT_PARTS] ALIGNED(4) = {
    {8, 0, 0x12},
    {8, 1, 0x10},
    {8, 2, 0x10},
    {8, 3, 0x10},
    {8, 4, 0x27},
    {9, 0, 0x31},
    {0, 0, 0xFF}
};
/* D_801D88E0 */
SpriteRunPart g_MenuCommandFrame[MENU_COMMAND_FRAME_PART_COUNT] ALIGNED(4) = {
    {0, 0, 0x32},
    {0, 2, 0x33},
    {1, 2, 0x34},
    {2, 2, 0x34},
    {3, 2, 0x34},
    {4, 2, 0x34},
    {5, 2, 0x35},
    {0, 0, 0xFF}
};
/* D_801D88F8 */
SpriteRunPart g_MenuCommandFrameSelected[MENU_COMMAND_FRAME_PART_COUNT] ALIGNED(4) = {
    {0, 0, 0x36},
    {0, 2, 0x37},
    {1, 2, 0x38},
    {2, 2, 0x38},
    {3, 2, 0x38},
    {4, 2, 0x38},
    {5, 2, 0x39},
    {0, 0, 0xFF}
};
/* D_801D8910 */
SpriteRunPart g_MenuEquipCompareSprites[MENU_EQUIP_COMPARE_SPRITE_COUNT] ALIGNED(4) = {
    {0,  0, 0x0B},
    {1,  0, 0x0C},
    {4,  0, 0x01},
    {5,  0, 0x01},
    {6,  0, 0x01},
    {7,  0, 0x01},
    {8,  0, 0x01},
    {9,  0, 0x01},
    {10, 0, 0x01},
    {11, 0, 0x01},
    {12, 0, 0x09},
    {14, 0, 0x0A},
    {15, 0, 0x03},
    {0,  0, 0xFF}
};
/* D_801D893C */
SpriteRunPart g_MenuListTab2OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {0, 0, 0x0B},
    {1, 0, 0x14},
    {2, 0, 0x0C},
    {0, 0, 0xFF}
};
/* D_801D8948 */
SpriteRunPart g_MenuInventoryTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x15},
    {0,  0, 0xFF}
};
/* D_801D8954 */
SpriteRunPart g_MenuListTab2OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {0, 0, 0x0B},
    {1, 0, 0x2D},
    {2, 0, 0x0C},
    {0, 0, 0xFF}
};
/* D_801D8960 */
SpriteRunPart g_MenuInventoryTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x2E},
    {0,  0, 0xFF}
};
/* D_801D896C */
SpriteRunPart g_MenuListTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x1F},
    {0,  0, 0xFF}
};
/* D_801D8978 */
SpriteRunPart g_MenuListTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x2F},
    {0,  0, 0xFF}
};
/* D_801D8984 */
SpriteRunPart g_MenuExperienceSprites[MENU_EXPERIENCE_SPRITE_COUNT] = {
    {0x00, 0x00, 0x0B},
    {0x01, 0x00, 0x0C},
    {0x04, 0x00, 0x01},
    {0x05, 0x00, 0x01},
    {0x06, 0x00, 0x01},
    {0x07, 0x00, 0x01},
    {0x08, 0x00, 0x01},
    {0x09, 0x00, 0x01},
    {0x0A, 0x00, 0x09},
    {0x0C, 0x00, 0x0A},
    {0x0D, 0x00, 0x03},
    {0x00, 0x03, 0x04},
    {0x00, 0x04, 0x04},
    {0x0D, 0x03, 0x08},
    {0x0D, 0x04, 0x08},
    {0x00, 0x05, 0x05},
    {0x01, 0x05, 0x06},
    {0x02, 0x05, 0x06},
    {0x03, 0x05, 0x06},
    {0x04, 0x05, 0x06},
    {0x05, 0x05, 0x06},
    {0x06, 0x05, 0x06},
    {0x07, 0x05, 0x06},
    {0x08, 0x05, 0x06},
    {0x09, 0x05, 0x06},
    {0x0A, 0x05, 0x06},
    {0x0B, 0x05, 0x06},
    {0x0C, 0x05, 0x06},
    {0x0D, 0x05, 0x07},
    {0x00, 0x00, 0xFF},
};
/* D_801D89E0 */
SpriteRunPart g_MenuEquipStatSprites[MENU_EQUIP_STAT_SPRITE_COUNT] ALIGNED(4) = {
    {0,  0, 0x17},
    {1,  0, 0x18},
    {2,  0, 0x18},
    {3,  0, 0x18},
    {4,  0, 0x18},
    {5,  0, 0x19},
    {6,  0, 0x1A},
    {7,  0, 0x1A},
    {8,  0, 0x1B},
    {9,  0, 0x09},
    {9,  1, 0x0A},
    {9,  2, 0x0A},
    {9,  3, 0x0A},
    {9,  4, 0x0A},
    {9,  5, 0x0B},
    {9,  6, 0x0C},
    {10, 0, 0x0D},
    {10, 5, 0x0E},
    {11, 0, 0x0D},
    {11, 5, 0x0E},
    {12, 0, 0x0D},
    {12, 5, 0x0E},
    {13, 0, 0x12},
    {13, 1, 0x10},
    {13, 2, 0x10},
    {13, 3, 0x10},
    {13, 4, 0x10},
    {13, 5, 0x13},
    {14, 0, 0x31},
    {0,  0, 0xFF}
};
/* D_801D8A3C */
SpriteRunPart g_SaveSlotFrameSprites[SAVE_SLOT_FRAME_SPRITE_COUNT] ALIGNED(4) = {
    {0,  0, 0x00},
    {3,  0, 0x01},
    {4,  0, 0x01},
    {5,  0, 0x01},
    {6,  0, 0x01},
    {7,  0, 0x01},
    {8,  0, 0x01},
    {9,  0, 0x01},
    {0,  2, 0x14},
    {6,  2, 0x15},
    {7,  2, 0x15},
    {8,  2, 0x15},
    {9,  2, 0x15},
    {10, 0, 0x08},
    {11, 0, 0x09},
    {12, 0, 0x0D},
    {13, 0, 0x0D},
    {14, 0, 0x0D},
    {15, 0, 0x0F},
    {11, 1, 0x0A},
    {15, 1, 0x10},
    {11, 2, 0x0A},
    {15, 2, 0x10},
    {11, 3, 0x0A},
    {15, 3, 0x10},
    {11, 4, 0x0A},
    {15, 4, 0x10},
    {11, 5, 0x0B},
    {11, 6, 0x0C},
    {12, 5, 0x0E},
    {13, 5, 0x0E},
    {14, 5, 0x0E},
    {15, 5, 0x11},
    {16, 0, 0x09},
    {17, 0, 0x0D},
    {18, 0, 0x0D},
    {19, 0, 0x0D},
    {20, 0, 0x0F},
    {16, 1, 0x0A},
    {20, 1, 0x10},
    {16, 2, 0x0A},
    {20, 2, 0x10},
    {16, 3, 0x0A},
    {20, 3, 0x10},
    {16, 4, 0x0A},
    {20, 4, 0x10},
    {16, 5, 0x0B},
    {16, 6, 0x0C},
    {17, 5, 0x0E},
    {18, 5, 0x0E},
    {19, 5, 0x0E},
    {20, 5, 0x11},
    {21, 0, 0x09},
    {22, 0, 0x0D},
    {23, 0, 0x0D},
    {24, 0, 0x0D},
    {25, 0, 0x12},
    {21, 1, 0x0A},
    {25, 1, 0x10},
    {21, 2, 0x0A},
    {25, 2, 0x10},
    {21, 3, 0x0A},
    {25, 3, 0x10},
    {21, 4, 0x0A},
    {25, 4, 0x10},
    {21, 5, 0x0B},
    {21, 6, 0x0C},
    {22, 5, 0x0E},
    {23, 5, 0x0E},
    {24, 5, 0x0E},
    {25, 5, 0x13},
    {25, 5, 0x13},
    {0,  0, 0xFF}
};
/* D_801D8B18 */
u8                 g_MenuLabelPoison[MENU_MEDIUM_LABEL_SIZE]       = "Pois" T_END;
/* D_801D8B20 */
u8                 g_MenuLabelConfusion[MENU_MEDIUM_LABEL_SIZE]    = "Conf" T_END;
/* D_801D8B28 */
u8                 g_MenuLabelPower[MENU_SHORT_LABEL_SIZE]         = "Pwr";
/* D_801D8B2C */
u8                 g_MenuLabelDefense[MENU_SHORT_LABEL_SIZE]       = "Def";
/* D_801D8B30 */
u8                 g_MenuLabelIntelligence[MENU_SHORT_LABEL_SIZE]  = "Int";
/* D_801D8B34 */
u8                 g_MenuLabelAgility[MENU_SHORT_LABEL_SIZE]       = "Agl";
/* D_801D8B38 */
u8                 g_MenuEquipRowIcons[MENU_EQUIP_SLOT_ICON_BYTES] = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};
/* D_801D8B40 */
u8                 g_MenuLabelEquip[MENU_MEDIUM_LABEL_SIZE]        = "EQUIP";
/* D_801D8B48 */
u8                 g_MenuLabelExp[MENU_SHORT_LABEL_SIZE]           = "EXP";
/* D_801D8B4C */
u8                 g_MenuLabelNext[MENU_MEDIUM_LABEL_SIZE]         = "NEXT";
/* D_801D8B54 */
MenuPortraitSprite g_MenuPortraitAtlas[MENU_PORTRAIT_ATLAS_COUNT]  = {
    {120, 0,  176, 2},
    {40,  48, 240, 2},
    {80,  0,  32,  2},
    {160, 0,  192, 2},
    {200, 0,  208, 2},
    {40,  0,  0,   2},
    {80,  48, 208, 1},
    {0,   0,  16,  2},
    {120, 48, 224, 1},
    {120, 0,  176, 2},
    {0,   48, 224, 2},
    {160, 48, 240, 1},
};
/* D_801D8B84 */
u8      g_MenuStatLabels[MENU_STAT_LABELS_BYTES]           = "Pwr" T_END3 "Def" T_END3 "Int" T_END3 "Agl";
/* D_801D8B9C */
Offset2 g_MenuFormationArrow[FORMATION_ARROW_VERTEX_COUNT] = {
    {0,  -12},
    {-4, 12 },
    {4,  12 }
};

/* D_801D8BB4 */
u8 g_MenuCaptionIcon[MENU_SHORT_LABEL_SIZE] = {0x60, 0x00, 0x00, 0x00};

/* D_801D8BB8 */
u8 g_MenuClockColon[MENU_SHORT_LABEL_SIZE] = ">" T_END;

static u8 s_CommandUse[MENU_SHORT_LABEL_SIZE]        = "Use" T_END;
static u8 s_CommandSort[MENU_MEDIUM_LABEL_SIZE]      = "Sort" T_END;
static u8 s_CommandDrop[MENU_MEDIUM_LABEL_SIZE]      = "Drop" T_END;
static u8 s_CommandEquip[MENU_MEDIUM_LABEL_SIZE]     = "Eqip" T_END;
static u8 s_CommandOption[MENU_MEDIUM_LABEL_SIZE]    = "Opti" T_END;
static u8 s_CommandAbility[MENU_MEDIUM_LABEL_SIZE]   = "Abil" T_END;
static u8 s_CommandBuy[MENU_SHORT_LABEL_SIZE]        = "Buy" T_END;
static u8 s_CommandSell[MENU_MEDIUM_LABEL_SIZE]      = "Sell" T_END;
static u8 s_CommandChange[MENU_MEDIUM_LABEL_SIZE]    = "Chng" T_END;
static u8 s_CommandRead[MENU_MEDIUM_LABEL_SIZE]      = "Read" T_END;
static u8 s_CommandVital[MENU_MEDIUM_LABEL_SIZE]     = "Vtal" T_END;
static u8 s_CommandQuit[MENU_MEDIUM_LABEL_SIZE]      = "Quit" T_END;
static u8 s_CommandFormation[MENU_MEDIUM_LABEL_SIZE] = "Form" T_END;
static u8 s_CommandButton[MENU_MEDIUM_LABEL_SIZE]    = "Bttn" T_END;
static u8 s_CommandInit[MENU_MEDIUM_LABEL_SIZE]      = "Init" T_END;
static u8 s_CommandNote[MENU_MEDIUM_LABEL_SIZE]      = "Note" T_END;
static u8 s_CommandFast[MENU_MEDIUM_LABEL_SIZE]      = "Fast" T_END;
static u8 s_CommandPool[MENU_MEDIUM_LABEL_SIZE]      = "Pool" T_END;
static u8 s_CommandAlly[MENU_MEDIUM_LABEL_SIZE]      = "Ally" T_END;
static u8 s_CommandGene[MENU_MEDIUM_LABEL_SIZE]      = "Gene" T_END;
static u8 s_CommandType[MENU_MEDIUM_LABEL_SIZE]      = "Knd" T_END;
static u8 s_CommandLook[MENU_MEDIUM_LABEL_SIZE]      = "Look" T_END;
static u8 s_CommandEnd[MENU_SHORT_LABEL_SIZE]        = "End" T_END;

/* D_801D8C68 */
u8* g_MenuCommandLabels[MENU_COMMAND_LABEL_COUNT] = {
    s_CommandUse,       s_CommandSort,   s_CommandDrop,   s_CommandEquip, s_CommandOption, s_CommandAbility,
    s_CommandBuy,       s_CommandSell,   s_CommandChange, s_CommandRead,  s_CommandVital,  s_CommandQuit,
    s_CommandFormation, s_CommandButton, s_CommandInit,   s_CommandNote,  s_CommandFast,   s_CommandPool,
    s_CommandAlly,      s_CommandGene,   s_CommandType,   s_CommandLook,  s_CommandEnd,
};

/* D_801D8CC4 */
u8 g_MenuCommandRows[MENU_COMMAND_ROW_COUNT][MENU_COMMAND_ROW_BYTES] ALIGNED(4) = {
    {0x04, 0x00, 0x01, 0x02, 0x0A},
    {0x04, 0x03, 0x04, 0x10, 0x11},
    {0x04, 0x05, 0x01, 0x0F, 0x13},
    {0x02, 0x06, 0x07, 0x00, 0x00},
    {0x02, 0x15, 0x08, 0x00, 0x00},
    {0x03, 0x09, 0x01, 0x02, 0x00},
    {0x02, 0x0B, 0x0E, 0x00, 0x00},
    {0x02, 0x0C, 0x12, 0x00, 0x00},
    {0x02, 0x14, 0x16, 0x00, 0x00}
};
/* D_801D8CF4 */
u8     g_MenuEquipCompareLabels[MENU_STAT_LABELS_BYTES] ALIGNED(4)   = {0x50, 0x77, 0x72, 0x00, 0x00, 0x00, 0x44, 0x65,
                                                                        0x66, 0x00, 0x00, 0x00, 0x49, 0x6E, 0x74, 0x00,
                                                                        0x00, 0x00, 0x41, 0x67, 0x6C, 0x00, 0x00, 0x00};
/* D_801D8D0C */
u8     g_MenuEquipSlotIcons[MENU_EQUIP_SLOT_ICON_BYTES] ALIGNED(4)   = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};
/* D_801D8D14 */
u8     g_MenuEquipStatLabels[MENU_EQUIP_STAT_LABELS_SIZE] ALIGNED(4) = {0x50, 0x77, 0x72, 0x00, 0x00, 0x00, 0x44,
                                                                        0x65, 0x66, 0x00, 0x00, 0x00, 0x41, 0x67,
                                                                        0x6C, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801D8D28 */
UvRect g_MenuClutStripCells[MENU_CLUT_STRIP_CELL_COUNT] ALIGNED(4)   = {
    {0,   0,   32, 16},
    {0,   16,  32, 16},
    {0,   32,  32, 16},
    {0,   48,  32, 16},
    {0,   64,  32, 32},
    {0,   96,  32, 32},
    {32,  0,   32, 16},
    {32,  16,  32, 16},
    {32,  32,  32, 16},
    {32,  48,  32, 16},
    {32,  64,  32, 32},
    {32,  96,  32, 16},
    {32,  112, 32, 16},
    {64,  0,   32, 16},
    {64,  16,  32, 16},
    {64,  32,  32, 16},
    {64,  48,  32, 16},
    {64,  64,  32, 32},
    {64,  96,  32, 32},
    {96,  0,   32, 32},
    {96,  32,  32, 32},
    {96,  64,  32, 32},
    {96,  96,  32, 16},
    {96,  112, 32, 16},
    {128, 0,   32, 16},
    {128, 16,  32, 16},
    {128, 32,  32, 32},
    {128, 64,  32, 32},
    {128, 96,  32, 32},
    {160, 0,   32, 32},
    {160, 32,  32, 32},
    {160, 64,  32, 32},
    {160, 96,  32, 16},
    {160, 112, 32, 16},
    {192, 0,   32, 32},
    {192, 32,  32, 32},
    {192, 64,  32, 32},
    {192, 96,  32, 32},
    {224, 0,   32, 32},
    {224, 32,  32, 32},
    {224, 64,  32, 32},
    {224, 96,  32, 16},
    {224, 112, 32, 16}
};
/* D_801D8DD4 */
u8 g_MenuClutStripEntries[MENU_CLUT_STRIP_ENTRY_COUNT] ALIGNED(4) = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01, 0x0B, 0x03, 0x04, 0x05, 0x0A, 0x05, 0x0C,
    0x07, 0x08, 0x09, 0x0D, 0x0E, 0x0D, 0x0E, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x0F, 0x10, 0x0E, 0x11, 0x12, 0x13,
    0x14, 0x15, 0x16, 0x17, 0x19, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x20, 0x21, 0x1A, 0x1B, 0x1F, 0x1A, 0x1B,
    0x1C, 0x1E, 0x20, 0x29, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x2A};
/* D_801D8E20 */
u8 g_MenuClutStripPalettes[MENU_CLUT_STRIP_PALETTE_COUNT] ALIGNED(4) = {0x00, 0x16, 0x2A, 0x3C};

static u8 s_InventoryTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM" T_END;
static u8 s_InventoryTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON" T_END;
static u8 s_InventoryTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR" T_END;
static u8 s_InventoryTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION" T_END;
static u8 s_InventoryTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL" T_END;

/* D_801D8E4C */
u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT] = {s_InventoryTitleItem, s_InventoryTitleWeapon, s_InventoryTitleArmor,
                                                  s_InventoryTitleOption, s_InventoryTitleVital};

static u8 s_AbilityTitleHeal[MENU_MEDIUM_LABEL_SIZE]   = "HEAL" T_END;
static u8 s_AbilityTitleAssist[MENU_MEDIUM_LABEL_SIZE] = "ASSIST" T_END;
static u8 s_AbilityTitleAttack[MENU_MEDIUM_LABEL_SIZE] = "ATTACK" T_END;
static u8 s_AbilityTitleSkill[MENU_MEDIUM_LABEL_SIZE]  = "SKILL" T_END;

/* D_801D8E80 */
u8* g_MenuAbilityListNames[MENU_ABILITY_LIST_COUNT] = {s_AbilityTitleHeal, s_AbilityTitleAssist, s_AbilityTitleAttack,
                                                       s_AbilityTitleSkill};

static u8 s_EquipTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM" T_END;
static u8 s_EquipTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON" T_END;
static u8 s_EquipTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR" T_END;
static u8 s_EquipTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION" T_END;
static u8 s_EquipTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL" T_END;

/* D_801D8EB8 */
u8* g_MenuEquipTitles[ITEM_CATEGORY_COUNT] = {s_EquipTitleItem, s_EquipTitleWeapon, s_EquipTitleArmor,
                                              s_EquipTitleOption, s_EquipTitleVital};

/* D_801D8ECC */
u16       g_BateEquipPreviewStats[EQUIP_PREVIEW_STAT_COUNT] = {0};
/* D_801D8ED4 */
BateState g_BateEquipState                                  = {0};
/* D_801D8EE8 */
s32       g_BateTrainingGains[BATE_TRAINING_STAT_COUNT]     = {0};
/* D_801D8F00 */
s32       g_BateTrainingShown[BATE_TRAINING_STAT_COUNT]     = {0};

/* D_801D8F18 */
Offset2 g_MenuFormationArrowTurned[FORMATION_ARROW_VERTEX_COUNT] ALIGNED(4) = {
    {0, 0},
    {0, 0},
    {0, 0}
};
/* D_801D8F30 */
Offset2 g_MenuFormationSpots[PARTY_SLOT_COUNT] ALIGNED(4) = {
    {0, 0},
    {0, 0},
    {0, 0}
};
/* D_801D8F48 */
u8 g_MenuEquipChoiceIds[INV_SLOTS_PER_CATEGORY] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801D8FC8 */
u8 g_MenuEquipChoiceCounts[INV_SLOTS_PER_CATEGORY] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
