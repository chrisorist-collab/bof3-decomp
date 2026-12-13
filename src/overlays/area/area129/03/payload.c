#include "area/map.h"
#include "sys/emi.h"

/* Payload data: no stack prologue and no `jr $ra` in the block. */
/* D_801F2C00 */
EMIModuleId g_AreaModuleId        = AREA_MODULE_ID(129);
/* D_801F2C04 */
u8          g_AreaSetupStream[52] = {0xE0, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x02, 0x00, 0x00, 0x00, 0x00,
                                     0x00, 0xE0, 0x03, 0x00, 0x10, 0x00, 0x41, 0x00, 0xE0, 0x0F, 0x00, 0x00, 0x00,
                                     0x00, 0x00, 0xE0, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x0C, 0x00, 0x00,
                                     0x00, 0x00, 0x00, 0xE0, 0x1A, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00};
/* D_801F2C38 */
u8*         g_AreaScripts[1]      = {(u8*)g_AreaScripts};
/* D_801F2C3C */
AreaLoad    g_AreaLoad            = {g_AreaSetupStream,
                                     NULL,
                                     (u8*)&g_AreaLoad,
                                     NULL,
                                     (u8*)g_AreaScripts,
                                     NULL,
                                     NULL,
                                     NULL,
                                     g_AreaSetupStream,
                                     NULL,
                                     NULL,
                                     NULL,
                                     0,
                                     0,
                                     AREA_LOAD_FLAG_FISHING,
                                     0,
                                     NULL,
                                     NULL,
                                     NULL,
                                     NULL};
