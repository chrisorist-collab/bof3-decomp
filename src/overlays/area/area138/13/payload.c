#include "area/map.h"
#include "sys/emi.h"

#define AREA138_EXITS_BYTES        36
#define AREA138_SETUP_STREAM_BYTES 56
#define AREA138_SCRIPTS_COUNT      1

/* Payload data: no stack prologue and no `jr $ra` in the block. */
/* D_801F2C00 */
EMIModuleId g_AreaModuleId                   = AREA_MODULE_ID(138);
/* D_801F2C04 */
u8          g_AreaExits[AREA138_EXITS_BYTES] = {0x08, 0x3F, 0x97, 0x00, 0x00, 0x22, 0x00, 0x1C, 0x00, 0x04, 0x04, 0x00,
                                                0x1E, 0x10, 0x8B, 0x00, 0x00, 0x56, 0x80, 0x2C, 0x01, 0x02, 0x07, 0x00,
                                                0x2B, 0x0B, 0x8B, 0x00, 0x00, 0x46, 0x80, 0x06, 0x01, 0x02, 0x07, 0x00};
/* D_801F2C28 */
u8          g_AreaSetupStream[AREA138_SETUP_STREAM_BYTES] = {
    0x90, 0x00, 0x4B, 0x00, 0x00, 0x11, 0x00, 0x26, 0x75, 0x07, 0x00, 0x00, 0x00, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x12,
    0x00, 0x3F, 0x76, 0x13, 0x03, 0x00, 0x00, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x31, 0x00, 0x3A, 0x77, 0x58, 0x00, 0x00,
    0x00, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x26, 0x00, 0x12, 0x7A, 0x1E, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00};
/* D_801F2C60 */
u8*      g_AreaScripts[AREA138_SCRIPTS_COUNT] = {(u8*)g_AreaScripts};
/* D_801F2C64 */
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
