#include "area033_13.h"

/* D_801F501C */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F502C */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F5034 */
PORT(const)
Callback g_AreaMode2ModeHandlers[AREA033_MODE2_HANDLER_COUNT] ALIGNED(4) = {Area_StartCellActor,
                                                                            Area_StepStreamSetDrawMode};
