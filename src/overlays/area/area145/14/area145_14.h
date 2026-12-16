#ifndef OVERLAY_WORLD03_AREA145_14_H
#define OVERLAY_WORLD03_AREA145_14_H

/* The world03/area145/14 overlay: one file per split function
 * and its data. Only this image includes the file. */
#include "overlays/area/worlds/world03.h"
#include "scenario/effect.h"
#include "platform/platform.h"

#define AREA145_MODE_HANDLERS_COUNT                     2
#define AREA145_COLONY_FENCE_ARC_SPANS_COUNT            4
#define AREA145_COLONY_FENCE_ARC_STEP_HANDLERS_COUNT    2
#define AREA145_COLONY_BEAM_BARRIER_MODE_HANDLERS_COUNT 2
#define AREA145_COLONY_LIGHT_PILLAR_MODE_HANDLERS_COUNT 2
#define AREA145_SUB_STEP_HANDLERS_COUNT                 2
#define AREA145_PARTY_MEMBER_MESSAGES_COUNT             3
#define AREA145_TRIGGERS_COUNT                          7
FAKE_ALIAS_DECL(u8 g_Scenario13Flags[SCENE_FLAG_ROW_BYTES]);

/* The actor row table and the per-actor 16-byte turn records. */

/* The work word the stage route reads. */
/* The shared route steps the stage table indexes. */

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The state handler tables the dispatchers index. */
/* D_801F5434 */
extern PORT(const) Callback g_AreaModeHandlers[AREA145_MODE_HANDLERS_COUNT];
extern AreaCellSpan g_AreaColonyFenceArcSpans[AREA145_COLONY_FENCE_ARC_SPANS_COUNT];
extern PORT(const) Callback g_AreaColonyFenceArcStepHandlers[AREA145_COLONY_FENCE_ARC_STEP_HANDLERS_COUNT];

/* The selected win entry and the cue wrappers that act on it. */

/* The game-overlay state bytes the win-close path resets. */
/* The scenario request step bytes the arm sets. */
/* The stage byte the sound step tests. */

/* The selection-arm and work-reset calls shared with the field. */
/* The bounds step and the choice query the handlers enter. */
/* The semi-transparent quad that joins the two marker fans. */
/* Area_BeamBarrierDrawSides */
/* Area_BeamBarrierDrawSides */

/* Claims an actor slot of type 0x3F, seeds its two points and returns 1 when no slot is free. */

extern PORT(const) Callback g_AreaColonyBeamBarrierModeHandlers[AREA145_COLONY_BEAM_BARRIER_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaColonyLightPillarModeHandlers[AREA145_COLONY_LIGHT_PILLAR_MODE_HANDLERS_COUNT];
/* D_801F5C94 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA145_SUB_STEP_HANDLERS_COUNT];
/* D_801F5C9C */
extern PartyMemberMessages g_PartyMemberMessages[AREA145_PARTY_MEMBER_MESSAGES_COUNT];
/* D_801F5CC0 */
extern SceneTrigger        g_Area145Triggers[AREA145_TRIGGERS_COUNT];
#define AREA145_MIRROR_STEP_COUNT 4

/* The per-direction stage steps of a full stage and of a half stage: the route
 * index, the stage length and the next stage code in each four-byte record. */
typedef struct {
    u8 heading;
    u8 duration;
    u8 next_stage;
    u8 pad_03;
} Area145Step;

ASSERT_SIZE(Area145Step, 0x04);

/* Laser reflection steps for mirror 0, mirror 1 (stage 1 / other), and mirror 2 (stage 1 / other). */
extern Area145Step g_AreaColonyMirror0Steps[AREA145_MIRROR_STEP_COUNT];
extern Area145Step g_AreaColonyMirror1Stage1Steps[AREA145_MIRROR_STEP_COUNT];
extern Area145Step g_AreaColonyMirror1OtherSteps[AREA145_MIRROR_STEP_COUNT];
extern Area145Step g_AreaColonyMirror2Stage1Steps[AREA145_MIRROR_STEP_COUNT];
extern Area145Step g_AreaColonyMirror2OtherSteps[AREA145_MIRROR_STEP_COUNT];

/* func_801F2CD4 */
void Area_FenceArcInit(void);
/* func_801F2D44 */
void Area_FenceArcUpdate(void);
void Area_BeamBarrierStart(void);
void Area_ClearActor(void);
void Area_PlaySEOnAreaChange(void);
/* func_801F2E2C */
void Area_FenceArcWaitIdle(void);
void Area_ColonyDropFall(void);
void Area_ColonyDropStart(void);

/* func_801F38E0 */
void Area_LightPillarInit(void);
void Area_DrawActorLightPillar(void);
/* func_801F3C90 */
void Area_AnswerColonyPrompt(void);
/* func_801F3CE4 */
void Area_MirrorStartTurn(void);
void Area_RunSubStep(void);
void Area_EnterRelayPointPortal(void);
void Area_ActorRunAreaStep(void);
void UI_MessageShowParty(void);
void Area_ShowPartyMessage1(void);
void Area_ShowPartyMessage2(void);
void Area_ShowFoundKeyItem(void);
void Area_SkipIfHasKey(void);
void Area_PauseBGM(void);
void Area_ResumeBGM(void);
void Area_DoNothing(void);

void Area_BeamBarrierDrawEnd(s16 x, s16 y, s16 radius, u16 angle);

#endif
