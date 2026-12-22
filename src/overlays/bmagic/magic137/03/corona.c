/* magic137: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "magic137_03.h"
#include "platform/seams.h"

#define BMAGIC_CORONA_RAY_STEP_COUNT 8

static PORT(const) Callback s_BMagicCoronaRayStepHandlers[BMAGIC_CORONA_RAY_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* Starts the spell's effects and prepares the palette. */
/* func_801EEC7C */
MATCH void BMagic_CoronaStart(void) {
    u16*     dest;
    u16*     src;
    s32      slot;
    u32      i;
    u32      enemy;
    Battler* image;
    void*    effect_record;
    s32      effect_offset;
    void*    effect_slots;
    u8*      effects;

    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x18;
    SELF(PartyMember)->header.mode += 1;
    slot                               = (u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x4B);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].facing       = g_BattleEffectBattler->facing;

    SELF(PartyMember)->param.timer += 1;
    slot                               = (u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x4B);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;

    SELF(PartyMember)->param.timer += 1;
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
    if (SEAM_EXPR(g_Battle.encounter != BATTLE_ENC_RANDOM,
                  g_Battle.encounter != BATTLE_ENC_RANDOM &&
                      g_Battle.active_battler >= BATTLE_PARTY_CHARACTERS_COUNT)) {
        if (g_BattleEnemyBattlers[g_Battle.active_battler - BATTLE_PARTY_CHARACTERS_COUNT].voice_bank_offset == 0x29) {
            slot          = (u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x4B);
            effect_offset = slot * sizeof(g_BattleEffects[0]);
            enemy         = g_Battle.active_battler - BATTLE_PARTY_CHARACTERS_COUNT;
            effect_slots  = g_BattleEffects;
            effects       = effect_slots;
            effect_record = effects + effect_offset;
            image         = effect_record;
            memcpy(image, &g_BattleEnemyBattlers[enemy], sizeof(*image));
            g_BattleEffects[slot].header.mode = 2;
            g_BattleEffects[slot].slot_mode   = 1;
            g_BattleEffects[slot].effect_type = 0x4B;
            g_BattleEffects[slot].header.step = 0;
            g_BattleEffects[slot].arg.count   = 0;
            g_BattleEffects[slot].action_step = 3;
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerCallSelector.inc.c"

/* func_801EEF64 */
MATCH void BMagic_CoronaEnd(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->arg.count = 30;
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EEFD4 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_CoronaRayDraw(void);

static void Effect_SetFacingMatrix(void);
static void BMagic_CoronaFlashDraw(void);

/* func_801EF018 */
MATCH static void BMagic_CoronaRayUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicCoronaRayStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Effect_SetFacingMatrix();
        BMagic_CoronaRayDraw();
        PopMatrix();
    }
}

/* func_801EF090 */
MATCH static void BMagic_CoronaRayStart(void) {
    PartyMember* member;

    SELF(PartyMember)->vars[0] = -TO_COORD_HALF(2);
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed = g_AreaScrollTargetCoordX.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_AreaScrollTargetCoordY.fixed + SELF(PartyMember)->vars[1];
    COORD_INT(SELF(PartyMember)->pos.z) =
        Area_HeightSample(g_AreaScrollTargetCoordX.fixed, g_AreaScrollTargetCoordY.fixed) + 0x200;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    member                       = SELF(PartyMember);
    member->param.timer          = 52;
    member->vars[2]              = 0x2FFF;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF174 */
MATCH static void BMagic_CoronaRayGrow(void) {
    PartyMember* work = SELF(PartyMember);
    u8           count;
    u8           phase = work->param.timer;
    u8           timer;
    phase += 1;
    timer             = work->arg.count;
    work->param.timer = phase + (timer >> 6);
    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->timer += 1;
    }
    count                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = count;
    if (count == 192) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF21C */
MATCH static void BMagic_CoronaRayHold(void) {
    PartyMember* work = SELF(PartyMember);
    u8           count;
    u8           phase = work->param.timer;
    u8           timer;
    phase += 1;
    timer             = work->arg.count;
    work->param.timer = phase + (timer >> 6);
    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->timer -= 1;
    }
    count                        = SELF(PartyMember)->arg.count - 2;
    SELF(PartyMember)->arg.count = count;
    if (count == 96) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DriftFacing.inc.c"

/* func_801EF4C4 */
MATCH static void BMagic_CoronaRayDraw(void) {
    POLY_GT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    g_ScratchPad.cells.halves[1] = 128;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[2] = 128;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->param.timer & 0x3F) << 6;
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(0x580), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rcos(0x580), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(0x280), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rcos(0x280), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
    for (i = 1; i < g_ScratchPad.cells.halves[0]; i++) {
        prim = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (i << 5) + 128;
        g_ScratchPad.cells.halves[4] = ((SELF(PartyMember)->param.timer + i) & 0x3F) << 6;
        g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz    = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx    = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[3].vy    = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[3].vz    = g_ScratchPadVectors[1].vz;
        setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(0x580), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rcos(0x580), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(0x280), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rcos(0x280), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
        if (SELF(PartyMember)->header.step == 3) {
            g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->arg.count - 48) / 3 * 8;
        }
        GFX_SET_RGB_ALL(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        if (i < 16) {
            setRGB0(prim, g_ScratchPad.cells.halves[1] / 16 * (i + 1), g_ScratchPad.cells.halves[1] / 16 * (i + 1),
                    g_ScratchPad.cells.halves[1] / 16 * (i + 1));
            setRGB1(prim, prim->r0, prim->g0, prim->b0);
            setRGB2(prim, g_ScratchPad.cells.halves[1] / 16 * i, g_ScratchPad.cells.halves[1] / 16 * i,
                    g_ScratchPad.cells.halves[1] / 16 * i);
            setRGB3(prim, prim->r2, prim->g2, prim->b2);
        }
        if (g_ScratchPad.cells.halves[0] - 8 < i) {
            g_ScratchPad.cells.halves[5] = g_ScratchPad.cells.halves[1];
            g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[1] / 8 * (g_ScratchPad.cells.halves[0] - i);
            setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            setRGB1(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[5] / 8 * (g_ScratchPad.cells.halves[0] - (i - 1));
            setRGB2(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            setRGB3(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        }
        prim->tpage                  = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
        prim->clut                   = GetClut(0, 506);
        g_ScratchPad.cells.halves[7] = 252 - ((((g_FrameCount * 2) ^ 0xFFFF) + i) & 0x3F) * 4;
        if (g_ScratchPad.cells.halves[7] == 252) {
            g_ScratchPad.cells.halves[7] = 251;
        }
        setUV4(prim, 0, g_ScratchPad.cells.halves[7], 255, g_ScratchPad.cells.halves[7], 0,
               g_ScratchPad.cells.halves[7] + 4, 255, g_ScratchPad.cells.halves[7] + 4);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_GT4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* func_801EFC58 */
MATCH static void BMagic_CoronaFlashUpdate(void) {
    SYS_DISPATCH_TASK((s_BMagicCoronaRayStepHandlers + 4), step, g_Self);
    if (SELF(PartyMember)->header.flags != 0) {
        BMagic_CoronaFlashDraw();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ArmCounterNextStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EFDF8 */
MATCH static void BMagic_CoronaFlashDraw(void) {
    POLY_G4* prim;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    if (g_BattleEffectBattler->facing & 1) {
        setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_WIDTH() - 1, 239);
    } else {
        setXY4(prim, HOOK_VIEWPORT_RIGHT() - 1, 0, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT() - 1, 0xEF,
               HOOK_VIEWPORT_LEFT(), 0xEF);
    }
    prim->r0 = prim->r3 = prim->g0 = prim->g3 = prim->b0 = prim->b3 = SELF(PartyMember)->arg.count;
    prim->r1 = prim->r2 = SELF(PartyMember)->arg.count * 12;
    prim->g1 = prim->b1 = prim->g2 = prim->b2 = SELF(PartyMember)->arg.count * 4;
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DispatchStep.inc.c"

/* func_801F001C */
MATCH void BMagic_CoronaEnemyStart(void) {
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    Script_Select(3);
    Script_AnimStepLoop();
    Area_AddActor();
    SELF(PartyMember)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_AddActor.inc.c"

/* func_801F00D8 */
MATCH void Effect_End(void) {
    Effect_Reset();
}

/* D_801F00F8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_CoronaRayUpdate, BMagic_CoronaFlashUpdate,
                                                                 Effect_DispatchStep};
/* D_801F0104 */
static PORT(const) Callback s_BMagicCoronaRayStepHandlers[BMAGIC_CORONA_RAY_STEP_COUNT] = {
    BMagic_CoronaRayStart,     BMagic_CoronaRayGrow,  BMagic_CoronaRayHold,    Effect_Drift,
    Effect_ArmCounterNextStep, Effect_CountUpAndStep, Effect_CountDownAndStep, Effect_TickOnTimerZero};
