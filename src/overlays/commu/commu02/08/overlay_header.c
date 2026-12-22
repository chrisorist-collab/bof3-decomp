#include "commu02_08.h"

/* D_801D0C00 */
OverlayHeader g_EmiOverlayHeader = {ETC_OVERLAY_COMMU02};

/* D_801D0C04 */
char g_CasinoFormat7d[CASINO_FMT_SHORT_LENGTH] ALIGNED(4)     = "%7d";
/* D_801D0C08 */
char g_CasinoFormat02d[CASINO_FMT_LONG_LENGTH] ALIGNED(4)     = "%02d";
/* D_801D0C10 */
char g_CasinoFormat03d[CASINO_FMT_LONG_LENGTH] ALIGNED(4)     = "%03d";
/* D_801D0C18 */
char g_CasinoFormat04d[CASINO_FMT_LONG_LENGTH] ALIGNED(4)     = "%04d";
/* D_801D0C20 */
char g_CasinoFormatInt[CASINO_FMT_SHORT_LENGTH] ALIGNED(4)    = "%d";
/* D_801D0C24 */
char g_CasinoFormat3d[CASINO_FMT_LONG_LENGTH] ALIGNED(4)      = "%d%d%d";
/* D_801D0C2C */
char g_CasinoDashGlyph[CASINO_FMT_SHORT_LENGTH] ALIGNED(4)    = "-";
/* D_801D0C30 */
u8   g_FairyStatBarColors[CASINO_STAT_COLOR_BYTES] ALIGNED(4) = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00,
                                                                 0x00, 0x00, 0x01, 0x00, 0x01, 0x01};
/* D_801D0C3C */
u8   g_NameEntryTagLabels[NAME_ENTRY_TAG_BYTES] ALIGNED(4)    = {'N', 'e', 'x', 't', '\0', 'B', 'a', 'c', 'k',  '\0',
                                                                 'Q', 'u', 'i', 't', '\0', 'E', 'n', 'd', '\0', '\0'};
