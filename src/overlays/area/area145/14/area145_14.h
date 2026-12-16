#ifndef OVERLAY_WORLD03_AREA145_14_H
#define OVERLAY_WORLD03_AREA145_14_H

/* The world03/area145/14 overlay: one file per split function
 * and its data. Only this image includes the file. */
#include "overlays/area/worlds/world03.h"
#include "scenario/effect.h"
#include "platform/platform.h"
FAKE_ALIAS_DECL(u8 D_80144EF0[]);

/* The actor row table and the per-actor 16-byte turn records. */

/* The work word the stage route reads. */
/* The shared route steps the stage table indexes. */

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The state handler tables the dispatchers index. */
/* D_801F5434 */
extern Callback     g_AreaModeHandlers[];
extern AreaCellSpan g_AreaColonyFenceArcSpans[4];
extern Callback     g_AreaColonyFenceArcStepHandlers[];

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

extern Callback            g_AreaColonyBeamBarrierModeHandlers[];
extern Callback            g_AreaColonyLightPillarModeHandlers[];
/* D_801F5C94 */
extern Callback            g_AreaSubStepHandlers[];
/* D_801F5C9C */
extern PartyMemberMessages g_PartyMemberMessages[3];
/* D_801F5CC0 */
extern SceneTrigger        g_Area145Triggers[];
/* The stage table: the route index, the stage length and the next stage code. */
extern u8                  D_801F5CDC[];
extern u8                  D_801F5CDD[];
extern u8                  D_801F5CDE[];

/* The per-direction stage steps of a full stage and of a half stage: the route
 * index, the stage length and the next stage code in each four-byte record. */
typedef struct {
    u8 heading;
    u8 duration;
    u8 next_stage;
    u8 unk_3;
} Area145Step;

ASSERT_SIZE(Area145Step, 0x04);

extern Area145Step D_801F5CEC[];
extern Area145Step D_801F5CFC[];
extern Area145Step D_801F5D0C[];
extern Area145Step D_801F5D1C[];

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

#endif
