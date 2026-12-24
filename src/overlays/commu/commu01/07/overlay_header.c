#include "commu01_07.h"

/* D_801D0C00 */
OverlayHeader g_EmiOverlayHeader = {ETC_OVERLAY_COMMU01};

/* D_801D0C04 */
u8   g_FairyChannelColors[FAIRY_CHANNEL_COLOR_COUNT]    = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00,
                                                           0x00, 0x00, 0x01, 0x00, 0x01, 0x01};
/* D_801D0C10 */
char g_FairyFoodCountFormat[FAIRY_FORMAT_LENGTH]        = "%2d";
/* D_801D0C14 */
char g_FairyCultureFormat[FAIRY_FORMAT_LENGTH]          = "%d";
/* D_801D0C18 */
u16  g_FairyRoomTypeMessages[FAIRY_ROOM_TYPE_MSG_COUNT] = {0x0047, 0x0054, 0x0095, 0x009A, 0x004E,
                                                           0x0093, 0x0058, 0x006C, 0x005D, 0x0000};
