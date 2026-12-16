/* area099: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area099_13.h"

/* func_801F2C08 */
MATCH static void Area_RefreshCameraOffsetZ(void) {
    u16 value;

    g_AreaCameraOffsetZ      = value;
    g_AreaCameraRefreshCount = 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ResetCameraOffsetZ.inc.c"

/* func_801F2C40 */
MATCH void Area_StartTurnScript(void) {
    u8 slot;

    if (!(SELF(Actor)->direction & 0x1)) {
        SELF(Actor)->direction = (SELF(Actor)->direction - 1) & 0x7;
    }
    SND_PlaySectionSE(SELF(Actor)->script_section);
    Script_Request(((SELF(Actor)->direction - 1) / 2) + 0x42);
    g_Game.current->u.field.flags |= 0x40;
    slot                          = Actor_FindFreeSpawned();
    SELF(Actor)->param.actor_slot = slot;
    if (SELF(Actor)->param.actor_slot != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 0x1B;
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2D68 */
MATCH void Area_RiseUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaRiseHandlers, SELF(Actor)->vars[1]);
}

/* func_801F2DAC */
MATCH void Area_RiseStart(void) {
    SELF(Actor)->counter = 0x48;
    SELF(Actor)->vars[1] = 1;
    g_CurrentActor->script_cursor -= 2;
}

/* func_801F2DEC */
MATCH void Area_RiseStep(void) {
    Actor* actor;

    actor = SELF(Actor);
    if (actor->counter != 0) {
        actor->pos.y.fixed -= g_AreaMountBoumoreRiseOffsets[actor->counter & 0xF] << 11;
        actor->counter--;
        g_CurrentActor->script_cursor -= 2;
    } else {
        actor->vars[1] = 0;
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2E58 */
MATCH void Area_HopUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHopHandlers, SELF(Actor)->vars[1]);
}
