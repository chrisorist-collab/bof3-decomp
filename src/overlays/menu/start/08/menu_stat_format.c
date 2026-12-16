#include "start_08.h"

/* clang-format off */
/* The stat format strings the item, party and save panels print numbers with. */
#include "start_08.h"

/* D_801D0C4C */
char g_MenuStatFormat[MENU_FORMAT_SHORT_SIZE]        = "%3d";
/* D_801D0C50 */
char g_MenuCurrentValueFormat[MENU_FORMAT_PAIR_SIZE] = "%3d/   ";
/* D_801D0C58 */
char g_MenuMaxValueFormat[MENU_FORMAT_PAIR_SIZE]     = "   /%3d";
/* D_801D0C60 */
char g_MenuExperienceFormat[MENU_FORMAT_SHORT_SIZE]  = "%8d";
/* D_801D0C64 */
char g_MenuExperienceBlank[MENU_FORMAT_BLANK_SIZE]   = "--------";

/* D_801D0C70 */
char g_MenuZennyFormat[MENU_FORMAT_SHORT_SIZE]       = "%7d";
/* D_801D0C74 */
char g_MenuNextExpBlank[MENU_FORMAT_PAIR_SIZE]       = "-------";

#include "overlays/menu/shared/Menu_FormationData.inc.c"
