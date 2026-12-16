/* magic107: one source file; the bytes show no boundary inside this image. */
#include "magic107_03.h"

#define BMAGIC_SLEEP_CHILD_MODE_COUNT 4

static PORT(const) Callback s_BMagicSleepChildModeHandlers[BMAGIC_SLEEP_CHILD_MODE_COUNT];

static void BMagic_SleepStart(void);

/* func_801EEC04 */
MATCH static void BMagic_SleepTask(void) {
    ACTOR_RUN_MODE_HANDLER(BMagic_SleepStart, Effect_PlayOnIdleTick);
}

/* The g_Self base for the span read must be fetched before the pos.x store and the z member read kept in place; both inline reads or an early span local shift the reload. */
/* func_801EEC5C */
MATCH static void BMagic_SleepStart(void) {
    PartyMember* work;
    s32          scroll_x;
    u32          slot;

    Battle_CenterCamera();
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 25) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    FAKE_BARRIER();
    g_BattleEffects[slot].facing      = g_BattleActiveActor->facing;
    scroll_x                          = g_AreaScrollTargetX;
    work                              = SELF(PartyMember);
    g_BattleEffects[slot].pos.x.fixed = scroll_x;
    FAKE_BARRIER();
    g_BattleEffects[slot].pos.y.fixed = g_AreaScrollTargetY;
    g_BattleEffects[slot].pos.z.fixed = work->pos.z.fixed + 0x04000000;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PlayOnIdleTick.inc.c"

static void BMagic_SleepDrawStem(void);
static void BMagic_SleepDrawDome(void);
static void BMagic_SleepDrawFan(void);
static void BMagic_SleepDrawShadowFan(void);
static void BMagic_SleepDrawTrail(void);
static void BMagic_SleepDrawTrailLines(void);

/* func_801EEDA0 */
MATCH static void BMagic_SleepChild(void) {
    SYS_DISPATCH_BYTE(s_BMagicSleepChildModeHandlers, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->header.flags != 0) {
        BMagic_SleepWaveMatrix();
        BMagic_SleepDrawStem();
        BMagic_SleepDrawDome();
        BMagic_SleepDrawFan();
        PopMatrix();
        Effect_SetActorMatrixQuarterRoll();
        BMagic_SleepDrawShadowFan();
        BMagic_SleepDrawTrail();
        BMagic_SleepDrawTrailLines();
        PopMatrix();
    }
}

/* func_801EEE50 */
MATCH static void BMagic_SleepChildStart(void) {
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.mode++;
}

/* func_801EEEA0 */
MATCH static void BMagic_SleepChildGrow(void) {
    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->timer += 1;
    if (SELF(PartyMember)->arg.count == 0x20) {
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_AdvanceOnTick.inc.c"

/* func_801EEF5C */
MATCH static void BMagic_SleepChildFade(void) {
    PartyMember* active;

    SELF(PartyMember)->arg.count = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->timer     = SELF(PartyMember)->timer - 1;
    if (SELF(PartyMember)->timer == 0) {
        active              = g_BattleEffectBattler;
        active->param.timer = 255;
        Effect_Reset();
    }
}

/* func_801EEFD4 */
MATCH void BMagic_SleepWaveMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;
    u8      angle;

    PushMatrix();
    if (SELF(PartyMember)->facing & 0x1) {
        rot.vx = 0;
        angle  = SELF(PartyMember)->arg.count & 0x3F;
        rot.vy = (u32)rsin(angle << 6) >> 3;
        rot.vz = 0;
    } else {
        angle = SELF(PartyMember)->arg.count & 0x3F;
        setVector(&rot, (u32)rsin(angle << 6) >> 3, 0, 0);
    }
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801EF0E4 */
MATCH static void BMagic_SleepDrawStem(void) {
    LINE_G3* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    s32*     shade;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(LINE_G3);
    SetLineG3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    /* FAKE: retail stores the vx words through g_ScratchPadVectors and the vy/vz words through the scratchpad view, and the shade through a pointer local; the one-view spellings and the direct D_1F80000C store change the base register. */
    g_ScratchPad.vectors[0].vy = 0;
    g_ScratchPadVectors[0].vx  = 0;
    g_ScratchPad.vectors[0].vz = 0;
    g_ScratchPad.vectors[1].vy = 0;
    g_ScratchPadVectors[1].vx  = 0;
    g_ScratchPad.vectors[1].vz = 0x170;
    g_ScratchPad.vectors[2].vy = 0;
    g_ScratchPadVectors[2].vx  = 0;
    g_ScratchPad.vectors[2].vz = 384;
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                  (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
    shade  = &SCRATCH_PAD_WORD3;
    *shade = SELF(PartyMember)->timer * 6;
    setRGB0(prim, *shade, *shade, *shade);
    setRGB1(prim, *shade, *shade, *shade);
    setRGB2(prim, 1, 1, 1);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(LINE_G3));
}

/* func_801EF290 */
MATCH static void BMagic_SleepDrawFan(void) {
    POLY_F3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      semi;
    s32      tpage;

    semi  = SELF(PartyMember)->header.mode & 1;
    tpage = getTPage(TPAGE_DEPTH_4BIT, semi, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.words[0] = 32;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]), 448);
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[0].vz = 384;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[1].vz = g_ScratchPadVectors[2].vz;
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.words[0]),
                  FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.words[0]), 448);
        if (i < 8 || i > 12) {
            prim = GFX_CURSOR(POLY_F3);
            SetPolyF3(prim);
            SetSemiTrans(prim, semi);
            RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                          (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
            if (SELF(PartyMember)->header.mode & 1) {
                setRGB0(prim, SELF(PartyMember)->timer * 6, 1, 1);
            } else {
                if (i < 8) {
                    g_ScratchPad.cells.words[3] = 145 - i * 16;
                } else {
                    g_ScratchPad.cells.words[3] = (i - 8) * 16 + 17;
                }
                setRGB0(prim, 192, g_ScratchPad.cells.words[3], 16);
            }
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_F3));
        }
    }
}

/* func_801EF544 */
MATCH static void BMagic_SleepDrawDome(void) {
    POLY_F4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      row;
    s32      semi;
    s32      tpage;

    semi  = SELF(PartyMember)->header.mode & 1;
    tpage = getTPage(TPAGE_DEPTH_4BIT, semi, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.words[0] = 32;
    for (row = 8; row >= 5; row--) {
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), FIXED_MUL(rcos((row - 1) << 8), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), FIXED_MUL(rcos((row - 1) << 8), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[1].vz = FIXED_MUL(rsin((row - 1) << 8), g_ScratchPad.cells.words[0]) + 448;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(0), FIXED_MUL(rcos(row << 8), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(0), FIXED_MUL(rcos(row << 8), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[3].vz = FIXED_MUL(rsin(row << 8), g_ScratchPad.cells.words[0]) + 448;
        for (i = 1; i <= 16; i++) {
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz;
            setVector(&g_ScratchPadVectors[1],
                      FIXED_MUL(rsin(i << 8), FIXED_MUL(rcos((row - 1) << 8), g_ScratchPad.cells.words[0])),
                      FIXED_MUL(rcos(i << 8), FIXED_MUL(rcos((row - 1) << 8), g_ScratchPad.cells.words[0])),
                      FIXED_MUL(rsin((row - 1) << 8), g_ScratchPad.cells.words[0]) + 448);
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz;
            setVector(&g_ScratchPadVectors[3],
                      FIXED_MUL(rsin(i << 8), FIXED_MUL(rcos(row << 8), g_ScratchPad.cells.words[0])),
                      FIXED_MUL(rcos(i << 8), FIXED_MUL(rcos(row << 8), g_ScratchPad.cells.words[0])),
                      FIXED_MUL(rsin(row << 8), g_ScratchPad.cells.words[0]) + 448);
            if (i >= 5) {
                prim = GFX_CURSOR(POLY_F4);
                SetPolyF4(prim);
                SetSemiTrans(prim, semi);
                RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                              &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                              (s32*)&prim->x3, &depth, &flag);
                if (SELF(PartyMember)->header.mode & 1) {
                    setRGB0(prim, SELF(PartyMember)->timer * 6, 1, 1);
                } else {
                    if (i < 8) {
                        g_ScratchPad.cells.words[3] = i * 16 + 1;
                    } else {
                        g_ScratchPad.cells.words[3] = 129 - (i - 8) * 16;
                    }
                    setRGB0(prim, 192, g_ScratchPad.cells.words[3], 1);
                }
                Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_F4));
            }
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrixQuarterRoll.inc.c"

/* func_801EFAE0 */
MATCH static void BMagic_SleepDrawTrail(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    u32      span;
    u32      angle_index;

    g_ScratchPad.cells.words[3] = (SELF(PartyMember)->timer >> 1) * 4 + 1;
    g_ScratchPad.cells.words[0] = 384;
    g_ScratchPad.cells.words[1] = 480;
    angle_index                 = SELF(PartyMember)->arg.count & 0x3F;
    span                        = (SELF(PartyMember)->timer >> 1) + 1;
    g_ScratchPad.cells.words[2] = FIXED_MUL(rsin(angle_index << 6), 512) + 0x400;
    setVector(&g_ScratchPadVectors[1], 0, FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]));
    setVector(&g_ScratchPadVectors[3], 0, FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[1]),
              FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[1]));
    for (angle_index = (angle_index - 1) & 0x3F; angle_index != ((SELF(PartyMember)->arg.count - span) & 0x3F);
         angle_index = (angle_index - 1) & 0x3F) {
        g_ScratchPad.cells.words[2] = FIXED_MUL(rsin(angle_index << 6), 512) + 0x400;
        g_ScratchPadVectors[0].vx   = 0;
        g_ScratchPadVectors[0].vy   = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz   = g_ScratchPadVectors[1].vz;
        setVector(&g_ScratchPadVectors[1], 0, FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]),
                  FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[2].vx = 0;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz;
        setVector(&g_ScratchPadVectors[3], 0, FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[1]),
                  FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[1]));
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.words[3], 1, 1);
        setRGB1(prim, g_ScratchPad.cells.words[3], 1, 1);
        setRGB2(prim, g_ScratchPad.cells.words[3] -= 4, 1, 1);
        setRGB3(prim, g_ScratchPad.cells.words[3], 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* func_801EFEA8 */
MATCH static void BMagic_SleepDrawTrailLines(void) {
    LINE_G4* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    u32      count;
    u32      span;
    u32      angle_index;

    count                       = SELF(PartyMember)->timer >> 2;
    g_ScratchPad.cells.words[3] = count * 12 + 1;
    span                        = count + 1;
    for (angle_index = SELF(PartyMember)->arg.count & 0x3F;
         angle_index != ((SELF(PartyMember)->arg.count - span) & 0x3F); angle_index = (angle_index - 1) & 0x3F) {
        g_ScratchPad.cells.words[2] = FIXED_MUL(rsin(angle_index << 6), 512) + 0x400;
        g_ScratchPadVectors[0].vx   = 0;
        g_ScratchPadVectors[0].vy   = FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vz   = FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[1].vx   = 0;
        g_ScratchPadVectors[1].vy   = (u32)rcos(g_ScratchPad.cells.words[2]) >> 8;
        g_ScratchPadVectors[1].vz   = (u32)rsin(g_ScratchPad.cells.words[2]) >> 8;
        g_ScratchPadVectors[2].vx   = 0;
        g_ScratchPadVectors[2].vy   = (u32)(rcos(g_ScratchPad.cells.words[2]) * 21) >> 8;
        g_ScratchPadVectors[2].vz   = (u32)(rsin(g_ScratchPad.cells.words[2]) * 21) >> 8;
        g_ScratchPadVectors[3].vx   = 0;
        g_ScratchPadVectors[3].vy   = (u32)(rcos(g_ScratchPad.cells.words[2]) * 3) >> 5;
        g_ScratchPadVectors[3].vz   = (u32)(rsin(g_ScratchPad.cells.words[2]) * 3) >> 5;
        tpage                       = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(LINE_G4);
        SetLineG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[3]);
        setRGB2(prim, g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[3]);
        setRGB3(prim, 1, 1, 1);
        g_ScratchPad.cells.words[3] -= 12;
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(LINE_G4));
    }
}

/* Draws the sixteen-segment fan of semi-transparent triangles around the effect, shaded by the timer. */
/* func_801F01AC */
MATCH static void BMagic_SleepDrawShadowFan(void) {
    POLY_G3* prim;
    s32      y;
    s16      centre;
    s32      i;
    s32      depth;
    s32      flag;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.words[0] = 384;
    g_ScratchPad.cells.words[2] = ((rsin((SELF(PartyMember)->arg.count & 0x3F) << 6) << 9) >> 12) + 0x400;
    y                           = FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
    g_ScratchPad.cells.words[0] = 48;
    g_ScratchPadVectors[2].vx   = FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]);
    centre                      = y;
    y += FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]);
    g_ScratchPadVectors[2].vy = y;
    g_ScratchPadVectors[2].vz = 512;
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = centre;
        g_ScratchPadVectors[0].vz = 512;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[1].vz = 512;
        g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[2].vy = centre + FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[2].vz = 512;
        prim                      = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        g_ScratchPad.cells.words[3] = SELF(PartyMember)->timer * 3;
        setRGB0(prim, g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[3]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* D_801F048C */
static PORT(const) Callback s_BMagicSleepChildModeHandlers[BMAGIC_SLEEP_CHILD_MODE_COUNT] = {
    BMagic_SleepChildStart, BMagic_SleepChildGrow, Effect_AdvanceOnTick, BMagic_SleepChildFade};
