/* magic115: one source file; the bytes show no boundary inside this image. */
#include "magic115_03.h"

static Callback s_BMagicRemedyOrbitHandlers[BMAGIC_REMEDY_STEP_COUNT];
static Callback s_BMagicRemedyMoteHandlers[BMAGIC_REMEDY_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_UpdateStepHandlers.inc.c"

/* func_801EEC80 */
MATCH void BMagic_RemedyStart(void) {
    PartyMember* actor;
    PartyMember* work;
    u32          slot;
    u8           i;
    u16*         dest;
    u16*         src;

    actor                              = g_Battle.selected_actor;
    SELF(PartyMember)->pos.x.fixed     = actor->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed     = actor->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed     = actor->pos.z.fixed;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 48) & BYTE_MASK;
    work                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].target.party = work;
    GFX_PaletteFreeFadeTarget(actor);
    SELF(PartyMember)->timer = GFX_PaletteAllocFade(actor, 0, 0, 0, 1);
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i] = src[i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_GfxPalettePending                             = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 1;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode++;
}

/* func_801EEDDC */
MATCH void BMagic_RemedyTintUp(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r = SELF(PartyMember)->arg.count * 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g = SELF(PartyMember)->arg.count * 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b = SELF(PartyMember)->arg.count * 2;
    if (SELF(PartyMember)->arg.count >= 6) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EEEB0 */
MATCH void BMagic_RemedyFadeOut(void) {
    if (g_FrameCount & 1) {
        g_PaletteFades[SELF(PartyMember)->timer].offset.r -= 1;
        g_PaletteFades[SELF(PartyMember)->timer].offset.g -= 1;
        g_PaletteFades[SELF(PartyMember)->timer].offset.b -= 1;
    }
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r == 0) {
        GFX_PaletteFreeFade(SELF(PartyMember)->timer);
        SELF(PartyMember)->header.mode++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF054 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF098 */
MATCH static void BMagic_RemedyOrbitUpdate(void) {
    BMAGIC_DISPATCH_SCRIPT_GRID(s_BMagicRemedyOrbitHandlers);
}

/* func_801EF130 */
MATCH static void BMagic_RemedyOrbitStart(void) {
    SELF(PartyMember)->pos.x.fixed          = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed          = g_BattleEffectBattler->pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z)     = COORD_INT(g_BattleEffectBattler->pos.z) + 0x2C0;
    SELF(PartyMember)->sheet_page           = 0x1D;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->scale.x              = 0x10000;
    SELF(PartyMember)->scale.y              = 0x10000;
    SELF(PartyMember)->scale_flag           = 1;
    SELF(PartyMember)->clut_select          = 0xA0;
    SELF(PartyMember)->palette_8bit         = 0;
    SELF(PartyMember)->active_flags         = 4;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    Script_Select(0U);
    SELF(PartyMember)->arg.count = 0xFF;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF27C */
MATCH static void BMagic_RemedyOrbit(void) {
    s32          angle;
    s32*         angle_cell;
    u8           count;
    u32          slot;
    s8           tint;
    PartyMember* battler;

    Script_AnimStepLoop();
    count                          = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count   = count;
    angle                          = (count & 0x3F) << 6;
    angle_cell                     = &g_ScratchPad.cells.words[0];
    *angle_cell                    = angle;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin(angle), 0xC000);
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(*angle_cell), 0xC000);
    if ((SELF(PartyMember)->arg.count & 7) == 0) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 48) & BYTE_MASK;
        battler                            = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].target.party = battler;
        g_BattleEffects[slot].arg.count    = (SELF(PartyMember)->arg.count & 0xFC) + 8;
        g_BattleEffects[slot].pos.x.fixed  = SELF(PartyMember)->pos.x.fixed;
        g_BattleEffects[slot].pos.y.fixed  = SELF(PartyMember)->pos.y.fixed;
        g_BattleEffects[slot].pos.z.fixed  = SELF(PartyMember)->pos.z.fixed;
        g_BattleEffectBattler->arg.count++;
        g_BattleEffectBattler->param.timer++;
    }
    if (SELF(PartyMember)->arg.count == 0x40) {
        SELF(PartyMember)->header.flags |= 0x20;
        SELF(PartyMember)->tint.rgb.flags = 1;
        tint                              = -0x40;
        SELF(PartyMember)->tint.rgb.r     = tint;
        SELF(PartyMember)->tint.rgb.g     = tint;
        SELF(PartyMember)->tint.rgb.b     = tint;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF49C */
MATCH static void BMagic_RemedyOrbitFade(void) {
    s32  value = -0x80;
    s32* d;
    u8   tick;

    SELF(PartyMember)->tint.rgb.r -= 4;
    SELF(PartyMember)->tint.rgb.g -= 4;
    SELF(PartyMember)->tint.rgb.b -= 4;
    Script_AnimStepLoop();
    tick                           = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count   = tick;
    d                              = &g_ScratchPad.cells.words[0];
    d[0]                           = BMAGIC_PHASE_ANGLE(tick & BMAGIC_PHASE_MASK);
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin(d[0]), 0xC000);
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(d[0]), 0xC000);
    SELF(PartyMember)->tint.rgb.r  = value;
    SELF(PartyMember)->header.step += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"

/* func_801EF5F8 */
MATCH static void BMagic_RemedyMoteUpdate(void) {
    BMAGIC_DISPATCH_SCRIPT_GRID(s_BMagicRemedyMoteHandlers);
}

/* func_801EF690 */
MATCH static void BMagic_RemedyMoteStart(void) {
    SELF(PartyMember)->sheet_page           = 0x1D;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->scale.x              = 0x10000;
    SELF(PartyMember)->scale.y              = 0x10000;
    SELF(PartyMember)->scale_flag           = 1;
    SELF(PartyMember)->clut_select          = 0xA0;
    SELF(PartyMember)->palette_8bit         = 0;
    SELF(PartyMember)->active_flags         = 4;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    Script_Select(1U);
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF7A4 */
MATCH static void BMagic_RemedyMoteTick(void) {
    Script_AnimStepOnce();
    if (Script_AnimStepOnce() != 0u) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 2;
    }
}

/* func_801EF7F4 */
MATCH static void BMagic_RemedyMoteDim(void) {
    s32 value = -0x80;
    SELF(PartyMember)->tint.rgb.r -= 4;
    SELF(PartyMember)->tint.rgb.g -= 4;
    SELF(PartyMember)->tint.rgb.b -= 4;
    Script_AnimStepOnce();
    SELF(PartyMember)->tint.rgb.r = value;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF888 */
MATCH static void BMagic_RemedyMoteFadeOut(void) {
    EFFECT_TICK_DOWN_AND_CLEAR();
}

/* D_801EF8BC */
Callback g_BMagicEffectModeHandlers[BMAGIC_REMEDY_MODE_COUNT] = {BMagic_RemedyOrbitUpdate, BMagic_RemedyMoteUpdate};

/* D_801EF8C4 */
static Callback s_BMagicRemedyOrbitHandlers[BMAGIC_REMEDY_STEP_COUNT] = {
    BMagic_RemedyOrbitStart, BMagic_RemedyOrbit, BMagic_RemedyOrbitFade, Effect_TickDownAndClear};
/* D_801EF8D4 */
static Callback s_BMagicRemedyMoteHandlers[BMAGIC_REMEDY_STEP_COUNT] = {BMagic_RemedyMoteStart, BMagic_RemedyMoteTick,
                                                                        BMagic_RemedyMoteDim, BMagic_RemedyMoteFadeOut};
