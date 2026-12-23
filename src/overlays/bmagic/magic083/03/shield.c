#include "magic083_03.h"

#define BMAGIC_SHIELD_BATTLER_STEP_COUNT 5
#define BMAGIC_MAGIC083_DEPTH_COUNT      16

static PORT(const) Callback s_BMagicShieldBattlerStepHandlers[BMAGIC_SHIELD_BATTLER_STEP_COUNT];
static void BMagic_ShieldStart(void);
static s32  BMagic_ShieldVariant(void);

#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_ShieldStart
#include "overlays/bmagic/shared/Effect_RunSlotsWithSetup.inc.c"

/* Clears the effect slot table, then spawns one effect on each selectable battler of the targeted side at its position. */
/* BMagic_ShieldStart */
/* func_801EED04 */
MATCH static void BMagic_ShieldStart(void) {
    PartyMember* owner;
    u16*         dest;
    u16*         src;
    u8           slot;
    u8           count;
    u8           index;
    u8           i;

    count = 0;
    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->pick.variant = BMagic_ShieldVariant();
    SELF(PartyMember)->param.timer  = 0;
    SELF(PartyMember)->header.mode++;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            index = i + 3;
            if (!(Battle_SlotIsBlocked(index) & BYTE_MASK)) {
                slot  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SHIELD) & BYTE_MASK;
                owner = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].sub.battler  = i;
                g_BattleEffects[slot].target.party = owner;
                g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
                g_BattleEffects[slot].param.timer  = count;
                g_BattleEffects[slot].arg.count    = (count * 16) + 1;
                COORD3_COPY(g_BattleEffects[slot].pos, g_BattleEnemyBattlers[i].pos);
                SELF(PartyMember)->param.timer++;
                count++;
            }
        }
    } else {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if (!(Battle_SlotIsBlocked(i) & BYTE_MASK)) {
                slot  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SHIELD) & BYTE_MASK;
                owner = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].sub.battler  = i;
                g_BattleEffects[slot].target.party = owner;
                g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
                g_BattleEffects[slot].param.timer  = count;
                g_BattleEffects[slot].arg.count    = (count * 16) + 1;
                COORD3_COPY(g_BattleEffects[slot].pos, g_Game.members[i].pos);
                SELF(PartyMember)->param.timer++;
                count++;
            }
        }
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF0CC */
MATCH static s32 BMagic_ShieldVariant(void) {
    if (g_Battle.action_type != BATTLE_ACTION_ABILITY && g_Battle.action_id == 0x136) {
        g_Battle.action_id = ABILITY_SHIELD;
    }
    return 0;
}

/* func_801EF108 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF14C */
MATCH void BMagic_ShieldBattlerUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicShieldBattlerStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_ShieldDrawRing();
        BMagic_ShieldDrawDisc();
        PopMatrix();
    }
}

/* func_801EF1DC */
MATCH static void BMagic_ShieldBattlerStart(void) {
    void* battler;
    u8    count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = &g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
        } else {
            battler = &g_Game.members[SELF(PartyMember)->sub.battler];
        }
        GFX_PaletteFreeFadeTarget(battler);
        SELF(PartyMember)->timer     = GFX_PaletteAllocFade(battler, 0, 0, 0, 1);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF2F8 */
MATCH static void BMagic_ShieldBattlerGlow(void) {
    PartyMember* owner;
    u8           slot;
    u8           base;
    u8           i;

    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r != 8) {
        g_PaletteFades[SELF(PartyMember)->timer].offset.r++;
        g_PaletteFades[SELF(PartyMember)->timer].offset.g++;
        g_PaletteFades[SELF(PartyMember)->timer].offset.b++;
    }
    if (++SELF(PartyMember)->arg.count == 16) {
        base                           = SELF(PartyMember)->param.timer;
        SELF(PartyMember)->param.timer = 0;
        for (i = 0; i < 3; i++) {
            slot = BMagic_AllocEffect();
            if (slot != 0xFF) {
                owner                                  = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].header.step  = 0;
                BMAGIC_EFFECT_SLOTS[slot].sub.battler  = base + (i << 4);
                BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
                BMAGIC_EFFECT_SLOTS[slot].pick.variant = SELF(PartyMember)->pick.variant;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i * 10;
                BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 8 + 1;
                BMAGIC_EFFECT_SLOTS[slot].timer        = 1;
                SELF(PartyMember)->param.timer++;
            }
        }
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOnZeroTick.inc.c"

/* func_801EF55C */
MATCH static void BMagic_ShieldBattlerRestore(void) {
    PartyMember* battler;
    u8           slot;

    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        slot    = SELF(PartyMember)->sub.battler + 3;
        battler = (PartyMember*)&g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
    } else {
        slot    = SELF(PartyMember)->sub.battler;
        battler = &g_Game.members[slot];
    }
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r != 0) {
        g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
        g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
        g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    }
    if (--SELF(PartyMember)->arg.count == 0) {
        GFX_PaletteFreeFadeTarget(battler);
        Battle_FadePoisonedBattler(slot);
        Battle_QueueModeEffect(SELF(PartyMember)->pick.variant, SELF(PartyMember)->sub.battler);
        SELF(PartyMember)->param.timer++;
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnZeroTick.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF844 */
MATCH void BMagic_ShieldDrawDisc(void) {
    POLY_G3* poly;
    s32      tpage;
    s32      i;
    s32      depth;
    s32      flag;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 5;
    g_ScratchPad.cells.halves[4] =
        g_BMagicShieldDiscTints[SELF(PartyMember)->pick.variant].r * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] =
        g_BMagicShieldDiscTints[SELF(PartyMember)->pick.variant].g * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] =
        g_BMagicShieldDiscTints[SELF(PartyMember)->pick.variant].b * SELF(PartyMember)->arg.count;
    g_ScratchPadVectors[2].vx = (u32)rsin(0) >> 5;
    g_ScratchPadVectors[2].vy = (u32)rcos(0) >> 5;
    for (i = 1; i < 17; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], (u32)rsin(i << 8) >> 5, (u32)rcos(i << 8) >> 5, 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        poly                      = GFX_CURSOR(POLY_G3);
        SetPolyG3(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&poly->x0,
                      (s32*)&poly->x1, (s32*)&poly->x2, &depth, &flag);
        setRGB0(poly, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFB24 */
MATCH void BMagic_ShieldDrawRing(void) {
    POLY_G4* poly;
    s32      tpage;
    s32      i;
    s32      depth;
    s32      flag;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[4] =
        g_BMagicShieldRingTints[SELF(PartyMember)->pick.variant].r * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] =
        g_BMagicShieldRingTints[SELF(PartyMember)->pick.variant].g * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] =
        g_BMagicShieldRingTints[SELF(PartyMember)->pick.variant].b * SELF(PartyMember)->arg.count;
    g_ScratchPadVectors[1].vx = (u32)rsin(0) >> 5;
    g_ScratchPadVectors[1].vy = (u32)rcos(0) >> 5;
    g_ScratchPadVectors[3].vx = (u32)rsin(0) >> 4;
    g_ScratchPadVectors[3].vy = (u32)rcos(0) >> 4;
    for (i = 1; i < 17; i++) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vx = (u32)rsin(i << 8) >> 5;
        g_ScratchPadVectors[1].vy = (u32)rcos(i << 8) >> 5;
        setVector(&g_ScratchPadVectors[3], (u32)rsin(i << 8) >> 4, (u32)rcos(i << 8) >> 4, 0);
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        poly                      = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                      &depth, &flag);
        setRGB0(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(poly, 1, 1, 1);
        setRGB3(poly, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFE54 */
MATCH void BMagic_ShieldGemDispatch(void) {
    SYS_DISPATCH_TASK(g_BMagicShieldGemModeHandlers, mode, g_Self);
}

/* func_801EFE98 */
MATCH void BMagic_ShieldGemUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicShieldGemStepHandlers, step, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_LaunchFromRing.inc.c"

static void BMagic_SetXFixed(s32 radius);
static void BMagic_ShieldDrawGem(void);

/* func_801F0010 */
#include "overlays/bmagic/shared/BMagic_BuffSpikeSteps.inc.c"

/* func_801F0010 */
MATCH void BMagic_ShieldGemRise(void) {
    BMAGIC_BUFF_SPIKE_DROP_BODY(BMagic_SetXFixed, BMagic_ShieldDrawGem);
}

/* func_801F0104 */
MATCH void BMagic_ShieldGemFall(void) {
    BMAGIC_BUFF_SPIKE_BOUNCE_BODY(BMagic_SetXFixed, BMagic_ShieldDrawGem);
}

/* func_801F01F8 */
MATCH void BMagic_ShieldGemSpinUp(void) {
    s32 spin_ticks;
    s32 radius;
    s32 sound;
    u8  remaining;
    u8  battler_index;

    Battle_ProjectRange();
    if ((SELF(PartyMember)->vars[0] == 4) && (SELF(PartyMember)->timer < 5U)) {
        radius = (RANDOM_MASK(3)) | 0x40;
    } else {
        radius = (RANDOM_MASK(3)) | 0x18;
    }
    BMagic_SetXFixed(radius);
    BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_ShieldDrawGem);
    if (SELF(PartyMember)->vars[0] < 4) {
        spin_ticks                 = SELF(PartyMember)->vars[1] + 1;
        SELF(PartyMember)->vars[1] = spin_ticks;
        if (!(spin_ticks & 0x7)) {
            SELF(PartyMember)->vars[0] += 1;
        }
    }
    SELF(PartyMember)->arg.count += SELF(PartyMember)->vars[0];
    if (SELF(PartyMember)->vars[0] == 4) {
        remaining                = SELF(PartyMember)->timer - 1;
        SELF(PartyMember)->timer = remaining;
        if (!(remaining & BYTE_MASK)) {
            battler_index = SELF(PartyMember)->sub.battler;
            if (!(battler_index & 0xF0)) {
                sound = EMI_SE_ID(SND_BANK_COMMON, 0x02);
                if (battler_index & 0x1) {
                    sound = EMI_SE_ID(SND_BANK_COMMON, 0x01);
                }
                SND_SEQueueSelection(sound);
            }
            SELF(PartyMember)->vars[1] = 8;
            SELF(PartyMember)->vars[2] = 8;
            SELF(PartyMember)->vars[5] = 8;
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801F038C */
#include "overlays/bmagic/shared/BMagic_BuffSpikeOrbitBody.inc.c"

/* func_801F038C */
MATCH void BMagic_ShieldGemOrbit(void) {
    BMAGIC_BUFF_SPIKE_ORBIT_BODY(BMagic_SetXFixed, BMagic_ShieldDrawGem, Actor_Clear);
}

/* func_801F050C */
MATCH static void BMagic_ShieldDrawGem(void) {
    POLY_G3* prim;
    u8*      start;
    s32      depths[BMAGIC_MAGIC083_DEPTH_COUNT];
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      i;
    s32      x;
    s32      y;
    s16      angle;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    start = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[1] = 0x50;
        g_ScratchPad.cells.halves[0] = 0x30;
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicShieldGemUpperShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicShieldGemUpperShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicShieldGemUpperShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = 0;
        g_ScratchPadVectors[0].vz    = g_ScratchPad.cells.halves[1];
        angle                        = i & 0x1F;
        g_ScratchPad.cells.halves[2] = angle << 7;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        angle                        = (i + 8) & 0x1F;
        g_ScratchPad.cells.halves[2] = angle << 7;
        g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        SetSemiTrans(prim, 0);
        depths[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, depths, start, 4, sizeof(POLY_G3), 0);
    start = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicShieldGemLowerShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicShieldGemLowerShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicShieldGemLowerShades[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = 0;
        g_ScratchPadVectors[0].vz    = -g_ScratchPad.cells.halves[1];
        angle                        = i & 0x1F;
        g_ScratchPad.cells.halves[2] = angle << 7;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        angle                        = (i + 8) & 0x1F;
        g_ScratchPad.cells.halves[2] = angle << 7;
        g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        SetSemiTrans(prim, 0);
        depths[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, depths, start, 4, sizeof(POLY_G3), 0);
}

/* func_801F0BA8 */
#include "overlays/bmagic/shared/BMagic_BuffSpikeGlowBody.inc.c"

/* func_801F0BA8 */
MATCH static void BMagic_SetXFixed(s32 radius) {
    BMAGIC_BUFF_SPIKE_GLOW_BODY(radius);
}

#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0E24 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801F0E74 */
u8    g_BMagicShieldGemUpperShades[BMAGIC_SHIELD_GEM_UPPER_SHADE_SET_COUNT][BMAGIC_SHIELD_GEM_UPPER_SHADE_STOP_COUNT]
                                  [BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
                                      {{0x60, 0xC0, 0x60}, {0x50, 0xA0, 0x50}, {0x60, 0xC0, 0x60}, {0x50, 0xA0, 0x50}},
                                      {{0x60, 0x60, 0xC0}, {0x50, 0x50, 0xA0}, {0x60, 0x60, 0xC0}, {0x50, 0x50, 0xA0}},
                                      {{0xC0, 0x40, 0x40}, {0xA0, 0x30, 0x30}, {0xC0, 0x40, 0x40}, {0xA0, 0x30, 0x30}},
                                      {{0xC0, 0xC0, 0x60}, {0xA0, 0xA0, 0x50}, {0xC0, 0xC0, 0x60}, {0xA0, 0xA0, 0x50}}
};
/* D_801F0EA4 */
u8    g_BMagicShieldGemLowerShades[BMAGIC_SHIELD_GEM_LOWER_SHADE_SET_COUNT][BMAGIC_SHIELD_GEM_LOWER_SHADE_STOP_COUNT]
                                  [BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
                                      {{0x50, 0xA0, 0x50}, {0x40, 0x80, 0x40}, {0x50, 0xA0, 0x50}, {0x40, 0x80, 0x40}},
                                      {{0x50, 0x50, 0xA0}, {0x40, 0x40, 0x80}, {0x50, 0x50, 0xA0}, {0x40, 0x40, 0x80}},
                                      {{0xA0, 0x30, 0x30}, {0x80, 0x20, 0x20}, {0xA0, 0x30, 0x30}, {0x80, 0x20, 0x20}},
                                      {{0xA0, 0xA0, 0x50}, {0x80, 0x80, 0x40}, {0xA0, 0xA0, 0x50}, {0x80, 0x80, 0x40}}
};
/* D_801F0ED4 */
RGBU8 g_BMagicShieldDiscTints[BMAGIC_SHIELD_DISC_TINT_COUNT] ALIGNED(4) = {
    {3, 5, 2},
    {2, 3, 5},
    {5, 3, 2},
    {5, 5, 2}
};
/* D_801F0EE0 */
RGBU8 g_BMagicShieldRingTints[BMAGIC_SHIELD_RING_TINT_COUNT] ALIGNED(4) = {
    {1, 5, 1},
    {1, 1, 5},
    {5, 1, 1},
    {5, 5, 1}
};
/* D_801F0EEC */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_ShieldBattlerUpdate};

/* D_801F0EF0 */
static PORT(const) Callback s_BMagicShieldBattlerStepHandlers[BMAGIC_SHIELD_BATTLER_STEP_COUNT] = {
    BMagic_ShieldBattlerStart, BMagic_ShieldBattlerGlow, Effect_StepOnZeroTick, BMagic_ShieldBattlerRestore,
    Effect_TickOnZeroTick};

/* D_801F0F04 */
Callback g_BMagicShieldGemModeHandlers[BMAGIC_SHIELD_GEM_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_ShieldGemUpdate};
/* D_801F0F08 */
Callback g_BMagicShieldGemStepHandlers[BMAGIC_SHIELD_GEM_STEP_COUNT] ALIGNED(4) = {
    (Callback)Effect_LaunchFromRing, (Callback)BMagic_ShieldGemRise, (Callback)BMagic_ShieldGemFall,
    (Callback)BMagic_ShieldGemSpinUp, (Callback)BMagic_ShieldGemOrbit};
/* D_801F0F1C */
BattleEffect g_BMagicShieldGems[BMAGIC_SHIELD_GEM_COUNT] ALIGNED(4) = {{0}};

/* func_801F0DC0 */
