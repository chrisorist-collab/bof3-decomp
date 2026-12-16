/* The character, stat, equipment and portrait windows the menu overlays share. */
#include "shop_00.h"

/* Shared code, placed here for link order. */
#define MENU_LABEL_POISON    g_MenuLabelPoison
#define MENU_LABEL_CONFUSION g_MenuLabelConfusion
#include "overlays/menu/shared/Menu_DrawCharacterWindow.inc.c"

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawStatPanels.inc.c"

#include "overlays/menu/shared/Menu_DrawExperienceWindow.inc.c"

/* func_801D8C58 */
MATCH static void Menu_DrawExpWindow(s16 x, s16 y, u8 index, u8 flag){
    MENU_DRAW_EXPERIENCE_WINDOW(g_MenuLabelExp, g_MenuLabelNext, g_MenuExperienceSprites)}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCursorFrame.inc.c"

/* Shop-panel atlas records: u, v, clut x, clut y (4-byte stride). */
#include "shared/Menu_DrawPortrait.inc.c"

#include "overlays/menu/shared/Menu_DrawPortraitLine.inc.c"

s32 Char_GetExpForLevel(s32 character, s32 level);

/* func_801D98C0 */
/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawEquipmentRows.inc.c"

/* func_801D98C0 */

/* func_801DA120 */
MATCH void Menu_DrawPanelIcon(u16 icon_x, u16 icon_y, s32 icon_u, s32 icon_v, u16 icon_clut, u8 icon_shade) {
    UI_DrawPanelIcon(icon_x, icon_y, icon_u, icon_v, icon_clut, icon_shade);
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCommandWindows.inc.c"

#include "overlays/menu/shared/Char_GetExpForLevel.inc.c"

#include "overlays/menu/shared/Char_GetExpProgress.inc.c"

#include "shared/Menu_DrawHeaderBar.inc.c"

#include "overlays/menu/shared/Menu_DrawEquipCompare.inc.c"

/* D_801E5814 */
u8 g_MenuLabelPoison[MENU_MEDIUM_LABEL_SIZE] = "Pois" T_END;

/* D_801E581C */
u8 g_MenuLabelConfusion[MENU_MEDIUM_LABEL_SIZE] = "Conf" T_END;

/* D_801E5824 */
u8 g_MenuLabelPower[MENU_SHORT_LABEL_SIZE] = "Pwr" T_END;

/* D_801E5828 */
u8 g_MenuLabelDefense[MENU_SHORT_LABEL_SIZE] = "Def" T_END;

/* D_801E582C */
u8 g_MenuLabelIntelligence[MENU_SHORT_LABEL_SIZE] = "Int" T_END;

/* D_801E5830 */
u8 g_MenuLabelAgility[MENU_SHORT_LABEL_SIZE] = "Agl" T_END;

/* D_801E5834 */
u8 g_MenuEquipRowIcons[MENU_EQUIP_SLOT_ICON_BYTES] = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};

/* D_801E583C */
u8 g_MenuLabelEquip[MENU_MEDIUM_LABEL_SIZE] = "EQUIP" T_END;

/* D_801E5844 */
u8 g_MenuLabelExp[MENU_SHORT_LABEL_SIZE] = "EXP" T_END;

/* D_801E5848 */
u8 g_MenuLabelNext[MENU_MEDIUM_LABEL_SIZE] = "NEXT" T_END;

/* D_801E5850 */
u8 g_MenuPortraitAtlas[MENU_PORTRAIT_ATLAS_BYTES] = {
    0x78, 0x00, 0xB0, 0x02, 0x28, 0x30, 0xF0, 0x02, 0x50, 0x00, 0x20, 0x02, 0xA0, 0x00, 0xC0, 0x02,
    0xC8, 0x00, 0xD0, 0x02, 0x28, 0x00, 0x00, 0x02, 0x50, 0x30, 0xD0, 0x01, 0x00, 0x00, 0x10, 0x02,
    0x78, 0x30, 0xE0, 0x01, 0x78, 0x00, 0xB0, 0x02, 0x00, 0x30, 0xE0, 0x02, 0xA0, 0x30, 0xF0, 0x01,
};

/* D_801E5880 */
u8 g_MenuStatLabels[MENU_STAT_LABELS_BYTES] = "Pwr" T_END3 "Def" T_END3 "Int" T_END3 "Agl";

/* D_801E5898 */
Offset2 g_MenuFormationArrow[FORMATION_ARROW_VERTEX_COUNT] = {
    {0,  -12},
    {-4, 12 },
    {4,  12 },
};

/* D_801E58B0 */
u8 g_MenuCaptionIcon[MENU_SHORT_LABEL_SIZE] = "`" T_END;

/* D_801E58B4 */
u8 g_MenuClockColon[MENU_SHORT_LABEL_SIZE] = ">" T_END;

static u8 s_CommandUse[MENU_SHORT_LABEL_SIZE] = "Use" T_END;

static u8 s_CommandSort[MENU_MEDIUM_LABEL_SIZE] = "Sort" T_END;

static u8 s_CommandDrop[MENU_MEDIUM_LABEL_SIZE] = "Drop" T_END;

static u8 s_CommandEquip[MENU_MEDIUM_LABEL_SIZE] = "Eqip" T_END;

static u8 s_CommandOption[MENU_MEDIUM_LABEL_SIZE] = "Opti" T_END;

static u8 s_CommandAbility[MENU_MEDIUM_LABEL_SIZE] = "Abil" T_END;

static u8 s_CommandBuy[MENU_SHORT_LABEL_SIZE] = "Buy" T_END;

static u8 s_CommandSell[MENU_MEDIUM_LABEL_SIZE] = "Sell" T_END;

static u8 s_CommandChange[MENU_MEDIUM_LABEL_SIZE] = "Chng" T_END;

static u8 s_CommandRead[MENU_MEDIUM_LABEL_SIZE] = "Read" T_END;

static u8 s_CommandVital[MENU_MEDIUM_LABEL_SIZE] = "Vtal" T_END;

static u8 s_CommandQuit[MENU_MEDIUM_LABEL_SIZE] = "Quit" T_END;

static u8 s_CommandFormation[MENU_MEDIUM_LABEL_SIZE] = "Form" T_END;

static u8 s_CommandButton[MENU_MEDIUM_LABEL_SIZE] = "Bttn" T_END;

static u8 s_CommandInit[MENU_MEDIUM_LABEL_SIZE] = "Init" T_END;

static u8 s_CommandNote[MENU_MEDIUM_LABEL_SIZE] = "Note" T_END;

static u8 s_CommandFast[MENU_MEDIUM_LABEL_SIZE] = "Fast" T_END;

static u8 s_CommandPool[MENU_MEDIUM_LABEL_SIZE] = "Pool" T_END;

static u8 s_CommandAlly[MENU_MEDIUM_LABEL_SIZE] = "Ally" T_END;

static u8 s_CommandGene[MENU_MEDIUM_LABEL_SIZE] = "Gene" T_END;

static u8 s_CommandType[MENU_MEDIUM_LABEL_SIZE] = "Knd" T_END;

static u8 s_CommandLook[MENU_MEDIUM_LABEL_SIZE] = "Look" T_END;

static u8 s_CommandEnd[MENU_SHORT_LABEL_SIZE] = "End" T_END;

/* D_801E5964 */
u8* g_MenuCommandLabels[MENU_COMMAND_LABEL_COUNT] = {
    s_CommandUse,       s_CommandSort,   s_CommandDrop,   s_CommandEquip, s_CommandOption, s_CommandAbility,
    s_CommandBuy,       s_CommandSell,   s_CommandChange, s_CommandRead,  s_CommandVital,  s_CommandQuit,
    s_CommandFormation, s_CommandButton, s_CommandInit,   s_CommandNote,  s_CommandFast,   s_CommandPool,
    s_CommandAlly,      s_CommandGene,   s_CommandType,   s_CommandLook,  s_CommandEnd,
};

/* D_801E59C0 */
u8 g_MenuCommandRows[MENU_COMMAND_ROW_COUNT][MENU_COMMAND_ROW_BYTES] = {
    {0x04, 0x00, 0x01, 0x02, 0x0A},
    {0x04, 0x03, 0x04, 0x10, 0x11},
    {0x04, 0x05, 0x01, 0x0F, 0x13},
    {0x02, 0x06, 0x07, 0x00, 0x00},
    {0x02, 0x15, 0x08, 0x00, 0x00},
    {0x03, 0x09, 0x01, 0x02, 0x00},
    {0x02, 0x0B, 0x0E, 0x00, 0x00},
    {0x02, 0x0C, 0x12, 0x00, 0x00},
    {0x02, 0x14, 0x16, 0x00, 0x00},
};

/* D_801E59F0 */
u8 g_MenuEquipCompareLabels[MENU_STAT_LABELS_BYTES] = "Pwr" T_END3 "Def" T_END3 "Int" T_END3 "Agl";

/* D_801E5A08 */
u8 g_MenuEquipSlotIcons[MENU_EQUIP_SLOT_ICON_BYTES] = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};

/* D_801E5A10 */
u8 g_MenuEquipStatLabels[MENU_EQUIP_STAT_LABELS_SIZE] = "Pwr" T_END3 "Def" T_END3 "Agl";
