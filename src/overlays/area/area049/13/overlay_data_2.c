#include "area049_13.h"

/* D_801181C0 */
Offset2 g_AreaPlantShardSpawnOffsets[AREA049_SHARD_SPAWN_COUNT] ALIGNED(4) = {
    {1294336, 3129344},
    {573440,  3325952}
};

/* D_801181D0 */
u8 g_AreaPlantShardFlags[AREA049_SHARD_FLAG_BYTES] ALIGNED(4) = {0x26, 0x27, 0x00, 0x00};

/* D_801181D4 */
u8 g_AreaPlantGlowBounds[AREA049_GLOW_SET_COUNT][AREA049_GLOW_BOUND_COUNT] ALIGNED(4) = {
    {17, 45, 20, 53},
    {6,  48, 12, 51}
};

/* D_801181DC */
AreaSprite* g_AreaPlantActiveSprite = NULL;
