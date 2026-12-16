#include "area/map.h"
#include "sys/emi.h"

#define AREA159_EXITS_BYTES                48
#define AREA159_SETUP_STREAM_BYTES         44
#define AREA159_SCRIPT_0_BYTES             4
#define AREA159_SCRIPT_1_BYTES             4
#define AREA159_SCRIPTS_COUNT              2
#define AREA159_SCRIPTS_14_ENTRY_0_BYTES   4
#define AREA159_ACTOR_INDEX_SCRIPT_0_BYTES 20
#define AREA159_ACTOR_INDEX_SCRIPT_1_BYTES 16
#define AREA159_SCRIPTS_14_COUNT           1
#define AREA159_ACTOR_INDICES_COUNT        2

/* Payload data: no stack prologue and no `jr $ra` in the block. */
/* D_801F2C00 */
EMIModuleId g_AreaModuleId                   = AREA_MODULE_ID(159);
/* D_801F2C04 */
u8          g_AreaExits[AREA159_EXITS_BYTES] = {0x04, 0x1B, 0x9D, 0x00, 0x80, 0x22, 0x00, 0x33, 0x00, 0x02, 0x05, 0x00,
                                                0x0C, 0x11, 0x9D, 0x00, 0x00, 0x27, 0x80, 0x2C, 0x01, 0x02, 0x07, 0x00,
                                                0x27, 0x04, 0x9D, 0x00, 0x00, 0x21, 0x80, 0x34, 0x01, 0x02, 0x03, 0x00,
                                                0x1D, 0x0C, 0x9D, 0x00, 0x80, 0x1A, 0x00, 0x39, 0x00, 0x02, 0x01, 0x00};
/* D_801F2C34 */
u8  g_AreaSetupStream[AREA159_SETUP_STREAM_BYTES] = {0xF0, 0x08, 0x00, 0xF1, 0x02, 0x22, 0x70, 0x01, 0xD7, 0x01, 0x01,
                                                     0x00, 0x06, 0x00, 0x15, 0x04, 0x02, 0x00, 0x58, 0xFF, 0xFF, 0x01,
                                                     0x00, 0x70, 0x01, 0xD7, 0x01, 0x01, 0x05, 0x09, 0x00, 0x14, 0x04,
                                                     0x02, 0x00, 0x58, 0xFF, 0xFF, 0x01, 0x01, 0xFE, 0xFE, 0xFF, 0x00};
/* D_801F2C60 */
u8  g_AreaScript0[AREA159_SCRIPT_0_BYTES]         = {0xFF, 0x00, 0x00, 0x00};
/* D_801F2C64 */
u8  g_AreaScript1[AREA159_SCRIPT_1_BYTES]         = {0xA1, 0x00, 0xE6, 0x00};
/* D_801F2C68 */
u8* g_AreaScripts[AREA159_SCRIPTS_COUNT]          = {g_AreaScript0, g_AreaScript1};
/* D_801F2C70 */
u8  g_AreaScripts14Entry0[AREA159_SCRIPTS_14_ENTRY_0_BYTES]     = {0xC3, 0x00, 0x01, 0x01};
/* D_801F2C74 */
u8  g_AreaActorIndexScript0[AREA159_ACTOR_INDEX_SCRIPT_0_BYTES] = {0xC6, 0x80, 0x80, 0x80, 0x83, 0xA1, 0x02,
                                                                   0x8C, 0x91, 0x9F, 0x58, 0xA2, 0xA1, 0x0A,
                                                                   0x5F, 0xA0, 0x00, 0xEF, 0x00, 0x00};
/* D_801F2C88 */
u8  g_AreaActorIndexScript1[AREA159_ACTOR_INDEX_SCRIPT_1_BYTES] = {0xC6, 0x80, 0x80, 0x80, 0x83, 0xA1, 0x02, 0x8C,
                                                                   0x91, 0x9F, 0xA1, 0x0A, 0xEF, 0x00, 0x00, 0x00};
/* D_801F2C98 */
u8* g_AreaScripts14[AREA159_SCRIPTS_14_COUNT]                   = {g_AreaScripts14Entry0};
/* D_801F2C9C */
u8* g_AreaActorIndices[AREA159_ACTOR_INDICES_COUNT]             = {g_AreaActorIndexScript0, g_AreaActorIndexScript1};
/* D_801F2CA4 */
AreaLoad g_AreaLoad                                             = {g_AreaSetupStream,
                                                                   NULL,
                                                                   (u8*)&g_AreaLoad,
                                                                   NULL,
                                                                   (u8*)g_AreaScripts,
                                                                   g_AreaScripts14,
                                                                   (u32*)g_AreaActorIndices,
                                                                   NULL,
                                                                   g_AreaExits,
                                                                   NULL,
                                                                   NULL,
                                                                   NULL,
                                                                   3,
                                                                   0,
                                                                   0,
                                                                   0,
                                                                   NULL,
                                                                   NULL,
                                                                   NULL,
                                                                   NULL};
