#include "magic066_03.h"

#define BMAGIC_TSUNAMI_WAVE_STEP_COUNT 5

static PORT(const) Callback s_BMagicTsunamiWaveStepHandlers[BMAGIC_TSUNAMI_WAVE_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_TsunamiStart(void) {
    PartyMember* task;
    PartyMember* battler;
    u32          slot;
    u32          i;
    u16*         src;
    u16*         dest;

    battler = g_BattleEffectBattler;
    task    = SELF(PartyMember);
    COORD3_COPY(task->pos, battler->pos);
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 17) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    /* Copies arena palette rows 26 and 2 into the work copy with STP set, then restores row 2's color 0. */
    for (i = 0, dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW],
        src = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
         i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    {
        u16* row_dest;
        u16* row_src;

        for (i = 0, row_dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW],
            row_src = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
             i < 16; i++) {
            *row_dest++ = *row_src++ | PSX_COLOR_STP_BIT;
        }
    }
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_GfxPalettePending                           = 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 24;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEDB8 */
MATCH void BMagic_TsunamiRings(void) {
    u8           timer;
    u32          slot;
    PartyMember* work;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 17) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].target.party = work;
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x20);
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PlayOnIdleTick.inc.c"

/* func_801EEEBC */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_TsunamiWaveDraw(void);

/* func_801EEF00 */
MATCH static void BMagic_TsunamiWaveUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicTsunamiWaveStepHandlers, SELF(PartyMember)->header.step);
    if (g_BattleEffectBattler->param.timer != 0xFF) {
        BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_TsunamiWaveDraw);
    }
}

/* func_801EEF78 */
MATCH static void BMagic_TsunamiWaveStart(void) {
    SELF(PartyMember)->pos.x.fixed = g_AreaScrollTargetX + 0xFFEE0000;
    SELF(PartyMember)->pos.y.fixed = g_AreaScrollTargetY + 0x880000;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    SELF(PartyMember)->param.timer = 26;
    SELF(PartyMember)->arg.count   = 0x10;
    SELF(PartyMember)->vars[1]     = 0;
    SELF(PartyMember)->vars[2]     = 0xF0;
    SELF(PartyMember)->header.step++;
}

/* func_801EEFF8 */
MATCH static void BMagic_TsunamiWaveRise(void) {
    PartyMember* work = SELF(PartyMember);
    u8           timer;

    work->pos.y.fixed += 0xFFFF4000;

    timer           = work->arg.count - 1;
    work->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF04C */
MATCH static void BMagic_TsunamiWaveGrow(void) {
    s32 phase;

    SELF(PartyMember)->param.timer = (SELF(PartyMember)->param.timer - 1) & 0x1F;
    phase                          = SELF(PartyMember)->vars[1] + 2;
    SELF(PartyMember)->vars[1]     = phase;
    if (phase == 0x80) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF0A4 */
MATCH static void BMagic_TsunamiWaveShrink(void) {
    SELF(PartyMember)->param.timer = (SELF(PartyMember)->param.timer - 1) & 0x1F;
    SELF(PartyMember)->vars[2] -= 2;
    SELF(PartyMember)->vars[1] -= 2;
    if (SELF(PartyMember)->vars[1] == 0x20) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF108 */
MATCH static void BMagic_TsunamiWaveEnd(void) {
    s32 count;

    count = SELF(PartyMember)->vars[1] - 1;
    SELF(PartyMember)->vars[2] -= 2;
    SELF(PartyMember)->vars[1] = count;
    if (count == 0) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* func_801EF158 */
MATCH static void BMagic_TsunamiWaveDraw(void) {
    POLY_FT4* poly;
    POLY_G4*  prim;
    s32       depth;
    s32       flag;
    s32       tpage;
    s32       i;
    s16       angle;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, tpage);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[2];
    angle                        = SELF(PartyMember)->param.timer;
    g_ScratchPadVectors[0].vx    = 0;
    g_ScratchPadVectors[0].vy    = 0;
    angle &= 0x1F;
    g_ScratchPad.cells.halves[3] = angle << 7;
    g_ScratchPadVectors[0].vz    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
    for (i = 1; i < 128; i++) {
        poly = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        g_ScratchPadVectors[2].vx    = 0;
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz    = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx    = 0x1000;
        g_ScratchPadVectors[3].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[3].vz    = g_ScratchPadVectors[0].vz;
        angle                        = (SELF(PartyMember)->param.timer + i) & 0x1F;
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPad.cells.halves[3] = angle << 7;
        g_ScratchPadVectors[0].vy    = -(i * 128 + (SELF(PartyMember)->vars[1] >> 1) * i);
        g_ScratchPadVectors[0].vz    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vx    = 0x1000;
        g_ScratchPadVectors[1].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[1].vz    = g_ScratchPadVectors[0].vz;
        if (SELF(PartyMember)->header.step == 4) {
            g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->vars[1] / 2) * 8;
        } else {
            g_ScratchPad.cells.halves[1] = 0x80;
        }
        setRGB0(poly, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        poly->tpage                  = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 0x340, 0x100);
        poly->clut                   = GetClut(0, 0x1FA);
        g_ScratchPad.cells.halves[4] = 0xE0 - (((SELF(PartyMember)->param.timer + i) & 7) << 4);
        setUV4(poly, 0, g_ScratchPad.cells.halves[4], 0xF8, g_ScratchPad.cells.halves[4], 0,
               g_ScratchPad.cells.halves[4] + 0x10, 0xF8, g_ScratchPad.cells.halves[4] + 0x10);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
    }
    i -= 2;
    angle                        = (SELF(PartyMember)->param.timer + i) & 0x1F;
    g_ScratchPadVectors[0].vx    = 0;
    g_ScratchPad.cells.halves[3] = angle << 7;
    g_ScratchPadVectors[0].vy    = -(i * 128 + (SELF(PartyMember)->vars[1] >> 1) * i);
    g_ScratchPadVectors[0].vz    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
    for (i++; i < 129; i++) {
        prim                         = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[2].vx    = 0;
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz    = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx    = 0x1000;
        g_ScratchPadVectors[3].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[3].vz    = g_ScratchPadVectors[0].vz;
        angle                        = (SELF(PartyMember)->param.timer + i) & 0x1F;
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPad.cells.halves[3] = angle << 7;
        g_ScratchPadVectors[0].vy    = -(i * 128 + (SELF(PartyMember)->vars[1] >> 1) * i);
        g_ScratchPadVectors[0].vz    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vx    = 0x1000;
        g_ScratchPadVectors[1].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[1].vz    = g_ScratchPadVectors[0].vz;
        if (SELF(PartyMember)->header.step == 4) {
            g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->vars[1] / 2) * 12;
        } else {
            g_ScratchPad.cells.halves[1] = 0xC0;
        }
        if (i == 128) {
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
            setRGB2(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            setRGB3(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        } else {
            setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            setRGB1(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

static void BMagic_TsunamiRingsDraw(void);
static void BMagic_TsunamiRingSetMatrix(void);
static void BMagic_TsunamiRingDrawQuads(void);

/* func_801EF834 */
MATCH static void BMagic_TsunamiRingsUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicTsunamiRingsStepHandlers, step, g_Self);
}

/* func_801EF878 */
MATCH void BMagic_TsunamiRingsStart(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        g_BMagicTsunamiRingFrames[i] = 0;
    }
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF8C8 */
MATCH void BMagic_TsunamiRingsGrow(void) {
    u8 timer;

    BMagic_TsunamiRingsDraw();
    timer                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 96) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF930 */
MATCH void BMagic_TsunamiRingsEnd(void) {
    u8 timer;

    BMagic_TsunamiRingsDraw();
    timer                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer;
    if ((timer & BYTE_MASK) == 128) {
        Effect_Reset();
    }
}

/* Draws the effect's three layers over every selectable enemy and party member, then advances the four staggered frame counters. */
/* func_801EF984 */
MATCH static void BMagic_TsunamiRingsDraw(void) {
    PartyMember* work;
    s32          tpage;
    u32          j;
    u32          i;
    u8           slot;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 8; i++) {
            slot = i;
            if (Battle_SlotIsBlocked((i + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK) != 0) {
                continue;
            }
            SELF(PartyMember)->param.timer = j;
            SELF(PartyMember)->timer       = slot;
            work                           = SELF(PartyMember);
            work->pos.x.fixed              = g_BattleEnemyBattlers[i].pos.x.fixed + g_BMagicTsunamiRingOffsets[j].x;
            work->pos.y.fixed              = g_BattleEnemyBattlers[i].pos.y.fixed + g_BMagicTsunamiRingOffsets[j].y;
            work->pos.z.fixed              = g_BattleEnemyBattlers[i].pos.z.fixed + g_BMagicTsunamiRingOffsets[j].z;
            BMagic_TsunamiRingSetMatrix();
            BMagic_TsunamiRingDrawQuads();
            PopMatrix();
        }
    }
    for (j = 0; j < 3; j++) {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if (Battle_SlotIsBlocked(i & BYTE_MASK) != 0) {
                continue;
            }
            SELF(PartyMember)->param.timer = j;
            SELF(PartyMember)->timer       = i;
            work                           = SELF(PartyMember);
            work->pos.x.fixed              = g_Game.members[i].pos.x.fixed + g_BMagicTsunamiRingOffsets[j].x;
            work->pos.y.fixed              = g_Game.members[i].pos.y.fixed + g_BMagicTsunamiRingOffsets[j].y;
            work->pos.z.fixed              = g_Game.members[i].pos.z.fixed + g_BMagicTsunamiRingOffsets[j].z;
            BMagic_TsunamiRingSetMatrix();
            BMagic_TsunamiRingDrawQuads();
            PopMatrix();
        }
    }
    for (j = 0; j < 4; j++) {
        if (j * 3 < SELF(PartyMember)->arg.count) {
            g_BMagicTsunamiRingFrames[j]++;
        }
        if (SELF(PartyMember)->header.step == 1) {
            g_BMagicTsunamiRingFrames[j] &= 0xF;
        }
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801EFCC8 */
MATCH static void BMagic_TsunamiRingDrawQuads(void) {
    POLY_FT4* poly;
    s32       depth;
    s32       flag;
    s32       i;

    for (i = 0; i < 4; i++) {
        if (i * 3 < SELF(PartyMember)->arg.count && g_BMagicTsunamiRingFrames[i] < 16) {
            poly = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(poly);
            PSX_SET_SEMI_TRANSPARENT(poly);
            g_ScratchPad.cells.halves[0] = g_BMagicTsunamiRingFrames[i] * 4 + 50;
            g_ScratchPad.cells.halves[2] = g_BMagicTsunamiRingFrames[i] * 15;
            g_ScratchPadVectors[0].vx    = FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.halves[0]);
            g_ScratchPadVectors[0].vy    = FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.halves[0]);
            g_ScratchPadVectors[0].vz    = -g_ScratchPad.cells.halves[2];
            setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(0x600), g_ScratchPad.cells.halves[0]),
                      FIXED_MUL(rsin(0x600), g_ScratchPad.cells.halves[0]), -g_ScratchPad.cells.halves[2]);
            setVector(&g_ScratchPadVectors[2], FIXED_MUL(rcos(0xE00), g_ScratchPad.cells.halves[0]),
                      FIXED_MUL(rsin(0xE00), g_ScratchPad.cells.halves[0]), -g_ScratchPad.cells.halves[2]);
            setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(0xA00), g_ScratchPad.cells.halves[0]),
                      FIXED_MUL(rsin(0xA00), g_ScratchPad.cells.halves[0]), -g_ScratchPad.cells.halves[2]);
            poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x340, 0x100);
            poly->clut  = GetClut(0, 0x1E2);
            setUVWH(poly, 0, 0, 32, 32);
            g_ScratchPad.cells.halves[1] = 0x41 - (g_BMagicTsunamiRingFrames[i] >> 1) * 4;
            setRGB0(poly, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                          &depth, &flag);
            GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_FT4));
        }
    }
}

/* func_801EFFB0 */
MATCH static void BMagic_TsunamiRingSetMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, 3072, 0, 0);
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* D_801F0064 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_TsunamiWaveUpdate, BMagic_TsunamiRingsUpdate};
/* D_801F006C */
static PORT(const) Callback s_BMagicTsunamiWaveStepHandlers[BMAGIC_TSUNAMI_WAVE_STEP_COUNT] = {
    BMagic_TsunamiWaveStart, BMagic_TsunamiWaveRise, BMagic_TsunamiWaveGrow, BMagic_TsunamiWaveShrink,
    BMagic_TsunamiWaveEnd};

/* D_801F0080 */
Callback g_BMagicTsunamiRingsStepHandlers[BMAGIC_TSUNAMI_RINGS_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_TsunamiRingsStart, (Callback)BMagic_TsunamiRingsGrow, (Callback)BMagic_TsunamiRingsEnd};
/* D_801F008C */
Vec3S32 g_BMagicTsunamiRingOffsets[BMAGIC_TSUNAMI_RING_OFFSET_COUNT] ALIGNED(4) = {
    {0,      0,      12582912},
    {-16384, -32768, 0       },
    {16384,  -32768, 0       }
};
/* D_801F00B0 */
u8 g_BMagicTsunamiRingFrames[BMAGIC_TSUNAMI_RING_FRAME_COUNT] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
