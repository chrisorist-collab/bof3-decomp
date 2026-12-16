#ifndef OVERLAY_WORLD03_AREA141_13_H
#define OVERLAY_WORLD03_AREA141_13_H

/* The world03/area141/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA141_RYU_DREAM_TILES_STEP_HANDLERS_COUNT 3
#define AREA141_RYU_DREAM_SETUP_STREAM_BYTES        796
#define AREA141_RYU_DREAM_SHADE_DOWN_HANDLERS_COUNT 2
#define AREA141_RYU_DREAM_SHADE_UP_HANDLERS_COUNT   2

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The fixed work record the dispatch compares the work pointer against. */

/* The state handler tables the dispatchers index. */
/* D_801F47E8 */
extern PORT(const) Callback g_AreaRyuDreamTilesStepHandlers[AREA141_RYU_DREAM_TILES_STEP_HANDLERS_COUNT];
/* The angular speed of the marker ring's wave, one per row parity. */
extern s8 g_AreaRyuDreamSetupStream[AREA141_RYU_DREAM_SETUP_STREAM_BYTES];

enum {
    AREA141_TILE_SPAN_COUNT       = 5,
    AREA141_CELL_RUN_COUNT        = 8,
    AREA141_CELL_RUN_BYTES        = 5,
    AREA141_BRIDGE_CELL_RUN_BYTES = 8,
    AREA141_TRIGGER_COUNT         = 2,
    AREA141_PAIR_COUNT            = 2,
    AREA141_PARTY_SPAWN_BYTES     = 16,
    AREA141_RECORD_SPAWN_BYTES    = 17,
    AREA141_SOLO_SPAWN_HEAD_BYTES = 16
};

/* D_801F4D94 */
extern u8 g_AreaRyuDreamCellRuns[AREA141_CELL_RUN_COUNT][AREA141_CELL_RUN_BYTES];
/* D_801F4DBC */
extern u8 g_AreaRyuDreamBridgeCellRun[AREA141_BRIDGE_CELL_RUN_BYTES];
/* D_801F4DC4 */
extern PORT(const) Callback g_AreaRyuDreamShadeDownHandlers[AREA141_RYU_DREAM_SHADE_DOWN_HANDLERS_COUNT];

/* func_801F3740 */
void Area_RyuDreamShadeDownStep(void);
/* func_801F390C */
void Area_RyuDreamShadeUpStep(void);

/* D_801F4DCC */
extern PORT(const) Callback g_AreaRyuDreamShadeUpHandlers[AREA141_RYU_DREAM_SHADE_UP_HANDLERS_COUNT];
/* D_801F4DDC */
extern u8 g_AreaRyuDreamPairAnimatedSpawns[AREA141_PAIR_COUNT][AREA141_PARTY_SPAWN_BYTES];
/* D_801F4E0C */
extern u8 g_AreaRyuDreamPairSpawns[AREA141_PAIR_COUNT][AREA141_PARTY_SPAWN_BYTES];
/* D_801F4E2C */
extern u8 g_AreaRyuDreamRecordPairSpawns[AREA141_PAIR_COUNT][AREA141_RECORD_SPAWN_BYTES];

/* func_801F4300 */
void Area_CellSetRun(u8* table, u8 arg);

/* The cells that start the scene events of Area_StartSceneTrigger. */
/* D_801F4DD4 */
extern SceneTrigger g_AreaRyuDreamTriggers[AREA141_TRIGGER_COUNT];
/* D_801F4DFC */
extern u8           g_AreaRyuDreamSoloAnimatedSpawn[AREA141_PARTY_SPAWN_BYTES];

/* D_801F4E50 */
extern u8 g_AreaRyuDreamRecordSoloSpawn[AREA141_SOLO_SPAWN_HEAD_BYTES];

/* The five-bit fade field of a cell entry: bit 19, filled up to CELL_FADE_MAX by the fade-in step. */
#define CELL_FADE_SHIFT  19
#define CELL_FADE_MAX    0x10
/* The part-word bits the upload steps clear before a cell re-stages its rows. */
#define CELL_UPLOAD_MASK (~(0x1F << CELL_FADE_SHIFT))

/* D_801F47D4 */
extern AreaCellSpan g_AreaRyuDreamTileSpans[AREA141_TILE_SPAN_COUNT];
/* The primitive rows one cell id selects, two per row. */

void Area_RyuDreamTilesPlace(void);
/* func_801F2F14 */
void Area_RyuDreamTilesWaitFlag(void);
void Area_RyuDreamTilesFade(void);
/* func_801F3234 */
void Area_RyuDreamDrawSparkRing(void);
void Area_RyuDreamShadeOff(void);
void Area_WalkToColumn69(void);
void Area_RyuDreamUpdateShadeDown(void);
/* func_801F36CC */
void Area_RyuDreamShadeDownStart(void);
void Area_RyuDreamUpdateShadeUp(void);
void Area_RyuDreamShadeUpStart(void);
/* func_801F3A38 */
void Area_RyuDreamAnswerRoute(void);
void UI_MessageClear(void);
void Area_RyuDreamInitCells(void);
/* func_801F4230 */
void Area_RyuDreamDispatchTrigger(Actor* actor);

#endif
