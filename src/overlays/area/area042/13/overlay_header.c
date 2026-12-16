#include "common.h"

/* Loader-verified payload id: 52 + area. */
/* D_801F2C00 */
u32 g_AreaModuleId = 94;

/* Header strings and their alignment bytes. */
/* D_801F2C04 */
u8 g_AreaMomoTowerOutsideTimerFormat[16] = {
    0x25, 0x30, 0x32, 0x64, 0x2E, 0x25, 0x30, 0x32, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
