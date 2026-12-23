#include "shisu_00.h"

/* D_801D9688 */
u32 g_ShisuScales[SHISU_SCALE_COUNT] ALIGNED(4) = {
    0x00000000, 0x00000266, 0x00000333, 0x00000400, 0x00000599, 0x00000666, 0x00000733,
    0x00000800, 0x00000999, 0x00000B33, 0x00000CCC, 0x00000E66, 0x00001000, 0x00001199,
    0x00001333, 0x000014CC, 0x00001666, 0x00001800, 0x00001999, 0x00001B33, 0x00001CCC};

/* D_801D96DC */
PORT(const)
Callback g_ShisuStepHandlers[SHISU_STEP_COUNT] = {Shisu_Begin, Menu_UpdateShisuStep1, Menu_UpdateShisuStep2,
                                                  Menu_UpdateShisuStep3, Shisu_End};
/* D_801D96F0 */
PORT(const) Callback g_ShisuStep1SubStepHandlers[SHISU_STEP1_COUNT] = {Shisu_FadeInStart, Shisu_FadeInWait};
/* D_801D96F8 */
PORT(const) Callback g_ShisuStep3SubStepHandlers[SHISU_STEP3_COUNT] = {Shisu_FadeOutStart, Shisu_FadeOutWait};
/* D_801D9700 */
PORT(const)
Callback g_ShisuStep2SubStepHandlers[SHISU_STEP2_COUNT] = {Shisu_RunCommandMenu, Shisu_RunIngredientMenu,
                                                           Menu_RunShisuStep2Sub2};
/* D_801D970C */
PORT(const)
Callback g_ShisuStep2Sub2StepHandlers[SHISU_STEP2_SUB2_COUNT] = {
    Menu_SetState, Shisu_WaitModelsReady, Shisu_StartColorFade, Shisu_FadeColorsUp, Shisu_StepColorFade};
/* D_801D9720 */
PORT(const)
Callback g_ShisuBaseModeHandlers[SHISU_BASE_MODE_COUNT] = {Menu_DoNothing, Shisu_TurnBaseRight, Shisu_TurnBaseStep,
                                                           Shisu_DropBase, Shisu_BaseHold};
/* D_801D9734 */
PORT(const)
Callback g_ShisuToppingModeHandlers[SHISU_TOPPING_MODE_COUNT] = {Shisu_ToppingIdle,     Shisu_TurnToppingLeft,
                                                                 Shisu_TurnToppingStep, Shisu_ToppingFall,
                                                                 Shisu_ToppingHold,     Shisu_TurnToppingRight};
/* D_801D974C */
PORT(const)
Callback g_ShisuTaskStepHandlers[SHISU_TASK_COUNT] = {UI_CursorDrawPanel, Menu_UpdateShisuTask1,
                                                      Shisu_UpdateCommandPanel, Menu_UpdateShisuTask3};
/* D_801D975C */
PORT(const)
Callback g_ShisuTask1StepHandlers[SHISU_TASK1_STATE_COUNT] = {Shisu_TaskPanelIdle, Shisu_Task1PanelSlideOut,
                                                              Shisu_Task1PanelSlideIn};
/* D_801D9768 */
PORT(const)
Callback g_ShisuTask2StepHandlers[SHISU_TASK2_STATE_COUNT] = {Shisu_TaskPanelIdle, Shisu_Task2PanelSlideOut,
                                                              Menu_AdvancePanelY};

/* D_801D9774 */
PORT(const)
Callback g_ShisuTask3StepHandlers[SHISU_TASK3_STATE_COUNT] = {Shisu_TaskPanelIdle, Shisu_Task3PanelSlideOut,
                                                              Shisu_Task3PanelSetPosX};

/* D_801D9780 */
SpriteRunPart g_ShisuLine1Run[MENU_LINE_RUN_PART_COUNT] ALIGNED(4) = {
    {0, 0, 0x0B},
    {1, 0, 0x14},
    {2, 0, 0x0C},
    {0, 0, 0xFF}
};
/* D_801D978C */
SpriteRunPart g_ShisuLine2Run[MENU_LINE_RUN_PART_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x1F},
    {0,  0, 0xFF}
};
/* D_801D9798 */
u8            g_ShisuIngredientItemIds[SHISU_INGREDIENT_COUNT]                        = {0x4D, 0x23, 0x24, 0x56};
/* D_801D979C */
u8            g_ShisuMenuTitle[SHISU_MENU_TITLE_SIZE]                                 = "SHISU\0f";
/* D_801D97A4 */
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
/* D_801D9834 */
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
/* D_801D9860 */
SpriteRunPart g_MenuStatFrameMiddle[MENU_STAT_FRAME_MID_PART_COUNT] ALIGNED(4) = {
    {2, 0, 0x0D},
    {2, 5, 0x0E},
    {0, 0, 0xFF}
};
/* D_801D986C */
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
/* D_801D9884 */
SpriteRunPart g_MenuCaptionLeft[MENU_CAPTION_SIDE_PART_COUNT] ALIGNED(4) = {
    {0, 0, 0x28},
    {0, 1, 0x2B},
    {0, 2, 0x2D},
    {0, 0, 0xFF}
};
/* D_801D9890 */
SpriteRunPart g_MenuCaptionMiddle[MENU_CAPTION_MID_PART_COUNT] ALIGNED(4) = {
    {1, 0, 0x29},
    {1, 2, 0x2E},
    {0, 0, 0xFF}
};
/* D_801D989C */
SpriteRunPart g_MenuCaptionRight[MENU_CAPTION_SIDE_PART_COUNT] ALIGNED(4) = {
    {12, 0, 0x2A},
    {12, 1, 0x2C},
    {12, 2, 0x2F},
    {0,  0, 0xFF}
};
/* D_801D98A8 */
SpriteRunPart g_MenuClockCaption[MENU_CLOCK_CAPTION_PART_COUNT] ALIGNED(4) = {
    {0, 0, 0x30},
    {0, 2, 0x2D},
    {1, 2, 0x2E},
    {2, 2, 0x2E},
    {3, 2, 0x2E},
    {0, 0, 0xFF}
};
/* D_801D98BC */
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
/* D_801D98E0 */
SpriteRunPart g_MenuFormationFrameMiddle[MENU_FORMATION_FRAME_MID_PARTS] ALIGNED(4) = {
    {2, 0, 0x0D},
    {2, 4, 0x26},
    {0, 0, 0xFF}
};
/* D_801D98EC */
SpriteRunPart g_MenuFormationFrameRight[MENU_FORMATION_FRAME_RIGHT_PARTS] ALIGNED(4) = {
    {8, 0, 0x12},
    {8, 1, 0x10},
    {8, 2, 0x10},
    {8, 3, 0x10},
    {8, 4, 0x27},
    {9, 0, 0x31},
    {0, 0, 0xFF}
};
/* D_801D9904 */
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
/* D_801D991C */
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
/* D_801D9934 */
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
/* D_801D9960 */
SpriteRunPart g_MenuListTab2OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {0, 0, 0x0B},
    {1, 0, 0x14},
    {2, 0, 0x0C},
    {0, 0, 0xFF}
};
/* D_801D996C */
SpriteRunPart g_MenuInventoryTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x15},
    {0,  0, 0xFF}
};
/* D_801D9978 */
SpriteRunPart g_MenuListTab2OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {0, 0, 0x0B},
    {1, 0, 0x2D},
    {2, 0, 0x0C},
    {0, 0, 0xFF}
};
/* D_801D9984 */
SpriteRunPart g_MenuInventoryTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x2E},
    {0,  0, 0xFF}
};
/* D_801D9990 */
SpriteRunPart g_MenuListTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x1F},
    {0,  0, 0xFF}
};
/* D_801D999C */
SpriteRunPart g_MenuListTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] ALIGNED(4) = {
    {15, 0, 0x09},
    {17, 0, 0x0A},
    {18, 0, 0x2F},
    {0,  0, 0xFF}
};
/* D_801D99A8 */
SpriteRunPart g_MenuExperienceSprites[MENU_EXPERIENCE_SPRITE_COUNT] ALIGNED(4) = {
    {0,  0, 0x0B},
    {1,  0, 0x0C},
    {4,  0, 0x01},
    {5,  0, 0x01},
    {6,  0, 0x01},
    {7,  0, 0x01},
    {8,  0, 0x01},
    {9,  0, 0x01},
    {10, 0, 0x09},
    {12, 0, 0x0A},
    {13, 0, 0x03},
    {0,  3, 0x04},
    {0,  4, 0x04},
    {13, 3, 0x08},
    {13, 4, 0x08},
    {0,  5, 0x05},
    {1,  5, 0x06},
    {2,  5, 0x06},
    {3,  5, 0x06},
    {4,  5, 0x06},
    {5,  5, 0x06},
    {6,  5, 0x06},
    {7,  5, 0x06},
    {8,  5, 0x06},
    {9,  5, 0x06},
    {10, 5, 0x06},
    {11, 5, 0x06},
    {12, 5, 0x06},
    {13, 5, 0x07},
    {0,  0, 0xFF}
};
/* D_801D9A04 */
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
/* D_801D9A60 */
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
/* D_801D9B3C */
u8                 g_MenuLabelPoison[MENU_MEDIUM_LABEL_SIZE]       = "Pois" T_END;
/* D_801D9B44 */
u8                 g_MenuLabelConfusion[MENU_MEDIUM_LABEL_SIZE]    = "Conf" T_END;
/* D_801D9B4C */
u8                 g_MenuLabelPower[MENU_SHORT_LABEL_SIZE]         = "Pwr";
/* D_801D9B50 */
u8                 g_MenuLabelDefense[MENU_SHORT_LABEL_SIZE]       = "Def";
/* D_801D9B54 */
u8                 g_MenuLabelIntelligence[MENU_SHORT_LABEL_SIZE]  = "Int";
/* D_801D9B58 */
u8                 g_MenuLabelAgility[MENU_SHORT_LABEL_SIZE]       = "Agl";
/* D_801D9B5C */
u8                 g_MenuEquipRowIcons[MENU_EQUIP_SLOT_ICON_BYTES] = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};
/* D_801D9B64 */
u8                 g_MenuLabelEquip[MENU_MEDIUM_LABEL_SIZE]        = "EQUIP";
/* D_801D9B6C */
u8                 g_MenuLabelExp[MENU_SHORT_LABEL_SIZE]           = "EXP";
/* D_801D9B70 */
u8                 g_MenuLabelNext[MENU_MEDIUM_LABEL_SIZE]         = "NEXT";
/* D_801D9B78 */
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
/* D_801D9BA8 */
u8      g_MenuStatLabels[MENU_STAT_LABELS_BYTES]           = "Pwr" T_END3 "Def" T_END3 "Int" T_END3 "Agl";
/* D_801D9BC0 */
Offset2 g_MenuFormationArrow[FORMATION_ARROW_VERTEX_COUNT] = {
    {0,  -12},
    {-4, 12 },
    {4,  12 }
};
/* D_801D9BD8 */
u8 g_MenuCaptionIcon[MENU_SHORT_LABEL_SIZE] ALIGNED(4) = {0x60, 0x00, 0x00, 0x00};

/* D_801D9BDC */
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

/* D_801D9C8C */
u8* g_MenuCommandLabels[MENU_COMMAND_LABEL_COUNT] = {
    s_CommandUse,       s_CommandSort,   s_CommandDrop,   s_CommandEquip, s_CommandOption, s_CommandAbility,
    s_CommandBuy,       s_CommandSell,   s_CommandChange, s_CommandRead,  s_CommandVital,  s_CommandQuit,
    s_CommandFormation, s_CommandButton, s_CommandInit,   s_CommandNote,  s_CommandFast,   s_CommandPool,
    s_CommandAlly,      s_CommandGene,   s_CommandType,   s_CommandLook,  s_CommandEnd,
};

/* D_801D9CE8 */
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
/* D_801D9D18 */
u8     g_MenuEquipCompareLabels[MENU_STAT_LABELS_BYTES] ALIGNED(4)   = {0x50, 0x77, 0x72, 0x00, 0x00, 0x00, 0x44, 0x65,
                                                                        0x66, 0x00, 0x00, 0x00, 0x49, 0x6E, 0x74, 0x00,
                                                                        0x00, 0x00, 0x41, 0x67, 0x6C, 0x00, 0x00, 0x00};
/* D_801D9D30 */
u8     g_MenuEquipSlotIcons[MENU_EQUIP_SLOT_ICON_BYTES] ALIGNED(4)   = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};
/* D_801D9D38 */
u8     g_MenuEquipStatLabels[MENU_EQUIP_STAT_LABELS_SIZE] ALIGNED(4) = {0x50, 0x77, 0x72, 0x00, 0x00, 0x00, 0x44,
                                                                        0x65, 0x66, 0x00, 0x00, 0x00, 0x41, 0x67,
                                                                        0x6C, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801D9D4C */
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
/* D_801D9DF8 */
u8 g_MenuClutStripEntries[MENU_CLUT_STRIP_ENTRY_COUNT] ALIGNED(4) = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01, 0x0B, 0x03, 0x04, 0x05, 0x0A, 0x05, 0x0C,
    0x07, 0x08, 0x09, 0x0D, 0x0E, 0x0D, 0x0E, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x0F, 0x10, 0x0E, 0x11, 0x12, 0x13,
    0x14, 0x15, 0x16, 0x17, 0x19, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x20, 0x21, 0x1A, 0x1B, 0x1F, 0x1A, 0x1B,
    0x1C, 0x1E, 0x20, 0x29, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x2A};
/* D_801D9E44 */
u8 g_MenuClutStripPalettes[MENU_CLUT_STRIP_PALETTE_COUNT] ALIGNED(4) = {0x00, 0x16, 0x2A, 0x3C};

static u8 s_InventoryTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM" T_END;
static u8 s_InventoryTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON" T_END;
static u8 s_InventoryTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR" T_END;
static u8 s_InventoryTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION" T_END;
static u8 s_InventoryTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL" T_END;

/* D_801D9E70 */
u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT] = {s_InventoryTitleItem, s_InventoryTitleWeapon, s_InventoryTitleArmor,
                                                  s_InventoryTitleOption, s_InventoryTitleVital};

static u8 s_AbilityTitleHeal[MENU_MEDIUM_LABEL_SIZE]   = "HEAL" T_END;
static u8 s_AbilityTitleAssist[MENU_MEDIUM_LABEL_SIZE] = "ASSIST" T_END;
static u8 s_AbilityTitleAttack[MENU_MEDIUM_LABEL_SIZE] = "ATTACK" T_END;
static u8 s_AbilityTitleSkill[MENU_MEDIUM_LABEL_SIZE]  = "SKILL" T_END;

/* D_801D9EA4 */
u8* g_MenuAbilityListNames[MENU_ABILITY_LIST_COUNT] = {s_AbilityTitleHeal, s_AbilityTitleAssist, s_AbilityTitleAttack,
                                                       s_AbilityTitleSkill};

static u8 s_EquipTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM" T_END;
static u8 s_EquipTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON" T_END;
static u8 s_EquipTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR" T_END;
static u8 s_EquipTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION" T_END;
static u8 s_EquipTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL" T_END;

/* D_801D9EDC */
u8* g_MenuEquipTitles[ITEM_CATEGORY_COUNT] = {s_EquipTitleItem, s_EquipTitleWeapon, s_EquipTitleArmor,
                                              s_EquipTitleOption, s_EquipTitleVital};

/* D_801D9EF0 */
u8 g_ShisuSavedToppingRGB[PARTY_MEMBER_RGB_COUNT] = {0};
/* D_801D9EF4 */
u8 g_ShisuSavedBaseRGB[PARTY_MEMBER_RGB_COUNT]    = {0};

/* D_801D9EF8 */
Offset2 g_MenuFormationArrowTurned[FORMATION_ARROW_VERTEX_COUNT] ALIGNED(4) = {
    {0, 0},
    {0, 0},
    {0, 0}
};
/* D_801D9F10 */
Offset2 g_MenuFormationSpots[PARTY_SLOT_COUNT] ALIGNED(4) = {
    {0, 0},
    {0, 0},
    {0, 0}
};
/* D_801D9F28 */
u8 g_MenuEquipChoiceIds[INV_SLOTS_PER_CATEGORY] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801D9FA8 */
u8 g_MenuEquipChoiceCounts[INV_SLOTS_PER_CATEGORY] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801DA028 */
ShisuIngredients g_ShisuIngredients ALIGNED(4) = {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    0, 0, 0, 0
};
/* D_801DA034 */
s32 g_ShisuToppingRatioScore   = 0;
/* D_801DA038 */
s32 g_ShisuSeasoningRatioScore = 0;
/* D_801DA03C */
s32 g_ShisuRoundScore          = 0;
/* D_801DA040 */
s32 g_ShisuBalanceScore        = 0;
/* D_801DA044 */
s32 g_ShisuDishScore           = 0;

/* D_801DA048 */
ActorBase                     g_ShisuBaseActor = {0};
/* D_801DA0C0 */
ActorBase g_ShisuToppingActor ALIGNED(8)       = {0};
