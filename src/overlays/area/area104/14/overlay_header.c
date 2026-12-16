#include "area104_14.h"

/* Loader-verified payload id: 52 + area. */
/* D_801F2C00 */
u32 g_AreaModuleId = 156;

/* The torch gauge arrow cells, one per gauge state. */
/* D_801F2C04 */
TorchGaugeCells g_AreaTorchGaugeCells = {
    {{0xB0, 0x98}, {0xE0, 0x90}}
};

/* Header string and its alignment bytes. */
/* D_801F2C08 */
u8 g_AreaTidalCavesTimerFormat[AREA104_TIDAL_CAVES_TIMER_FORMAT_BYTES] = {
    0x25, 0x30, 0x32, 0x64, 0x2E, 0x25, 0x64, 0x25, 0x64, 0x00, 0x10, 0x00,
};
