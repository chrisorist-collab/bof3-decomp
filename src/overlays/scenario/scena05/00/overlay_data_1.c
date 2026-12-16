#include "scena05_00.h"

/* D_801FD5A8 */
Callback g_SceneEntityDispatch[3] ALIGNED(4)     = {(Callback)Scene_InitAuraRing, (Callback)Scene_ExpandAuraRing,
                                                    (Callback)Scene_ClearActor};
/* D_801FD5B4 */
Callback g_SceneActorModeHandlers[3] ALIGNED(4)  = {(Callback)Scene_InitRingEmitter, (Callback)Scene_StepRingEmitter,
                                                    (Callback)Scene_ClearRingEmitter};
/* D_801FD5C0 */
u8       g_SceneContestSeedIds[8] ALIGNED(4)     = {0x1C, 0x1C, 0x30, 0x1C, 0x30, 0x28, 0x14, 0x00};
/* D_801FD5C8 */
ScenarioHandlers g_Scenario05Handlers ALIGNED(4) = {
    Scene_RunFrame, Scene_DispatchActor, Scene_CheckContestStep, Scene_CheckNever, Scene_CheckContestCell,
};
