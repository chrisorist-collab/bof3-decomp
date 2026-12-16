#ifndef OVERLAY_WORLD03_AREA134_13_H
#define OVERLAY_WORLD03_AREA134_13_H

/* The world03/area134/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "sys/exe.h"

/* The row count this overlay clears. */
#define SCRATCH_COLUMN_COUNT              32

#define AREA134_CHASER_ROLL_COUNT         32
#define AREA134_MODE_HANDLER_COUNT        24
#define AREA134_ROW1_MODE_HANDLER_COUNT   24
#define AREA134_CHASER_MODE_HANDLER_COUNT 5
#define AREA134_QUAD_EMITTER_MODE_COUNT   3
#define AREA134_RING_MODE_HANDLER_COUNT   4
#define AREA134_SPIN_MODE_HANDLER_COUNT   4
#define AREA134_RING_SEGMENT_COUNT        4
#define AREA134_ACTOR_SELECTION_COUNT     12

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The game-overlay state bytes the area request paths write. */

extern u8       g_AreaBlackShipAmmoniteChaserRolls[AREA134_CHASER_ROLL_COUNT];
/* The state handler tables the dispatchers index. */
/* D_801F5744 */
extern Callback g_AreaModeHandlers[AREA134_MODE_HANDLER_COUNT];
extern Callback g_AreaBlackShipAmmoniteRow1ModeHandlers[AREA134_ROW1_MODE_HANDLER_COUNT];
extern s32      g_AreaBlackShipAmmoniteQuadEmitterCount;
extern Callback g_AreaBlackShipAmmoniteQuadEmitterModeHandlers[AREA134_QUAD_EMITTER_MODE_COUNT];
extern Callback g_AreaBlackShipAmmoniteRingModeHandlers[AREA134_RING_MODE_HANDLER_COUNT];
extern Callback g_AreaBlackShipAmmoniteSpinModeHandlers[AREA134_SPIN_MODE_HANDLER_COUNT];
/* D_801F5848 */
extern s32      g_AreaBlackShipAmmoniteRingSignsX[AREA134_RING_SEGMENT_COUNT];
/* D_801F5858 */
extern s32      g_AreaBlackShipAmmoniteRingSignsY[AREA134_RING_SEGMENT_COUNT];
/* D_801F5868 */
extern u8       g_AreaBlackShipAmmoniteActorSelections[AREA134_ACTOR_SELECTION_COUNT];
/* D_801F5874 */
extern u8       g_AreaBlackShipAmmoniteLeaderSelections[AREA134_ACTOR_SELECTION_COUNT];

/* The shared work-area reset; the executable map has no name for it yet. */

/* The overlay's gate the request wrapper tests. */

/* The request bytes the selection clear tests. */
/* Steps the given actor's x by a quarter cell four times and returns the work the step
 * replaced; the ten x step functions of this overlay differ only in the actor index and
 * the code they store through the returned pointer. The two y steps loop twice, so they
 * keep their own body. */
static inline u8* Area_AdvanceRow(s32 actor_index) {
    Actor* actor;
    u8*    work;
    s32    i;

    i    = 0;
    work = SELF(u8);
    SELF_SET(&g_Actors[actor_index]);
    actor = &g_Actors[actor_index];
    do {
        actor->pos.x.fixed += 0x4000;
        i++;
    } while ((u8)i < 4);
    return work;
}

/* The party position x the area compares its work position against. */
FAKE_ALIAS_DECL(u8 D_80146110);
FAKE_ALIAS_DECL(u8 D_80146865);
FAKE_ALIAS_DECL(u8 D_80146866);
/* D_80146920 and D_80146954 declared in sys/actor.h. */

/* Returns the area task to the first step of mode 1. */
static inline void Area_EnterMode1(void) {
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = 1;
    ACTOR_CLEAR_STEP();
}

/* Takes mode 0xD once the party leader's x has reached `bound`, else the given mode; `actor` is the task the
 * dispatch visits. The party record goes into the cell through its untyped view, which keeps the write the
 * next one overwrites. A statement macro: the member declares Actor* work. */
#define AREA_SET_MODE_OR_END(actor, bound, next_mode) \
    work = SELF(Actor);                               \
    SELF_SET((actor));                                \
    g_GameState = g_Game.members;                     \
    SELF_SET(work);                                   \
    *(void**)&g_Self = g_Game.members;                \
    SELF_SET(work);                                   \
    if ((bound) >= g_Game.members[0].pos.x.fixed) {   \
        work->header.mode  = 0xD;                     \
        SELF(Actor)->timer = 0;                       \
        return;                                       \
    }                                                 \
    work->header.mode = (next_mode)

/* Claims an actor slot of the given type for party member `member`, at its screen position, and stores the
 * claimed slot in the task's byte 0x0B unless none is free. A statement macro: the member declares u8* work,
 * u8 index, s16 y, s16 x, u8 selection and s32 result. */
#define AREA_CLAIM_MEMBER_SLOT(member, type)                          \
    *(void**)&g_Self = &g_Game.members[member];                       \
    index            = g_PartyFieldOrder[member];                     \
    y                = g_Game.members[member].screen_y.signed_value;  \
    x                = g_Game.members[member].screen_x.signed_value;  \
    selection        = g_AreaBlackShipAmmoniteActorSelections[index]; \
    result           = Actor_ClaimSlot(type, 0, selection, x, y);     \
    if ((u8)result != 0xFF) {                                         \
        work      = SELF(u8);                                         \
        work[0xB] = result;                                           \
    }

/* Counts the work byte 0x09 down and takes the given mode when it reaches zero.
 * The member declares work and timer. */
#define AREA_TICK_MODE_CHANGE(next_mode)        \
    work    = SELF(u8);                         \
    timer   = work[9];                          \
    work[9] = timer + 0xFF;                     \
    if (timer == 0) {                           \
        SELF(Actor)->header.mode = (next_mode); \
    }

void Area_ClearActor(void);
void Area_DoNothing(void);
/* func_801F3440 */
void Area_ChaserResolveEscape(void);
void Area_TurnSpinEffect(void);
void Area_ZubloRingFade(void);
void Area_ZubloRingGrow(void);
void Area_ZubloRingStart(void);

void Area_SpawnType4AtLeader(void);
void Area_AddCameraOffsetX2(void);
void Area_SubCameraOffsetX2(void);
void Area_ResetCameraOffsetX(void);
void Area_SpawnType1AtLeader(void);
void Area_AddCameraOffsetY8(void);
void Area_SubCameraOffsetY8(void);
void Area_SpawnType3AtMember1(void);
void Area_SpawnType3AtMember2(void);
void Area_ResetCameraOffsetY(void);
void Area_SpawnType1AtMember1(void);
void Area_SpawnType1AtMember2(void);
void Area_BlackShipAmmoniteSpawnActorAtFocus(void);
void Area_BlackShipAmmoniteSpawnSecondActorAtFocus(void);
void Area_SpawnType93AtFocus(void);
void Area_SpawnType99AtFocus(void);

/* D_801F5804 */
extern Callback g_AreaBlackShipAmmoniteChaserModeHandlers[AREA134_CHASER_MODE_HANDLER_COUNT];

#endif
