/* area134: code that recurs in other area overlays. */
#include "area134_13.h"

/* func_801F5114 */
MATCH void Area_SpawnType4AtLeader(void) {
    Area_ClaimPartyActor(0, g_AreaBlackShipAmmoniteLeaderSelections, 4);
}

/* func_801F5194 */
MATCH void Area_AddCameraOffsetX2(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetX      = g_AreaCameraOffsetX + 2;
}

/* func_801F51BC */
MATCH void Area_SubCameraOffsetX2(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetX      = g_AreaCameraOffsetX - 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ResetCameraOffsetX.inc.c"

/* func_801F5200 */
MATCH void Area_SpawnType1AtLeader(void) {
    Area_ClaimPartyActor(0, g_AreaBlackShipAmmoniteActorSelections, 1);
}

/* func_801F5280 */
MATCH void Area_AddCameraOffsetY8(void) {
    u16 count_;

    count_                   = g_AreaCameraOffsetY;
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = (count_ + 8);
}

/* func_801F52A8 */
MATCH void Area_SubCameraOffsetY8(void) {
    u16 count_;

    count_                   = g_AreaCameraOffsetY;
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = (count_ - 8);
}

/* func_801F52D0 */
MATCH void Area_SpawnType3AtMember1(void) {
    Area_ClaimPartyActor(1, g_AreaBlackShipAmmoniteActorSelections, 3);
}

/* func_801F5350 */
MATCH void Area_SpawnType3AtMember2(void) {
    Area_ClaimPartyActor(2, g_AreaBlackShipAmmoniteActorSelections, 3);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* Spawn an actor record at the focus point and copy the work position into it. */
static inline void Area_SpawnActorAtFocus(void) {
    SpawnedActor* slot;
    Actor*        work;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x90;
        slot->header.mode  = 0;
        work               = SELF(Actor);
        WorldPos_Copy(&slot->pos, &work->pos);
    }
}

/* Spawn an actor record of `actor_type` at the focus point without resetting its mode. */
#define AREA_SPAWN_ACTOR_TYPE_AT_FOCUS(actor_type)    \
    SpawnedActor* slot;                               \
    Actor*        work;                               \
    u8            index;                              \
                                                      \
    index = Actor_FindFreeSpawned();                  \
    if (index != GAME_NONE) {                         \
        slot               = &g_SpawnedActors[index]; \
        slot->header.flags = ACTOR_FLAG_IN_USE;       \
        slot->type         = (actor_type);            \
        work               = SELF(Actor);             \
        WorldPos_Copy(&slot->pos, &work->pos);        \
    }

/* func_801F53EC */
MATCH void Area_SpawnType1AtMember1(void) {
    Area_ClaimPartyActor(1, g_AreaBlackShipAmmoniteActorSelections, 1);
}

/* func_801F546C */
MATCH void Area_SpawnType1AtMember2(void) {
    Area_ClaimPartyActor(2, g_AreaBlackShipAmmoniteActorSelections, 1);
}

/* func_801F54EC */
MATCH void Area_BlackShipAmmoniteSpawnActorAtFocus(void) {
    Area_SpawnActorAtFocus();
}

/* func_801F557C */
MATCH void Area_BlackShipAmmoniteSpawnSecondActorAtFocus(void) {
    Area_SpawnActorAtFocus();
}

/* func_801F560C */
MATCH void Area_SpawnType93AtFocus(void){AREA_SPAWN_ACTOR_TYPE_AT_FOCUS(0x93)}

/* func_801F5698 */
MATCH void Area_SpawnType99AtFocus(void) {
    AREA_SPAWN_ACTOR_TYPE_AT_FOCUS(0x99)
}
