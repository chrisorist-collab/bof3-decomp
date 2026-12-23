#include "magic167_03.h"

#define BMAGIC_LAST_RESORT_RING_STEP_COUNT 3

static PORT(const) Callback s_BMagicLastResortRingStepHandlers[BMAGIC_LAST_RESORT_RING_STEP_COUNT];

#include "overlays/bmagic/shared/Effect_DispatchMode.inc.c"

/* Copies the selected battler's pose into the effect. */
/* func_801EEC94 */
MATCH void BMagic_LastResortStart(void) {
    PartyMember* battler;
    PartyMember* target;
    u32          first_slot;
    u8           i;
    u8           slot;

    battler                        = g_BattleSelectedActor;
    SELF(PartyMember)->facing      = battler->facing;
    SELF(PartyMember)->pos.x       = battler->pos.x;
    SELF(PartyMember)->pos.y       = battler->pos.y;
    SELF(PartyMember)->pos.z       = battler->pos.z;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 16;
    SELF(PartyMember)->header.mode += 1;
    first_slot                                   = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x47) & BYTE_MASK;
    g_BattleEffects[first_slot].target.party     = SELF(PartyMember);
    g_BattleEffects[first_slot].header.mode      = 0;
    g_BattleEffects[first_slot].arg.count        = 0;
    g_BattleEffects[first_slot].pos.x            = SELF(PartyMember)->pos.x;
    g_BattleEffects[first_slot].pos.y            = SELF(PartyMember)->pos.y;
    COORD_INT(g_BattleEffects[first_slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);
    SELF(PartyMember)->param.timer += 1;
    i = 0;
    do {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x47);
        target                             = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].param.timer  = (i & 0x3) * 8;
        g_BattleEffects[slot].arg.count    = ((i >> 2) * 40) + 17;
        g_BattleEffects[slot].target.party = target;
        g_BattleEffects[slot].pos.x        = SELF(PartyMember)->pos.x;
        g_BattleEffects[slot].pos.y        = SELF(PartyMember)->pos.y;
        g_BattleEffects[slot].pos.z        = SELF(PartyMember)->pos.z;
        SELF(PartyMember)->param.timer += 1;
        i++;
    } while (i < 8);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEE88 */
#include "overlays/bmagic/shared/Effect_PreparePalette.inc.c"

#include "overlays/bmagic/shared/Effect_BrightenPalette.inc.c"

#include "overlays/bmagic/shared/Effect_Pause.inc.c"

/* Darkens the palette fade row the effect timer indexes and, when its red reaches zero, releases the selected battler's fades and advances the mode. */
/* func_801EF080 */
MATCH void BMagic_LastResortFadeDown(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r == 0) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF2D8 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_LastResortRingDrawDisc(void);
static void BMagic_LastResortRingDrawBand(void);
static void BMagic_LastResortBeamDrawColumn(void);
static void BMagic_LastResortBeamDrawSparks(s32 step);

/* func_801EF31C */
MATCH static void BMagic_LastResortRingUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicLastResortRingStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrix();
        g_ScratchPad.cells.words[1] = SELF(PartyMember)->arg.count * 5;
        BMagic_LastResortRingDrawDisc();
        BMagic_LastResortRingDrawBand();
        PopMatrix();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_StepWhileTickUnderTwo.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801EF4B0 */
MATCH static void BMagic_LastResortRingDrawDisc(void) {
    POLY_G3* poly;
    s32      tpage;
    s32      i;
    s32      flag;
    s32      depth;
    s32*     shade;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPadVectors[2].vx = (rsin(0) * 3U) >> 6;
    g_ScratchPadVectors[2].vy = (rcos(0) * 3U) >> 6;
    for (i = 1; i < 17; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], (rsin(i << 8) * 3U) >> 6, (rcos(i << 8) * 3U) >> 6, 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        poly                      = GFX_CURSOR(POLY_G3);
        SetPolyG3(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&poly->x0,
                      (s32*)&poly->x1, (s32*)&poly->x2, &depth, &flag);
        shade = &g_ScratchPad.cells.words[1];
        setRGB0(poly, *shade, *shade, *shade);
        setRGB1(poly, *shade, *shade / 2, 1);
        setRGB2(poly, *shade, *shade / 2, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF708 */
MATCH static void BMagic_LastResortRingDrawBand(void) {
    POLY_G4* poly;
    s32      tpage;
    s32      i;
    s32      depth;
    s32      flag;
    s32*     shade;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPadVectors[1].vx = (rsin(0) * 3U) >> 6;
    g_ScratchPadVectors[1].vy = (rcos(0) * 3U) >> 6;
    g_ScratchPadVectors[3].vx = (u32)rsin(0) >> 4;
    g_ScratchPadVectors[3].vy = (u32)rcos(0) >> 4;
    for (i = 1; i < 17; i++) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vx = (rsin(i << 8) * 3U) >> 6;
        g_ScratchPadVectors[1].vy = (rcos(i << 8) * 3U) >> 6;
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
        shade = &g_ScratchPad.cells.words[1];
        setRGB0(poly, *shade, *shade / 2, 1);
        setRGB1(poly, *shade, *shade / 2, 1);
        setRGB2(poly, 1, 1, 1);
        setRGB3(poly, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF9B8 */
MATCH static void BMagic_LastResortBeamUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicLastResortBeamStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        if (SELF(PartyMember)->header.step < 3) {
            BMagic_LastResortBeamDrawColumn();
        }
        BMagic_LastResortBeamDrawSparks(2);
        BMagic_LastResortBeamDrawSparks(3);
        PopMatrix();
    }
}

/* func_801EFA70 */
MATCH static void BMagic_LastResortBeamWait(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->timer       = 1;
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EFACC */
MATCH static void BMagic_LastResortBeamRise(void) {
    u8 timer;

    SELF(PartyMember)->param.timer += 2;
    SELF(PartyMember)->arg.count += 1;
    timer = SELF(PartyMember)->timer;
    if (timer < 16U) {
        SELF(PartyMember)->timer = timer + 1;
    }
    if (SELF(PartyMember)->arg.count == 0x18) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFB5C */
MATCH static void BMagic_LastResortBeamShrink(void) {
    SELF(PartyMember)->param.timer += 2;
    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->timer -= 1;
    if (SELF(PartyMember)->arg.count == 0x28) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFBE4 */
MATCH static void BMagic_LastResortBeamEnd(void) {
    PartyMember* work;
    u8           next;

    work        = SELF(PartyMember);
    next        = work->timer + 1;
    work->timer = next;
    if (next == 0x18) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}

/* BMagic_LastResortBeamDrawColumn */
/* func_801EFC44 */
MATCH static void BMagic_LastResortBeamDrawColumn(void) {
    POLY_G4* poly;
    s32      depth;
    s32      flag;
    SVECTOR  rim;
    s32      i;
    s32      join;
    s32      shade;
    s32      span;
    s32      tpage;
    s32      x;
    s32      y;

    g_ScratchPad.cells.words[3] = (SELF(PartyMember)->param.timer & 0x1F) << 7;
    g_ScratchPad.cells.words[0] = 0xC0 - SELF(PartyMember)->arg.count * 2;
    g_ScratchPad.cells.words[2] = -(SELF(PartyMember)->arg.count * 12);
    span                        = SELF(PartyMember)->timer * 2;
    rim.vx                      = FIXED_MUL(rsin(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
    rim.vy                      = FIXED_MUL(rcos(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
    rim.vz                      = g_ScratchPad.cells.words[2];
    join                        = span;
    for (i = 1; i < SELF(PartyMember)->timer; i++) {
        g_ScratchPad.cells.words[3] = ((SELF(PartyMember)->param.timer - i) & 0x1F) << 7;
        g_ScratchPad.cells.words[0] = 0xC0 - (SELF(PartyMember)->arg.count - i) * 2;
        g_ScratchPad.cells.words[2] = -((SELF(PartyMember)->arg.count - i) * 12);
        span                        = SELF(PartyMember)->timer * 3 - i / 2;

        /* The join face: this tick's rim against the rim point the previous tick left. */
        g_ScratchPadVectors[1].vx = rim.vx;
        g_ScratchPadVectors[1].vy = rim.vy;
        g_ScratchPadVectors[1].vz = rim.vz - join;
        g_ScratchPadVectors[3].vx = rim.vx;
        g_ScratchPadVectors[3].vy = rim.vy;
        g_ScratchPadVectors[3].vz = rim.vz - join / 2;
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vz = g_ScratchPad.cells.words[2] - span;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPad.cells.words[2] - span / 2;
        x                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        poly = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                      &depth, &flag);
        if (SELF(PartyMember)->header.step == 2) {
            shade                       = i - (24 - SELF(PartyMember)->arg.count);
            g_ScratchPad.cells.words[1] = shade;
            if (shade >= 17) {
                shade                       = 15;
                g_ScratchPad.cells.words[1] = shade;
            }
            shade                       = 0xC0 - shade * 12;
            g_ScratchPad.cells.words[1] = 0x30 - g_ScratchPad.cells.words[1] * 3;
        } else {
            g_ScratchPad.cells.words[1] = 0x30 - i * 3;
            shade                       = 0xC0 - i * 12;
        }
        setRGB0(poly, 1, 1, 1);
        setRGB1(poly, 1, 1, 1);
        setRGB2(poly, shade, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        if (i == 1) {
            setRGB3(poly, i, i, i);
        } else {
            setRGB3(poly, shade, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        }
        Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));

        g_ScratchPadVectors[1].vx = rim.vx;
        g_ScratchPadVectors[1].vy = rim.vy;
        g_ScratchPadVectors[1].vz = rim.vz - join / 2;
        g_ScratchPadVectors[3].vx = rim.vx;
        g_ScratchPadVectors[3].vy = rim.vy;
        g_ScratchPadVectors[3].vz = rim.vz;
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vz = g_ScratchPad.cells.words[2] - span / 2;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPad.cells.words[2];
        poly                      = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                      &depth, &flag);
        setRGB0(poly, shade, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        setRGB1(poly, shade, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        setRGB2(poly, shade, shade, shade);
        setRGB3(poly, shade, shade, shade);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));

        g_ScratchPadVectors[1].vx = rim.vx;
        g_ScratchPadVectors[1].vy = rim.vy;
        g_ScratchPadVectors[1].vz = rim.vz;
        g_ScratchPadVectors[3].vx = rim.vx;
        g_ScratchPadVectors[3].vy = rim.vy;
        g_ScratchPadVectors[3].vz = rim.vz + join / 2;
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vz = g_ScratchPad.cells.words[2];
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPad.cells.words[2] + span / 2;
        poly                      = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                      &depth, &flag);
        setRGB0(poly, shade, shade, shade);
        setRGB1(poly, shade, shade, shade);
        setRGB2(poly, shade, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        setRGB3(poly, shade, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));

        /* The outer face of the join, in a second packet, which leaves this tick's rim for the next tick. */
        g_ScratchPadVectors[1].vx = rim.vx;
        g_ScratchPadVectors[1].vy = rim.vy;
        g_ScratchPadVectors[1].vz = rim.vz + join / 2;
        g_ScratchPadVectors[3].vx = rim.vx;
        g_ScratchPadVectors[3].vy = rim.vy;
        g_ScratchPadVectors[3].vz = rim.vz + join;
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(g_ScratchPad.cells.words[3]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vz = g_ScratchPad.cells.words[2] + span / 2;
        setVector(&g_ScratchPadVectors[2], g_ScratchPadVectors[0].vx, g_ScratchPadVectors[0].vy,
                  g_ScratchPad.cells.words[2] + span);
        join   = span;
        rim.vx = g_ScratchPadVectors[0].vx;
        rim.vy = g_ScratchPadVectors[0].vy;
        rim.vz = g_ScratchPad.cells.words[2];
        tpage  = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        poly = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                      &depth, &flag);
        if (i == 1) {
            setRGB1(poly, i, i, i);
        } else {
            setRGB1(poly, shade, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        }
        setRGB0(poly, shade, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        setRGB2(poly, 1, 1, 1);
        setRGB3(poly, 1, 1, 1);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
    }
}

/* func_801F05C8 */
MATCH static void BMagic_LastResortBeamDrawSparks(s32 step) {
    TILE_1*      prim;
    PartyMember* work;
    s32*         angle;
    s32*         shade;
    s32          tpage;
    s32          i;
    s32          rise;
    s32          height;
    s32          turn;
    s32          jitter;
    s32          x;
    s32          y;
    s32          p;
    s32          flag;

    /* The angle word sits three scratch words after the radius word; the depth word lies between them. */
    i     = 1;
    angle = &g_ScratchPad.cells.words[3];
    for (; i < 24; i += step) {
        if (i >= SELF(PartyMember)->arg.count) {
            break;
        }
        if (SELF(PartyMember)->header.step == 3) {
            if (SELF(PartyMember)->timer + i >= 25) {
                break;
            }
            jitter                      = rand();
            rise                        = (SELF(PartyMember)->timer + i) * (step + 2);
            g_ScratchPad.cells.words[1] = 0x80 - (SELF(PartyMember)->timer + i) * 5;
            height                      = rise + (jitter & 3);
        } else {
            jitter                      = rand();
            rise                        = i * (step + 2);
            g_ScratchPad.cells.words[1] = 0x80 - i * 5;
            height                      = rise + (jitter & 3);
        }
        work                      = SELF(PartyMember);
        turn                      = ((work->param.timer - i) & 0x1F) << 7;
        angle[0]                  = turn;
        angle[-3]                 = 0xC0 - (work->arg.count - i) * 2;
        angle[-1]                 = -((work->arg.count - i) * 12);
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(turn), angle[-3]);
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(angle[0]), angle[-3]);
        g_ScratchPadVectors[0].vz = angle[-1] + height + 8;
        if (g_ScratchPadVectors[0].vz > 0) {
            g_ScratchPadVectors[0].vz = 0;
        }
        x     = (g_ScratchPadVectors[0].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y     = (g_ScratchPadVectors[0].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(TILE_1);
        SetTile1(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers(g_ScratchPadVectors, (s32*)&prim->x0, &p, &flag);
        shade = &g_ScratchPad.cells.words[1];
        setRGB0(prim, *shade, *shade, *shade);
        /* Retail advances the cell by 0x24 bytes here, more than the tile takes. */
        Area_CellAddPrim(x, y, 0, GFX_PADDED_SIZE(TILE_1, 0x24));
    }
}

/* D_801F08B0 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_LastResortRingUpdate,
                                                                 BMagic_LastResortBeamUpdate};

/* D_801F08B8 */
static PORT(const) Callback s_BMagicLastResortRingStepHandlers[BMAGIC_LAST_RESORT_RING_STEP_COUNT] = {
    Effect_CountUpAndStep, Effect_StepWhileTickUnderTwo, Effect_TickOnTimerZero};
/* D_801F08C4 */
PORT(const)
Callback g_BMagicLastResortBeamStepHandlers[BMAGIC_LAST_RESORT_BEAM_STEP_COUNT] = {
    BMagic_LastResortBeamWait, BMagic_LastResortBeamRise, BMagic_LastResortBeamShrink, BMagic_LastResortBeamEnd};
