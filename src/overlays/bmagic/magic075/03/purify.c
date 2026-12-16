/* magic075: one source file; the bytes show no boundary inside this image. */
#include "magic075_03.h"

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_PurifyStart(void) {
    PartyMember* actor;
    PartyMember* work;
    u32          slot;
    u8           i;
    u16*         dest;
    u16*         src;

    actor                          = g_Battle.selected_actor;
    SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = actor->pos.z.fixed;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    i = 0;
    do {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 37) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = i * 5 + 1;
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].target.party = work;
        i++;
    } while (i < 7);
    GFX_PaletteFreeFadeTarget(actor);
    SELF(PartyMember)->timer = GFX_PaletteAllocFade(actor, 0, 0, 0, 1);
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i] = src[i];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEDE0 */
MATCH void BMagic_PurifyGlow(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r = SELF(PartyMember)->param.timer * 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g = SELF(PartyMember)->param.timer * 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b = SELF(PartyMember)->param.timer * 2;
    if (SELF(PartyMember)->param.timer == 7) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EEEB0 */
MATCH void BMagic_PurifyFadeDown(void) {
    u16* flags;

    g_PaletteFades[SELF(PartyMember)->timer].offset.r -= 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g -= 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b -= 2;
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r == 0) {
        GFX_PaletteFreeFade(SELF(PartyMember)->timer);
        Battle_MarkDamaged(g_Battle.target_selector);
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
        Effect_Reset();
    }
}

/* func_801EEFF4 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF038 */
MATCH static void BMagic_PurifyMoteTask(void) {
    BMAGIC_DISPATCH_SCRIPT_GRID(g_BMagicEffectModeHandlers + 1);
}

/* func_801EF0D0 */
MATCH static void BMagic_PurifyMotePlace(void) {
    s32          angle;
    s32*         angle_cell;
    u8           count;
    PartyMember* work;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        angle                               = (SELF(PartyMember)->param.timer & 0x7) << 9;
        angle_cell                          = &g_ScratchPad.cells.words[0];
        *angle_cell                         = angle;
        SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed + FIXED_MUL(rsin(angle), 0xA000);
        SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed + FIXED_MUL(rcos(*angle_cell), 0xA000);
        COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z) + 0x180;
        SELF(PartyMember)->sheet_page       = 0x1D;
        SELF(PartyMember)->sheet_row        = 0;
        SELF(PartyMember)->clut_select      = 0xA0;
        SELF(PartyMember)->palette_8bit     = 0;
        SELF(PartyMember)->tint.rgb.r       = 0;
        SELF(PartyMember)->tint.rgb.g       = 0;
        SELF(PartyMember)->tint.rgb.b       = 0;
        SELF(PartyMember)->tint.rgb.flags   = 0;
        SELF(PartyMember)->mirror           = 0;
        SELF(PartyMember)->draw_layer       = 4;
        SELF(PartyMember)->active_flags     = 4;
        work                                = SELF(PartyMember);
        work->rotation                      = 1;
        work->script_section.value          = 0;
        Script_Select((SELF(PartyMember)->param.timer / 3) & BYTE_MASK);
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF2A8 */
MATCH static void BMagic_PurifyMoteEnd(void) {
    PartyMember* work;

    if (Script_AnimStepOnce() != 0u) {
        work              = (PartyMember*)g_BattleEffectBattler;
        work->param.timer = work->param.timer + 1;
        Effect_Reset();
    }
}

/* func_801EF2F4 */
MATCH static void BMagic_PurifyDrawFan(s32 radius) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    radius += g_FrameCount & 1;
    for (i = 0; i < 16; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 8), radius),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 8), radius),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 8), radius),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 8), radius));
        setRGB0(prim, 0x60, 0x60, 0x60);
        setRGB1(prim, 0x20, 0x20, 0x40);
        setRGB2(prim, 0x20, 0x20, 0x40);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_G3));
    }
}

/* func_801EF500 */
MATCH static void BMagic_PurifyDrawRing(s32 outer, s32 inner) {
    POLY_G4* prim;
    s32      i;
    s32      tpage;

    outer += g_FrameCount & 1;
    inner += g_FrameCount & 1;
    for (i = 0; i < 16; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY4(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 8), outer),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 8), outer),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 8), outer),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 8), outer),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 8), inner),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 8), inner),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 8), inner),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 8), inner));
        setRGB0(prim, 0x20, 0x20, 0x40);
        setRGB1(prim, 0x20, 0x20, 0x40);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_G4));
    }
}

/* D_801EF7A0 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_PurifyMoteTask, BMagic_PurifyMotePlace,
                                                                 BMagic_PurifyMoteEnd};
