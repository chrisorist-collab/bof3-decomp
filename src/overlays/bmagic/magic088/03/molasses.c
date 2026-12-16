/* magic088: one source file; the bytes show no boundary inside this image. */
#include "magic088_03.h"

#include "overlays/bmagic/shared/BMagic_UpdateBattlerMode.inc.c"

static s32  BMagic_MolassesActionIndex(void);
static void BMagic_MolassesDrawFan(void);
static void BMagic_MolassesWaveShift(void);
static void BMagic_MolassesDrawWave(void);

/* func_801EECA4 */
MATCH void BMagic_MolassesStart(void) {
    PartyMember* actor;
    u8           slot;
    u8           i;
    u16*         src;
    u16*         dest;

    actor = g_Battle.selected_actor;
    COORD3_COPY(SELF(PartyMember)->pos, actor->pos);
    SELF(PartyMember)->pick.variant = BMagic_MolassesActionIndex();
    SELF(PartyMember)->param.timer  = 0;
    SELF(PartyMember)->arg.count    = 16;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 32);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 0;
    g_BattleEffects[slot].timer        = 0;
    COORD3_COPY(g_BattleEffects[slot].pos, SELF(PartyMember)->pos);
    SELF(PartyMember)->param.timer += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 32);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
    g_BattleEffects[slot].arg.count    = SELF(PartyMember)->arg.count;
    g_BattleEffects[slot].timer        = 16;
    COORD3_COPY(g_BattleEffects[slot].pos, SELF(PartyMember)->pos);
    SELF(PartyMember)->param.timer += 1;
    for (i = 0, dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW],
        src = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
         i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEEF4 */
MATCH void BMagic_MolassesTintOn(void) {
    PartyMember* battler;
    u8           frames_left;

    battler                      = g_Battle.selected_actor;
    frames_left                  = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = frames_left;
    if (!(frames_left & BYTE_MASK)) {
        battler->tint.rgb.flags = 1;
        GFX_PaletteFreeFadeTarget(battler);
        SELF(PartyMember)->timer     = GFX_PaletteAllocFade(battler, 0, 0, 0, 1);
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEFA0 */
MATCH void BMagic_MolassesDarken(void) {
    u8 timer;

    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_Pause.inc.c"

/* func_801EF0A8 */
MATCH void BMagic_MolassesLighten(void) {
    PartyMember* actor;

    actor = g_Battle.selected_actor;
    g_PaletteFades[SELF(PartyMember)->timer].offset.r++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g++;
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r != 0) {
        return;
    }
    actor->tint.rgb.flags = 0;
    GFX_PaletteFreeFadeTarget(actor);
    Battle_FadePoisonedBattler(g_Battle.target_selector);
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EF1AC */
MATCH void BMagic_MolassesApply(void) {
    u32 slot;

    if (SELF(PartyMember)->param.timer != 0) {
        return;
    }
    if (Battle_TryStatChange(g_BattleStatChangeStats[SELF(PartyMember)->pick.variant], g_Battle.target_selector) &
        BYTE_MASK) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72) & BYTE_MASK;
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant + 4;
        g_BattleEffects[slot].arg.count    = 1;
        g_BattleEffects[slot].timer        = 0;
        SELF(PartyMember)->param.timer++;
    } else {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72) & BYTE_MASK;
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].pick.variant = 8;
        g_BattleEffects[slot].arg.count    = 1;
        g_BattleEffects[slot].timer        = 0;
        SELF(PartyMember)->param.timer++;
    }
    SELF(PartyMember)->header.mode++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF34C */
MATCH static s32 BMagic_MolassesActionIndex(void) {
    s32 result;

    if (LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) {
        switch (g_Battle.action_id) {
            case ABILITY_WEAKEN:
            case ABILITY_WEAKEN_SKILL:
                result = 0;
                break;
            case ABILITY_MOLASSES:
            case ABILITY_SLOW:
            case ABILITY_SLOW_SKILL:
                result = 1;
                break;
            case ABILITY_TARBABY:
            case ABILITY_BLUNT:
            case ABILITY_BLUNT_SKILL:
                result = 2;
                break;
            default:
                result = 3;
                break;
        }
    } else if (g_Battle.action_id == 0x112) {
        g_Battle.action_id = ABILITY_WEAKEN;
        result             = 0;
    } else {
        result = 3;
    }
    return result;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF4E0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF524 */
MATCH void BMagic_MolassesFanUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicMolassesFanStepHandlers, SELF(PartyMember)->header.step);
    BMAGIC_DRAW_IF_ALIVE(BMagic_MolassesDrawFan);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_StepWhileTickUnderTwo.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EF68C */
MATCH static void BMagic_MolassesDrawFan(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->arg.count * 12;
    g_ScratchPad.cells.halves[0] = 240;
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        copyVector2(&g_ScratchPadVectors[1], &g_ScratchPadVectors[2]);
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        prim                      = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF900 */
MATCH void BMagic_MolassesWaveUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicMolassesWaveStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_MolassesWaveShift();
        BMagic_MolassesDrawWave();
        PopMatrix();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountUpAndStepAt32.inc.c"

/* func_801EFA2C */
MATCH void BMagic_MolassesWaveWait(void) {
    u8 timer_next;

    timer_next               = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer_next;
    if (!(timer_next & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFA94 */
MATCH void BMagic_MolassesWaveEnd(void) {
    PartyMember* work;

    work            = SELF(PartyMember);
    work->arg.count = work->arg.count - 2;
    if (SELF(PartyMember)->arg.count == 0) {
        Effect_Reset();
    }
}

/* func_801EFAE8 */
MATCH static void BMagic_MolassesWaveShift(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (i & 0x1) {
            g_BMagicMolassesBandPhases[i] = g_BMagicMolassesBandPhases[i] - 1;
        } else {
            g_BMagicMolassesBandPhases[i] = g_BMagicMolassesBandPhases[i] + 1;
        }
    }
}

/* func_801EFB34 */
MATCH static void BMagic_MolassesDrawWave(void) {
    POLY_F4* prim;
    s32      depth;
    s32      flag;
    s32      band;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->arg.count;
    for (band = 0; band < 6; band++) {
        g_ScratchPad.cells.halves[0] = band << 5;
        g_ScratchPad.cells.halves[1] = (band + 1) << 5;
        g_ScratchPad.cells.halves[5] = g_BMagicMolassesWaveBandColors[SELF(PartyMember)->pick.variant][band][0] *
                                       (SELF(PartyMember)->arg.count >> 1);
        g_ScratchPad.cells.halves[6] = g_BMagicMolassesWaveBandColors[SELF(PartyMember)->pick.variant][band][1] *
                                       (SELF(PartyMember)->arg.count >> 1);
        g_ScratchPad.cells.halves[7] = g_BMagicMolassesWaveBandColors[SELF(PartyMember)->pick.variant][band][2] *
                                       (SELF(PartyMember)->arg.count >> 1);
        g_ScratchPad.cells.halves[3] = (g_BMagicMolassesBandPhases[band] & 0xF) << 8;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[1].vz    = -(g_ScratchPad.cells.halves[4] +
                                         FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[4]));
        g_ScratchPad.cells.halves[3] = ((g_BMagicMolassesBandPhases[band] + 1) & 0xF) << 8;
        g_ScratchPadVectors[3].vx    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[3].vy    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[3].vz    = -(g_ScratchPad.cells.halves[4] +
                                         FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[4]));
        for (i = 1; i <= 64; i++) {
            g_ScratchPad.cells.halves[2] = i << 6;
            g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[0].vz    = g_ScratchPadVectors[1].vz;
            setVector(&g_ScratchPadVectors[2], g_ScratchPadVectors[3].vx, g_ScratchPadVectors[3].vy,
                      g_ScratchPadVectors[3].vz);
            setVector(&g_ScratchPadVectors[1],
                      FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]),
                      FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]),
                      -(g_ScratchPad.cells.halves[4] +
                        FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[4])));
            g_ScratchPad.cells.halves[3] = ((i + g_BMagicMolassesBandPhases[band] + 1) & 0xF) << 8;
            setVector(&g_ScratchPadVectors[3],
                      FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
                      FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
                      -(g_ScratchPad.cells.halves[4] +
                        FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[4])));
            prim = GFX_CURSOR(POLY_F4);
            SetPolyF4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_F4));
        }
    }
}
