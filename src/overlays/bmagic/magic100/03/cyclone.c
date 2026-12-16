/* magic100: one source file; the bytes show no boundary inside this image. */
#include "magic100_03.h"

#define BMAGIC_CYCLONE_FUNNEL_TASK_STEP_COUNT 4

static PORT(const) Callback s_BMagicCycloneFunnelTaskStepHandlers[BMAGIC_CYCLONE_FUNNEL_TASK_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_CycloneStart(void) {
    PartyMember* work;
    PartyMember* counter;
    u8           slot;
    u8           count;
    u32          i;
    u32          odd;

    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_Battle.selected_actor->pos.z.fixed;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    i   = 0;
    odd = 1;
    do {
        slot                              = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 10) & BYTE_MASK;
        work                              = SELF(PartyMember);
        g_BattleEffects[slot].header.mode = 0;
        g_BattleEffects[slot].param.timer = i;
        g_BattleEffects[slot].arg.count   = odd;
        counter                           = SELF(PartyMember);
        /* FAKE: the target link stays before the loop counter update. */
        do {
            g_BattleEffects[slot].target.party = work;
        } while (0);
        count = counter->param.timer;
        i += 1;
        counter->param.timer = count + 1;
        odd += 2;
    } while (i < 8);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EED9C */
MATCH void BMagic_CycloneWait(void) {
    if (SELF(PartyMember)->arg.count != 0) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10U);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEE58 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF434 */
static void BMagic_CycloneUpperMatrix(void);
static void BMagic_CycloneFunnelDraw(void);
/* func_801EF8E8 */
static void BMagic_CycloneGroundMatrix(void);
static void BMagic_CycloneFunnelDrawGround(void);

/* func_801EEE9C */
MATCH static void BMagic_CycloneFunnelTask(void) {
    SYS_DISPATCH_BYTE(s_BMagicCycloneFunnelTaskStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_CycloneUpperMatrix();
        BMagic_CycloneFunnelDraw();
        PopMatrix();
        BMagic_CycloneGroundMatrix();
        BMagic_CycloneFunnelDrawGround();
        PopMatrix();
    }
}

/* func_801EEF3C */
MATCH static void BMagic_CycloneFunnelWait(void) {
    PartyMember* battler;
    PartyMember* work;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
        SELF(PartyMember)->vars[0] = 0x60000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
        battler                        = g_BattleEffectBattler;
        work                           = SELF(PartyMember);
        WorldPos_Copy(&work->pos, &battler->pos);
        SELF(PartyMember)->vars[5] =
            (ratan2(battler->pos.x.fixed - work->pos.x.fixed, battler->pos.y.fixed - work->pos.y.fixed) + ANGLE_180) &
            ANGLE_MASK;
        if (SELF(PartyMember)->param.timer & 1) {
            SELF(PartyMember)->vars[3] = -(RANDOM_MASK(3) + 4);
        } else {
            SELF(PartyMember)->vars[3] = RANDOM_MASK(3) + 4;
        }
        SELF(PartyMember)->vars[4] = (RANDOM_MASK(0x30)) + 0x50;
        SELF(PartyMember)->timer   = 0;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF0D8 */
MATCH static void BMagic_CycloneFunnelApproach(void) {
    u32          slot;
    PartyMember* battler;
    u8           timer;

    slot = LOBU(g_Battle.target_selector);
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        battler = &g_Game.members[slot];
    } else {
        battler = (PartyMember*)&ENEMY_COMBATANT(slot);
    }
    if (SELF(PartyMember)->param.timer & 0x1) {
        SELF(PartyMember)->vars[5] = (SELF(PartyMember)->vars[5] + ANGLE_45) & ANGLE_MASK;
    } else {
        SELF(PartyMember)->vars[5] = (SELF(PartyMember)->vars[5] - ANGLE_45) & ANGLE_MASK;
    }
    SELF(PartyMember)->vars[2] =
        Battle_StepRangeTowardOffset((BattleRange*)battler, 0xC000, SELF(PartyMember)->vars[3] * 64);
    timer                    = SELF(PartyMember)->timer + 4;
    SELF(PartyMember)->timer = timer;
    if (timer == 16) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF1DC */
MATCH static void BMagic_CycloneFunnelOrbit(void) {
    u32          slot;
    PartyMember* battler;

    slot = LOBU(g_Battle.target_selector);
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        battler = &g_Game.members[slot];
    } else {
        battler = (PartyMember*)&ENEMY_COMBATANT(slot);
    }
    if (SELF(PartyMember)->param.timer & 0x1) {
        SELF(PartyMember)->vars[5] = (SELF(PartyMember)->vars[5] + ANGLE_45) & ANGLE_MASK;
    } else {
        SELF(PartyMember)->vars[5] = (SELF(PartyMember)->vars[5] - ANGLE_45) & ANGLE_MASK;
    }
    SELF(PartyMember)->vars[1] = SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2] =
        Battle_StepRangeTowardOffset((BattleRange*)battler, 0xC000, SELF(PartyMember)->vars[3] * 64);
    if (Battle_IsInRange((BattleRange*)battler, 0xC000) == 0) {
        SELF(PartyMember)->vars[1] =
            (SELF(PartyMember)->vars[1] & ANGLE_MASK) - (SELF(PartyMember)->vars[2] & ANGLE_MASK);
        if (SELF(PartyMember)->vars[1] < 0) {
            SELF(PartyMember)->vars[1] = ~SELF(PartyMember)->vars[1] + 1;
        }
        if (SELF(PartyMember)->vars[1] <= 0x400 || SELF(PartyMember)->vars[1] >= 0xC00) {
            return;
        }
    }
    g_BattleEffectBattler->arg.count++;
    SELF(PartyMember)->header.step++;
}

/* func_801EF358 */
MATCH static void BMagic_CycloneFunnelRise(void) {
    PartyMember* setup_task;
    PartyMember* position_task;
    PartyMember* timer_task;
    PartyMember* battler;
    s32          angle;
    u8           timer;

    setup_task          = SELF(PartyMember);
    setup_task->vars[0] = 0x1000;
    setup_task->vars[1] = 0;
    Effect_RotatePosition(setup_task);
    position_task              = SELF(PartyMember);
    position_task->pos.x.fixed = position_task->pos.x.fixed + position_task->vars[0];
    position_task->pos.y.fixed = position_task->pos.y.fixed + position_task->vars[1];
    COORD_INT(position_task->pos.z) += 0x40;
    if (position_task->param.timer & 1) {
        angle = position_task->vars[5] + ANGLE_45;
    } else {
        angle = position_task->vars[5] - ANGLE_45;
    }
    position_task->vars[5] = angle & ANGLE_MASK;
    timer_task             = (PartyMember*)g_ScratchPad.self;
    timer                  = timer_task->timer - 1;
    timer_task->timer      = timer;
    if (timer == 0) {
        battler = g_BattleEffectBattler;
        battler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF434 */
MATCH static void BMagic_CycloneUpperMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    ;
    PushMatrix();
    setVector(&rot, 0, 0, 0);
    setVector(&pos, (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN,
              (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              -(COORD_INT(SELF(PartyMember)->pos.z) + 0x100) / 2);
    RotTransMatrix(&pos, matrix, &flags);
    Camera_SetModelMatrix(&rot, &matrix);
}

/* func_801EF4E8 */
MATCH static void BMagic_CycloneFunnelDraw(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      i;
    s16      phase;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[4] + FIXED_MUL(rsin(0), SELF(PartyMember)->vars[4] / 2);
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[4];
    phase                        = (SELF(PartyMember)->vars[5] / 64) & 0x3F;
    g_ScratchPad.cells.halves[4] = phase;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->timer * 12;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[5] = phase << 6;
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(phase << 6), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[1]);
    for (i = 1; i < 32; i++) {
        g_ScratchPad.cells.halves[5] = ((i + g_ScratchPad.cells.halves[4]) & 0x3F) * 64;
        g_ScratchPad.cells.halves[0] =
            SELF(PartyMember)->vars[4] + FIXED_MUL(rsin(i << 6), SELF(PartyMember)->vars[4] / 2);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = 0;
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[0]), 0);
        setVector(&g_ScratchPadVectors[2], g_ScratchPadVectors[3].vx, g_ScratchPadVectors[3].vy, 0);
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[1]), 0);
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB1(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* func_801EF8E8 */
MATCH static void BMagic_CycloneGroundMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, 0, 0, 0);
    pos.vx = (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    pos.vy = (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
    if (SELF(PartyMember)->header.step < 3) {
        pos.vz = -COORD_INT(SELF(PartyMember)->pos.z) / 2;
    } else {
        pos.vz = -(s16)Area_HeightSample(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed) / 2;
    }
    RotTransMatrix(&pos, matrix, &flags);
    Camera_SetModelMatrix(&rot, &matrix);
}

/* func_801EF9D4 */
MATCH static void BMagic_CycloneFunnelDrawGround(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      i;
    s16      phase;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[4] - 0x20;
    g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[1] + FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1] / 2);
    phase                        = (SELF(PartyMember)->vars[5] / 64) & 0x3F;
    g_ScratchPad.cells.halves[4] = phase;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->timer * 2;
    g_ScratchPad.cells.halves[5] = phase << 6;
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(phase << 6), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[1]);
    for (i = 1; i < 32; i++) {
        g_ScratchPad.cells.halves[5] = ((i + g_ScratchPad.cells.halves[4]) & 0x3F) * 64;
        g_ScratchPad.cells.halves[0] =
            g_ScratchPad.cells.halves[1] + FIXED_MUL(rsin(i << 6), g_ScratchPad.cells.halves[1] / 2);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = 0;
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[0]), 0);
        setVector(&g_ScratchPadVectors[2], g_ScratchPadVectors[3].vx, g_ScratchPadVectors[3].vy, 0);
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(g_ScratchPad.cells.halves[5]), g_ScratchPad.cells.halves[1]), 0);
        prim = GFX_BeginPolyG4(1);
        setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB1(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* D_801EFDCC */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_CycloneFunnelTask};

/* D_801EFDD0 */
static PORT(const) Callback s_BMagicCycloneFunnelTaskStepHandlers[BMAGIC_CYCLONE_FUNNEL_TASK_STEP_COUNT] = {
    BMagic_CycloneFunnelWait, BMagic_CycloneFunnelApproach, BMagic_CycloneFunnelOrbit, BMagic_CycloneFunnelRise};
