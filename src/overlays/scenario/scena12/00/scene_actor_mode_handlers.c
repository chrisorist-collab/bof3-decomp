#include "scena12_00.h"

/* D_801FD178 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] = {Scene_RunActorStep, Scene_RunCounterStep,
                                                               Scene_BoostCounterRun};

/* D_801FD184 */
PORT(const)
Callback g_SceneActorStepHandlers[SCENE_ACTOR_STEP_HANDLER_COUNT] = {Scene_BoostCounterInit, Scene_StepCounter,
                                                                     Scene_StartScript};
/* D_801FD190 */
PORT(const)
Callback g_SceneCounterStepHandlers[SCENA12_COUNTER_STEP_HANDLERS_COUNT] = {Scene_StepBoostCounter,
                                                                            Scene_StartBoostScript};

/* D_801FD198 */
PORT(const)
Callback         g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] = {Scene_BeamStart, Scene_BeamUpdate,
                                                                             Scene_ClearActor};
/* D_801FD1A4 */
ScenarioHandlers g_Scenario12Handlers                                     = {
    Scene_RunFrame,
    Scene_DispatchActor,
    Scene_Scenario12TestStepTrigger,
    Scene_Scenario12TestArriveTrigger,
    Scene_Scenario12TestCellTrigger,
};
/* D_801FD1B8 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};
/* D_801FD1C4 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,     Scene_RunShipTalk,   Scene_RunBeachPrompt, Scene_ModeIdleSlot3, Scene_RunShipBoarding,
    Scene_RunBoostGame, Scene_RunShipLaunch, Scene_RunShipDeck,    Scene_RunShipCabins, Scene_RunAmmonite};
