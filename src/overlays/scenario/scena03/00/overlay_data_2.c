#include "scena03_00.h"

/* D_801FCFE0 */
Callback g_SceneStateHandlers[9] ALIGNED(4) = {
    (Callback)Scene_ModeIdle,        (Callback)Scene_RunMyrnegAwakening, (Callback)Scene_RunMyrnegEntry,
    (Callback)Scene_RunCastlePrison, (Callback)Scene_WyndiaLowerRun,     (Callback)Scene_RunGenmelArrival,
    (Callback)Scene_RunBoumoreClimb, (Callback)Scene_RunBoumoreBurst,    (Callback)Scene_RunBoumoreWarp};
/* D_801FD004 */
s8                 g_SceneSlowTremorSteps[4] ALIGNED(4) = {-1, 0, 1, 0};
/* D_801FD008 */
s8                 g_SceneFastTremorSteps[2] ALIGNED(4) = {-1, 1};
/* D_801FD00C */
SceneActorCallback g_SceneActorDispatch[9] ALIGNED(4)   = {(SceneActorCallback)(void (*)(void))Scene_WyndiaLowerBegin,
                                                           (SceneActorCallback)(void (*)(void))Scene_FindFirstKid,
                                                           (SceneActorCallback)(void (*)(void))Scene_FindSecondKid,
                                                           (SceneActorCallback)(void (*)(void))Scene_FindThirdKid,
                                                           (SceneActorCallback)(void (*)(void))Scene_FindFourthKid,
                                                           (SceneActorCallback)(void (*)(void))Scene_GiveFlier,
                                                           (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot6,
                                                           (SceneActorCallback)(void (*)(void))Scene_BeginBoumoreClimb,
                                                           (SceneActorCallback)(void (*)(void))Scene_BeginBoumoreBurst};
/* D_801FD030 */
u8                 g_SceneWyndiaCellTriggers[8] ALIGNED(4) = {0x63, 0x23, 0x4F, 0x01, 0x01, 0x00, 0x00, 0x00};
