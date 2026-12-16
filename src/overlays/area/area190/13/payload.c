#include "area/map.h"
#include "sys/emi.h"

#define AREA190_EXITS_BYTES        12
#define AREA190_SETUP_STREAM_BYTES 4
#define AREA190_SCRIPTS_COUNT      1

/* Payload data: no stack prologue and no `jr $ra` in the block. */
/* D_801F2C00 */
EMIModuleId g_AreaModuleId                   = AREA_MODULE_ID(190);
/* D_801F2C04 */
u8          g_AreaExits[AREA190_EXITS_BYTES] = {0x09, 0x08, 0x17, 0x00, 0x00, 0x4A, 0x80, 0x41, 0x00, 0x01, 0x07, 0x00};
/* D_801F2C10 */
u8          g_AreaSetupStream[AREA190_SETUP_STREAM_BYTES] = {0xFF, 0x00, 0x00, 0x00};
/* D_801F2C14 */
u8*         g_AreaScripts[AREA190_SCRIPTS_COUNT]          = {(u8*)g_AreaScripts};
/* D_801F2C18 */
AreaLoad    g_AreaLoad                                    = {g_AreaSetupStream,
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
                                                             0,
                                                             0,
                                                             0,
                                                             0,
                                                             NULL,
                                                             NULL,
                                                             NULL,
                                                             NULL};
