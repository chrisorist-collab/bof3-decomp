#include "area108_14.h"

/* D_801F63C4 */
PORT(const) Callback g_AreaSubStepHandlers[AREA108_SUB_STEP_COUNT] = {Area_FadeActorInit, Area_FadeActorStep};

/* D_801F63CC */
SceneTrigger g_AreaZombieDragonTriggers[AREA108_TRIGGER_COUNT] ALIGNED(4) = {
    {0x2E, 0x51, 0x07, 0x18},
    {0x36, 0x45, 0x07, 0x19},
    {0x2A, 0x44, 0x07, 0x1A},
    {0x1F, 0x3E, 0x07, 0x1B},
};

/* D_801F63DC */
Pos2 g_AreaZombieDragonRaisedCells[AREA108_RAISED_CELL_COUNT] ALIGNED(4) = {
    {0x33, 0x3B},
    {0x34, 0x3B},
    {0x33, 0x3C},
    {0x34, 0x3C},
};

/* D_801F63EC */
u8* g_AreaZombieDragonShardCursor = NULL;
