#include "shisu_00.h"

/* D_801D0D64 */
char g_SaveSlotLevelFormat[MENU_FORMAT_SHORT_SIZE]         = "%2d";
/* D_801D0D68 */
char g_SaveSlotTimeFormat[MENU_SAVE_SLOT_TIME_FORMAT_SIZE] = "%02d %02d";
/* D_801D0D74 */
u8   g_SaveSlotTimeColon[MENU_FORMAT_SHORT_SIZE]           = "  :";
/* D_801D0D78 */
u8   g_SaveCardPortLabelFirst[SAVE_CARD_PORT_LABEL_BYTES]  = "1";
/* D_801D0D7C */
u8   g_SaveCardPortLabelSecond[SAVE_CARD_PORT_LABEL_BYTES] = {
    0x32,
    0x00,
    0x00,
    0x0D,
};
