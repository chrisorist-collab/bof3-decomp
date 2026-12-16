#include "area087_13.h"

#define AREA087_RHAPALA_CELL_ACTOR_MODE_HANDLERS_COUNT 2

/* D_801F57EC */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F57FC */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F5804 */
PORT(const)
Callback g_AreaRhapalaCellActorModeHandlers[AREA087_RHAPALA_CELL_ACTOR_MODE_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Area_StartCellActor, (Callback)Area_StepStreamSetDrawMode};
