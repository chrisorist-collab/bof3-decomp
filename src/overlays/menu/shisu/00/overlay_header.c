#include "shisu_00.h"

/* D_801D0C00 */
OverlayHeader g_EmiOverlayHeader = {ETC_OVERLAY_SHISU};

/* clang-format off */
/* The format strings, the ten formation layouts of the party formation menu, and the address runs ahead of the code. */
/* D_801D0C04 */
char g_MenuStatFormat[MENU_FORMAT_SHORT_SIZE] = "%3d";
/* D_801D0C08 */
char g_MenuCurrentValueFormat[MENU_FORMAT_PAIR_SIZE] = "%3d/   ";
/* D_801D0C10 */
char g_MenuMaxValueFormat[MENU_FORMAT_PAIR_SIZE] = "   /%3d";
/* D_801D0C18 */
char g_MenuExperienceFormat[MENU_FORMAT_SHORT_SIZE] = "%8d";
/* D_801D0C1C */
char g_MenuExperienceBlank[MENU_FORMAT_BLANK_SIZE] = "--------";
/* D_801D0C28 */
char g_MenuZennyFormat[MENU_FORMAT_SHORT_SIZE] = "%7d";
/* D_801D0C2C */
char g_MenuNextExpBlank[MENU_NEXT_EXP_BLANK_SIZE] = "-------";

#include "overlays/menu/shared/Menu_FormationData.inc.c"
