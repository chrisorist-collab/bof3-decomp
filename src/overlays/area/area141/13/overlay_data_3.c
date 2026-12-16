#include "area141_13.h"

/* D_801F4DD4 */
SceneTrigger g_AreaRyuDreamTriggers[AREA141_TRIGGER_COUNT] ALIGNED(4) = {
    {64, 46, 7, 30},
    {64, 55, 7, 40},
};
/* D_801F4DDC */
u8 g_AreaRyuDreamPairAnimatedSpawns[AREA141_PAIR_COUNT][AREA141_PARTY_SPAWN_BYTES] ALIGNED(4) = {
    {97,  8, 3, 3, 5, 67, 0, 6, 4, 2, 0, 65, 0, 0, 2, 1},
    {101, 8, 3, 3, 5, 70, 0, 6, 4, 2, 0, 65, 0, 0, 3, 2},
};
/* D_801F4DFC */
u8 g_AreaRyuDreamSoloAnimatedSpawn[AREA141_PARTY_SPAWN_BYTES] ALIGNED(4) = {
    99, 8, 3, 3, 5, 68, 5, 10, 4, 2, 0, 65, 0, 0, 4, 1,
};
/* D_801F4E0C */
u8 g_AreaRyuDreamPairSpawns[AREA141_PAIR_COUNT][AREA141_PARTY_SPAWN_BYTES] ALIGNED(4) = {
    {99, 4, 3, 3, 0, 100, 0, 54, 4, 2, 0, 64, 0, 0, 5, 1},
    {99, 4, 3, 3, 0, 93,  0, 47, 4, 2, 0, 65, 0, 0, 6, 2},
};
/* D_801F4E2C */
u8 g_AreaRyuDreamRecordPairSpawns[AREA141_PAIR_COUNT][AREA141_RECORD_SPAWN_BYTES] ALIGNED(4) = {
    {0, 2, 202, 0, 3, 3, 0, 56, 0, 53, 4, 2, 0, 73,  255, 255, 7},
    {5, 0, 204, 0, 3, 3, 0, 55, 5, 45, 4, 2, 0, 193, 255, 255, 8},
};
/* D_801F4E50 */
u8 g_AreaRyuDreamRecordSoloSpawn[AREA141_SOLO_SPAWN_HEAD_BYTES] ALIGNED(4) = {
    2, 2, 202, 0, 3, 3, 5, 49, 5, 50, 4, 2, 0, 73, 255, 255,
};
