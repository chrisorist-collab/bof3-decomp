/* area110: one source file; the bytes show no boundary inside this image. */
#include "area110_13.h"

#define AREA110_SETUP_STREAM_BYTES 108
#define AREA110_SCRIPTS_COUNT      1

/* area110's code in link order: one translation unit for the whole .text run. */
#include "overlays/area/shared/Area_SpawnWeightedActor.inc.c"

/* Area_SpawnWeightedActorOp */
/* func_801F2D2C */
MATCH static void Area_SpawnWeightedActorOp(void) {
    Area_SpawnWeightedActor();
}

/* Payload data after the last function. */
/* D_801F2D4C */
u8 g_AreaSetupStream[AREA110_SETUP_STREAM_BYTES] = {
    0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x22, 0x03, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00,
    0x51, 0x00, 0x28, 0xFF, 0x0A, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x04,
    0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x05, 0x00, 0x00, 0x01, 0x90, 0x00,
    0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x15, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00,
    0x28, 0xFF, 0x16, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x1B, 0x00, 0x00,
    0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x1C, 0x00, 0x00, 0x01, 0xFF, 0x00, 0x00, 0x00};
/* D_801F2DB8 */
u8*   g_AreaScripts[AREA110_SCRIPTS_COUNT]        = {(u8*)g_AreaScripts};
/* D_801F2DBC */
Cell2 g_AreaSpawnPositions[AREA_SPAWN_SLOT_COUNT] = {
    {0x15, 0x10},
    {0x23, 0x13},
    {0x1F, 0x20},
    {0x0C, 0x25},
    {0x1F, 0x1B},
    {0x15, 0x16},
    {0x25, 0x0B},
    {0x23, 0x23}
};
/* D_801F2DCC */
u8       g_AreaSpawnWeights[AREA_SPAWN_SLOT_COUNT] = {0x10, 0x0C, 0x0C, 0x08, 0x08, 0x04, 0x02, 0x02};
/* g_AreaLoad */
AreaLoad g_AreaLoad                                = {g_AreaSetupStream,
                                                      NULL,
                                                      g_AreaSpawnPositions,
                                                      NULL,
                                                      (u8*)g_AreaScripts,
                                                      NULL,
                                                      NULL,
                                                      NULL,
                                                      NULL,
                                                      NULL,
                                                      NULL,
                                                      NULL,
                                                      0,
                                                      0,
                                                      0x06,
                                                      0,
                                                      NULL,
                                                      NULL,
                                                      NULL,
                                                      Area_SpawnWeightedActorOp};
