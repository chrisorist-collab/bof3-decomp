#include "magic102_03.h"

#define QUAKE_PREV_WAVE_PAD_BYTES 16

/* D_801F0C94 */
s8 g_BMagicQuakeOriginOffsets[QUAKE_ORIGIN_OFFSET_BYTES] ALIGNED(4)               = {-11, -8, -8, -11, -2, -8, -8, -2};
/* D_801F0C9C */
u8 g_BMagicQuakeRiseDivisors[QUAKE_FACING_PAIR_COUNT][QUAKE_WAVE_COLS] ALIGNED(4) = {
    {0x08, 0x04, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x03, 0x04, 0x05, 0x08},
    {0x08, 0x05, 0x04, 0x03, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x04, 0x08}
};
/* D_801F0CBC */
u8 g_BMagicQuakeFacing          ALIGNED(4)                                                           = 0x00;
/* D_801F0CC0 */
u8 g_BMagicQuakeClampEnemyFloor ALIGNED(4)                                                           = 0x00;
/* D_801F0CC4 */
s16 g_BMagicQuakeOriginX        ALIGNED(4)                                                           = 0;
/* D_801F0CC8 */
s16 g_BMagicQuakeOriginY        ALIGNED(4)                                                           = 0;
/* D_801F0CCC */
s8                              g_BMagicQuakeWaveHeight[QUAKE_WAVE_ROWS][QUAKE_WAVE_COLS] ALIGNED(4) = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};
/* D_801F0DCC */
s8 g_BMagicQuakePrevWaveHeight[QUAKE_PREV_WAVE_ROWS][QUAKE_WAVE_COLS] ALIGNED(4) = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};
static u8 s_gap_801F0EBC[QUAKE_PREV_WAVE_PAD_BYTES] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                                  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801F0ECC */
s16       g_BMagicQuakePartyHeightOffsets[BATTLE_PARTY_CHARACTERS_COUNT] ALIGNED(4) = {0, 0, 0};
/* D_801F0ED4 */
s16       g_BMagicQuakeActorHeightOffsets[ACTOR_COUNT] ALIGNED(4) = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                                                     0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
/* D_801F0F10 */
s16       g_BMagicQuakePartyActorHeightOffsets[PARTY_ACTOR_COUNT] ALIGNED(4) = {0, 0, 0, 0};
/* D_801F0F18 */
s16       g_BMagicQuakeSpawnedHeightOffsets[ACTOR_SLOT_COUNT] ALIGNED(4)     = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                                                                0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
/* D_801F0F40 */
s16       g_BMagicQuakeEnemyHeightOffsets[ENCOUNTER_ENEMY_COUNT] ALIGNED(4)  = {0, 0, 0, 0, 0, 0, 0, 0};
/* D_801F0F50 */
s16       g_BMagicQuakeEnemyFloorZ[ENCOUNTER_ENEMY_COUNT] ALIGNED(4)         = {0, 0, 0, 0, 0, 0, 0, 0};
