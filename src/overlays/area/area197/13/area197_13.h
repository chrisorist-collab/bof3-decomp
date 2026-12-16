#ifndef OVERLAY_WORLD04_AREA197_13_H
#define OVERLAY_WORLD04_AREA197_13_H

/* The world04/area197/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA197_CHIMERA_SHARDS_MODE_HANDLERS_COUNT 3
#define AREA197_CHIMERA_FLOOR_STEP_HANDLERS_COUNT  3
#define AREA197_PARTY_MEMBER_MESSAGES_COUNT        7
#define AREA197_SUB_STEP_HANDLERS_COUNT            2
#define AREA197_CHIMERA_SHAKE_OFFSETS_BYTES        16
#define AREA197_CHIMERA_CHIP_TRIANGLES_COUNT       8
/* The state handler banks the step dispatchers index. */
/* D_801F431C */
extern PORT(const) Callback g_AreaChimeraShardsModeHandlers[AREA197_CHIMERA_SHARDS_MODE_HANDLERS_COUNT];
/* D_801F4368 */
extern PORT(const) Callback g_AreaChimeraFloorStepHandlers[AREA197_CHIMERA_FLOOR_STEP_HANDLERS_COUNT];

/* The scratchpad work row and the published record the step paths read. */

/* The character work record, viewed as bytes here. */

/* The area-flag bit store. */
/* D_801F4A2C */
extern PartyMemberMessages g_PartyMemberMessages[AREA197_PARTY_MEMBER_MESSAGES_COUNT];
/* D_801F4A80 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA197_SUB_STEP_HANDLERS_COUNT];
/* The two-byte step table the falling path indexes. */
extern s8 g_AreaChimeraShakeOffsets[AREA197_CHIMERA_SHAKE_OFFSETS_BYTES];

/* The image's step passes. */

/* The seeded sparks' launch speed, lifetime and shade; the dropped rows fall
 * twice as fast. */
#define AREA_SPARK_SPEED     0x1000
#define AREA_DROP_SPEED      0x2000
#define AREA_SPARK_LIFE_BASE 0x18
#define AREA_SPARK_SHADE     0x48

extern TriangleOffset g_AreaChimeraChipTriangles[AREA197_CHIMERA_CHIP_TRIANGLES_COUNT];

/* The dropped sparks follow the sparks at AREA_WORK. */
#define AREA_SPARK_ROW_COUNT 128
#define AREA_DROP_COUNT      128
#define AREA_DROP_ROWS       ((AreaDropParticle*)(AREA_WORK_AS(u8) + AREA_SPARK_ROW_COUNT * sizeof(SparkParticle)))

/* One dropped spark: it falls and bounces like an SparkParticle. */
typedef struct AreaDropParticle {
    EffectSlotHeader header;
    VECTOR           velocity; /* 0x04 */
    VECTOR           pos;      /* 0x14 */
} AreaDropParticle;

ASSERT_OFFSET(AreaDropParticle, velocity, 0x04);
ASSERT_OFFSET(AreaDropParticle, pos, 0x14);
ASSERT_SIZE(AreaDropParticle, 0x24);

void Area_ClearActor(void);

s32 Area_MyriaChimeraStepHook(s32 entry_x, s32 entry_y);

#endif
