#ifndef OVERLAY_SCENARIO_SCE15EF2_00_H
#define OVERLAY_SCENARIO_SCE15EF2_00_H

/* The scenario/sce15ef2/00 overlay's local declarations. */

#define SCENE_ENTITY_DISPATCH_COUNT 4
#include "overlays/scenario/scenario.h"

enum {
    SCE15EF2_SCENARIO15_RED_GRADIENT_MODE_HANDLERS_COUNT = 3,
    SCE15EF2_SCENARIO15_SCAN_MODE_HANDLERS_COUNT         = 3,
    SCE15EF2_SCENARIO15_ELLIPSE_MODE_HANDLERS_COUNT      = 4,
};

#define g_ScanBars AREA_WORK_AS(ScanBar)

/* D_801D1B1C */
/* D_801D1B2C */
extern PORT(const) Callback g_SceneScenario15ScanModeHandlers[SCE15EF2_SCENARIO15_SCAN_MODE_HANDLERS_COUNT];
/* D_801D1B38 */
extern PORT(const) Callback g_SceneScenario15EllipseModeHandlers[SCE15EF2_SCENARIO15_ELLIPSE_MODE_HANDLERS_COUNT];
/* D_801D1B48 */
extern PORT(const) Callback
    g_SceneScenario15RedGradientModeHandlers[SCE15EF2_SCENARIO15_RED_GRADIENT_MODE_HANDLERS_COUNT];

void Scene_EndScan(void);
void Scene_Scenario15EllipseGrow(void);
void Scene_Scenario15EllipseHold(void);
void Scene_Scenario15EllipseShrink(void);
void Scene_Scenario15EllipseStart(void);
void Scene_Scenario15GlowGrow(void);
void Scene_Scenario15GlowHold(void);
void Scene_Scenario15GlowShrink(void);
void Scene_Scenario15GlowStart(void);
void Scene_Scenario15RedGradientFadeIn(void);
void Scene_Scenario15RedGradientFadeOut(void);
void Scene_Scenario15RedGradientStart(void);
void Scene_Scenario15ScanDrain(void);
void Scene_Scenario15ScanSpawn(void);

#endif
