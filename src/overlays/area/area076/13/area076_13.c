/* area076: one source file; the bytes show no boundary inside this image. */
#include "area076_13.h"

#define AREA076_EXITS_BYTES        36
#define AREA076_SETUP_STREAM_BYTES 80
#define AREA076_SCRIPTS_COUNT      1

/* area076's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH s32 Area_ClearMode5Event(void) {
    s8* state = &g_SaveData.scene_event.mode;

    if (*state == 5) {
        *state                      = 0;
        g_SaveData.scene_event.step = 0;
        g_SaveData.unk_10[1]        = 0;
    }
    return 0;
}

/* Payload data after the last function. */
/* D_801F2C38 */
u8 g_AreaExits[AREA076_EXITS_BYTES] = {0x36, 0x53, 0x57, 0x00, 0x00, 0x29, 0x00, 0x27, 0x01, 0x03, 0x04, 0x00,
                                       0x20, 0x2F, 0x4D, 0x00, 0x80, 0x27, 0x00, 0x11, 0x00, 0x02, 0x01, 0x00,
                                       0x21, 0x49, 0x4D, 0x00, 0x80, 0x34, 0x00, 0x2F, 0x00, 0x02, 0x01, 0x00};
/* D_801F2C5C */
u8 g_AreaSetupStream[AREA076_SETUP_STREAM_BYTES] = {
    0x90, 0x01, 0x02, 0x00, 0x00, 0x1F, 0x00, 0x4A, 0x2C, 0x47, 0x01, 0x10, 0x00, 0x90, 0x01, 0x02,
    0x00, 0x00, 0x1C, 0x00, 0x4A, 0x2D, 0x47, 0x01, 0x10, 0x00, 0x90, 0x01, 0x02, 0x00, 0x00, 0x1C,
    0x00, 0x4C, 0x2E, 0x47, 0x01, 0x10, 0x00, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x2B, 0x00, 0x24, 0x32,
    0x1D, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x25, 0x00, 0x45, 0x33, 0x37, 0x02, 0x10,
    0x00, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x18, 0x00, 0x35, 0x34, 0x2C, 0x03, 0x00, 0x00, 0xFF, 0x00};
/* D_801F2CAC */
u8*      g_AreaScripts[AREA076_SCRIPTS_COUNT] = {(u8*)g_AreaScripts};
/* g_AreaLoad */
AreaLoad g_AreaLoad                           = {g_AreaSetupStream,
                                                 NULL,
                                                 (u8*)&g_AreaLoad,
                                                 NULL,
                                                 (u8*)g_AreaScripts,
                                                 NULL,
                                                 NULL,
                                                 NULL,
                                                 g_AreaExits,
                                                 NULL,
                                                 NULL,
                                                 NULL,
                                                 2,
                                                 0,
                                                 0,
                                                 0,
                                                 NULL,
                                                 NULL,
                                                 NULL,
                                                 NULL};
