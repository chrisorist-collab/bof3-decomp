/* area093: one source file; the bytes show no boundary inside this image. */
#include "area093_13.h"

#define AREA093_EXITS_BYTES         12
#define AREA093_SETUP_STREAM_BYTES  24
#define AREA093_SCRIPT_0_BYTES      4
#define AREA093_SCRIPTS_COUNT       1
#define AREA093_SETUP_CHAIN_0_BYTES 32
#define AREA093_SETUP_LISTS_COUNT   1

/* area093's code in link order: one translation unit for the whole .text run. */
#include "overlays/area/shared/Area_StartScriptSelectionEvent.inc.c"

/* Payload data after the last function. */
/* D_801F2C44 */
u8  g_AreaExits[AREA093_EXITS_BYTES] = {0x11, 0x0D, 0x41, 0x00, 0x00, 0x3A, 0x00, 0x3B, 0x00, 0x05, 0x04, 0x00};
/* D_801F2C50 */
u8  g_AreaSetupStream[AREA093_SETUP_STREAM_BYTES]  = {0xF1, 0x10, 0x0B, 0x00, 0x02, 0x79, 0x00, 0x03,
                                                      0x03, 0x00, 0x1D, 0x00, 0x2D, 0x04, 0x02, 0x00,
                                                      0x48, 0xC0, 0x00, 0x00, 0xFE, 0xFF, 0x00, 0x00};
/* D_801F2C68 */
u8  g_AreaScript0[AREA093_SCRIPT_0_BYTES]          = {0xFF, 0x00, 0x00, 0x00};
/* D_801F2C6C */
u8* g_AreaScripts[AREA093_SCRIPTS_COUNT]           = {g_AreaScript0};
/* D_801F2C70 */
u8  g_AreaSetupChain0[AREA093_SETUP_CHAIN_0_BYTES] = {0xF1, 0x0B, 0x07, 0xF1, 0x0B, 0x00, 0xD0, 0x00, 0x20, 0xF8, 0xFD,
                                                      0xD0, 0x00, 0x20, 0xF9, 0xD0, 0x08, 0x80, 0x25, 0xFE, 0xFD, 0xD0,
                                                      0x00, 0x20, 0xF9, 0xD0, 0x08, 0x80, 0x25, 0xFE, 0xFF, 0x00};
/* D_801F2C90 */
u8* g_AreaSetupLists[AREA093_SETUP_LISTS_COUNT]    = {g_AreaSetupChain0};
/* g_AreaLoad */
AreaLoad g_AreaLoad                                = {g_AreaSetupStream,
                                                      g_AreaSetupLists,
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
