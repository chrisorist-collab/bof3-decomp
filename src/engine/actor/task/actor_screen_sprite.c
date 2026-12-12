/* Screen-space sprite effect actors (blink, play-once, fade, drift). */
#include "engine/game/00/game_00.h"

/* func_8019A3B8 */
MATCH void Actor_ScreenSpriteUpdate(void) {
    g_ActorScreenSpriteModeHandlers[SELF(Actor)->header.mode]();
}

/* FAKE: retail reads the screen origin as unsigned halfwords (lhu). */
/* func_8019A3FC */
MATCH void Actor_ScreenSpriteStart(void) {
    Actor* work;
    Actor* other;
    Actor* ptr;
    s32    delta;
    s32    total;

    Area_SceneSelectRecord(0x18);

    ptr             = SELF(Actor);
    ptr->scale_flag = 0;

    work               = SELF(Actor);
    delta              = work->vel.x;
    total              = work->screen_x + delta;
    delta              = work->vel.y;
    work->active_flags = 0;
    work->screen_x     = total;
    total              = (u16)work->screen_y;
    other              = SELF(Actor);
    work->screen_y     = (total - delta);
    other->mirror      = 0;

    work             = SELF(Actor);
    work->draw_layer = 2;

    if (SELF(Actor)->vars[3] == 3) {
        SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        work                 = SELF(Actor);
        work->tint.rgb.flags = 1;
        work                 = SELF(Actor);
        work->tint.delta.b   = -8;
        work->tint.delta.g   = -8;
        work->tint.delta.r   = -8;
        work                 = SELF(Actor);
        work->timer          = 20;
    } else {
        SELF(Actor)->tint.rgb.flags = 0;
        ptr                         = SELF(Actor);
        ptr->tint.rgb.b             = 0;
        ptr->tint.rgb.g             = 0;
        ptr->tint.rgb.r             = 0;
        work                        = SELF(Actor);
        work->timer                 = 16;
    }

    /* Retail leaves other in a1. Omitting it changes the scratchpad base register at +0x20. */
    FAKE_CALL_WITH_EXTRA(Script_Select, other, s_ActorScreenSpriteScripts[SELF(Actor)->vars[3]]);

    SELF(Actor)->header.mode = 1;
}

/* func_8019A53C */
MATCH void Actor_ScreenSpriteTypeUpdate(void) {
    g_ActorScreenSpriteTypeHandlers[SELF(Actor)->vars[3]]();
}

/* func_8019A580 */
MATCH void Actor_ScreenSpriteBlink(void) {
    Actor* work;
    Actor* next;

    work = SELF(Actor);
    work->timer--;
    next = SELF(Actor);
    if (next->timer == 0) {
        next->header.mode++;
        return;
    }
    Script_AnimStepLoop();
    next = SELF(Actor);
    if ((next->timer & 0x4) != 0) {
        if (next->vars[2] == 6) {
            Area_AddActor();
            return;
        }
        Area_AddGridActor();
    }
}

/* func_8019A630 */
MATCH void Actor_ScreenSpritePlayOnce(void) {
    Actor* work;
    Actor* next;

    if (Script_AnimStepOnce() != 0u) {
        work = SELF(Actor);
        work->header.mode++;
    }

    next = SELF(Actor);
    if (next->vars[2] == 6) {
        Area_AddActor();
        return;
    }
    Area_AddGridActor();
}

/* func_8019A6AC */
MATCH void Actor_ScreenSpriteFade(void) {
    Actor* actor;

    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode++;
        return;
    }
    SELF(Actor)->tint.rgb.r -= 6;
    SELF(Actor)->tint.rgb.g -= 6;
    SELF(Actor)->tint.rgb.b -= 6;
    Script_AnimStepLoop();
    actor = SELF(Actor);
    if (actor->vars[2] == 6) {
        if ((actor->timer & 0x1) != 0) {
            actor->screen_y++;
        }
        Area_AddActor();
    } else {
        if ((actor->timer & 0x1) != 0) {
            actor->vel.y--;
        }
        Area_AddGridActor();
    }
}

/* func_8019A7D4 */
MATCH void Actor_ScreenSpriteEnd(void) {
    Actor* work;

    work             = SELF(Actor);
    work->tint.rgb.b = 0;
    work->tint.rgb.g = 0;
    work->tint.rgb.r = 0;
    Actor_Clear();
}

/* func_8019A804 */
MATCH void Actor_ScreenSpriteDriftUpdate(void) {
    g_ActorScreenSpriteDriftModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019A848 */
MATCH void Actor_ScreenSpriteDriftTypeUpdate(void) {
    Actor* work;

    g_ActorScreenSpriteDriftTypeHandlers[SELF(Actor)->vars[3]]();

    work = SELF(Actor);
    work->screen_x += work->vel.x;
    work->screen_y -= work->vel.y;
}
