#ifndef OVERLAY_WORLD01_AREA049_13_H
#define OVERLAY_WORLD01_AREA049_13_H

/* The world01/area049/13 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/area/worlds/world01.h"
#include "overlays/scenario/scenario.h"
#include "shared/AreaSprite.h"

/* The work-window byte offset and row stride this overlay scans. */
#define SCRATCH_ROW_OFFSET           0x00
#define SCRATCH_ROW_STRIDE           0x28
#define AREA049_SPARK_MODE_COUNT     2
#define AREA049_SPARK_STAGE_COUNT    2
#define AREA049_SHARDS_MODE_COUNT    4
#define AREA049_STEP_COUNT           2
#define AREA049_STEP2_COUNT          3
#define AREA049_SHARD_SPAWN_COUNT    2
#define AREA049_SHARD_FLAG_BYTES     4
#define AREA049_GLOW_SET_COUNT       2
#define AREA049_GLOW_BOUND_COUNT     4
#define AREA049_SPARK_SIZE_AXES      2
#define AREA049_CAMERA_SCRATCH_BYTES 32
#define AREA049_PROJECTION_WORDS     6

extern u32 g_AreaPlantSparkModuleId;
extern PORT(const) Callback g_AreaPlantSparkModeHandlers[AREA049_SPARK_MODE_COUNT];
extern PORT(const) Callback g_AreaPlantSparkStageHandlers[AREA049_SPARK_STAGE_COUNT];
extern PORT(const) Callback g_AreaPlantShardsModeHandlers[AREA049_SHARDS_MODE_COUNT];
/* D_801181B4 */
extern PORT(const) Callback g_AreaStep2StepHandlers[AREA049_STEP2_COUNT];

/* The fixed x/y pair and the flag bit a scene spawns its helper actors with,
 * both indexed by the task's cell column. */
extern Offset2 g_AreaPlantShardSpawnOffsets[AREA049_SHARD_SPAWN_COUNT];
extern u8      g_AreaPlantShardFlags[AREA049_SHARD_FLAG_BYTES];

/* The visible cell window per column: first row, first column, last row, last column. */
extern u8          g_AreaPlantGlowBounds[AREA049_GLOW_SET_COUNT][AREA049_GLOW_BOUND_COUNT];
extern AreaSprite* g_AreaPlantActiveSprite;
FAKE_ALIAS_DECL(u8 g_Scenario9Flags[SCENE_FLAG_ROW_BYTES]);
/* D_1F800034 viewed unsigned via SPAD_SCREEN_U16 in sys/scratchpad.h. */

void Area_SparkUpdateMode(void);
void Area_AdvanceActorStepOp(void);

extern PORT(const) Callback g_AreaStepHandlers[AREA049_STEP_COUNT];

#endif
