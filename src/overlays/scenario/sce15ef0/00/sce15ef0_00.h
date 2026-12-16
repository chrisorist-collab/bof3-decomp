#ifndef OVERLAY_SCENARIO_SCE15EF0_00_H
#define OVERLAY_SCENARIO_SCE15EF0_00_H

/* The scenario/sce15ef0/00 overlay's local declarations. */

#define SCENE_ENTITY_DISPATCH_COUNT 8
#include "overlays/scenario/scenario.h"
#include "platform/platform.h"

enum {
    SCE15EF0_GAP_BYTES = 16,
};

/* D_801D1F88 */

void GFX_DrawColorFan(s32* pos, s16 origin, s32 flags);
void Scene_Scenario15FanStart(void);
void Scene_Scenario15FanGrow(void);
void Scene_Scenario15FanHold(void);
void Scene_Scenario15FanPanelsIn(void);
void Scene_Scenario15FanPanelsOut(void);
void Scene_Scenario15FanBeams(void);
void Scene_Scenario15FanShrink(void);
void Scene_Scenario15FanFade(void);

#endif
