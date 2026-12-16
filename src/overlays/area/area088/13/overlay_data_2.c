#include "area088_13.h"

#define AREA088_DISPATCH_MODE_HANDLERS_COUNT 2

/* D_801F6258 */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F6268 */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F6270 */
PORT(const)
Callback g_AreaDispatchModeHandlers[AREA088_DISPATCH_MODE_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Area_StartCellActor, (Callback)Area_StepStreamSetDrawMode};
