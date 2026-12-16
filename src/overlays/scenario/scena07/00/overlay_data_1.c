#include "scena07_00.h"

/* D_801FDD14 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_RunActorStep,    (Callback)Scene_StepAreaTint,   (Callback)Scene_UpdateDropTrail,
    (Callback)Scene_UpdateStreak,    (Callback)Scene_UpdateColumn,   (Callback)Scene_UpdateRightRing,
    (Callback)Scene_UpdateRingSpark, (Callback)Scene_UpdateLeftRing, (Callback)Scene_UpdateSphere,
    (Callback)Scene_UpdateGlideTrail};
/* D_801FDD3C */
PORT(const)
Callback g_SceneActorStepHandlers[SCENE_ACTOR_STEP_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_SparkEmitterInit, (Callback)Scene_SparkEmitterRun, (Callback)Scene_SparkEmitterEnd};
/* D_801FDD48 */
Callback g_SceneAreaTintSteps[SCENA07_AREA_TINT_STEPS_COUNT] ALIGNED(4)   = {(Callback)Scene_InitAreaTint,
                                                                             (Callback)Scene_FadeAreaTint};
/* D_801FDD50 */
Callback g_SceneDropTrailSteps[SCENA07_DROP_TRAIL_STEPS_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitDropTrail,     (Callback)Scene_TrailDropStep, (Callback)Scene_TrailWaitSound,
    (Callback)Scene_PanelBrightenStep, (Callback)Scene_PanelFadeStep, (Callback)Scene_HoldDropPanel,
    (Callback)Scene_EndDropPanel,      (Callback)Scene_ClearActor};
/* D_801FDD70 */
Callback g_SceneStreakSteps[SCENA07_STREAK_STEPS_COUNT] ALIGNED(4) = {
    (Callback)Scene_EffectEmitterInit, (Callback)Scene_EffectEmitterRun, (Callback)Scene_EffectEmitterEnd};
/* D_801FDD7C */
u8       g_SceneStreakMasks[SCENA07_STREAK_MASKS_COUNT] ALIGNED(4)   = {0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801FDD84 */
u8       g_SceneStreakCounts[SCENA07_STREAK_COUNTS_COUNT] ALIGNED(4) = {0x01, 0x01, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00};
/* D_801FDD8C */
Callback g_SceneColumnSteps[SCENA07_COLUMN_STEPS_COUNT] ALIGNED(4)   = {
    (Callback)Scene_BurstColumnStart, (Callback)Scene_BurstColumnRise, (Callback)Scene_BurstColumnGrow,
    (Callback)Scene_BurstColumnLift};
/* D_801FDD9C */
u8       g_SceneColumnMasks[SCENA07_COLUMN_MASKS_COUNT] ALIGNED(4)   = {0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801FDDA4 */
u8       g_SceneColumnDeltas[SCENA07_COLUMN_DELTAS_COUNT] ALIGNED(4) = {0x01, 0x01, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00};
/* D_801FDDAC */
Callback g_SceneRightRingSteps[SCENA07_RIGHT_RING_STEPS_COUNT] ALIGNED(4) = {(Callback)Scene_BurstRingsStart,
                                                                             (Callback)Scene_TurnBurstRight};
/* D_801FDDB4 */
Callback g_SceneRingSparkSteps[SCENA07_RING_SPARK_STEPS_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitRingSparks, (Callback)Scene_BurstRingsRun, (Callback)Scene_RunSparksThenClear};
/* D_801FDDC0 */
Callback g_SceneLeftRingSteps[SCENA07_LEFT_RING_STEPS_COUNT] ALIGNED(4)     = {(Callback)Scene_BurstRingsStartAtLead,
                                                                               (Callback)Scene_TurnBurstLeft};
/* D_801FDDC8 */
Callback g_SceneSphereSteps[SCENA07_SPHERE_STEPS_COUNT] ALIGNED(4)          = {(Callback)Scene_InitLightSphere,
                                                                               (Callback)Scene_StepLightSphere};
/* D_801FDDD0 */
Callback g_SceneGlideTrailSteps[SCENA07_GLIDE_TRAIL_STEPS_COUNT] ALIGNED(4) = {
    (Callback)Scene_TrailPrime,         (Callback)Scene_TrailGlideStep, (Callback)Scene_HoldGlideTrail,
    (Callback)Scene_BrightenGlidePanel, (Callback)Scene_FadeGlidePanel, (Callback)Scene_HoldGlidePanel,
    (Callback)Scene_EndGlidePanel,      (Callback)Scene_ClearGlidePanel};
/* D_801FDDF0 */
void (*g_SceneSparkCallbacks[SCENA07_SPARK_CALLBACKS_COUNT])(FallingSpark* spark)
    ALIGNED(4)                                   = {(void (*)(FallingSpark* spark))(void (*)(void))Scene_SparkStepGlow,
                                                    (void (*)(FallingSpark* spark))(void (*)(void))Actor_Wait,
                                                    (void (*)(FallingSpark* spark))(void (*)(void))Scene_RiseSpark};
/* D_801FDDFC */
ScenarioHandlers g_Scenario07Handlers ALIGNED(4) = {
    Scene_RunFrame, Scene_DispatchActor, Scene_CheckAngelStep, Scene_BeginGisshanFight, Scene_DispatchByPosition,
};
