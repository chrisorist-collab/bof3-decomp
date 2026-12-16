#include "area030_04.h"

/* D_801D0C00 */
u32 g_FishingModuleId = 22;

/* D_801D0C04 */
char g_FishingTwoDigitFormat[FISHING_TWO_DIGIT_FORMAT_BYTES]     = "%2d";
/* D_801D0C08 */
char g_FishingGuidePageFormat[FISHING_GUIDE_PAGE_FORMAT_BYTES]   = "%d/6";
/* D_801D0C10 */
char g_FishingSpeciesCountText[FISHING_SPECIES_COUNT_TEXT_BYTES] = "23";
/* D_801D0C14 */
char g_FishingCountFormat[FISHING_COUNT_FORMAT_BYTES]            = "*%2d";
/* D_801D0C18 */
u8   g_FishingFormatsTailPadding[FISHING_FORMATS_TAIL_PAD_BYTES] = {0x00, 0x94, 0x10, 0x00};
