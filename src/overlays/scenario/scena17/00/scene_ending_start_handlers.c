#include "scena17_00.h"

/* D_801F973C */
PORT(const)
Callback g_SceneEndingStartHandlers[SCENA17_ENDING_START_HANDLERS_COUNT] = {
    Scene_EnterSaveArea, Scene_EndingSaveSnapshot, Scene_EndingRunStage};
/* D_801F9748 */
PORT(const)
Callback g_SceneEndingStageHandlers[SCENA17_ENDING_STAGE_HANDLERS_COUNT] = {
    Scene_EndingStageIdle, Scene_EndingRunFlyover, Scene_EndingRunCredits, Scene_ModeRun};
/* D_801F9758 */
PORT(const)
Callback g_EndingFlyoverSteps[SCENA17_ENDING_FLYOVER_STEPS_COUNT] = {
    Scene_EndingBeginFlyover, Scene_EndingWaitBGM,     Scene_EndingWaitThenPlayBGM, Scene_EndingStartPan,
    Scene_EndingFadeSnapshot, Scene_EndingPanApproach, Scene_EndingTiltCamera,      Scene_EndingPanDunes,
    Scene_EndingDropCamera,   Scene_EndingRiseCamera,  Scene_EndingZoomDesert,      Scene_EndingClimbOverlook,
    Scene_EndingWaitWalk,     Scene_EndingRiseSky,     Scene_EndingFadeSky,         Scene_EndingEndFlyover};
/* D_801F9798 */
PORT(const)
Callback g_EndingCreditsSteps[SCENA17_ENDING_CREDITS_STEPS_COUNT] = {Scene_StartEndingXA, Scene_WaitEndingXA,
                                                                     Scene_EndingRollRun};

/* D_801F97A4 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_EpilogueBegin,      Scene_EpilogueWaitFade,   Scene_EpilogueOpenIris, Scene_EpilogueHoldSprout,
    Scene_EpilogueWaitSprout, Scene_EpilogueExpandIris, Scene_EpilogueFadeIris, Scene_EpilogueFadeEmblem,
    Scene_EpilogueHoldEmblem, Scene_EpilogueWaitExit,   Scene_EndingStopBGM,    Scene_EndingStartFrontend,
    Scene_EndingOpenSaveMenu};
