/* area134: code that recurs in other area overlays. */
#include "area134_13.h"

/* func_801F5114 */
MATCH void Area_SpawnType4AtLeader(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET((u8*)g_Game.members);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][0];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = g_AreaBlackShipAmmoniteChaserRolls[0x150u + index];
    result    = Actor_ClaimSlot(4, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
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
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET((u8*)g_Game.members);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][0];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = g_AreaBlackShipAmmoniteChaserRolls[0x144u + index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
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
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    AREA_CLAIM_MEMBER_SLOT(1, 3);
}

/* func_801F5350 */
MATCH void Area_SpawnType3AtMember2(void) {
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    AREA_CLAIM_MEMBER_SLOT(2, 3);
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

/* func_801F53EC */
MATCH void Area_SpawnType1AtMember1(void) {
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    AREA_CLAIM_MEMBER_SLOT(1, 1);
}

/* func_801F546C */
MATCH void Area_SpawnType1AtMember2(void) {
    u8* work;
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    AREA_CLAIM_MEMBER_SLOT(2, 1);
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
MATCH void Area_SpawnType93AtFocus(void) {
    SpawnedActor* slot;
    Actor*        work;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x93;
        work               = SELF(Actor);
        WorldPos_Copy(&slot->pos, &work->pos);
    }
}

/* func_801F5698 */
MATCH void Area_SpawnType99AtFocus(void) {
    SpawnedActor* slot;
    Actor*        work;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x99;
        work               = SELF(Actor);
        WorldPos_Copy(&slot->pos, &work->pos);
    }
}
