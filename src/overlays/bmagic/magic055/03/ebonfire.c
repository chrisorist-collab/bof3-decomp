#include "magic055_03.h"

static void BMagic_RingBandDraw(void);

#include "overlays/bmagic/shared/Effect_DrawActor.inc.c"

/* Task mode 0: copies the selected actor's facing and position into the task, starts BMAGIC_RING_COUNT ring bands, queues the selection sound and applies the damage flags. */
/* func_801EECCC */
MATCH void BMagic_RingStart(void) {
    u32          i;
    u8           slot;
    s8           delay;
    PartyMember* actor;
    PartyMember* task;
    PartyMember* work;
    u16*         src;
    u16*         dest;

    actor                     = g_Battle.selected_actor;
    SELF(PartyMember)->facing = actor->facing;
    task                      = SELF(PartyMember);
    WorldPos_Copy(&task->pos, &actor->pos);
    task->param.timer = 0;
    for (i = 0, delay = BMAGIC_RING_FIRST_DELAY; i < BMAGIC_RING_COUNT; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_EBONFIRE);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].arg.count    = delay;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
        delay += BMAGIC_RING_STAGGER;
    }
    i    = 1;
    dest = &g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][1];
    src  = &g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][1];
    for (; i < 16; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = 0;
    g_GfxPalettePending                             = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
    SELF(PartyMember)->arg.count = 1;
    SELF(PartyMember)->timer     = 1;
    SELF(PartyMember)->header.mode += 1;
}

#include "overlays/bmagic/shared/BMagic_RingLife.inc.c"

/* func_801EEFFC */
#include "overlays/bmagic/shared/BMagic_RingBand.inc.c"

/* func_801EEFFC */

/* func_801EF240 */
MATCH static void BMagic_RingBandDraw(void) {
    POLY_GT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       tpage;
    s32       x;
    s32       y;
    s32       phase;

    BMAGIC_DRAW_RING_BAND(TPAGE_ABR_SUB);
}

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

#include "overlays/bmagic/shared/BMagic_RingDraw.inc.c"
