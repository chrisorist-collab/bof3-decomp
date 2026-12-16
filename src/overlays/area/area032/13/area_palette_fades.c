#include "area032_13.h"

/* func_801F3728 */
static void Area_GhostFadeOutStart(void);
/* func_801F378C */
static void Area_GhostFadeOutStep(void);
/* func_801F3844 */
static void Area_GhostFadeInStart(void);
/* func_801F3920 */
static void Area_GhostFadeInStep(void);

/* func_801F363C */
static void Area_AnswerTriggerLeaderScript80(void);
static void UI_MessageClear(void);
static void Area_RunSubStep(void);
static void Area_RunFadeIn(void);
/* func_801F3A78 */
void        Area_SpawnEffect50Layer120(void);
/* func_801F3C18 */
static void Area_SpawnEffect4FLinked(void);
/* func_801F3D28 */
void        Area_SpawnEffect4E(void);
/* func_801F3DCC */
static void Area_SpawnEffect50Layer60(void);

static const Callback g_AreaSubStepHandlers[AREA032_SUB_STEP_COUNT];
static const Callback s_AreaDaunaMineGhostFadeInHandlers[AREA032_GHOST_FADE_STEP_COUNT];

/* Shared code, placed here for link order. */
#include "shared/Actor_FreePaletteFades.inc.c"

/* func_801F363C */
MATCH static void Area_AnswerTriggerLeaderScript80(void) {
    u8* previous;

    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 1) {
        previous = SELF(u8);
        SELF_SET(g_Game.members);
        Script_Select(0x80);
        SELF_SET(previous);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClear.inc.c"

/* func_801F36E4 */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* func_801F3728 */
MATCH static void Area_GhostFadeOutStart(void) {
    u16* counter;
    s32  value;
    u8   flag;
    /* FAKE: pin the reloaded cell pointer to v1 (retail's second
     * g_Self load lands in $v1; allocator picks $v0 without it). */
    FAKE_REG(Actor*, work, "$3");

    Actor_SetSemiTransparent();
    flag                        = 1;
    SELF(Actor)->tint.rgb.flags = flag;
    work                        = SELF(Actor);
    value                       = work->pos.x.fixed;
    work->vars[1]               = flag;
    counter                     = &g_Game.current->u.field.slide_counter;
    value += work->vel.x;
    work->pos.x.fixed = value;
    *counter -= 2;
}

/* func_801F378C */
MATCH static void Area_GhostFadeOutStep(void) {
    Actor* slot;
    u16    counter;

    if ((Area_StepFadeOut(8) & BYTE_MASK) == 0) {
        counter                               = (g_Game.current->u.field.slide_counter - 2);
        slot                                  = SELF(Actor);
        g_Game.current->u.field.slide_counter = counter;
        slot->pos.x.fixed += slot->vel.x;
        return;
    }
    SELF(Actor)->vars[1] = 0;
}

/* func_801F3800 */
MATCH static void Area_RunFadeIn(void) {
    SYS_DISPATCH_BYTE(s_AreaDaunaMineGhostFadeInHandlers, SELF(Actor)->vars[1]);
}

/* func_801F3844 */
MATCH static void Area_GhostFadeInStart(void) {
    /* FAKE: v1 pin keeps slot pointer live; unpinned spills to a1. */
    FAKE_REG(Actor*, work, "v1");
    Actor* slot;
    s32    value;
    Actor* base;

    g_CurrentActor->fade_slot = GFX_PaletteAllocFade(g_Self, 0, 0, 0, 1);
    work                      = SELF(Actor);
    work->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    work = SELF(Actor);
    work->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->tint.rgb.flags = 1;
    slot                        = SELF(Actor);
    slot->tint.delta.b          = -0x80;
    slot->tint.delta.g          = -0x80;
    slot->tint.delta.r          = -0x80;
    work                        = SELF(Actor);
    value                       = 0x2000;
    work->vel.x                 = value;
    value                       = work->pos.x.fixed;
    work->vars[1]               = 1;
    base                        = g_CurrentActor;
    work->pos.x.fixed           = value + 0x2000;
    base->script_cursor -= 2;
}

/* func_801F3920 */
MATCH static void Area_GhostFadeInStep(void) {
    Actor* work;
    Actor* slot;

    if (SELF(Actor)->tint.delta.r < -0x40) {
        SELF(Actor)->tint.delta.r += 4;
    }
    if (SELF(Actor)->tint.delta.g < -0x40) {
        SELF(Actor)->tint.delta.g += 4;
    }
    if (SELF(Actor)->tint.delta.b < -0x40) {
        SELF(Actor)->tint.delta.b += 4;
    }
    work = SELF(Actor);
    if ((work->tint.raw & ~0xFF) == 0xC0C0C000) {
        GFX_PaletteFreeFade(g_CurrentActor->fade_slot);
        SELF(Actor)->header.flags   = (SELF(Actor)->header.flags & 0xDF);
        SELF(Actor)->tint.rgb.flags = 0;
        slot                        = SELF(Actor);
        slot->tint.delta.b          = 0;
        slot->tint.delta.g          = 0;
        slot->tint.delta.r          = 0;
        SELF(Actor)->vars[1]        = 0;
        g_CurrentActor->move_mode   = 2;
    } else {
        work->pos.x.fixed += work->vel.x;
        g_CurrentActor->script_cursor -= 2;
    }
}

/* Original passes no mode argument; declared arg-less to match. */

/* func_801F3A78 */
MATCH void Area_SpawnEffect50Layer120(void) {
    u8 index;

    index                    = Actor_FindFreeSpawned();
    SELF(Actor)->param.value = index;
    if (SELF(Actor)->param.value == GAME_NONE) {
        return;
    }
    g_SpawnedActors[SELF(Actor)->param.value].header.flags = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[SELF(Actor)->param.value].type         = 0x50;
    g_SpawnedActors[SELF(Actor)->param.value].area_slot    = SELF(Actor)->direction;
    g_SpawnedActors[SELF(Actor)->param.value].pos.x.fixed  = SELF(Actor)->pos.x.fixed;
    g_SpawnedActors[SELF(Actor)->param.value].pos.y.fixed  = SELF(Actor)->pos.y.fixed + 0x4000;
    g_SpawnedActors[SELF(Actor)->param.value].pos.z.fixed  = SELF(Actor)->pos.z.fixed + 0x01000000;
    g_SpawnedActors[SELF(Actor)->param.value].layer        = 0x78;
}

/* func_801F3C18 */
MATCH static void Area_SpawnEffect4FLinked(void) {
    u8 slot;

    slot                     = Actor_FindFreeSpawned();
    SELF(Actor)->param.value = slot;
    if (SELF(Actor)->param.value != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.value].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.value].type         = 0x4F;
        g_SpawnedActors[SELF(Actor)->param.value].link         = g_CurrentActor - g_Actors;
    }
}

/* func_801F3D28 */
MATCH void Area_SpawnEffect4E(void) {
    u8 slot;

    slot                     = Actor_FindFreeSpawned();
    SELF(Actor)->param.value = slot;
    if (SELF(Actor)->param.value != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.value].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.value].type         = 0x4E;
    }
}

/* Original passes no mode argument; declared arg-less to match. */

/* func_801F3DCC */
MATCH static void Area_SpawnEffect50Layer60(void) {
    u8 index;

    index                    = Actor_FindFreeSpawned();
    SELF(Actor)->param.value = index;
    if (SELF(Actor)->param.value == GAME_NONE) {
        return;
    }
    g_SpawnedActors[SELF(Actor)->param.value].header.flags = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[SELF(Actor)->param.value].type         = 0x50;
    g_SpawnedActors[SELF(Actor)->param.value].area_slot    = SELF(Actor)->direction;
    g_SpawnedActors[SELF(Actor)->param.value].pos.x.fixed  = SELF(Actor)->pos.x.fixed;
    g_SpawnedActors[SELF(Actor)->param.value].pos.y.fixed  = SELF(Actor)->pos.y.fixed + COORD_HALF;
    g_SpawnedActors[SELF(Actor)->param.value].pos.z.fixed  = SELF(Actor)->pos.z.fixed + 0x01000000;
    g_SpawnedActors[SELF(Actor)->param.value].layer        = 0x3C;
}

/* The area actor's mode handlers; the records of the area032_13 script block point at it. */
static const Callback s_AreaActorModeHandlers[AREA032_ACTOR_MODE_COUNT] = {
    Area_AnswerTriggerLeaderScript80, UI_MessageClear,          Area_RunSubStep,    Area_RunFadeIn,
    Area_SpawnEffect50Layer120,       Area_SpawnEffect4FLinked, Area_SpawnEffect4E, Area_SpawnEffect50Layer60,
};
/* D_801F48BC */
const AreaLoad g_AreaLoad = {
    (void*)g_AreaDaunaMineSetupStream,
    NULL,
    (void*)g_AreaDefRows,
    NULL,
    (void*)g_AreaDaunaMineScripts,
    (u8**)g_AreaDaunaMineScripts14,
    (void*)&g_AreaDaunaMineScripts14[4],
    (u8**)g_AreaDaunaMineCameraScripts,
    (u8*)g_AreaDaunaMineExits,
    NULL,
    NULL,
    NULL,
    8,
    0,
    0,
    0,
    (Callback*)s_AreaActorModeHandlers,
    NULL,
    (void*)&s_AreaActorModeHandlers[2],
    NULL,
};

/* Handlers selected by work byte +0x04. */
/* D_801F4900 */
static const Callback g_AreaSubStepHandlers[AREA032_SUB_STEP_COUNT] = {
    Area_GhostFadeOutStart,
    Area_GhostFadeOutStep,
};
static const Callback s_AreaDaunaMineGhostFadeInHandlers[AREA032_GHOST_FADE_STEP_COUNT] = {
    Area_GhostFadeInStart,
    Area_GhostFadeInStep,
};
