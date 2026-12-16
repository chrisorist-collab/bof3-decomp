#include "scena12_00.h"

/* D_801FD178 */
Callback g_SceneEntityDispatch[3] = {Scene_RunActorStep, Scene_RunCounterStep, Scene_BoostCounterRun};

/* D_801FD184 */
Callback g_SceneActorStepHandlers[3]   = {Scene_BoostCounterInit, Scene_StepCounter, Scene_StartScript};
/* D_801FD190 */
Callback g_SceneCounterStepHandlers[2] = {Scene_StepBoostCounter, Scene_StartBoostScript};

/* D_801FD198 */
Callback         g_SceneActorModeHandlers[3] = {Scene_BeamStart, Scene_BeamUpdate, Scene_ClearActor};
/* D_801FD1A4 */
ScenarioHandlers g_Scenario12Handlers        = {
    Scene_RunFrame,
    Scene_DispatchActor,
    Scene_Scenario12TestStepTrigger,
    Scene_Scenario12TestArriveTrigger,
    Scene_Scenario12TestCellTrigger,
};
/* D_801FD1B8 */
Callback g_SceneFrameHandlers[3]  = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};
/* D_801FD1C4 */
Callback g_SceneStateHandlers[10] = {
    Scene_ModeIdle,     Scene_RunShipTalk,   Scene_RunBeachPrompt, Scene_ModeIdleSlot3, Scene_RunShipBoarding,
    Scene_RunBoostGame, Scene_RunShipLaunch, Scene_RunShipDeck,    Scene_RunShipCabins, Scene_RunAmmonite};
