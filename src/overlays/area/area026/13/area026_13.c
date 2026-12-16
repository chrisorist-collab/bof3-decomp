/* area026: one source file; the bytes show no boundary inside this image. */
#include "area026_13.h"
#include "hooks/mods.h"

#define AREA026_SPIN_EFFECT_MODE_HANDLERS_COUNT 4
#define AREA026_RING_SIGNS_X_COUNT              4
#define AREA026_RING_SIGNS_Y_COUNT              4
#define AREA026_ANSWER_SCRIPT_MESSAGES_COUNT    2
#define AREA026_EMOTION_HEIGHTS_BYTES           4
#define AREA026_SCRATCH_BYTES                   32

static void Area_DrawSpinRing(s32* center, s32 radius);
static void Area_ZubloRingDrawSegment(s32* center, s32 radius, u16 angle, s32 offset_x, s32 offset_y);

/* Defined at their addresses after the functions. */
static const Callback s_SpinEffectModeHandlers[AREA026_SPIN_EFFECT_MODE_HANDLERS_COUNT];
static const s32      s_AreaRingSignsX[AREA026_RING_SIGNS_X_COUNT];
static const s32      s_AreaRingSignsY[AREA026_RING_SIGNS_Y_COUNT];
static u16            g_AreaAnswerScriptMessages[AREA026_ANSWER_SCRIPT_MESSAGES_COUNT];
static u8             s_AreaEmotionHeights[AREA026_EMOTION_HEIGHTS_BYTES];

/* func_801F2C04 */
MATCH static void Area_UpdateSpinEffect(void) {
    SYS_DISPATCH_BYTE(s_SpinEffectModeHandlers, SELF(Actor)->header.mode);
}

/* `work2` re-reads the slot so each site emits its own address load;
 * both pointers denote the same object. */
/* func_801F2C48 */
MATCH static void Area_StartSpinEffect(void) {
    Actor* work;
    Actor* work2;
    s32    v0;
    s32    v1;
    s32    v2;

    work          = SELF(Actor);
    v0            = work->pos.x.fixed;
    v1            = work->pos.y.fixed;
    v2            = work->pos.z.fixed;
    work->timer   = 10;
    work2         = SELF(Actor);
    work->args[1] = 0;
    work->vel.x   = v0;
    work->vel.y   = v1;
    work->vel.z   = v2;
    work2->header.mode++;
}

/* `work2`/`work3` re-read the slot so each site emits its own address
 * load; all pointers denote the same object. */
/* func_801F2C94 */
MATCH static void Area_TurnSpinEffect(void) {
    Actor* work;
    Actor* work2;
    Actor* work3;
    u8     count;

    work = SELF(Actor);
    Area_DrawSpinRing(&work->vel.x, work->args[1]);
    work2 = SELF(Actor);
    work->args[1] += 0x1199;
    count        = (work2->timer - 1);
    work2->timer = count;
    if (count == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 13));
        work3 = SELF(Actor);
        work3->header.mode++;
    }
}

/* func_801F2D1C */
MATCH static void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F2D3C */
MATCH static void Area_SpinClearActor(void) {
    Actor_Clear();
}

/* The table pointers must stay non-const: the original build reads them
 * through writable pointers, which keeps the outgoing 5th argument store
 * ordered before the table loads. */
/* func_801F2D5C */
MATCH static void Area_DrawSpinRing(s32* center, s32 radius) {
    u8   scratch[AREA026_SCRATCH_BYTES];
    s32* signs_x;
    s32* signs_y;
    s32  i;
    s32  table_index;

    Camera_SetMatrix(scratch);
    i       = 0;
    signs_x = (s32*)s_AreaRingSignsX;
    signs_y = (s32*)s_AreaRingSignsY;
    do {
        table_index = i & BYTE_MASK;
        Area_ZubloRingDrawSegment(center, radius, (table_index << 10), signs_x[table_index], signs_y[table_index]);
        i += 1;
    } while (((i & BYTE_MASK)) < 4u);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ZubloRingDrawSegment.inc.c"

/* func_801F300C */
MATCH void Area_AnswerPickMessageScript(void) {
    s8 state;

    state                    = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaAnswerScriptMessages[state];
    switch (state) {
        case 0:
            g_ScriptVars[0] = 0xBE;
            break;
        case 1:
            g_ScriptVars[0] = 0xBF;
            break;
        default:
            return;
    }
}

/* func_801F305C */
MATCH void UI_MessageAnswerSelectValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 0x08, 0x0F);
}

/* func_801F309C */
MATCH void Area_SwitchGuardWatchY(void) {
    SYS_SetFlag(g_SceneFlags, 41u);
    SYS_ClearFlag(g_SceneFlags, 40u);
}

/* func_801F30D4 */
MATCH void Area_DisableGuardWatchY(void) {
    SYS_ClearFlag(g_SceneFlags, 41u);
}

/* func_801F30FC */
MATCH void Area_EnableGuardWatchX(void) {
    SYS_SetFlag(g_SceneFlags, 40u);
}

/* func_801F3124 */
MATCH void Area_DisableGuardWatchX(void) {
    SYS_ClearFlag(g_SceneFlags, 40u);
}

/* func_801F314C */
MATCH void Area_EnablePatrolWatchX(void) {
    SYS_SetFlag(g_SceneFlags, 43u);
}

/* func_801F3174 */
MATCH void Area_DisablePatrolWatchX(void) {
    SYS_ClearFlag(g_SceneFlags, 43u);
}

/* func_801F319C */
MATCH void Area_EnablePatrolWatchY(void) {
    SYS_SetFlag(g_SceneFlags, 44u);
}

/* func_801F31C4 */
MATCH void Area_DisablePatrolWatchY(void) {
    SYS_ClearFlag(g_SceneFlags, 44u);
}

/* func_801F31EC */
MATCH void Area_GiveEgg(void) {
    Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_EGG,
             HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_VITAL, VITAL_ITEM_EGG), 0);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    SYS_SetFlag(g_SceneFlags, 51u);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

/* func_801F3280 */
MATCH void Area_ResetCameraBGM(void) {
    g_AreaCameraOffsetY      = 0;
    g_AreaCameraRefreshCount = 2;
    SND_SeqStop(0u, 0);
}

/* Slot re-read per site so each emits its own address load. */
/* func_801F32B8 */
MATCH void Area_SpawnEmotionIcon(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET((Actor*)g_Game.members);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][0];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = s_AreaEmotionHeights[index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != GAME_NONE) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F3338 */
MATCH void Area_DisableGateWatch(void) {
    SYS_SetFlag(g_SceneFlags, 46u);
}

/* Original sets no mode argument (etc/game/00 revision ignores it); declared
 * arg-less to match. Table is the etc/game/00 SpawnedActor table. */

/* func_801F3360 */
MATCH void Area_SpawnSpinEffect(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0x33;
    slot->pos.x.fixed  = TO_COORD(7);
    slot->pos.y.fixed  = TO_COORD(6) + COORD_HALF;
    slot->pos.z.fixed  = (Area_HeightSample(slot->pos.x.fixed, TO_COORD(6) + COORD_HALF) << 0x10);
}

/* Dispatch handlers, indexed by work byte +0x01. */
static const Callback s_SpinEffectModeHandlers[AREA026_SPIN_EFFECT_MODE_HANDLERS_COUNT] = {
    Area_StartSpinEffect,
    Area_TurnSpinEffect,
    Area_ClearActor,
    Area_SpinClearActor,
};

/* Per-effect signed deltas passed to Area_ZubloRingDrawSegment. */
/* D_801F33FC */
static const s32 s_AreaRingSignsX[AREA026_RING_SIGNS_X_COUNT] = {1, -1, -1, 1};
/* D_801F340C */
static const s32 s_AreaRingSignsY[AREA026_RING_SIGNS_Y_COUNT] = {1, 1, -1, -1};

/* Variable-length script records; no reader names a field, so the block stays a byte array. */

/* Request codes for state 0/1, and the party-order byte table. */
/* D_801F4CDC */
static u16 g_AreaAnswerScriptMessages[AREA026_ANSWER_SCRIPT_MESSAGES_COUNT] = {0x0031, 0xFFFF};
/* D_801F4CE0 */
static u8  s_AreaEmotionHeights[AREA026_EMOTION_HEIGHTS_BYTES]              = {0x1C, 0x00, 0x00, 0x1C};

/* Last payload byte; no reader in this target. */
/* D_801F4CE4 */
u8 g_AreaMcNeilCourtyardTailByte = 0x30;
