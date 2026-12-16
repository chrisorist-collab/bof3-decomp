/* The equipment stat, clut strip, filled panel and window frame drawing shared by the menu overlays. */
#include "shop_00.h"

#include "overlays/menu/shared/Menu_DrawEquipStatWindow.inc.c"

#include "overlays/menu/shared/Menu_DrawWindowFrames.inc.c"

/* D_801D0C94 */
char g_SaveScanWildcard[MENU_FORMAT_SHORT_SIZE] = "*";

/* D_801D0C98 */
char g_SaveCardIconTitleFormat[SAVE_CARD_ICON_TITLE_FORMAT_SIZE] = {
    0x82, 0x61, 0x82, 0x92, 0x82, 0x85, 0x82, 0x81, 0x82, 0x94, 0x82, 0x88, 0x81, 0x40, 0x82, 0x8F, 0x82,
    0x86, 0x81, 0x40, 0x82, 0x65, 0x82, 0x89, 0x82, 0x92, 0x82, 0x85, 0x81, 0x40, 0x82, 0x52, 0x81, 0x69,
    0x25, 0x73, 0x81, 0x6A, 0x81, 0x40, 0x25, 0x73, 0x25, 0x73, 0x82, 0x88, 0x25, 0x73, 0x25, 0x73, 0x82,
    0x8D, 0x81, 0x40, 0x82, 0x6B, 0x82, 0x96, 0x81, 0x44, 0x25, 0x73, 0x25, 0x73, 0x00, 0x65, 0x70, 0x74,
};

/* D_801D0CDC */
char g_InoculationCostFormat[MENU_FORMAT_PAIR_SIZE]  = "%3dZ\0\x94\x08";
/* D_801D0CE4 */
char g_MenuStatFormat[MENU_FORMAT_SHORT_SIZE]        = "%3d";
/* D_801D0CE8 */
char g_MenuCurrentValueFormat[MENU_FORMAT_PAIR_SIZE] = "%3d/   ";
/* D_801D0CF0 */
char g_MenuMaxValueFormat[MENU_FORMAT_PAIR_SIZE]     = "   /%3d";
/* D_801D0CF8 */
char g_MenuExperienceFormat[MENU_FORMAT_SHORT_SIZE]  = "%8d";
/* D_801D0CFC */
char g_MenuExperienceBlank[MENU_FORMAT_BLANK_SIZE]   = "--------";
/* D_801D0D08 */
char g_MenuZennyFormat[MENU_FORMAT_SHORT_SIZE]       = "%7d";
/* D_801D0D0C */
char g_MenuNextExpBlank[MENU_FORMAT_PAIR_SIZE]       = "-------";

#include "overlays/menu/shared/Menu_FormationData.inc.c"
