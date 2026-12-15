/* The scene actor spawn and the toss spawn. */
#include "engine/game/00/game_00.h"

static s8 Actor_ScaleScreenYOffset(void);

/* The slot scanner is entered with a0 still holding the caller's argument, so it is reached through a K&R declaration rather than its typed prototype. */

/* func_801ADAC0 */
MATCH void Actor_SpawnSceneActor(s8 actor_slot) {
    s8 offset;

    SELF(Actor)->param.value = Actor_FindFreeSpawned();
    if (SELF(Actor)->param.value != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 0x19;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot    = actor_slot;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].vx           = 0;
        offset                                                      = Actor_ScaleScreenYOffset();
        g_SpawnedActors[SELF(Actor)->param.actor_slot].selection    = offset + 0x28;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.y.fixed  = SELF(Actor)->pos.y.fixed;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.z.fixed  = SELF(Actor)->pos.z.fixed;
    }
}

/* func_801ADC98 */
MATCH static s8 Actor_ScaleScreenYOffset(void) {
    s8 unit;
    s8 scaled;

    unit   = (s8)(LOBU(SELF(Actor)->screen_y) - ((u8*)&g_Game.members[0].screen_y)[0]) / 28;
    scaled = unit < 0 ? unit << 2 : unit;
    return scaled;
}

/* K&R call forwards a0 untouched to the callee. */

/* func_801ADCF4 */
/* Spawns a type 0x32 actor that starts on the actor in the given slot. */
/* func_801ADCF4 */
MATCH void Actor_SpawnToss(u8 source_slot) {
    SELF(Actor)->param.value = Actor_FindFreeSpawned();
    if (SELF(Actor)->param.value != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 0x32;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot    = source_slot;
    }
}
