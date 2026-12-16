#include "shop_00.h"

static char s_SaveCardDigit0[SAVE_CARD_DIGIT_BYTES] = "\x82\x4F";

static char s_SaveCardDigit1[SAVE_CARD_DIGIT_BYTES] = "\x82\x50";

static char s_SaveCardDigit2[SAVE_CARD_DIGIT_BYTES] = "\x82\x51";

static char s_SaveCardDigit3[SAVE_CARD_DIGIT_BYTES] = "\x82\x52";

static char s_SaveCardDigit4[SAVE_CARD_DIGIT_BYTES] = "\x82\x53";

static char s_SaveCardDigit5[SAVE_CARD_DIGIT_BYTES] = "\x82\x54";

static char s_SaveCardDigit6[SAVE_CARD_DIGIT_BYTES] = "\x82\x55";

static char s_SaveCardDigit7[SAVE_CARD_DIGIT_BYTES] = "\x82\x56";

static char s_SaveCardDigit8[SAVE_CARD_DIGIT_BYTES] = "\x82\x57";

static char s_SaveCardDigit9[SAVE_CARD_DIGIT_BYTES] = "\x82\x58";

/* D_801E5434 */
const char* g_SaveCardFullWidthDigits[SAVE_CARD_DIGIT_COUNT] = {
    s_SaveCardDigit0, s_SaveCardDigit1, s_SaveCardDigit2, s_SaveCardDigit3, s_SaveCardDigit4,
    s_SaveCardDigit5, s_SaveCardDigit6, s_SaveCardDigit7, s_SaveCardDigit8, s_SaveCardDigit9,
};

/* D_801E545C */
PORT(const)
Callback g_InoculationSubStepHandlers[INOCULATION_STEP_COUNT] = {
    Menu_InoculationSlideIn,  Menu_InoculationChooseMember, Menu_InoculationChooseType,  Menu_InoculationConfirm,
    Menu_InoculationSlideOut, Menu_InoculationDoneMessage,  Menu_InoculationQuitMessage, Menu_InoculationRefuseMessage,
};

/* D_801E547C */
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

/* D_801E550C */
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

/* D_801E5538 */
SpriteRunPart g_MenuStatFrameMiddle[MENU_STAT_FRAME_MID_PART_COUNT] = {
    {2, 0, 13            },
    {2, 5, 14            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E5544 */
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

/* D_801E555C */
SpriteRunPart g_MenuCaptionLeft[MENU_CAPTION_SIDE_PART_COUNT] = {
    {0, 0, 40            },
    {0, 1, 43            },
    {0, 2, 45            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E5568 */
SpriteRunPart g_MenuCaptionMiddle[MENU_CAPTION_MID_PART_COUNT] = {
    {1, 0, 41            },
    {1, 2, 46            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E5574 */
SpriteRunPart g_MenuCaptionRight[MENU_CAPTION_SIDE_PART_COUNT] = {
    {12, 0, 42            },
    {12, 1, 44            },
    {12, 2, 47            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5580 */
SpriteRunPart g_MenuClockCaption[MENU_CLOCK_CAPTION_PART_COUNT] = {
    {0, 0, 48            },
    {0, 2, 45            },
    {1, 2, 46            },
    {2, 2, 46            },
    {3, 2, 46            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E5594 */
SpriteRunPart g_MenuFormationFrameLeft[MENU_FORMATION_FRAME_LEFT_PARTS] = {
    {0, 0, 28            },
    {0, 1, 29            },
    {0, 2, 29            },
    {0, 3, 29            },
    {0, 4, 36            },
    {1, 0, 9             },
    {1, 1, 10            },
    {1, 2, 10            },
    {1, 3, 10            },
    {1, 4, 37            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E55B8 */
SpriteRunPart g_MenuFormationFrameMiddle[MENU_FORMATION_FRAME_MID_PARTS] = {
    {2, 0, 13            },
    {2, 4, 38            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E55C4 */
SpriteRunPart g_MenuFormationFrameRight[MENU_FORMATION_FRAME_RIGHT_PARTS] = {
    {8, 0, 18            },
    {8, 1, 16            },
    {8, 2, 16            },
    {8, 3, 16            },
    {8, 4, 39            },
    {9, 0, 49            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E55DC */
SpriteRunPart g_MenuCommandFrame[MENU_COMMAND_FRAME_PART_COUNT] = {
    {0, 0, 50            },
    {0, 2, 51            },
    {1, 2, 52            },
    {2, 2, 52            },
    {3, 2, 52            },
    {4, 2, 52            },
    {5, 2, 53            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E55F4 */
SpriteRunPart g_MenuCommandFrameSelected[MENU_COMMAND_FRAME_PART_COUNT] = {
    {0, 0, 54            },
    {0, 2, 55            },
    {1, 2, 56            },
    {2, 2, 56            },
    {3, 2, 56            },
    {4, 2, 56            },
    {5, 2, 57            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E560C */
SpriteRunPart g_MenuEquipCompareSprites[MENU_EQUIP_COMPARE_SPRITE_COUNT] = {
    {0,  0, 11            },
    {1,  0, 12            },
    {4,  0, 1             },
    {5,  0, 1             },
    {6,  0, 1             },
    {7,  0, 1             },
    {8,  0, 1             },
    {9,  0, 1             },
    {10, 0, 1             },
    {11, 0, 1             },
    {12, 0, 9             },
    {14, 0, 10            },
    {15, 0, 3             },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5638 */
SpriteRunPart g_MenuListTab2OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {0, 0, 11            },
    {1, 0, 20            },
    {2, 0, 12            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E5644 */
SpriteRunPart g_MenuInventoryTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 21            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5650 */
SpriteRunPart g_MenuListTab2OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {0, 0, 11            },
    {1, 0, 45            },
    {2, 0, 12            },
    {0, 0, SPRITE_RUN_END},
};

/* D_801E565C */
SpriteRunPart g_MenuInventoryTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 46            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5668 */
SpriteRunPart g_MenuListTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 31            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5674 */
SpriteRunPart g_MenuListTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 47            },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E5680 */
SpriteRunPart g_MenuExperienceSprites[MENU_EXPERIENCE_SPRITE_COUNT] = {
    {0,  0, 11            },
    {1,  0, 12            },
    {4,  0, 1             },
    {5,  0, 1             },
    {6,  0, 1             },
    {7,  0, 1             },
    {8,  0, 1             },
    {9,  0, 1             },
    {10, 0, 9             },
    {12, 0, 10            },
    {13, 0, 3             },
    {0,  3, 4             },
    {0,  4, 4             },
    {13, 3, 8             },
    {13, 4, 8             },
    {0,  5, 5             },
    {1,  5, 6             },
    {2,  5, 6             },
    {3,  5, 6             },
    {4,  5, 6             },
    {5,  5, 6             },
    {6,  5, 6             },
    {7,  5, 6             },
    {8,  5, 6             },
    {9,  5, 6             },
    {10, 5, 6             },
    {11, 5, 6             },
    {12, 5, 6             },
    {13, 5, 7             },
    {0,  0, SPRITE_RUN_END},
};

/* D_801E56DC */
SpriteRunPart g_MenuEquipStatSprites[MENU_EQUIP_STAT_SPRITE_COUNT] = {
    {0,  0, 23            },
    {1,  0, 24            },
    {2,  0, 24            },
    {3,  0, 24            },
    {4,  0, 24            },
    {5,  0, 25            },
    {6,  0, 26            },
    {7,  0, 26            },
    {8,  0, 27            },
    {9,  0, 9             },
    {9,  1, 10            },
    {9,  2, 10            },
    {9,  3, 10            },
    {9,  4, 10            },
    {9,  5, 11            },
    {9,  6, 12            },
    {10, 0, 13            },
    {10, 5, 14            },
    {11, 0, 13            },
    {11, 5, 14            },
    {12, 0, 13            },
    {12, 5, 14            },
    {13, 0, 18            },
    {13, 1, 16            },
    {13, 2, 16            },
    {13, 3, 16            },
    {13, 4, 16            },
    {13, 5, 19            },
    {14, 0, 49            },
    {0,  0, SPRITE_RUN_END},
};

/* clang-format off */
/* D_801E5738 */
SpriteRunPart g_SaveSlotFrameSprites[SAVE_SLOT_FRAME_SPRITE_COUNT] = {
    {0, 0, 0}, {3, 0, 1}, {4, 0, 1}, {5, 0, 1},
    {6, 0, 1}, {7, 0, 1}, {8, 0, 1}, {9, 0, 1},
    {0, 2, 20}, {6, 2, 21}, {7, 2, 21}, {8, 2, 21},
    {9, 2, 21}, {10, 0, 8}, {11, 0, 9}, {12, 0, 13},
    {13, 0, 13}, {14, 0, 13}, {15, 0, 15}, {11, 1, 10},
    {15, 1, 16}, {11, 2, 10}, {15, 2, 16}, {11, 3, 10},
    {15, 3, 16}, {11, 4, 10}, {15, 4, 16}, {11, 5, 11},
    {11, 6, 12}, {12, 5, 14}, {13, 5, 14}, {14, 5, 14},
    {15, 5, 17}, {16, 0, 9}, {17, 0, 13}, {18, 0, 13},
    {19, 0, 13}, {20, 0, 15}, {16, 1, 10}, {20, 1, 16},
    {16, 2, 10}, {20, 2, 16}, {16, 3, 10}, {20, 3, 16},
    {16, 4, 10}, {20, 4, 16}, {16, 5, 11}, {16, 6, 12},
    {17, 5, 14}, {18, 5, 14}, {19, 5, 14}, {20, 5, 17},
    {21, 0, 9}, {22, 0, 13}, {23, 0, 13}, {24, 0, 13},
    {25, 0, 18}, {21, 1, 10}, {25, 1, 16}, {21, 2, 10},
    {25, 2, 16}, {21, 3, 10}, {25, 3, 16}, {21, 4, 10},
    {25, 4, 16}, {21, 5, 11}, {21, 6, 12}, {22, 5, 14},
    {23, 5, 14}, {24, 5, 14}, {25, 5, 19}, {25, 5, 19},
    {0, 0, SPRITE_RUN_END},
};
