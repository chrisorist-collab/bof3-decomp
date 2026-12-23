#include "magic145_03.h"

#define BMAGIC_NOTING_QUAD_STEP_COUNT 3

static PORT(const) Callback g_BMagicNotingQuadStepHandlers[BMAGIC_NOTING_QUAD_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_NotingStart(void) {
    u8           i;
    u8           slot;
    PartyMember* work;
    u16*         dest;
    u16*         src;

    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 3; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 108);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = i * 4 + 1;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    /* Copies colours 1 to 15 of CLUT 1 of arena palette row 26 into the work copy with STP set, then clears colour 0. */
    i    = 1;
    dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (; i < 16; i++) {
        dest[i + 32] = src[i + 32] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][AREA_PALETTE_UNIT / sizeof(u16)] = 0;
    g_GfxPalettePending                                                           = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_NextStepOnZeroTick.inc.c"

#include "shared/Effect_PlayOnce.inc.c"

/* func_801EEE2C */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEE70 */
MATCH void BMagic_NotingQuadUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(g_BMagicNotingQuadStepHandlers, Effect_DrawTexturedQuad)}

/* func_801EEEE8 */
MATCH static void BMagic_NotingQuadPlace(void) {
    PartyMember* actor;
    PartyMember* member;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        actor                     = g_Battle.selected_actor;
        SELF(PartyMember)->facing = actor->facing;
        member                    = SELF(PartyMember);
        member->vars[0]           = g_BMagicNotingCasterQuadOffsets[member->param.timer].x;
        member->vars[1]           = g_BMagicNotingCasterQuadOffsets[member->param.timer].y;
        Effect_RotatePosition(member);
        SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed =
            actor->pos.z.fixed + g_BMagicNotingCasterQuadOffsets[SELF(PartyMember)->param.timer].z;
        Battle_ProjectRange();
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpTimersByTwoNextStep.inc.c"

/* func_801EF0A0 */
MATCH static void Effect_CountDownTimer(void) {
    BMagic_CountDownEffectTimer(1);
}

#include "overlays/bmagic/shared/Effect_DrawTexturedQuad.inc.c"

/* D_801EF414 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_NotingQuadUpdate};

/* D_801EF418 */
static PORT(const) Callback g_BMagicNotingQuadStepHandlers[BMAGIC_NOTING_QUAD_STEP_COUNT] = {
    BMagic_NotingQuadPlace, Effect_CountUpTimersByTwoNextStep, Effect_CountDownTimer};

/* D_801EF424 */
Vec3S32 g_BMagicNotingCasterQuadOffsets[BMAGIC_NOTING_CASTER_QUAD_OFFSET_COUNT] ALIGNED(4) = {
    {0, 0,      0       },
    {0, 32768,  8388608 },
    {0, -32768, 16777216}
};
