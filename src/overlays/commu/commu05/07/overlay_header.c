#include "commu05_07.h"

/* D_801D0C00 */
OverlayHeader g_EmiOverlayHeader = {ETC_OVERLAY_COMMU05};

/* Text strings of the scene, ahead of its code. */
/* D_801D0C04 */
char g_FairyReportPageFormat[FAIRY_REPORT_PAGE_FMT_LENGTH]   = "%d/%d";
/* D_801D0C0C */
u8   g_FairyReportCountFormat[FAIRY_REPORT_COUNT_FMT_LENGTH] = "%2d";
