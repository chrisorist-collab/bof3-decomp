/* The actor velocity clear and move. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

#include "shared/Actor_ClearVelocity.inc.c"

/* func_801C57B4 */
MATCH void Actor_Move(void) {
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
}

/* func_801C57F4 */
MATCH void Actor_UpdateScrollMode(void) {
    SYS_DISPATCH_BYTE(g_AreaScrollModeHandlers, g_AreaScrollMode);
}

/* func_801C5830 */
MATCH void Actor_ScrollModeIdle(void) {
}

/* func_801C5838 */
MATCH void Actor_UpdateScrollStep(void) {
    SYS_DISPATCH_BYTE(g_AreaScrollStepHandlers, g_AreaScrollStep);
}

/* func_801C5874 */
MATCH void Actor_ScrollScriptStep(void) {
    s32*          px;
    s32*          py;
    ScriptStream* list;
    ScriptStream  target;
    u8            sel;
    s32           dx;
    s32           dy;
    s32           range;
    s32           step;

    if (g_ScrollActor.script_state.wait_timer != 0) {
        g_ScrollActor.script_state.wait_timer -= 1;
        return;
    }
    list   = ((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->camera_scripts;
    target = list[g_ScrollActor.script_state.script_index];
    SELF_SET(&g_ScrollActor);
    sel                          = Script_Run(&g_ScrollActor.script_state, target);
    g_ScrollActor.base.direction = sel;
    if (g_ScrollActor.script_state.flags & 0x8) {
        g_ScrollActor.script_state.flags &= 0xF7;
        g_AreaScrollMode                     = 0;
        g_AreaScrollStep                     = 0;
        g_ScrollActor.base.vars[0]           = 0;
        g_ScrollActor.script_state.move_mode = 3;
        return;
    }
    if (sel == GAME_NONE) {
        if (g_ScrollActor.script_state.flags & 0x4) {
            px    = &g_AreaScrollTargetX;
            py    = &g_AreaScrollTargetY;
            dx    = *px - g_PartyX;
            dy    = *py - g_PartyY;
            range = ABS(dx);
            CLAMP_MIN(range, ABS(dy));
            if (range == 0) {
                g_ScrollActor.script_state.flags &= 0xFB;
            } else {
                range *= 2;
                g_AreaCameraSpeed = (g_RouteSpeedScale[g_ScrollActor.script_state.move_mode] * 8);
                step = Seam_SafeDiv(g_ScrollActor.base.pos.z.fixed -
                                        TO_COORD(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY)),
                                    Seam_SafeDiv(0x80, g_AreaCameraSpeed) * (range >> 16));
                g_AreaCameraHeightDelta  = 0;
                g_AreaScrollStep         = 3;
                g_ScrollHeight           = g_AreaCameraHeight;
                *px                      = g_PartyX;
                *py                      = g_PartyY;
                g_ScrollActor.base.vel.z = step;
                return;
            }
        } else {
            g_AreaScrollTargetX = g_PartyX;
            g_AreaScrollTargetY = g_PartyY;
            Area_InitMapRenderer();
            g_ScrollActor.base.direction = 0;
        }
    } else {
        if (g_ScrollActor.script_state.flags & 0x20) {
            g_AreaScrollStep = 2;
            return;
        }
        if (g_ScrollActor.script_state.flags & 0x80) {
            g_AreaScrollStep = 4;
            return;
        }
        if (g_ScrollActor.script_state.steps != 0) {
            g_ScrollActor.base.pos.z.fixed += g_ScrollActor.base.vel.z;
            /* FAKE: barrier keeps argument load below the store. */
            FAKE_ORDER_FENCE();
            Area_ScrollAdvance(g_ScrollHeight);
            g_AreaScrollStep = 1;
            return;
        }
    }
    g_AreaScrollStep = 0;
}

/* func_801C5BB8 */
MATCH void Actor_ScrollStepPan(void) {
    u8*  flags;
    s32* pos_z;

    if (g_AreaCameraMoving == 0) {
        flags = &g_ScrollActor.script_state.flags;
        if ((*flags & 0x40) == 0) {
            Area_ScrollAdvance(Area_HeightSample(g_AreaCamera.scroll_x.fixed, g_AreaCamera.scroll_y.fixed));
        }
        g_ScrollActor.script_state.steps = 0;
        g_AreaScrollStep                 = 0;
        *flags &= 0xBF;
        Actor_ScrollScriptStep();
    } else {
        pos_z = &g_PartyPos.z.fixed;
        *pos_z += g_ScrollActor.base.vel.z;
        Area_ScrollAdvance(COORD_INT(g_PartyPos.z));
    }
}

/* func_801C5C7C */
MATCH void Actor_ScrollStepWaitMessage(void) {
    u8* flags;

    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        flags            = &g_ScrollActor.script_state.flags;
        g_AreaScrollStep = 0;
        *flags &= 0xDF;
    }
}

/* func_801C5CB4 */
MATCH void Actor_ScrollStepRamp(void) {
    u8* addr;
    u8  val;

    if (g_AreaCameraMoving == 0) {
        Area_ScrollAdvance(Area_HeightSample(g_AreaCamera.scroll_x.fixed, g_AreaCamera.scroll_y.fixed));
        addr                         = &g_ScrollActor.script_state.flags;
        val                          = *addr;
        g_ScrollActor.base.vel.z     = 0;
        g_ScrollActor.base.direction = 0;
        g_AreaScrollStep             = 0;
        *addr                        = (val & 0xFB);
        return;
    }
    if (g_ScrollActor.base.vel.z != 0) {
        g_ScrollActor.base.pos.z.fixed += g_ScrollActor.base.vel.z;
        /* Overlap view: upper half of s32 D_80143F84; sibling TU uses both views. */
        Area_ScrollAdvance(HIH(g_ScrollActor.base.pos.z.fixed));
    }
}

/* func_801C5D68 */
MATCH void Actor_ScrollStepCount(void) {
    s16 height;
    u8* counter;

    counter = &g_ScrollActor.base.timer;
    if (*counter != 0) {
        height         = g_ScrollHeight + g_ScrollActor.base.vel.z;
        g_ScrollHeight = height;
        Area_ScrollAdvance(height);
        (*counter)--;
        return;
    }
    g_AreaScrollStep = 0;
    g_ScrollActor.script_state.flags &= 0x7F;
}
