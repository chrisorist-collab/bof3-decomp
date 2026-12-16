#ifndef OVERLAY_SCENARIO_SCENA17_00_H
#define OVERLAY_SCENARIO_SCENA17_00_H

/* The scenario/scena17/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

FAKE_ALIAS_DECL(s8 D_80146873);
/* D_801F973C */
extern Callback g_SceneEndingStartHandlers[];
/* D_801F9748 */
extern Callback g_SceneEndingStageHandlers[];
/* D_801F9758 */
extern Callback g_EndingFlyoverSteps[];
/* D_801F9798 */
extern Callback g_EndingCreditsSteps[];

/* D_801F97D8 */
/* D_801F9DBC */
extern Callback g_SceneSaveMenuStepHandlers[];

/* D_801F97DC */
extern u8  g_EndingGlyphWidth[];
/* D_801F981C */
extern u8* g_EndingRollText[];
/* D_801F9DD0 */
extern u16 g_EndingRollLine;
/* D_801F9DD4 */
extern u8  g_EndingRollScroll;
/* D_801F9DD8 */
extern u8  g_EndingInputPressed;

void Scene_EndingOpenSaveMenu(void);
void Scene_EndingStartFrontend(void);
void Scene_EndingStopBGM(void);
/* func_801F81F8 */
void Scene_EpilogueBegin(void);
/* func_801F8274 */
void Scene_EpilogueWaitFade(void);
/* func_801F82C0 */
void Scene_EpilogueOpenIris(void);
/* func_801F833C */
void Scene_EpilogueHoldSprout(void);
/* func_801F83A8 */
void Scene_EpilogueWaitSprout(void);
/* func_801F8404 */
void Scene_EpilogueExpandIris(void);
/* func_801F8480 */
void Scene_EpilogueFadeIris(void);
/* func_801F84F4 */
void Scene_EpilogueFadeEmblem(void);
/* func_801F8594 */
void Scene_EpilogueHoldEmblem(void);
/* func_801F8664 */
void Scene_EpilogueWaitExit(void);
void Scene_EnterSaveMenu(void);
void Scene_ExitToTitle(void);
void Scene_DispatchIdle(void);
void Scene_SetPartyRyuYoungTeepoRei(void);
void Scene_UpdateSaveMenu(void);

void Scene_EndingRollRun(void);
/* func_801F78E0 */
void Scene_EndingRunFlyover(void);
/* func_801F8088 */
void Scene_EndingRunCredits(void);
void Scene_EndingRunStage(void);
void Scene_EndingSaveSnapshot(void);
void Scene_EndingWaitThenPlayBGM(void);
void Scene_EnterSaveArea(void);
void Scene_EndingStageIdle(void);
void Scene_ModeRun(void);
void Scene_StartEndingXA(void);
void Scene_WaitEndingXA(void);
/* func_801F7924 */
void Scene_EndingBeginFlyover(void);
/* func_801F79AC */
void Scene_EndingWaitBGM(void);
/* func_801F7A84 */
void Scene_EndingStartPan(void);
/* func_801F7B20 */
void Scene_EndingFadeSnapshot(void);
/* func_801F7B88 */
void Scene_EndingPanApproach(void);
/* func_801F7BC0 */
void Scene_EndingTiltCamera(void);
/* func_801F7C14 */
void Scene_EndingPanDunes(void);
/* func_801F7C6C */
void Scene_EndingDropCamera(void);
/* func_801F7D08 */
void Scene_EndingRiseCamera(void);
/* func_801F7DF4 */
void Scene_EndingZoomDesert(void);
/* func_801F7E9C */
void Scene_EndingClimbOverlook(void);
/* func_801F7F04 */
void Scene_EndingWaitWalk(void);
/* func_801F7F3C */
void Scene_EndingRiseSky(void);
/* func_801F7F94 */
void Scene_EndingFadeSky(void);
/* func_801F7FF0 */
void Scene_EndingEndFlyover(void);

extern ScenarioHandlers g_Scenario17Handlers;
void                    Scene_RunFrame(void);
void                    Scene_DispatchActor(Actor* entity);
s8                      Scene_Scenario17TestStepTrigger(s32 x, s32 y);
s8                      Scene_Scenario17TestArriveTrigger(s32 x, s32 y);
s32                     Scene_CheckNever(void);

extern u8 g_CreditsText[];

/* D_801F9DC8 */
extern Callback g_Scenario17RunHandlers[SCENARIO_17_RUN_HANDLER_COUNT];
/* D_801F9DCC */
extern Callback g_Scenario17DispatchHandlers[SCENARIO_17_DISPATCH_HANDLER_COUNT];

#endif
