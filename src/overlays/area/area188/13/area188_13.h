#ifndef OVERLAY_WORLD04_AREA188_13_H
#define OVERLAY_WORLD04_AREA188_13_H

/* The world04/area188/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#include "shared/Area_DrawDimQuad.inc.c"

#define AREA188_ROUTE_CHOICE_COUNT   6
#define AREA188_ROUTE_CHOICE_COLS    2
#define AREA188_WALK_LIMIT_BYTES     4
#define AREA188_DIM_SHADE_BYTES      4
#define AREA188_PULSE_MODE_COUNT     2
#define AREA188_PULSE_REL_MODE_COUNT 2
#define AREA188_LAUNCH_HANDLER_COUNT 9
#define AREA188_EXIT_BYTES           180
#define AREA188_EXIT_LIST_BYTES      20
#define AREA188_EXIT_COUNT_BYTES     4
#define AREA188_EXIT_LIST_COUNT      1
#define AREA188_TILE_RUN_BYTES       40
#define AREA188_SETUP_STREAM_BYTES   1528
#define AREA188_SCRIPT_STREAM_BYTES  820
#define AREA188_SCRIPT_COUNT         28

/* Choice arg pairs (first, second) indexed by g_UIMessageChoice. */
extern u8 g_BlackShipRouteChoiceArgs[AREA188_ROUTE_CHOICE_COUNT][AREA188_ROUTE_CHOICE_COLS];
/* Per-scene y limit bytes the walk step reads, in 16.16 units. */
extern u8 g_BlackShipWalkLimits[AREA188_WALK_LIMIT_BYTES];

#define AREA_SPIN_RADIUS     16
#define AREA_SPIN_PITCH      (RANDOM_MASK(0x7FF) - 0x400)
#define AREA_SPIN_SCALE_MASK 0x2
#define AREA_SPIN_SCALE_BASE 3
#define AREA_SPIN_FADE       0x20

/* The party position in 16.16 fixed point: x, y and the ground height. */

/* The image payload as its byte view; its leading bytes are the fade ramp the
 * transition step walks. */
extern u8 g_BlackShipDimShades[AREA188_DIM_SHADE_BYTES];

/* The scrolling halfword and the selection byte the store paths write. */

/* The scratchpad work row the state dispatchers read. */
/* The per-state handler tables the dispatchers index. */
/* D_801F4DF4 */
extern PORT(const) Callback g_AreaBlackShipPulseModeHandlers[AREA188_PULSE_MODE_COUNT];
/* D_801F4DFC */
extern PORT(const) Callback g_AreaBlackShipPulseReleaseModeHandlers[AREA188_PULSE_REL_MODE_COUNT];
/* D_801F4E04 */
extern PORT(const) Callback g_AreaBlackShipLaunchHandlers[AREA188_LAUNCH_HANDLER_COUNT];
/* The fade ramp index and the fade colour it selects. */
extern u8 g_BlackShipDimRampIndex;
extern u8 g_BlackShipDimShade;

#define AREA_SPAWN_SLOT_LIFE        0x10
#define AREA_SPAWN_SLOT_RADIUS      0x100
#define AREA_SPAWN_SLOT_CORE_SHADE  0x40
#define AREA_SPAWN_SLOT_RADIUS_STEP 0x10
/* func_801F44B4 */
void Area_BlackShipDrawSlots(void);

/* The per-image spawn step Area_UpdateSpawn runs between the slot claim and the slot pass. */
#define AREA_SPAWN_TICK Area_BlackShipDrawSlots

/* func_801F3ADC */
void Area_DrawYellowLine(s32* from, s32* to, u8 intensity);

/* Draws the screen fade: advances the timer, takes the next fade colour when the
 * timer reaches its threshold and resets it, then covers the screen with one
 * semi-transparent quad.
 * Area_BlackShipPulseStep and Area_BlackShipPulseReleaseStep draw it; every change must verify both. */
static inline void Area_DrawFadeQuad(void) {
    POLY_G4* prim;

    if (SELF(Actor)->timer++ >= 16) {
        g_BlackShipDimShade = g_BlackShipDimShades[g_BlackShipDimRampIndex];
        SELF(Actor)->timer  = 0;
        if (g_BlackShipDimRampIndex++ != 0) {
            g_BlackShipDimRampIndex = 0;
        }
    }

    AREA_DRAW_DIM_QUAD(2, g_BlackShipDimShade);
}

/* Restarts the area task at mode 1 and resets the fade colour and its ramp index. */
#define AREA_RESET_TASK_TO_MODE1()  \
    SELF(Actor)->timer       = 0;   \
    SELF(Actor)->header.mode = 1;   \
    g_BlackShipDimShade      = 0xF; \
    g_BlackShipDimRampIndex  = 0;

void Area_BlackShipLaunchStart(void);
void Area_BlackShipLaunchGrow(void);
void Area_BlackShipLaunchHold(void);
void Area_BlackShipLaunchRise(void);
void Area_UpdateSpawn(void);
void Area_BlackShipLaunchSparks(void);
void Area_BlackShipLaunchFly(void);
void Area_BlackShipLaunchFlyWait(void);
void Area_ClearActor(void);
void Area_AnswerStartEvent(void);
void Area_BlackShipStartEvent1(void);
/* func_801F46CC */
void Area_AnswerBlackShipRest(void);
/* func_801F477C */
void Area_AnswerBlackShipRoute(void);
void Area_ActorWalkWhileWithinLimit(void);
void Area_AddCameraOffsetY2(void);
void Area_SubCameraOffsetY2(void);
void Area_ResetCameraOffsetY(void);
void Area_SetCellCodes(void);
void Area_BlackShipSetCells1(void);
void Area_BlackShipClearCells2(void);
void Area_BlackShipSetCells2(void);
void Area_ClearCellCodes(void);
void Area_BlackShipSpawnLaunch(void);
/* func_801F4D88 */
void Area_BlackShipUpdateCellScript(void);

enum {
    AREA188_BLACKSHIPSCRIPT14STREAM_SIZE     = 1432,
    AREA188_BLACKSHIPSCRIPTS14_SIZE          = 76,
    AREA188_BLACKSHIPCAMERASCRIPTSTREAM_SIZE = 72,
    AREA188_BLACKSHIPCAMERASCRIPTS_SIZE      = 5,
    AREA188_BLACKSHIPDEFQUADS0_SIZE          = 1960,
    AREA188_AREADEFROWS_SIZE                 = 1,
    AREA188_BLACKSHIPROUTEPOINTS_SIZE        = 20,
    AREA188_BLACKSHIPSTEPS_SIZE              = 14,
    AREA188_BLACKSHIPSETUPCHAINS_SIZE        = 88,
    AREA188_AREASETUPLISTS_SIZE              = 5,
};

void GFX_DrawColorFan(void* position, s32 radius, s32 colors);

#endif
