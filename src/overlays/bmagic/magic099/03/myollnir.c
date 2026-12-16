/* magic099: one source file; the bytes show no boundary inside this image. */
#include "magic099_03.h"

#define BMAGIC_MYOLLNIR_BOLT_STEP_COUNT 4
#define BMAGIC_MYOLLNIR_ORB_STEP_COUNT  4
#define BMAGIC_MYOLLNIR_RING_STEP_COUNT 4

static void BMagic_MyollnirDrawBand(s16 band_height, s16 radius, s16 jitter_mask);
static PORT(const) Callback s_BMagicMyollnirBoltStepHandlers[BMAGIC_MYOLLNIR_BOLT_STEP_COUNT];
static PORT(const) Callback s_BMagicMyollnirOrbStepHandlers[BMAGIC_MYOLLNIR_ORB_STEP_COUNT];
static PORT(const) Callback s_BMagicMyollnirRingStepHandlers[BMAGIC_MYOLLNIR_RING_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_UpdateTaskSteps.inc.c"

/* func_801EEC88 */
MATCH void BMagic_MyollnirStart(void) {
    PartyMember* actor;
    PartyMember* work;
    u32          slot;
    u32          i;

    actor                          = g_Battle.selected_actor;
    SELF(PartyMember)->facing      = actor->facing;
    SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = actor->pos.z.fixed;
    GFX_PaletteFreeFadeTarget(actor);
    SELF(PartyMember)->timer           = GFX_PaletteAllocFade(actor, 0, 0, 0, 1);
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 12) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    for (i = 0; i < 4; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 12) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].sub.vars     = i;
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].param.timer  = i * 4;
        g_BattleEffects[slot].target.party = work;
    }
    for (i = 0; i < 4; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 12) & BYTE_MASK;
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].sub.vars     = i;
        g_BattleEffects[slot].header.mode  = 2;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->arg.count   = 8;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEE70 */
MATCH void BMagic_MyollnirFadeOut(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    if (--SELF(PartyMember)->arg.count == 0) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 16);
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EEF98 */
MATCH void BMagic_MyollnirWaitChildren(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->param.timer != 0) {
        work->arg.count   = 8;
        work              = SELF(PartyMember);
        work->header.mode = work->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_BrightenPalette.inc.c"

/* func_801EF0EC */
MATCH void BMagic_MyollnirEnd(void) {
    if (SELF(PartyMember)->param.timer == 9) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EF16C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrixRolled.inc.c"

/* func_801EF264 */
MATCH static void BMagic_MyollnirBoltUpdate(void) {
    s_BMagicMyollnirBoltStepHandlers[SELF(PartyMember)->header.step]();
    Battle_ProjectRange();
    if (SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrixRolled();
        BMagic_MyollnirDrawBand(0x60, 0x20, 7);
        PopMatrix();
    }
}

/* func_801EF2EC */
MATCH static void BMagic_MyollnirBoltStart(void) {
    SELF(PartyMember)->param.timer = RANDOM_MASK(0xF);
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF374 */
MATCH static void BMagic_MyollnirGrowHold(void) {
    BMagic_EffectTimerStep();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_Wait.inc.c"

static void BMagic_MyollnirDrawFlash(void);

/* func_801EF44C */
MATCH static void BMagic_MyollnirBoltEnd(void) {
    PartyMember* work;
    PartyMember* active;
    u8           count;

    work = SELF(PartyMember);
    work->param.timer++;
    work        = SELF(PartyMember);
    count       = work->timer - 1;
    work->timer = count;
    if (count == 0) {
        active = g_BattleEffectBattler;
        active->param.timer++;
        Effect_Reset();
    }
}

/* func_801EF4C4 */
MATCH static void BMagic_MyollnirOrbUpdate(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    s_BMagicMyollnirOrbStepHandlers[work->header.step]();
    Battle_ProjectRange();
    if (SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrixRolled();
        BMagic_MyollnirDrawBand(0x20, 0x50, 0xF);
        BMagic_MyollnirDrawFlash();
        PopMatrix();
    }
}

/* func_801EF554 */
MATCH static void BMagic_MyollnirOrbStart(void) {
    PartyMember* member;
    s32          temp;
    s32          angle;
    s32*         angle_cell;
    s32          velocity;

    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 0;

    member                      = SELF(PartyMember);
    temp                        = member->sub.vars << 5;
    angle_cell                  = &g_ScratchPad.cells.words[1];
    angle                       = (temp & 0x7F) << 5;
    member->vars[0]             = temp;
    *angle_cell                 = angle;
    g_ScratchPad.cells.words[0] = 0x28;

    velocity            = rcos(angle) * g_ScratchPad.cells.words[0];
    member              = SELF(PartyMember);
    member->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + velocity;

    velocity                       = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + velocity;

    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z);
    SELF(PartyMember)->header.step++;
}

/* func_801EF654 */
MATCH static void BMagic_MyollnirOrbWait(void) {
    BMagic_EffectTimerStep();
}

/* func_801EF6C4 */
MATCH static void BMagic_MyollnirOrbCircle(void) {
    BMagic_OrbitProjectionStep(0x28);
}

/* func_801EF7D8 */
MATCH static void BMagic_MyollnirOrbEnd(void) {
    PartyMember* member;
    s32          counter;
    s32          angle;
    s32*         angle_cell;
    s32          velocity;

    SELF(PartyMember)->param.timer++;

    member                      = SELF(PartyMember);
    counter                     = member->vars[0] + 1;
    member->vars[0]             = counter;
    angle                       = (counter & 0x7F) << 5;
    angle_cell                  = &g_ScratchPad.cells.words[1];
    *angle_cell                 = angle;
    g_ScratchPad.cells.words[0] = 0x28;

    velocity            = rcos(angle) * g_ScratchPad.cells.words[0];
    member              = SELF(PartyMember);
    member->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + velocity;

    velocity                       = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + velocity;

    if (--SELF(PartyMember)->timer == 0) {
        g_BattleEffectBattler->param.timer++;
        Effect_Reset();
    }
}

/* Draws seventeen bands of three projected POLY_G4 quads, each band 0x40 deeper than the last. */
/* func_801EF8F0 */
MATCH static void BMagic_MyollnirDrawBand(s16 band_height, s16 radius, s16 jitter_mask) {
    POLY_G4* prim;
    s32      p;
    s32      flag;
    s32      tpage;
    s32      shade;
    s32      i;
    s32*     cell;
    s32*     base;

    base                        = &g_ScratchPad.cells.words[0];
    *base                       = 16;
    g_ScratchPad.cells.words[1] = (SELF(PartyMember)->param.timer & 0xF) * 256;
    g_ScratchPad.cells.words[2] = SELF(PartyMember)->timer * 15;
    shade                       = SELF(PartyMember)->timer * 15;
    g_ScratchPadVectors[0].vy   = FIXED_MUL(rsin(g_ScratchPad.cells.words[1]), *base);
    g_ScratchPadVectors[0].vz   = 0;
    tpage                       = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    for (i = 1; i < 18; i++) {
        cell     = &g_ScratchPad.cells.words[1];
        cell[0]  = ((SELF(PartyMember)->param.timer + i) & 0xF) << 8;
        cell[-1] = radius + (RANDOM_MASK(1) ? (rand() & jitter_mask) : -(rand() & jitter_mask));
        /* FAKE: keeps the jittered radius store at the join, ahead of the angle reload (6 rows without). */
        FAKE_BARRIER();
        g_ScratchPadVectors[2].vx = 0;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx = 0;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[0].vy - band_height;
        g_ScratchPadVectors[3].vz = g_ScratchPadVectors[0].vz;
        setVector(&g_ScratchPadVectors[0], 0, FIXED_MUL(rsin(cell[0]), cell[-1]), -(i << 6));
        setVector(&g_ScratchPadVectors[1], 0, g_ScratchPadVectors[0].vy - band_height, -(i << 6));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, cell[1], cell[1], cell[1]);
        setRGB1(prim, 1, 1, shade);
        if (i == 1) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        } else {
            setRGB2(prim, cell[1], cell[1], cell[1]);
            setRGB3(prim, 1, 1, shade);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        if (prim->y2 > 0) {
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
            prim = GFX_CURSOR(POLY_G4);
            g_ScratchPadVectors[0].vy -= band_height;
            g_ScratchPadVectors[1].vy -= band_height;
            g_ScratchPadVectors[2].vy -= band_height;
            g_ScratchPadVectors[3].vy -= band_height;
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setRGB0(prim, 1, 1, shade);
            setRGB1(prim, 1, 1, 1);
            if (i == 1) {
                setRGB2(prim, 1, 1, 1);
                setRGB3(prim, 1, 1, 1);
            } else {
                setRGB2(prim, 1, 1, shade);
                setRGB3(prim, 1, 1, 1);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &p, &flag);
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
            prim = GFX_CURSOR(POLY_G4);
            g_ScratchPadVectors[0].vy += band_height * 2;
            g_ScratchPadVectors[1].vy += band_height * 2;
            g_ScratchPadVectors[2].vy += band_height * 2;
            g_ScratchPadVectors[3].vy += band_height * 2;
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setRGB0(prim, 1, 1, shade);
            setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
            if (i == 1) {
                setRGB2(prim, 1, 1, 1);
                setRGB3(prim, 1, 1, 1);
            } else {
                setRGB2(prim, 1, 1, shade);
                setRGB3(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &p, &flag);
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
            prim = GFX_CURSOR(POLY_G4);
            g_ScratchPadVectors[0].vy += band_height;
            g_ScratchPadVectors[1].vy += band_height;
            g_ScratchPadVectors[2].vy += band_height;
            g_ScratchPadVectors[3].vy += band_height;
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, shade);
            if (i == 1) {
                setRGB2(prim, 1, 1, 1);
                setRGB3(prim, 1, 1, 1);
            } else {
                setRGB2(prim, 1, 1, 1);
                setRGB3(prim, 1, 1, shade);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &p, &flag);
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
            g_ScratchPadVectors[0].vy -= band_height * 2;
        }
    }
}

/* func_801F0008 */
MATCH static void BMagic_MyollnirRingUpdate(void) {
    s_BMagicMyollnirRingStepHandlers[SELF(PartyMember)->header.step]();
    Battle_ProjectRange();
    if (SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrixRolled();
        Effect_DrawBolt();
        BMagic_MyollnirDrawFlash();
        PopMatrix();
    }
}

/* func_801F0090 */
MATCH static void BMagic_MyollnirRingStart(void) {
    PartyMember* member;
    s32          counter;
    s32          angle;
    s32*         angle_cell;
    s32          velocity;

    SELF(PartyMember)->param.timer = RANDOM_MASK(0xF);
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;

    member                      = SELF(PartyMember);
    counter                     = (member->sub.vars << 5) + 0x10;
    angle                       = (counter & 0x7F) << 5;
    member->vars[0]             = counter;
    angle_cell                  = &g_ScratchPad.cells.words[1];
    *angle_cell                 = angle;
    g_ScratchPad.cells.words[0] = 0x18;

    velocity                       = rcos(angle) * g_ScratchPad.cells.words[0];
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + velocity;

    velocity                       = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + velocity;

    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z);
    SELF(PartyMember)->header.step++;
}

/* func_801F01AC */
MATCH static void BMagic_MyollnirRingGrow(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->timer < 16) {
        work->timer += 2;
    } else {
        work->arg.count = 60;
        work            = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801F0200 */
MATCH static void BMagic_MyollnirRingCircle(void) {
    BMagic_OrbitProjectionStep(0x10);
}

/* func_801F0314 */
MATCH static void BMagic_MyollnirRingEnd(void) {
    PartyMember* work;
    PartyMember* scratch;
    s32          counter;
    s32          angle;
    s32*         angle_cell;
    s32          velocity;

    SELF(PartyMember)->param.timer++;

    work                        = SELF(PartyMember);
    counter                     = work->vars[0] + 1;
    work->vars[0]               = counter;
    angle                       = (counter & 0x7F) << 5;
    angle_cell                  = &g_ScratchPad.cells.words[1];
    *angle_cell                 = angle;
    g_ScratchPad.cells.words[0] = 0x18;

    velocity          = rcos(angle) * g_ScratchPad.cells.words[0];
    work              = SELF(PartyMember);
    work->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + velocity;

    velocity             = rsin(*angle_cell) * g_ScratchPad.cells.words[0];
    scratch              = SELF(PartyMember);
    scratch->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + velocity;
    scratch->timer -= 2;

    if (SELF(PartyMember)->timer == 0) {
        g_BattleEffectBattler->param.timer++;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawBolt.inc.c"

/* func_801F070C */
MATCH static void BMagic_MyollnirDrawFlash(void) {
    POLY_G3* prim;
    s32*     radius;
    s32      angle;
    s32      i;

    g_ScratchPad.cells.words[0] = RANDOM_MASK(7) + SELF(PartyMember)->timer * 3;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    i      = 0;
    radius = &g_ScratchPad.cells.words[0];
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));

    do {
        prim = GFX_BeginPolyG3(1);

        setXY0(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value);
        angle    = i << 9;
        prim->x1 = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(angle), *radius);
        prim->y1 = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(angle), *radius);
        i++;
        angle    = i << 9;
        prim->x2 = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(angle), *radius);
        prim->y2 = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(angle), *radius);
        setRGB0(prim, SELF(PartyMember)->timer * 14, SELF(PartyMember)->timer * 14, SELF(PartyMember)->timer * 12);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    } while (i < 8);
}

/* D_801F0994 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_MyollnirBoltUpdate, BMagic_MyollnirOrbUpdate,
                                                                 BMagic_MyollnirRingUpdate};

/* D_801F09A0 */
static PORT(const) Callback s_BMagicMyollnirBoltStepHandlers[BMAGIC_MYOLLNIR_BOLT_STEP_COUNT] = {
    BMagic_MyollnirBoltStart, BMagic_MyollnirGrowHold, Effect_Wait, BMagic_MyollnirBoltEnd};
/* D_801F09B0 */
static PORT(const) Callback s_BMagicMyollnirOrbStepHandlers[BMAGIC_MYOLLNIR_ORB_STEP_COUNT] = {
    BMagic_MyollnirOrbStart, BMagic_MyollnirOrbWait, BMagic_MyollnirOrbCircle, BMagic_MyollnirOrbEnd};
/* D_801F09C0 */
static PORT(const) Callback s_BMagicMyollnirRingStepHandlers[BMAGIC_MYOLLNIR_RING_STEP_COUNT] = {
    BMagic_MyollnirRingStart, BMagic_MyollnirRingGrow, BMagic_MyollnirRingCircle, BMagic_MyollnirRingEnd};
