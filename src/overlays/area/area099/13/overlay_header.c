#include "common.h"

/* Loader-verified payload id: 52 + area. */
/* D_801F2C00 */
u32 g_AreaModuleId = 151;

/* Header strings and their alignment bytes. */
/* D_801F2C04 */
u8 g_AreaMountBoumoreHeaderEntryBytes[4] = {
    0x00,
    0xFF,
    0x02,
    0x24,
};
