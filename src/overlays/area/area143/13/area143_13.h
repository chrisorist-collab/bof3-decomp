#ifndef OVERLAY_WORLD03_AREA143_13_H
#define OVERLAY_WORLD03_AREA143_13_H

/* The world03/area143/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

enum {
    AREA143_MODE_HANDLER_COUNT                     = 3,
    AREA143_STEP_HANDLER_COUNT                     = 3,
    AREA143_RING_TEX_ORIGIN_COUNT                  = 2,
    AREA143_PARTY_MSG_COUNT                        = 1,
    AREA143_PILLAR_MODE_COUNT                      = 2,
    AREA143_EXIT_BYTES                             = 144,
    AREA143_TILE_RUN_BYTES                         = 32,
    AREA143_SETUP_STREAM_BYTES                     = 1412,
    AREA143_SCRIPT_STREAM_BYTES                    = 356,
    AREA143_DRAGNIERSURFACESCRIPTS_SIZE            = 15,
    AREA143_DRAGNIERSURFACESCRIPTS14STREAM_SIZE    = 1660,
    AREA143_DRAGNIERSURFACESCRIPTS14_SIZE          = 35,
    AREA143_DRAGNIERSURFACECAMERASCRIPTSTREAM_SIZE = 72,
    AREA143_DRAGNIERSURFACECAMERASCRIPTS_SIZE      = 4,
    AREA143_DRAGNIERSURFACESETUPCHAIN_SIZE         = 36,
    AREA143_DRAGNIERSURFACESETUPLISTS_SIZE         = 2,
    AREA143_DRAGNIERSURFACESTEPHANDLERS_SIZE       = 13,
};

/* The shop panel step the request sets. */

/* The shop panel sub-step the request handlers advance. */

/* The game-overlay state bytes the cancel path resets. */

/* The variant byte the cancel path stores in the game-overlay state. */
#define AREA_RESET_SELECTION 0xFF
/* The emitters seeded at fixed cells, resting at the ground height. */
#define SPARK_EMITTER_COUNT  16
extern Step2 g_AreaDragnierSurfaceSparkEmitterOffsets[SPARK_EMITTER_COUNT];

/* The character work record the span step reads. */

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The scene position words the work step copies. */

/* The state handler tables the dispatchers index. */
/* D_801F4308 */
extern PORT(const) Callback g_AreaModeHandlers[AREA143_MODE_HANDLER_COUNT];

/* The texture-coordinate base pair the beam's ring band picks by its flag. */
extern Vec2U8              g_AreaDragnierSurfaceRingTexOrigins[AREA143_RING_TEX_ORIGIN_COUNT];
/* D_801F52FC */
extern PartyMemberMessages g_PartyMemberMessages[AREA143_PARTY_MSG_COUNT];
extern PORT(const) Callback g_AreaDragnierSurfacePillarModeHandlers[AREA143_PILLAR_MODE_COUNT];

/* The battle-step selector the handler tests. */
/* The frame word the request compares. */

/* The selection-arm and work-reset calls shared with the field. */
/* The scene steps the work step enters. */
/* The overlay's gate the request wrapper tests. */
/* The focus-point projection and the frame step the handlers enter. */
s32 Area_StepSparkEmitters(void);

/* The number of sprite sparks the spark step updated this frame. */
extern u16 g_AreaDragnierSurfaceSparkCount;

void Area_SparksEnd(void);
void Area_SparksPour(void);
void Area_SparksStart(void);
/* func_801F3230 */
void Area_DragnierRingWait(void);
/* func_801F3278 */
void Area_DragnierRingSweep(void);
/* func_801F3304 */
void Area_DragnierRingExpand(void);
void Area_ActorSnapToGround(void);
void Area_DrawActorLightPillar(void);

void Area_AnswerMasterTeachReady(void);
void Area_AnswerMasterSubStep3(void);
void Area_AnswerMasterSubStep5(void);
void Area_AnswerMasterFarewell(void);
void Area_AnswerDragnierFarewell(void);
void UI_MessageAnswerSelect(void);
/* func_801F3AF4 */
void Area_AnswerDragnierPortal(void);
void UI_MessageClearRequest(void);
void UI_MessageClear(void);
void Area_EnterRelayPointPortal(void);
void Area_ActorRunAreaStep(void);
void UI_MessageShowParty(void);
void Area_SkipScriptIfAdultRyu(void);

extern PORT(const) Callback g_AreaStepHandlers[AREA143_STEP_HANDLER_COUNT];

#endif
