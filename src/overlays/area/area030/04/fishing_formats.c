#include "area030_04.h"

/* D_801D0C00 */
u32 g_FishingModuleId = 22;

/* D_801D0C04 */
char g_FishingTwoDigitFormat[]      = "%2d";
/* D_801D0C08 */
char g_FishingGuidePageFormat[8]    = "%d/6";
/* D_801D0C10 */
char g_FishingSpeciesCountText[4]   = "23";
/* D_801D0C14 */
char g_FishingCountFormat[4]        = "*%2d";
/* D_801D0C18 */
u8   g_FishingFormatsTailPadding[4] = {0x00, 0x94, 0x10, 0x00};
