/* magic043: one source file; the bytes show no boundary inside this image. */
#include "magic043_03.h"

#define BMAGIC_WARD_OF_LIGHT_MOTE_STEP_COUNT 4
#define BMAGIC_WARD_OF_LIGHT_ANGLE_COUNT     4

typedef StepHandlers5 BMagicWardOfLightStepHandlers;

static const BMagicWardOfLightStepHandlers s_BMagicWardOfLightStepHandlers;
static Callback                            s_BMagicWardOfLightMoteStepHandlers[BMAGIC_WARD_OF_LIGHT_MOTE_STEP_COUNT];
static u16                                 s_BMagicWardOfLightAngles[BMAGIC_WARD_OF_LIGHT_ANGLE_COUNT];

static void BMagic_DispatchEffectMode(void);
static void BMagic_WardOfLightMoteDraw(void);

/* func_801EEC18 */
MATCH static void BMagic_WardOfLightTask(void) {
    BMagicWardOfLightStepHandlers handlers;
    PartyMember*                  saved_task;
    PartyMember*                  saved_battler;
    u8                            i;

    handlers = s_BMagicWardOfLightStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_DispatchEffectMode);
}

/* func_801EED30 */
MATCH static void BMagic_WardOfLightStart(void) {
    PartyMember* actor;
    PartyMember* work;
    u16*         src;
    u16*         dest;
    u8           slot;
    u8           i;

    BMAGIC_CLEAR_EFFECTS(i);
    actor                          = g_BattleSelectedActor;
    SELF(PartyMember)->facing      = actor->facing;
    SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = actor->pos.z.fixed;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 9;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 8; i++) {
        slot = BMagic_AllocEffect();
        if (slot != 0xFF) {
            work                                   = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 8 + 1;
            BMAGIC_EFFECT_SLOTS[slot].target.party = work;
            SELF(PartyMember)->param.timer += 1;
        }
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

/* func_801EEEF0 */
MATCH static void BMagic_WardOfLightArmFade(void) {
    PartyMember* battler;
    u8           frames_left;

    battler                      = g_Battle.selected_actor;
    frames_left                  = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = frames_left;
    if (!(frames_left & BYTE_MASK)) {
        GFX_PaletteFreeFadeTarget(battler);
        SELF(PartyMember)->timer     = GFX_PaletteAllocFade(battler, 0, 0, 0, 1);
        SELF(PartyMember)->arg.count = 4;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEF98 */
MATCH static void BMagic_WardOfLightBrighten(void) {
    u8 count;

    g_PaletteFades[SELF(PartyMember)->timer].offset.r += 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g += 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b += 2;
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        SELF(PartyMember)->arg.count = 4;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF0B4 */
MATCH static void BMagic_WardOfLightFade(void) {
    u8*          selector;
    u8           slot;
    PartyMember* work;
    u8           count;

    g_PaletteFades[SELF(PartyMember)->timer].offset.r -= 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g -= 2;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b -= 2;
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count != 0) {
        return;
    }
    if (SELF(PartyMember)->param.timer < 2) {
        GFX_PaletteFreeFade(SELF(PartyMember)->timer);
        selector = (u8*)&g_Battle.target_selector;
        Battle_FadePoisonedBattler(*selector);
        if (g_Battle.action_id == ABILITY_WARDOFLIGHT) {
            if (Battle_TryStatChange(1, *selector) & BYTE_MASK) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72);
                work                               = SELF(PartyMember);
                g_BattleEffects[slot].pick.vars    = 0;
                g_BattleEffects[slot].arg.count    = 1;
                g_BattleEffects[slot].timer        = 0;
                g_BattleEffects[slot].target.party = work;
                SELF(PartyMember)->param.timer += 1;
            } else {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72);
                work                               = SELF(PartyMember);
                g_BattleEffects[slot].pick.vars    = 8;
                g_BattleEffects[slot].arg.count    = 1;
                g_BattleEffects[slot].timer        = 0;
                g_BattleEffects[slot].target.party = work;
                SELF(PartyMember)->param.timer += 1;
            }
        }
        SELF(PartyMember)->header.mode += 1;
    } else {
        SELF(PartyMember)->arg.count = 4;
        SELF(PartyMember)->header.mode -= 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF360 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_WardOfLightMotePushMatrix(void);

/* func_801EF3A4 */
MATCH static void BMagic_WardOfLightMoteRun(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(s_BMagicWardOfLightMoteStepHandlers, BMagic_WardOfLightMotePushMatrix,
                                           BMagic_WardOfLightMoteDraw);
}

/* func_801EF42C */
MATCH static void BMagic_WardOfLightMoteLaunch(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0) {
        SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
        SELF(PartyMember)->vars[0] = 0x20000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + TO_COORD(256);
        SELF(PartyMember)->vars[0]     = -0x1000;
        SELF(PartyMember)->vars[1]     = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->vars[2]   = ratan2(g_BattleEffectBattler->pos.x.fixed - g_AreaScrollTargetX,
                                              g_BattleEffectBattler->pos.y.fixed - g_AreaScrollTargetY);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF55C */
MATCH static void BMagic_WardOfLightMoteGrow(void) {
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->timer += 2;
    if (SELF(PartyMember)->timer == 16) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF5E0 */
MATCH static void BMagic_WardOfLightMoteFly(void) {
    PartyMember* member;
    u8           count;

    member            = SELF(PartyMember);
    count             = member->arg.count + 1;
    member->arg.count = count;
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    if (count == 24) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF64C */
MATCH static void BMagic_WardOfLightMoteFade(void) {
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->timer -= 2;
    if (SELF(PartyMember)->timer == 0) {
        BMAGIC_TICK_EFFECT_WORK();
        BMagic_ResetLocalWork();
    }
}

/* func_801EF72C */
MATCH static void BMagic_WardOfLightMotePushMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, 1024, s_BMagicWardOfLightAngles[SELF(PartyMember)->facing], 0);
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* Draws the ring of eight shaded quads around the caster; the shades flicker while the action is 0x2B. */
/* func_801EF7F8 */
MATCH static void BMagic_WardOfLightMoteDraw(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 8;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 12;
    if (g_Battle.action_id == ABILITY_WARDOFLIGHT) {
        g_ScratchPad.cells.halves[3] = (RANDOM_MASK(7) + 4) * SELF(PartyMember)->timer;
        g_ScratchPad.cells.halves[4] = (RANDOM_MASK(7) + 4) * SELF(PartyMember)->timer;
        g_ScratchPad.cells.halves[5] = (RANDOM_MASK(7) + 4) * SELF(PartyMember)->timer;
    } else {
        g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer * 4;
        g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * 8;
        g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 4;
    }
    g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vz = 0;
    g_ScratchPadVectors[2].vz = 0;
    for (i = 1; i <= 8; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_G4));
        prim++;
    }
}

/* func_801EFC24 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801EEC04 */
static const BMagicWardOfLightStepHandlers s_BMagicWardOfLightStepHandlers = {
    {BMagic_WardOfLightStart, BMagic_WardOfLightArmFade, BMagic_WardOfLightBrighten, BMagic_WardOfLightFade,
     Effect_MarkDamagedOnZeroTick}
};

/* D_801EFC88 */
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_WardOfLightMoteRun};

/* D_801EFC8C */
static Callback s_BMagicWardOfLightMoteStepHandlers[BMAGIC_WARD_OF_LIGHT_MOTE_STEP_COUNT] = {
    BMagic_WardOfLightMoteLaunch, BMagic_WardOfLightMoteGrow, BMagic_WardOfLightMoteFly, BMagic_WardOfLightMoteFade};

/* D_801EFC9C */
static u16 s_BMagicWardOfLightAngles[BMAGIC_WARD_OF_LIGHT_ANGLE_COUNT] = {0x0400, 0x0800, 0x0C00, 0x0000};

/* D_801EFCA4 */
BattleEffect g_BMagicWardOfLightEffects[BMAGIC_WARD_OF_LIGHT_EFFECT_COUNT] = {0};
