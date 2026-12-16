#include "area151_13.h"

/* D_801F54E4 */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F54F4 */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F54FC */
Callback g_AreaKombinatWorldMapCellActorModeHandlers[2] ALIGNED(4) = {(Callback)Area_WorldMapStartCellActor,
                                                                      (Callback)Area_StepStreamSetDrawMode};
