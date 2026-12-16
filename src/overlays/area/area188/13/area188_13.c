/* area188: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area188_13.h"

#define AREA188_BLACK_SHIP_PULSE_MODE_HANDLERS_COUNT         2
#define AREA188_BLACK_SHIP_PULSE_RELEASE_MODE_HANDLERS_COUNT 2

void GFX_DrawColorFan(void* position, s32 radius, s32 colors);

/* func_801F2C3C */
MATCH static void Area_BlackShipDrawShadeSub(void) {
    POLY_G4* prim;

    AREA_DRAW_DIM_QUAD(2, 0);
}

/* func_801F2D18 */
MATCH static void Area_BlackShipDrawShadeSubUntilCue(void) {
    POLY_G4* prim;

    AREA_DRAW_DIM_QUAD(2, 0);

    if (g_ScriptVars[0] == 1) {
        Actor_Clear();
    }
}

/* func_801F2E10 */
MATCH static void Area_BlackShipDrawShadeHalf(void) {
    POLY_G4* prim;

    AREA_DRAW_DIM_QUAD(0, 0);
}

/* func_801F2EEC */
MATCH static void Area_BlackShipPulseUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipPulseModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2F30 */
MATCH static void Area_BlackShipPulseStart(void) {
    AREA_RESET_TASK_TO_MODE1();
}

/* func_801F2F6C */
MATCH static void Area_BlackShipPulseStep(void) {
    Area_DrawFadeQuad();
}

/* func_801F30C8 */
MATCH static void Area_BlackShipPulseReleaseUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipPulseReleaseModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F310C */
MATCH static void Area_BlackShipPulseReleaseStart(void) {
    AREA_RESET_TASK_TO_MODE1();
}

/* func_801F3148 */
MATCH static void Area_BlackShipPulseReleaseStep(void) {
    Area_DrawFadeQuad();
    if (g_ScriptVars[0] == 4) {
        Actor_Clear();
    }
}

/* func_801F32C0 */
MATCH static void Area_BlackShipLaunchUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipLaunchHandlers, SELF(Actor)->header.mode);
}

/* func_801F3304 */
MATCH void Area_BlackShipLaunchStart(void) {
    AREA_BURST_LAUNCH_START();
}

/* func_801F3368 */
MATCH void Area_BlackShipLaunchGrow(void) {
    u16 screen_x;
    u8  mode;

    screen_x              = SELF(Actor)->screen_x + 0x20;
    SELF(Actor)->screen_x = screen_x;
    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)screen_x, 6);
    ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->timer = 128;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x14));
    }
}

/* func_801F3400 */
MATCH void Area_BlackShipLaunchHold(void) {
    u8 mode;

    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)SELF(Actor)->screen_x, 6);
    ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.mode += 1;
    }
}

#include "overlays/area/shared/Area_BurstRiseStep.inc.c"

/* func_801F3484 */
MATCH void Area_BlackShipLaunchRise(void) {
    Area_BurstRiseStep(EMI_SE_ID(SND_BANK_AREA, 0x15));
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SpawnUpdate.inc.c"

/* func_801F364C */
MATCH void Area_BlackShipLaunchSparks(void) {
    AREA_SPAWN_SLOT_STEP(Area_BlackShipDrawSlots);
}

/* func_801F36C4 */
MATCH void Area_BlackShipLaunchFly(void) {
    Actor* task;
    u8     frame;
    u8     remaining;

    frame                = SELF(Actor)->vars[3];
    SELF(Actor)->vars[3] = frame + 1;
    if (!(frame & 3)) {
        Area_ClaimSpawnSlot();
    }
    Area_UpdateSpawnSlots();
    AREA_SPAWN_TICK();
    Area_DrawYellowLine(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, 0x40);
    task = SELF(Actor);
    task->vel.x -= 0x800;
    task->vel.y -= 0x200;
    task->args[0] += task->vel.x;
    task->vars[0] -= 4;
    task->args[1] += task->vel.y;
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F37CC */
MATCH void Area_BlackShipLaunchFlyWait(void) {
    u8 mode;
    u8 count;

    count                = SELF(Actor)->vars[3];
    SELF(Actor)->vars[3] = count + 1;
    if (!(count & 0x3)) {
        Area_ClaimSpawnSlot();
    }
    Area_UpdateSpawnSlots();
    Area_BlackShipDrawSlots();
    Area_DrawYellowLine(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, 0x40);
    if (*g_ScriptVars == 3) {
        if (SELF(Actor)->timer == 16) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x16));
        }
        ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
        if (!(mode & BYTE_MASK)) {
            SELF(Actor)->vars[0] = 0x80;
            SELF(Actor)->header.mode += 1;
        }
    }
}

/* func_801F38C0 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawRadialLight.inc.c"

/* Draws a fan of colored triangles. */
/* func_801F38E0 */
MATCH void GFX_DrawColorFan(void* position, s32 radius, s32 colors) {
    Area_DrawRadialLight(position, radius, colors, 5);
}

/* D_801F4DF4 */
PORT(const)
Callback g_AreaBlackShipPulseModeHandlers[AREA188_BLACK_SHIP_PULSE_MODE_HANDLERS_COUNT] = {Area_BlackShipPulseStart,
                                                                                           Area_BlackShipPulseStep};
/* D_801F4DFC */
PORT(const)
Callback g_AreaBlackShipPulseReleaseModeHandlers[AREA188_BLACK_SHIP_PULSE_RELEASE_MODE_HANDLERS_COUNT] = {
    Area_BlackShipPulseReleaseStart, Area_BlackShipPulseReleaseStep};
