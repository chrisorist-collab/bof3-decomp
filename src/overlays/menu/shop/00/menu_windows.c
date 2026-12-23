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

/* clang-format off */
/* D_801E5A24 */
UvRect g_MenuClutStripCells[MENU_CLUT_STRIP_CELL_COUNT] = {
 {0x00, 0x00, 0x20, 0x10},
 {0x00, 0x10, 0x20, 0x10},
 {0x00, 0x20, 0x20, 0x10},
 {0x00, 0x30, 0x20, 0x10},
 {0x00, 0x40, 0x20, 0x20},
 {0x00, 0x60, 0x20, 0x20},
 {0x20, 0x00, 0x20, 0x10},
 {0x20, 0x10, 0x20, 0x10},
 {0x20, 0x20, 0x20, 0x10},
 {0x20, 0x30, 0x20, 0x10},
 {0x20, 0x40, 0x20, 0x20},
 {0x20, 0x60, 0x20, 0x10},
 {0x20, 0x70, 0x20, 0x10},
 {0x40, 0x00, 0x20, 0x10},
 {0x40, 0x10, 0x20, 0x10},
 {0x40, 0x20, 0x20, 0x10},
 {0x40, 0x30, 0x20, 0x10},
 {0x40, 0x40, 0x20, 0x20},
 {0x40, 0x60, 0x20, 0x20},
 {0x60, 0x00, 0x20, 0x20},
 {0x60, 0x20, 0x20, 0x20},
 {0x60, 0x40, 0x20, 0x20},
 {0x60, 0x60, 0x20, 0x10},
 {0x60, 0x70, 0x20, 0x10},
 {0x80, 0x00, 0x20, 0x10},
 {0x80, 0x10, 0x20, 0x10},
 {0x80, 0x20, 0x20, 0x20},
 {0x80, 0x40, 0x20, 0x20},
 {0x80, 0x60, 0x20, 0x20},
 {0xA0, 0x00, 0x20, 0x20},
 {0xA0, 0x20, 0x20, 0x20},
 {0xA0, 0x40, 0x20, 0x20},
 {0xA0, 0x60, 0x20, 0x10},
 {0xA0, 0x70, 0x20, 0x10},
 {0xC0, 0x00, 0x20, 0x20},
 {0xC0, 0x20, 0x20, 0x20},
 {0xC0, 0x40, 0x20, 0x20},
 {0xC0, 0x60, 0x20, 0x20},
 {0xE0, 0x00, 0x20, 0x20},
 {0xE0, 0x20, 0x20, 0x20},
 {0xE0, 0x40, 0x20, 0x20},
 {0xE0, 0x60, 0x20, 0x10},
 {0xE0, 0x70, 0x20, 0x10},
};

/* D_801E5AD0 */
u8 g_MenuClutStripEntries[MENU_CLUT_STRIP_ENTRY_COUNT] = {
 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01,
 0x0B, 0x03, 0x04, 0x05, 0x0A, 0x05, 0x0C, 0x07, 0x08, 0x09, 0x0D, 0x0E,
 0x0D, 0x0E, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x0F, 0x10, 0x0E, 0x11,
 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x19, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
 0x1D, 0x1E, 0x20, 0x21, 0x1A, 0x1B, 0x1F, 0x1A, 0x1B, 0x1C, 0x1E, 0x20,
 0x29, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x22, 0x23, 0x24, 0x25,
 0x26, 0x27, 0x28, 0x2A,
};

/* D_801E5B1C */
u8 g_MenuClutStripPalettes[MENU_CLUT_STRIP_PALETTE_COUNT] = {0x00, 0x16, 0x2A, 0x3C};

static char s_InventoryTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM";
static char s_InventoryTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON";
static char s_InventoryTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR";
static char s_InventoryTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION";
static char s_InventoryTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL";

/* D_801E5B48 */
u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT] = {
    (u8*)s_InventoryTitleItem,   (u8*)s_InventoryTitleWeapon, (u8*)s_InventoryTitleArmor,
    (u8*)s_InventoryTitleOption, (u8*)s_InventoryTitleVital,
};

static u8 s_AbilityTitleHeal[MENU_MEDIUM_LABEL_SIZE]   = "HEAL";
static u8 s_AbilityTitleAssist[MENU_MEDIUM_LABEL_SIZE] = "ASSIST";
static u8 s_AbilityTitleAttack[MENU_MEDIUM_LABEL_SIZE] = "ATTACK";
static u8 s_AbilityTitleSkill[MENU_MEDIUM_LABEL_SIZE]  = "SKILL";

/* D_801E5B7C */
u8* g_MenuAbilityListNames[MENU_ABILITY_LIST_COUNT] = {
    s_AbilityTitleHeal,
    s_AbilityTitleAssist,
    s_AbilityTitleAttack,
    s_AbilityTitleSkill,
};

static char s_EquipTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM";
static char s_EquipTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON";
static char s_EquipTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR";
static char s_EquipTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION";
static char s_EquipTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL";

/* D_801E5BB4 */
u8* g_MenuEquipTitles[ITEM_CATEGORY_COUNT] = {
    (u8*)s_EquipTitleItem,   (u8*)s_EquipTitleWeapon, (u8*)s_EquipTitleArmor,
    (u8*)s_EquipTitleOption, (u8*)s_EquipTitleVital,
};
