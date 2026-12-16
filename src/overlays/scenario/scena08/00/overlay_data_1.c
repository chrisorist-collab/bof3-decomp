#include "scena08_00.h"

/* D_801FE894 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_BillboardEmitterInit, (Callback)Scene_BillboardEmitterRun, (Callback)Scene_BillboardEmitterEnd};
/* D_801FE8A0 */
PORT(const)
Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_SparkleStart,       (Callback)Scene_SparkleGrow,
    (Callback)Scene_SparkleWait,        (Callback)Scene_SparkleShrink,
    (Callback)Scene_SparkleRingTighten, (Callback)Scene_SparkleRingGrow,
    (Callback)Scene_SmallSparkleStart,  (Callback)Scene_SmallSparkleGrow,
    (Callback)Scene_SmallSparkleWait,   (Callback)Scene_SmallSparkleRingTighten,
    (Callback)Scene_StartRippleDisc,    (Callback)Scene_SparkleRingShrink};
/* D_801FE8D0 */
Callback g_SceneBillboardModes[SCENA08_BILLBOARD_MODES_COUNT] ALIGNED(4) = {(Callback)Scene_RunActorStep,
                                                                            (Callback)Scene_StepSweepTrail};
/* D_801FE8D8 */
PORT(const)
Callback g_SceneActorStepHandlers[SCENE_ACTOR_STEP_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_SparkEmitterInit, (Callback)Scene_SparkEmitterRun, (Callback)Scene_SparkEmitterEnd};
/* D_801FE8E4 */
Callback g_SceneSweepTrailSteps[SCENA08_SWEEP_TRAIL_STEPS_COUNT] ALIGNED(4) = {
    (Callback)Scene_StartTrailSweep,   (Callback)Scene_AdvanceTrailSweep, (Callback)Scene_ResetTrailSweep,
    (Callback)Scene_RetractTrailSweep, (Callback)Scene_HoldTrailSweep,    (Callback)Scene_FadeTrailSweep};
void (*g_SceneAdultSparkSteps[SCENA08_ADULT_SPARK_STEPS_COUNT])(FallingSpark* spark)
    ALIGNED(4) = {(void (*)(FallingSpark* spark))Scene_SparkStepGlow, (void (*)(FallingSpark* spark))Actor_Wait,
                  (void (*)(FallingSpark* spark))Scene_SparkStepFly};
/* D_801FE908 */
Callback g_SceneVignetteModes[SCENA08_VIGNETTE_MODES_COUNT] ALIGNED(4)      = {(Callback)Scene_HoldMineVignette,
                                                                               (Callback)Scene_ClearActor};
/* D_801FE910 */
Callback g_SceneShadowLeapModes[SCENA08_SHADOW_LEAP_MODES_COUNT] ALIGNED(4) = {
    (Callback)Scene_WaitShadowLeap,  (Callback)Scene_StartShadowArc,  (Callback)Scene_StepShadowWest,
    (Callback)Scene_StepShadowSouth, (Callback)Scene_StartShadowExit, (Callback)Scene_StepShadowExit,
    (Callback)Scene_StartFarmShadow, (Callback)Scene_StepFarmShadow,  (Callback)Scene_StartMikbaShadow,
    (Callback)Scene_StepMikbaShadow};
/* D_801FE938 */
Callback g_SceneSlashLineModes[SCENA08_SLASH_LINE_MODES_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitSlashLine,        (Callback)Scene_SweepSlashLine, (Callback)Scene_CloseSlashLine,
    (Callback)Scene_StepAdvanceActorMode, (Callback)Scene_EndSlashLine,   (Callback)Scene_ClearSlashLine};
/* D_801FE950 */
ScenarioHandlers g_Scenario08Handlers ALIGNED(4) = {
    Scene_RunFrame, Scene_DispatchActor, Scene_CheckAdultStep, Scene_CheckAdultArrive, NULL,
};
