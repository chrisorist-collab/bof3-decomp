#include "magic104_03.h"

#define BMAGIC_SIROCCO_WHIRL_STEP_COUNT 4
#define BMAGIC_SIROCCO_BURST_STEP_COUNT 2

static PORT(const) Callback s_BMagicSiroccoWhirlStepHandlers[BMAGIC_SIROCCO_WHIRL_STEP_COUNT];
static PORT(const) Callback s_BMagicSiroccoBurstStepHandlers[BMAGIC_SIROCCO_BURST_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_UpdateStepHandlers.inc.c"

/* func_801EEC80 */
MATCH void BMagic_SiroccoStart(void) {
    u8  slot;
    u32 i;

    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        if (g_Battle.active_battler < 3) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        }
    } else {
        if (g_Battle.active_battler < 3) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
        }
    }
    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < SIROCCO_TARGET_COUNT; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 11);
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = 0;
        g_BattleEffects[slot].timer        = i * 2;
        SELF(PartyMember)->vars[0]         = g_BMagicSiroccoTargetOffsets[i].x;
        SELF(PartyMember)->vars[1]         = g_BMagicSiroccoTargetOffsets[i].y;
        Effect_RotatePosition(SELF(PartyMember));
        g_BattleEffects[slot].pos.x.fixed = g_AreaScrollTargetX + SELF(PartyMember)->vars[0];
        g_BattleEffects[slot].pos.y.fixed = g_AreaScrollTargetY + SELF(PartyMember)->vars[1];
        g_BattleEffects[slot].pos.z.fixed = SELF(PartyMember)->pos.z.fixed;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
}

/* func_801EEE7C */
MATCH void BMagic_SiroccoWaitFirstRing(void) {
    if (SELF(PartyMember)->param.timer == 7) {
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEEC0 */
MATCH void BMagic_SiroccoSecondRing(void) {
    u8  timer;
    u8  slot;
    u32 i;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->header.mode += 1;
        for (i = 0; i < SIROCCO_TARGET_COUNT; i++) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 11);
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].header.mode  = 0;
            g_BattleEffects[slot].param.timer  = i;
            g_BattleEffects[slot].arg.count    = 0;
            g_BattleEffects[slot].timer        = i * 16 + 1;
            SELF(PartyMember)->vars[0]         = g_BMagicSiroccoTargetOffsets[i].x;
            SELF(PartyMember)->vars[1]         = g_BMagicSiroccoTargetOffsets[i].y;
            Effect_RotatePosition(SELF(PartyMember));
            g_BattleEffects[slot].pos.x.fixed = g_AreaScrollTargetX + SELF(PartyMember)->vars[0];
            g_BattleEffects[slot].pos.y.fixed = g_AreaScrollTargetY + SELF(PartyMember)->vars[1];
            g_BattleEffects[slot].pos.z.fixed = SELF(PartyMember)->pos.z.fixed;
        }
    }
}

/* func_801EF03C */
MATCH void BMagic_SiroccoEnd(void) {
    if (SELF(PartyMember)->param.timer == 7) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EF09C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EFA54 */
static void BMagic_SiroccoMatrix(void);
static void BMagic_SiroccoDrawRing(void);
static void BMagic_SiroccoDrawDisc(void);
static void BMagic_SiroccoDrawFunnel(void);
static void BMagic_SiroccoDrawSphere(void);

/* func_801EF0E0 */
MATCH void BMagic_SiroccoWhirl(void) {
    SYS_DISPATCH_BYTE(s_BMagicSiroccoWhirlStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_SiroccoMatrix();
        BMagic_SiroccoDrawRing();
        BMagic_SiroccoDrawDisc();
        BMagic_SiroccoDrawFunnel();
        PopMatrix();
    }
}

/* func_801EF178 */
MATCH static void BMagic_SiroccoWhirlWait(void) {
    s32 cue;
    u8  timer_next;

    timer_next               = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer_next;
    if (!(timer_next & BYTE_MASK)) {
        cue = 0x100;
        if (SELF(PartyMember)->param.timer & 0x1) {
            cue = 0x101;
        }
        SND_SEQueueSelection(cue);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF21C */
MATCH static void BMagic_SiroccoWhirlGrow(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 8) {
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF27C */
MATCH static void BMagic_SiroccoWhirlSpin(void) {
    u8 count;

    SELF(PartyMember)->timer += 1;
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x10) {
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF2F8 */
MATCH static void BMagic_SiroccoWhirlEnd(void) {
    PartyMember* work;
    PartyMember* active;

    work            = SELF(PartyMember);
    work->timer     = work->timer + 1;
    work            = SELF(PartyMember);
    work->arg.count = work->arg.count + 1;
    if (work->arg.count == 0x18) {
        active              = g_BattleEffectBattler;
        active->param.timer = SELF(PartyMember)->param.timer;
        Effect_Reset();
    }
}

/* func_801EF370 */
MATCH static void BMagic_SiroccoDrawFunnel(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      k;
    s32      i;
    s32      tpage;
    s32      x;
    s32      y;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 30;
    if (SELF(PartyMember)->header.step >= 2) {
        g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->arg.count - 8) * 15 + 240;
    }
    g_ScratchPad.cells.halves[2] = 24;
    if (SELF(PartyMember)->header.step >= 2) {
        g_ScratchPad.cells.halves[2] -= (SELF(PartyMember)->arg.count - 8) / 2;
    }
    for (k = g_ScratchPad.cells.halves[2]; k > 16; k--) {
        setVector(&g_ScratchPadVectors[1],
                  FIXED_MUL(rsin(0), FIXED_MUL(rcos((k - 1) << 7), g_ScratchPad.cells.halves[0])),
                  FIXED_MUL(rcos(0), FIXED_MUL(rcos((k - 1) << 7), g_ScratchPad.cells.halves[0])),
                  g_ScratchPadVectors[0].vz = (u32)FIXED_MUL(rsin((k - 1) << 7), g_ScratchPad.cells.halves[0]));
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(0), FIXED_MUL(rcos(k << 7), g_ScratchPad.cells.halves[0])),
                  FIXED_MUL(rcos(0), FIXED_MUL(rcos(k << 7), g_ScratchPad.cells.halves[0])),
                  g_ScratchPadVectors[2].vz = (u32)FIXED_MUL(rsin(k << 7), g_ScratchPad.cells.halves[0]));
        for (i = 1; i <= 16; i++) {
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[1].vx =
                FIXED_MUL(rsin(i << 8), FIXED_MUL(rcos((k - 1) << 7), g_ScratchPad.cells.halves[0]));
            g_ScratchPadVectors[1].vy =
                FIXED_MUL(rcos(i << 8), FIXED_MUL(rcos((k - 1) << 7), g_ScratchPad.cells.halves[0]));
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 8), FIXED_MUL(rcos(k << 7), g_ScratchPad.cells.halves[0]));
            g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 8), FIXED_MUL(rcos(k << 7), g_ScratchPad.cells.halves[0]));
            x                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y                         = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage                     = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            switch (SELF(PartyMember)->header.step) {
                case 1:
                    if (i < 8) {
                        setRGB0(prim, i * 16 + 80, (k - 16) * 8 + 1, (k - 16) * 8 + 1);
                        setRGB1(prim, i * 16 + 96, (k - 16) * 8 + 1, (k - 16) * 8 + 1);
                        setRGB2(prim, prim->r0, prim->g0, prim->b0);
                        setRGB3(prim, prim->r1, prim->g1, prim->b1);
                    } else {
                        setRGB0(prim, 208 - (i - 8) * 16, (k - 16) * 8 + 1, (k - 16) * 8 + 1);
                        setRGB1(prim, 224 - (i - 8) * 16, (k - 16) * 8 + 1, (k - 16) * 8 + 1);
                        setRGB2(prim, prim->r0, prim->g0, prim->b0);
                        setRGB3(prim, prim->r1, prim->g1, prim->b1);
                    }
                    break;
                case 2:
                    setRGB0(prim, 81 - SELF(PartyMember)->timer * 10, 17 - SELF(PartyMember)->timer * 2,
                            17 - SELF(PartyMember)->timer);
                    setRGB1(prim, prim->r0, prim->g0, prim->b0);
                    setRGB2(prim, 80, 16, 16);
                    setRGB3(prim, 80, 16, 16);
                    break;
                case 3:
                    setRGB0(prim, 1, 1, 1);
                    setRGB1(prim, 1, 1, 1);
                    setRGB2(prim, 81 - SELF(PartyMember)->timer * 10, 17 - SELF(PartyMember)->timer * 2,
                            17 - SELF(PartyMember)->timer * 2);
                    setRGB3(prim, prim->r2, prim->g2, prim->b2);
                    break;
            }
            Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
        }
    }
}

/* func_801EFA54 */
MATCH static void BMagic_SiroccoMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, 0, 0, 0);
    if (SELF(PartyMember)->slot == 12) {
        rot.vz = (g_FrameCount & 0xF) << 8;
    }
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801EFB2C */
MATCH static void BMagic_SiroccoDrawDisc(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;
    s32      x;
    s32      y;
    s32      radius;

    radius                       = rcos(ANGLE_180) * 30;
    g_ScratchPad.cells.halves[0] = FIXED_MUL(radius, SELF(PartyMember)->arg.count);
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    for (i = 1; i <= 32; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[0].vz = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz = 0;
        x                         = (g_ScratchPadVectors[2].vx >> 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[2].vy >> 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        if (SELF(PartyMember)->header.step == 3) {
            g_ScratchPad.cells.halves[3] = 65 - SELF(PartyMember)->timer * 8;
            setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], 1);
        } else {
            setRGB0(prim, 64, 64, 1);
        }
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        Area_CellAddPrim(x, y, 2, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFE34 */
MATCH static void BMagic_SiroccoDrawRing(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;
    s32      radius;

    radius                       = rcos(ANGLE_180) * 34;
    g_ScratchPad.cells.halves[0] = FIXED_MUL(radius, (SELF(PartyMember)->arg.count + 1));
    radius                       = rcos(ANGLE_180) * 34;
    g_ScratchPad.cells.halves[1] = FIXED_MUL(radius, SELF(PartyMember)->arg.count);
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    for (i = 1; i <= 32; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = 0;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vz = 0;
        if (SELF(PartyMember)->arg.count > 8) {
            g_ScratchPad.cells.halves[3] = 33 - (SELF(PartyMember)->arg.count - 8) * 2;
            setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
            setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        } else {
            setRGB0(prim, 32, 32, 32);
            setRGB1(prim, 32, 32, 32);
        }
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801F020C */
MATCH void BMagic_SiroccoBurst(void) {
    GFX_AddDitheredDrawMode(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    SYS_DISPATCH_BYTE(s_BMagicSiroccoBurstStepHandlers, SELF(PartyMember)->header.step);
    GFX_AddDitheredDrawMode(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
}

/* func_801F02F4 */
MATCH static void BMagic_SiroccoBurstDelay(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->timer == 0) {
        work->arg.count = 8;
        COORD_INT(work->pos.z) += 512;
        BMagic_NextStep();
    } else {
        work->timer = work->timer - 1;
    }
}

/* func_801F034C */
MATCH static void BMagic_SiroccoBurstDrop(void) {
    PartyMember* work;
    u8           next;

    BMagic_SiroccoMatrix();
    BMagic_SiroccoDrawSphere();
    PopMatrix();
    work = SELF(PartyMember);
    next = work->arg.count - 1;
    COORD_INT(work->pos.z) -= 64;
    work->arg.count = next;
    if (next == 0) {
        g_BattleEffectBattler->param.timer = SELF(PartyMember)->param.timer;
        Effect_Reset();
    }
}

/* func_801F03C4 */
MATCH static void BMagic_SiroccoDrawSphere(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      band;
    s32      i;
    s32      tpage;
    s32      x;
    s32      y;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 8;
    for (band = 4; band < 12; band++) {
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), FIXED_MUL(rcos(band << 8), g_ScratchPad.cells.halves[0]));
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), FIXED_MUL(rcos(band << 8), g_ScratchPad.cells.halves[0]));
        g_ScratchPadVectors[1].vz = FIXED_MUL(rsin(band << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(0), FIXED_MUL(rcos((band + 1) << 8), g_ScratchPad.cells.halves[0]));
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(0), FIXED_MUL(rcos((band + 1) << 8), g_ScratchPad.cells.halves[0]));
        g_ScratchPadVectors[3].vz = FIXED_MUL(rsin((band + 1) << 8), g_ScratchPad.cells.halves[0]);
        for (i = 1; i <= 8; i++) {
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz;
            setVector(&g_ScratchPadVectors[1],
                      FIXED_MUL(rsin(i << 9), FIXED_MUL(rcos(band << 8), g_ScratchPad.cells.halves[0])),
                      FIXED_MUL(rcos(i << 9), FIXED_MUL(rcos(band << 8), g_ScratchPad.cells.halves[0])),
                      FIXED_MUL(rsin(band << 8), g_ScratchPad.cells.halves[0]));
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz;
            setVector(&g_ScratchPadVectors[3],
                      FIXED_MUL(rsin(i << 9), FIXED_MUL(rcos((band + 1) << 8), g_ScratchPad.cells.halves[0])),
                      FIXED_MUL(rcos(i << 9), FIXED_MUL(rcos((band + 1) << 8), g_ScratchPad.cells.halves[0])),
                      FIXED_MUL(rsin((band + 1) << 8), g_ScratchPad.cells.halves[0]));
            x     = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y     = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            setRGB0(prim, SELF(PartyMember)->arg.count * 24 + 1, SELF(PartyMember)->arg.count * 24 + 1,
                    SELF(PartyMember)->arg.count * 16 + 1);
            setRGB1(prim, prim->r0, prim->g0, prim->b0);
            setRGB2(prim, prim->r0, prim->g0, prim->b0);
            setRGB3(prim, prim->r0, prim->g0, prim->b0);
            Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
        }
    }
}

/* D_801F08A8 */
Offset2 g_BMagicSiroccoTargetOffsets[SIROCCO_TARGET_COUNT] ALIGNED(4) = {
    {-0x40000, -0x18000},
    {-0x20000, 0x20000 },
    {-0x20000, -0x10000},
    {-0x40000, 0x18000 },
    {-0x10000, -0x18000},
    {-0x30000, -0x20000},
    {-0x30000, 0x20000 },
    {-0x10000, 0x18000 }
};
/* D_801F08E8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_SiroccoWhirl,
                                                                            (Callback)BMagic_SiroccoBurst};

/* D_801F08F0 */
static PORT(const) Callback s_BMagicSiroccoWhirlStepHandlers[BMAGIC_SIROCCO_WHIRL_STEP_COUNT] = {
    BMagic_SiroccoWhirlWait, BMagic_SiroccoWhirlGrow, BMagic_SiroccoWhirlSpin, BMagic_SiroccoWhirlEnd};
/* D_801F0900 */
static PORT(const) Callback s_BMagicSiroccoBurstStepHandlers[BMAGIC_SIROCCO_BURST_STEP_COUNT] = {
    BMagic_SiroccoBurstDelay, BMagic_SiroccoBurstDrop};
