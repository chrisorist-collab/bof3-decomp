#include "common.h"

/* Loader-verified payload id: 52 + area. */
/* D_801F2C00 */
u32 g_AreaModuleId = 187;

/* Header strings and their alignment bytes. */
/* D_801F2C04 */
u8 g_AreaDecimalFormat[8] = {
    0x25, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
