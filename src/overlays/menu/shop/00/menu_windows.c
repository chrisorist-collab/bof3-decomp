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
u8 g_MenuLabelPoison[8] = "Pois" T_END;

/* D_801E581C */
u8 g_MenuLabelConfusion[8] = "Conf" T_END;

/* D_801E5824 */
u8 g_MenuLabelPower[4] = "Pwr" T_END;

/* D_801E5828 */
u8 g_MenuLabelDefense[4] = "Def" T_END;

/* D_801E582C */
u8 g_MenuLabelIntelligence[4] = "Int" T_END;

/* D_801E5830 */
u8 g_MenuLabelAgility[4] = "Agl" T_END;

/* D_801E5834 */
u8 g_MenuEquipRowIcons[8] = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};

/* D_801E583C */
u8 g_MenuLabelEquip[8] = "EQUIP" T_END;

/* D_801E5844 */
u8 g_MenuLabelExp[4] = "EXP" T_END;

/* D_801E5848 */
u8 g_MenuLabelNext[8] = "NEXT" T_END;

/* D_801E5850 */
u8 g_MenuPortraitAtlas[48] = {
    0x78, 0x00, 0xB0, 0x02, 0x28, 0x30, 0xF0, 0x02, 0x50, 0x00, 0x20, 0x02, 0xA0, 0x00, 0xC0, 0x02,
    0xC8, 0x00, 0xD0, 0x02, 0x28, 0x00, 0x00, 0x02, 0x50, 0x30, 0xD0, 0x01, 0x00, 0x00, 0x10, 0x02,
    0x78, 0x30, 0xE0, 0x01, 0x78, 0x00, 0xB0, 0x02, 0x00, 0x30, 0xE0, 0x02, 0xA0, 0x30, 0xF0, 0x01,
};

/* D_801E5880 */
u8 g_MenuStatLabels[24] = "Pwr" T_END3 "Def" T_END3 "Int" T_END3 "Agl";

/* D_801E5898 */
Offset2 g_MenuFormationArrow[FORMATION_ARROW_VERTEX_COUNT] = {
    {0,  -12},
    {-4, 12 },
    {4,  12 },
};

/* D_801E58B0 */
u8 g_MenuCaptionIcon[4] = "`" T_END;

/* D_801E58B4 */
u8 g_MenuClockColon[4] = ">" T_END;

static u8 D_801E58B8[4] = "Use" T_END;

static u8 D_801E58BC[8] = "Sort" T_END;

static u8 D_801E58C4[8] = "Drop" T_END;

static u8 D_801E58CC[8] = "Eqip" T_END;

static u8 D_801E58D4[8] = "Opti" T_END;

static u8 D_801E58DC[8] = "Abil" T_END;

static u8 D_801E58E4[4] = "Buy" T_END;

static u8 D_801E58E8[8] = "Sell" T_END;

static u8 D_801E58F0[8] = "Chng" T_END;

static u8 D_801E58F8[8] = "Read" T_END;

static u8 D_801E5900[8] = "Vtal" T_END;

static u8 D_801E5908[8] = "Quit" T_END;

static u8 D_801E5910[8] = "Form" T_END;

static u8 D_801E5918[8] = "Bttn" T_END;

static u8 D_801E5920[8] = "Init" T_END;

static u8 D_801E5928[8] = "Note" T_END;

static u8 D_801E5930[8] = "Fast" T_END;

static u8 D_801E5938[8] = "Pool" T_END;

static u8 D_801E5940[8] = "Ally" T_END;

static u8 D_801E5948[8] = "Gene" T_END;

static u8 D_801E5950[8] = "Knd" T_END;

static u8 D_801E5958[8] = "Look" T_END;

static u8 D_801E5960[4] = "End" T_END;

/* D_801E5964 */
u8* g_MenuCommandLabels[23] = {
    D_801E58B8, D_801E58BC, D_801E58C4, D_801E58CC, D_801E58D4, D_801E58DC, D_801E58E4, D_801E58E8,
    D_801E58F0, D_801E58F8, D_801E5900, D_801E5908, D_801E5910, D_801E5918, D_801E5920, D_801E5928,
    D_801E5930, D_801E5938, D_801E5940, D_801E5948, D_801E5950, D_801E5958, D_801E5960,
};

/* D_801E59C0 */
u8 g_MenuCommandRows[][5] = {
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
u8 g_MenuEquipCompareLabels[24] = "Pwr" T_END3 "Def" T_END3 "Int" T_END3 "Agl";

/* D_801E5A08 */
u8 g_MenuEquipSlotIcons[8] = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00};

/* D_801E5A10 */
u8 g_MenuEquipStatLabels[20] = "Pwr" T_END3 "Def" T_END3 "Agl";
