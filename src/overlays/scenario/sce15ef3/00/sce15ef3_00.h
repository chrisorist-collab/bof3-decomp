#ifndef OVERLAY_SCENARIO_SCE15EF3_00_H
#define OVERLAY_SCENARIO_SCE15EF3_00_H

/* The scenario/sce15ef3/00 overlay's local declarations. */

#define SCENE_ENTITY_DISPATCH_COUNT 3
#include "overlays/scenario/scenario.h"

enum {
    SCE15EF3_SCENARIO15_RED_FADE_MODE_HANDLERS_COUNT     = 3,
    SCE15EF3_SCENARIO15_RED_GRADIENT_MODE_HANDLERS_COUNT = 3,
    SCE15EF3_SCENARIO15_SCAN_MODE_HANDLERS_COUNT         = 3,
    SCE15EF3_SCENARIO15_BEAM_MODE_HANDLERS_COUNT         = 5,
    SCE15EF3_SCENARIO15_PILLAR_MODE_HANDLERS_COUNT       = 5,
};

#define SPARK_EMITTER_COUNT 8

/* The scan bars follow the sprite sparks and the emitters. */
#define g_ScanBars                                                            \
    ((ScanBar*)(AREA_WORK_AS(u8) + SPRITE_SPARK_COUNT * sizeof(SpriteSpark) + \
                SPARK_EMITTER_COUNT * sizeof(SparkEmitter)))

/* D_801D27B0 */
extern Step2 g_SceneSparkEmitterOffsets[SPARK_EMITTER_COUNT];
/* D_801D27C0 */
/* D_801D27CC */
extern PORT(const) Callback
    g_SceneScenario15RedGradientModeHandlers[SCE15EF3_SCENARIO15_RED_GRADIENT_MODE_HANDLERS_COUNT];
/* D_801D27D8 */
extern PORT(const) Callback g_SceneScenario15PillarModeHandlers[SCE15EF3_SCENARIO15_PILLAR_MODE_HANDLERS_COUNT];
/* D_801D27EC */
extern PORT(const) Callback g_SceneScenario15BeamModeHandlers[SCE15EF3_SCENARIO15_BEAM_MODE_HANDLERS_COUNT];
/* D_801D2800 */
extern PORT(const) Callback g_SceneScenario15RedFadeModeHandlers[SCE15EF3_SCENARIO15_RED_FADE_MODE_HANDLERS_COUNT];

/* D_801D280C */
extern PORT(const) Callback g_SceneScenario15ScanModeHandlers[SCE15EF3_SCENARIO15_SCAN_MODE_HANDLERS_COUNT];

s32 Area_StepSparkEmitters(void);

void Scene_EndScan(void);
void Scene_Scenario15RedGradientFadeIn(void);
void Scene_Scenario15RedGradientFadeOut(void);
void Scene_Scenario15RedGradientStart(void);
void Scene_Scenario15ScanSpawn(void);
void Scene_StepAdvanceActorMode(void);

void Scene_Scenario15SparksStart(void);
void Scene_Scenario15SparksRun(void);
void Scene_ClearActor(void);

#endif
