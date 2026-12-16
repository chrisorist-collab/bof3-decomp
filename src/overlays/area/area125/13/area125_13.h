#ifndef OVERLAY_WORLD03_AREA125_13_H
#define OVERLAY_WORLD03_AREA125_13_H

/* The world03/area125/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

/* The work-window byte offset and row stride this overlay scans. */
#define SCRATCH_ROW_OFFSET             0x00
#define SCRATCH_ROW_STRIDE             0x28

/* The row count this overlay clears. */
#define SCRATCH_COLUMN_COUNT           16
#define AREA125_QUAD_SPRITE_SLOT_COUNT 16
#define AREA125_MODE_HANDLER_COUNT     9
#define AREA125_WAVE_COUNT             5
#define AREA125_SETUP_STREAM_BYTES     208
#define AREA125_SCRIPT0_BYTES          4
#define AREA125_SCRIPT_COUNT           1
#define AREA125_SPAWN_COUNT            8
#define AREA125_DRAW_WORK_SLOTS        8
#define AREA125_PROJ_SIZE_COUNT        2
#define AREA125_CAMERA_MATRIX_BYTES    0x30

extern DVECTOR  g_AreaDesertBattlefieldQuadSpriteOrigins[AREA125_QUAD_SPRITE_SLOT_COUNT];
extern DVECTOR  g_AreaDesertBattlefieldQuadSpriteVelocities[AREA125_QUAD_SPRITE_SLOT_COUNT];
extern Callback g_AreaDesertBattlefieldQuadSpriteModeHandlers[AREA125_MODE_HANDLER_COUNT];
extern u8       g_AreaDesertBattlefieldWaveSpawnCounts[AREA125_WAVE_COUNT];
extern u8       g_AreaDesertBattlefieldWaveIntervals[AREA125_WAVE_COUNT];
extern u8       g_AreaDesertBattlefieldQuadSpriteWave;

void Area_DesertBattlefieldQuadSpritesInit(void);
void Area_DesertBattlefieldQuadSpritesLaunch(void);
void Area_DesertBattlefieldQuadSpritesWait(void);
void Area_DesertBattlefieldQuadSpritesBurstStart(void);
void Area_DesertBattlefieldQuadSpritesBurst(void);
void Area_DesertBattlefieldQuadSpritesDrain(void);
void Area_DesertBattlefieldQuadSpritesResetScreen(void);
/* func_801F2E7C */
void Area_DesertBattlefieldQuadSpritesSpawnLoop(void);
void Area_DesertBattlefieldQuadSpritesEnd(void);
void Area_BattlefieldSpawnWeightedActor(void);

#endif
