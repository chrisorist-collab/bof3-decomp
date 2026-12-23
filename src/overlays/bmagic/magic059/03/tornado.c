/* magic059: one source file; the bytes show no boundary inside this image. */
#include "magic059_03.h"

#define BMAGIC_TORNADO_MOTE_TASK_STEP_COUNT 4

static void BMagic_TornadoStart(void);
static PORT(const) Callback s_BMagicTornadoMoteTaskStepHandlers[BMAGIC_TORNADO_MOTE_TASK_STEP_COUNT];

/* func_801EF118 */
static void BMagic_TornadoOrbitWait(void);
static void BMagic_TornadoSlotUpdate(void);
/* func_801EF638 */
static void BMagic_TornadoFunnelMatrix(void);
static void BMagic_TornadoFunnelDrawBand(s32 phase, s32 radius);
static void BMagic_TornadoMoteDraw(void);
/* func_801F0544 */
static void BMagic_TornadoMeanZ(void);

/* func_801EEC04 */
MATCH static void BMagic_TornadoTask(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_TornadoStart, BMagic_TornadoOrbitWait);
    Battle_ProjectRange();

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicTornadoEffects, BMagic_TornadoSlotUpdate);
}

/* func_801EED0C */
MATCH static void BMagic_TornadoStart(void) {
    u16* palette_src;
    u16* palette_dest;
    u32  i;
    s32  slot;

    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        BMAGIC_EFFECT_SLOTS[i].header.flags = 0;
        BMAGIC_EFFECT_SLOTS[i].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[i].header.step  = 0;
    }
    SELF(PartyMember)->param.timer     = 0;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x40) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    SELF(PartyMember)->param.timer++;

    for (i = 0; i < 8; i++) {
        slot                                   = BMagic_AllocEffect() & BYTE_MASK;
        BMAGIC_EFFECT_SLOTS[slot].target.party = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = i << 3;
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = 3;
        BMAGIC_EFFECT_SLOTS[slot].vars[0]      = 0x80;
        BMAGIC_EFFECT_SLOTS[slot].vars[2]      = 0x800000;
        SELF(PartyMember)->param.timer++;
    }
    for (i = 0; i < 8; i++) {
        slot                                   = BMagic_AllocEffect() & BYTE_MASK;
        BMAGIC_EFFECT_SLOTS[slot].target.party = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 8 + 2;
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = 2;
        BMAGIC_EFFECT_SLOTS[slot].vars[0]      = 0xC0;
        BMAGIC_EFFECT_SLOTS[slot].vars[2]      = 0x400000;
        SELF(PartyMember)->param.timer++;
    }
    for (i = 0; i < 8; i++) {
        slot                                   = BMagic_AllocEffect() & BYTE_MASK;
        BMAGIC_EFFECT_SLOTS[slot].target.party = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 8 + 4;
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = 1;
        BMAGIC_EFFECT_SLOTS[slot].vars[0]      = 0x100;
        BMAGIC_EFFECT_SLOTS[slot].vars[2]      = 0;
        SELF(PartyMember)->param.timer++;
    }

    i            = 0;
    palette_dest = GAME_PALETTE_MIRROR_U16 + 0xB00;
    palette_src  = GAME_PALETTE_STAGE_U16 + 0xB00;
    for (; i < 16; i++) {
        *palette_dest++ = *palette_src++ | 0x8000;
    }
    g_BattleEffectPalette[0] = g_BattleEffectPaletteSource[0];
    g_Battle.flags |= 0x200;
    g_GfxPalettePending = 1;

    SELF(PartyMember)->facing  = g_Battle.active_actor->facing;
    SELF(PartyMember)->vars[0] = 0x40000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    /* The Coord reads keep the y load behind the x store. */
    SELF(PartyMember)->vars[3]     = g_AreaScrollTargetCoordX.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->vars[4]     = g_AreaScrollTargetCoordY.fixed + SELF(PartyMember)->vars[1];
    SELF(PartyMember)->pos.x.fixed = SELF(PartyMember)->vars[3] + (rsin(0) << 6);
    SELF(PartyMember)->pos.y.fixed = SELF(PartyMember)->vars[4] + (rcos(0) << 6);
    BMagic_TornadoMeanZ();
    SND_SEQueueSelection(0x100);
    SELF(PartyMember)->arg.vars = g_BMagicTornadoFacingPhases[SELF(PartyMember)->facing];
    SELF(PartyMember)->header.mode++;
}

/* Moves the effect one step around a circle. */
/* func_801EF118 */
MATCH static void BMagic_TornadoOrbitWait(void) {
    u8           angle;
    s16*         cell;
    PartyMember* work;

    work                           = SELF(PartyMember);
    cell                           = (s16*)&g_ScratchPad.cells.halves[7];
    angle                          = work->arg.count + 1;
    work->arg.count                = angle;
    *cell                          = angle << 4;
    SELF(PartyMember)->pos.x.fixed = SELF(PartyMember)->vars[3] + (rsin((s16)(angle << 4)) << 6);
    SELF(PartyMember)->pos.y.fixed = SELF(PartyMember)->vars[4] + (rcos(*cell) << 6);
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EF1E0 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF224 */
MATCH static void BMagic_TornadoFunnelUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicTornadoFunnelStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_TornadoFunnelMatrix();
        BMagic_TornadoFunnelDrawBand(-SELF(PartyMember)->arg.count & 0x3F, 0x20);
        BMagic_TornadoFunnelDrawBand((8 - SELF(PartyMember)->arg.count) & 0x3F, 0x20);
        BMagic_TornadoFunnelDrawBand((16 - SELF(PartyMember)->arg.count) & 0x3F, 0x20);
        BMagic_TornadoFunnelDrawBand((24 - SELF(PartyMember)->arg.count) & 0x3F, 0x20);
        BMagic_TornadoFunnelDrawBand((32 - SELF(PartyMember)->arg.count) & 0x3F, 0x20);
        BMagic_TornadoFunnelDrawBand((40 - SELF(PartyMember)->arg.count) & 0x3F, 0x20);
        BMagic_TornadoFunnelDrawBand((48 - SELF(PartyMember)->arg.count) & 0x3F, 0x20);
        BMagic_TornadoFunnelDrawBand((56 - SELF(PartyMember)->arg.count) & 0x3F, 0x20);
        BMagic_TornadoFunnelDrawBand((4 - SELF(PartyMember)->arg.count * 2) & 0x3E, 0x50);
        BMagic_TornadoFunnelDrawBand((12 - SELF(PartyMember)->arg.count * 2) & 0x3E, 0x50);
        BMagic_TornadoFunnelDrawBand((20 - SELF(PartyMember)->arg.count * 2) & 0x3E, 0x50);
        BMagic_TornadoFunnelDrawBand((28 - SELF(PartyMember)->arg.count * 2) & 0x3E, 0x50);
        BMagic_TornadoFunnelDrawBand((36 - SELF(PartyMember)->arg.count * 2) & 0x3E, 0x50);
        BMagic_TornadoFunnelDrawBand((44 - SELF(PartyMember)->arg.count * 2) & 0x3E, 0x50);
        BMagic_TornadoFunnelDrawBand((52 - SELF(PartyMember)->arg.count * 2) & 0x3E, 0x50);
        BMagic_TornadoFunnelDrawBand((60 - SELF(PartyMember)->arg.count * 2) & 0x3E, 0x50);
        PopMatrix();
    }
}

/* func_801EF4C4 */
MATCH void BMagic_TornadoFunnelStart(void) {
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF504 */
MATCH static void BMagic_TornadoFunnelGrow(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->arg.count++;
    work = SELF(PartyMember);
    work->timer += 2;
    if (work->timer == 32) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801EF570 */
MATCH static void BMagic_TornadoFunnelHold(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(arg.count, 1, 160);
}

/* func_801EF5C0 */
MATCH static void Effect_CountDownTimer(void) {
    BMagic_CountDownEffectTimer(1);
}

/* func_801EF638 */
MATCH static void BMagic_TornadoFunnelMatrix(void) {
    PartyMember* src;
    SVECTOR      pos;
    SVECTOR      rot;
    MATRIX       matrix;
    s32          flags;

    PushMatrix();
    src = (PartyMember*)g_BattleEffectBattler;
    setVector(&rot, 0, 0, 0);
    SELF(PartyMember)->pos.x.fixed      = src->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed      = src->pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(src->pos.z);
    setVector(&pos, (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN,
              (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN, -COORD_INT(SELF(PartyMember)->pos.z) / 2);
    RotTransMatrix(&pos, matrix, &flags);
    Camera_SetModelMatrix(&rot, &matrix);
}

/* Draws fifteen steps of two quads each. */
/* func_801EF70C */
MATCH static void BMagic_TornadoFunnelDrawBand(s32 phase, s32 radius) {
    POLY_G4* prim;
    SVECTOR  inner;
    SVECTOR  outer;
    SVECTOR  far;
    s32      p;
    s32      flag;
    s32      tpage;
    s16      wave;
    s32      i;
    s16*     shade;
    s32      tick;
    s16      x;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));

    shade                        = &g_ScratchPad.cells.halves[6];
    tick                         = SELF(PartyMember)->timer * 3;
    g_ScratchPad.cells.halves[7] = (phase & 0x3F) << 6;
    g_ScratchPad.cells.halves[0] = radius + 0x32;
    g_ScratchPad.cells.halves[1] = radius + 0x1A;
    g_ScratchPad.cells.halves[3] = -0xC0;
    g_ScratchPad.cells.halves[2] = radius;
    g_ScratchPad.cells.halves[4] = -0x60;
    g_ScratchPad.cells.halves[5] = 0;
    *shade                       = tick;

    wave     = FIXED_MUL(rcos(((g_FrameCount + 4) & 0x3F) << 6), 0x80);
    inner.vx = x = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
    inner.vy     = wave + FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
    inner.vz     = g_ScratchPad.cells.halves[3];
    wave         = FIXED_MUL(rcos(((g_FrameCount + 2) & 0x3F) << 6), 0x80);
    outer.vx = x = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[1]);
    outer.vy     = wave + FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[1]);
    outer.vz     = g_ScratchPad.cells.halves[4];
    wave         = FIXED_MUL(rcos((g_FrameCount & 0x3F) << 6), 0x80);
    far.vx = x = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2]);
    far.vy     = wave + FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2]);
    far.vz     = g_ScratchPad.cells.halves[5];

    for (i = 1; i < 16; i++) {
        g_ScratchPad.cells.halves[7] = ((i + phase) & 0x3F) << 6;
        g_ScratchPad.cells.halves[0] += 13;
        g_ScratchPad.cells.halves[1] += 13;
        g_ScratchPad.cells.halves[2] += 13;
        g_ScratchPad.cells.halves[3] -= 0x40;
        g_ScratchPad.cells.halves[4] -= 0x40;
        g_ScratchPad.cells.halves[5] -= 0x40;
        g_ScratchPadVectors[0].vx = inner.vx;
        g_ScratchPadVectors[0].vy = inner.vy;
        g_ScratchPadVectors[0].vz = inner.vz;
        g_ScratchPadVectors[2].vx = outer.vx;
        g_ScratchPadVectors[2].vy = outer.vy;
        g_ScratchPadVectors[2].vz = outer.vz;
        wave                      = FIXED_MUL(rcos(((g_FrameCount + i + 4) & 0x3F) << 6), 0x80);
        g_ScratchPadVectors[1].vx = inner.vx =
            FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy = inner.vy =
            wave + FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz = inner.vz = g_ScratchPad.cells.halves[3];
        wave                                 = FIXED_MUL(rcos(((g_FrameCount + i + 2) & 0x3F) << 6), 0x80);
        g_ScratchPadVectors[3].vx            = outer.vx =
            FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vy = outer.vy =
            wave + FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vz = outer.vz = g_ScratchPad.cells.halves[4];
        prim                                 = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6]);
        setRGB3(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6]);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        setVector(&g_ScratchPadVectors[0], g_ScratchPadVectors[2].vx, g_ScratchPadVectors[2].vy,
                  g_ScratchPadVectors[2].vz);
        setVector(&g_ScratchPadVectors[1], g_ScratchPadVectors[3].vx, g_ScratchPadVectors[3].vy,
                  g_ScratchPadVectors[3].vz);
        setVector(&g_ScratchPadVectors[2], far.vx, far.vy, far.vz);
        wave                      = FIXED_MUL(rcos(((g_FrameCount + i) & 0x3F) << 6), 0x80);
        g_ScratchPadVectors[3].vx = far.vx =
            FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[3].vy = far.vy =
            wave + FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[3].vz = far.vz = g_ScratchPad.cells.halves[5];
        prim                               = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* func_801EFE48 */
MATCH static void BMagic_TornadoSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicTornadoFunnelStepHandlers + 4, mode, g_Self);
}

/* func_801EFE8C */
MATCH static void BMagic_TornadoMoteTask(void) {
    s16* angle;

    SYS_DISPATCH_BYTE(s_BMagicTornadoMoteTaskStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        angle                        = &g_ScratchPad.cells.halves[7];
        *angle                       = ((SELF(PartyMember)->arg.count * 3) & 0x3F) << 6;
        g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[0] + FIXED_MUL(rsin((g_FrameCount & 0xF) << 6), 16);
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + ((rcos(*angle) * g_ScratchPad.cells.halves[0]) >> 3);
        SELF(PartyMember)->pos.y.fixed =
            g_BattleEffectBattler->pos.y.fixed + ((rsin(*angle) * g_ScratchPad.cells.halves[0]) >> 3);
        SELF(PartyMember)->pos.y.fixed += (rcos((g_FrameCount & 0x3F) << 6) * 128) >> 3;
        Battle_ProjectRange();
        BMagic_TornadoMoteDraw();
    }
}

/* func_801F0018 */
MATCH void BMagic_TornadoMoteStart(void) {
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->vars[2];
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step++;
}

/* func_801F0070 */
MATCH static void BMagic_TornadoMoteRise(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->arg.count++;
    work = SELF(PartyMember);
    work->timer++;
    if (work->timer == 32) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801F00DC */
MATCH static void BMagic_TornadoHold(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(arg.count, 1, 160);
}

/* func_801F012C */
MATCH static void BMagic_TornadoMoteFade(void) {
    PartyMember* work;
    u8           count;

    work = SELF(PartyMember);
    work->arg.count++;
    work        = SELF(PartyMember);
    count       = work->timer - 1;
    work->timer = count;
    if (count == 0) {
        g_BattleEffectBattler->param.timer--;
        Actor_Clear();
    }
}

/* func_801F01A4 */
MATCH static void BMagic_TornadoMoteDraw(void) {
    POLY_FT4* prim;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[0] = 32;
    setXY4(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(3328), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(3328), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(2560), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(2560), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(512), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(512), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(1536), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(1536), g_ScratchPad.cells.halves[0]));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(0, 506);
    setUVWH(prim, 0, 0, 31, 32);
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->timer * SELF(PartyMember)->param.timer;
    setRGB0(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[6]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_FT4));
}

/* func_801F0490 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F04F4 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* Sets the effect height to the mean z of the unblocked battlers on the side opposite the active battler. */
/* func_801F0544 */
MATCH static void BMagic_TornadoMeanZ(void) {
    s32 count;
    s32 sum;
    s32 i;

    count = 0;
    sum   = 0;
    if (g_Battle.active_battler < 3) {
        for (i = 0; i < 8; i++) {
            if (!Battle_SlotIsBlocked((u8)(i + 3))) {
                sum += COORD_INT(g_BattleEnemyBattlers[i].pos.z);
                count++;
            }
        }
    } else {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if (!Battle_SlotIsBlocked((u8)i)) {
                sum += COORD_INT(g_Game.members[i].pos.z);
                count++;
            }
        }
    }
    COORD_INT(SELF(PartyMember)->pos.z) = Seam_SafeDiv(sum, count);
}

/* D_801F065C */
u32 g_BMagicTornadoFacingPhases[BMAGIC_TORNADO_FACING_PHASE_COUNT] = {128, 64, 0, 192};

/* D_801F066C */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_TornadoFunnelUpdate};

/* D_801F0670 */
PORT(const)
Callback g_BMagicTornadoFunnelStepHandlers[BMAGIC_TORNADO_FUNNEL_STEP_COUNT] = {
    BMagic_TornadoFunnelStart, BMagic_TornadoFunnelGrow, BMagic_TornadoFunnelHold, Effect_CountDownTimer,
    BMagic_TornadoMoteTask};

/* D_801F0684 */
static PORT(const) Callback s_BMagicTornadoMoteTaskStepHandlers[BMAGIC_TORNADO_MOTE_TASK_STEP_COUNT] = {
    BMagic_TornadoMoteStart, BMagic_TornadoMoteRise, BMagic_TornadoHold, BMagic_TornadoMoteFade};

/* D_801F0694 */
BattleEffect g_BMagicTornadoEffects[BMAGIC_TORNADO_EFFECT_COUNT] = {0};
