#include "magic063_03.h"

#define BMAGIC_SUDDEN_DEATH_ORBIT_STEP_COUNT 5

static void BMagic_SuddenDeathSpawn(void);
static void BMagic_SuddenDeathSlotUpdate(void);
static PORT(const) Callback s_BMagicSuddenDeathOrbitStepHandlers[BMAGIC_SUDDEN_DEATH_ORBIT_STEP_COUNT];

/* func_801EEC18 */
MATCH static void BMagic_SuddenDeathTask(void) {
    PartyMember* saved;
    PartyMember* swap;
    s32          count;

    BMagic_DispatchTaskPair(BMagic_SuddenDeathSpawn, Effect_StartOnZeroTick);
    count = 0;
    do {
        if (g_BMagicSuddenDeathOrbits[(u8)count].orbit.header.flags & 0x1) {
            saved                 = g_BattleEffectBattler;
            swap                  = g_BMagicSuddenDeathOrbits[(u8)count].owner;
            g_BMagicOrbit         = &g_BMagicSuddenDeathOrbits[(u8)count].orbit;
            g_BattleEffectBattler = swap;
            BMagic_SuddenDeathSlotUpdate();
            g_BattleEffectBattler = saved;
        }
        count += 1;
    } while ((u8)count < BMAGIC_ORBIT_ROW_COUNT);
}

/* func_801EECF8 */
MATCH static void BMagic_SuddenDeathSpawn(void) {
    u8 slot;
    u8 i;
    u8 battler;

    for (i = 0; i < BMAGIC_ORBIT_ROW_COUNT; i++) {
        g_BMagicSuddenDeathOrbits[i].orbit.header.flags = 0;
        g_BMagicSuddenDeathOrbits[i].orbit.header.mode  = 0;
        g_BMagicSuddenDeathOrbits[i].orbit.header.step  = 0;
    }
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 8; i++) {
        battler = i + BATTLE_PARTY_CHARACTERS_COUNT;
        if (!Battle_SlotIsBlocked(battler) && g_Battle.active_battler != i + BATTLE_PARTY_CHARACTERS_COUNT) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 104);
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].header.mode  = 0;
            g_BattleEffects[slot].pick.vars    = battler;
            SELF(PartyMember)->param.timer += 1;
        }
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        battler = i;
        if (!Battle_SlotIsBlocked(battler) && g_Battle.active_battler != battler) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 104);
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].header.mode  = 0;
            g_BattleEffects[slot].pick.vars    = i;
            SELF(PartyMember)->param.timer += 1;
        }
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEF30 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEF74 */
MATCH void BMagic_SuddenDeathTargetRun(void) {
    BMagicSuddenDeathStepHandlers handlers;

    handlers = g_BMagicSuddenDeathStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
}

/* func_801EEFE4 */
MATCH void BMagic_SuddenDeathTargetStart(void) {
    PartyMember* record;
    PartyMember* target;
    PartyMember* claims;
    PartyMember* count;
    u8           index;
    u8           claimed;
    u32          random;

    index = SELF(PartyMember)->pick.vars;
    if (index < BATTLE_PARTY_CHARACTERS_COUNT) {
        record = &g_Game.members[index];
    } else {
        record = (PartyMember*)&ENEMY_COMBATANT(index);
    }
    target                         = SELF(PartyMember);
    target->pos.x.fixed            = record->pos.x.fixed;
    target->pos.y.fixed            = record->pos.y.fixed;
    target->pos.z.fixed            = record->pos.z.fixed + TO_COORD(512);
    random                         = RANDOM_MASK(0xF);
    SELF(PartyMember)->arg.count   = random + 1;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.step += 1;
    claimed = BMagic_SuddenDeathMoteAlloc();
    if (claimed != GAME_NONE) {
        claims                                               = SELF(PartyMember);
        g_BMagicSuddenDeathOrbits[claimed].orbit.header.mode = 1;
        count                                                = SELF(PartyMember);
        g_BMagicSuddenDeathOrbits[claimed].owner             = claims;
        count->param.timer++;
    }
}

/* func_801EF110 */
MATCH void BMagic_SuddenDeathTargetWait(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        if (g_BattleEffectBattler->param.timer == 1) {
            SELF(PartyMember)->header.step = 3;
        } else {
            g_BattleEffectBattler->param.timer -= 1;
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801EF190 */
MATCH void BMagic_SuddenDeathTargetEnd(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Effect_Reset();
    }
}

/* func_801EF1C8 */
MATCH void BMagic_SuddenDeathBurstSpawn(void) {
    u8           i;
    u8           slot;
    u8           val;
    PartyMember* task;

    if (SELF(PartyMember)->param.timer != 0) {
        return;
    }
    i = 0;
    do {
        slot = BMagic_SuddenDeathMoteAlloc();
        if (slot != GAME_NONE) {
            task                                              = SELF(PartyMember);
            g_BMagicSuddenDeathOrbits[slot].orbit.header.mode = 0;
            g_BMagicSuddenDeathOrbits[slot].orbit.orbit_index = i;
            g_BMagicSuddenDeathOrbits[slot].owner             = task;
            val                                               = ((i >> 1) & 0x70) + (RANDOM_MASK(0xF)) + 1;
            g_BMagicSuddenDeathOrbits[slot].orbit.step.delay  = val;
            g_BMagicSuddenDeathOrbits[slot].orbit.frames_left = 64 - val;
            SELF(PartyMember)->param.timer++;
        }
        i++;
    } while (i < 0x5C);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
    SELF(PartyMember)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_EndOnZeroTick.inc.c"

/* func_801EF340 */
MATCH static void BMagic_SuddenDeathSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicSuddenDeathSlotModeHandlers, mode, g_BMagicOrbit);
}

/* func_801EF384 */
MATCH void BMagic_SuddenDeathBurstUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicSuddenDeathBurstStepHandlers, g_BMagicOrbit->header.step);
    if (g_BMagicOrbit->header.flags != 0 && g_BMagicOrbit->header.step != 0) {
        Effect_SetOrbitModelMatrix();
        BMagic_SuddenDeathMoteDraw();
        PopMatrix();
    }
}

#include "overlays/bmagic/shared/Effect_StartOrbit.inc.c"

/* func_801EF5CC */
MATCH static void BMagic_SuddenDeathBurstClose(void) {
    s32 threshold;

    g_BMagicOrbit->radius -= 2;
    g_BMagicOrbit->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + (rsin((s16)g_BMagicOrbit->angle) * g_BMagicOrbit->radius);
    g_BMagicOrbit->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + (rcos((s16)g_BMagicOrbit->angle) * g_BMagicOrbit->radius);
    g_BMagicOrbit->wedge_phase++;
    if (g_BMagicOrbit->fade_level < 0x10) {
        g_BMagicOrbit->fade_level += 2;
    }
    threshold = ((g_BMagicOrbit->orbit_index >> 5) * 8) + 0x20;
    if (g_BMagicOrbit->radius <= threshold) {
        g_BMagicOrbit->header.step++;
        if (g_BMagicOrbit->orbit_index == 0) {
            Battle_ApplyDamageFlags(g_BattleEffectBattler->pick.battler, 0x10);
        }
    }
}

/* func_801EF704 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOrbit.inc.c"

/* func_801EF880 */
MATCH static void BMagic_SuddenDeathBurstEnd(void) {
    BMAGIC_ORBIT_BATTLER_AND_CLEAR(BMagic_SuddenDeathOrbitClear);
}

/* func_801EF994 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetOrbitModelMatrix.inc.c"

/* Draws the four sparkle wedges round the orbiting effect. */
/* func_801EFA5C */
MATCH void BMagic_SuddenDeathMoteDraw(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    SVECTOR* vec;
    u8       i;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(g_BMagicOrbit->pos.x.fixed, g_BMagicOrbit->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[5] = g_BMagicOrbit->timer_05 * g_BMagicOrbit->fade_level;
    g_ScratchPad.cells.halves[6] = g_BMagicOrbit->timer_06 * g_BMagicOrbit->fade_level;
    g_ScratchPad.cells.halves[7] = g_BMagicOrbit->timer_07 * g_BMagicOrbit->fade_level;
    /* FAKE: the vector base in a local makes the centre vector the register base of the corner writes. */
    vec                          = g_ScratchPadVectors;
    g_ScratchPadVectors[0].vz    = 0;
    g_ScratchPadVectors[0].vy    = 0;
    vec[0].vx                    = 0;
    for (i = 0; i < 4; i++) {
        g_ScratchPad.cells.halves[0] = g_BMagicSuddenDeathWedgeInner[i];
        g_ScratchPad.cells.halves[1] = g_BMagicSuddenDeathWedgeOuter[i];
        g_ScratchPad.cells.halves[2] = g_BMagicSuddenDeathWedgeStartAngles[i];
        g_ScratchPad.cells.halves[3] = g_BMagicSuddenDeathWedgeEndAngles[i];
        g_ScratchPad.cells.halves[4] = ((g_BMagicOrbit->wedge_phase + g_BMagicSuddenDeathWedgePhases[i]) & 0xF) << 8;
        prim                         = GFX_BeginPolyG3(1);
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]),
                  g_ScratchPadVectors[1].vz = (u32)rsin(g_ScratchPad.cells.halves[4]) >> 7);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        Area_CellAddPrim(g_BMagicOrbit->pos.x.fixed, g_BMagicOrbit->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* func_801EFD7C */
MATCH void BMagic_SuddenDeathOrbitUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicSuddenDeathOrbitStepHandlers, g_BMagicOrbit->header.step);
    if (g_BMagicOrbit->header.flags != 0 && g_BMagicOrbit->header.step != 0) {
        Effect_SetOrbitModelMatrix();
        BMagic_SuddenDeathMoteDraw();
        PopMatrix();
    }
}

/* func_801EFE04 */
MATCH static void BMagic_SuddenDeathOrbitStart(void) {
    g_BMagicOrbit->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + (rsin(0) << 5);
    g_BMagicOrbit->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + (rcos(0) << 5);
    g_BMagicOrbit->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    g_BMagicOrbit->timer_05    = RANDOM_MASK(7) + 5;
    g_BMagicOrbit->timer_06    = RANDOM_MASK(7) + 5;
    g_BMagicOrbit->timer_07    = RANDOM_MASK(7) + 5;
    g_BMagicOrbit->angle       = 0;
    g_BMagicOrbit->roll_step   = 7;
    g_BMagicOrbit->fade_level  = 0;
    g_BMagicOrbit->step.delay  = 64;
    g_BMagicOrbit->wedge_phase = rand();
    g_BMagicOrbit->header.step += 1;
}

/* func_801EFF18 */
MATCH static void BMagic_SuddenDeathOrbitBrighten(void) {
    g_BMagicOrbit->angle       = (g_BMagicOrbit->angle + 0x20) & ANGLE_MASK;
    g_BMagicOrbit->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + (rsin((s16)g_BMagicOrbit->angle) << 5);
    g_BMagicOrbit->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + (rcos((s16)g_BMagicOrbit->angle) << 5);
    g_BMagicOrbit->fade_level += 2;
    g_BMagicOrbit->wedge_phase++;
    if (g_BMagicOrbit->fade_level == 0x10) {
        g_BMagicOrbit->header.step++;
    }
}

/* func_801EFFE8 */
MATCH static void BMagic_SuddenDeathOrbitCircle(void) {
    g_BMagicOrbit->angle       = (g_BMagicOrbit->angle + 0x20) & ANGLE_MASK;
    g_BMagicOrbit->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + (rsin(g_BMagicOrbit->angle) << 5);
    g_BMagicOrbit->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + (rcos((s16)g_BMagicOrbit->angle) << 5);
    g_BMagicOrbit->wedge_phase++;
    if (--g_BMagicOrbit->step.delay == 0) {
        if (g_BattleEffectBattler->header.step == 3) {
            g_BMagicOrbit->step.delay = 64;
        } else {
            g_BMagicOrbit->step.delay = 1;
        }
        g_BMagicOrbit->header.step++;
    }
}

/* func_801F00F0 */
MATCH static void BMagic_SuddenDeathOrbitSpin(void) {
    if (g_BattleEffectBattler->header.step == 3) {
        g_BMagicOrbit->wedge_phase += 4;
        g_BMagicOrbit->angle = (g_BMagicOrbit->angle + 0x40) & ANGLE_MASK;
    } else {
        g_BMagicOrbit->wedge_phase += 1;
        g_BMagicOrbit->angle = (g_BMagicOrbit->angle + 0x20) & ANGLE_MASK;
    }
    g_BMagicOrbit->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + (rsin((s16)g_BMagicOrbit->angle) << 5);
    g_BMagicOrbit->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + (rcos((s16)g_BMagicOrbit->angle) << 5);
    if (--g_BMagicOrbit->step.delay == 0) {
        g_BMagicOrbit->header.step++;
    }
}

/* func_801F0220 */
MATCH static void BMagic_SuddenDeathOrbitFade(void) {
    if (g_BattleEffectBattler->header.step == 3) {
        g_BMagicOrbit->wedge_phase += 2;
        g_BMagicOrbit->angle = (g_BMagicOrbit->angle + 0x40) & ANGLE_MASK;
    } else {
        g_BMagicOrbit->wedge_phase += 1;
        g_BMagicOrbit->angle = (g_BMagicOrbit->angle + 0x20) & ANGLE_MASK;
    }
    g_BMagicOrbit->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + (rsin((s16)g_BMagicOrbit->angle) << 5);
    g_BMagicOrbit->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + (rcos((s16)g_BMagicOrbit->angle) << 5);
    if (--g_BMagicOrbit->fade_level == 0) {
        g_BattleEffectBattler->param.timer--;
        BMagic_SuddenDeathOrbitClear();
    }
}

/* func_801F0354 */
MATCH u32 BMagic_SuddenDeathMoteAlloc(void) {
    u8 index;

    for (index = 0u; index < BMAGIC_ORBIT_ROW_COUNT; index++) {
        if ((g_BMagicSuddenDeathOrbits[index].orbit.header.flags & 0x1) == 0) {
            g_BMagicSuddenDeathOrbits[index].orbit.header.flags |= 1;
            return index;
        }
    }
    return 0xFFu;
}

/* func_801F03B0 */
MATCH void BMagic_SuddenDeathOrbitClear(void) {
    BMAGIC_CLEAR_ORBIT(g_BMagicOrbit);
}

/* D_801F0400 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_SuddenDeathTargetRun};
/* D_801F0404 */
Callback g_BMagicSuddenDeathSlotModeHandlers[BMAGIC_SUDDEN_DEATH_SLOT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_SuddenDeathBurstUpdate, (Callback)BMagic_SuddenDeathOrbitUpdate};

/* D_801F040C */
PORT(const)
Callback g_BMagicSuddenDeathBurstStepHandlers[BMAGIC_SUDDEN_DEATH_BURST_STEP_COUNT] = {
    Effect_StartOrbit, BMagic_SuddenDeathBurstClose, Effect_StepOrbit, BMagic_SuddenDeathBurstEnd};

/* D_801F041C */
s16 g_BMagicSuddenDeathWedgeInner[BMAGIC_SUDDEN_DEATH_WEDGE_INNER_COUNT] = {96, 48, 96, 48};

/* D_801F0424 */
s16 g_BMagicSuddenDeathWedgeOuter[BMAGIC_SUDDEN_DEATH_WEDGE_OUTER_COUNT] = {48, 128, 48, 128};

/* D_801F042C */
s16 g_BMagicSuddenDeathWedgeStartAngles[BMAGIC_SUDDEN_DEATH_WEDGE_START_ANGLE_COUNT] = {256, 1280, 3840, 2816};

/* D_801F0434 */
s16 g_BMagicSuddenDeathWedgeEndAngles[BMAGIC_SUDDEN_DEATH_WEDGE_END_ANGLE_COUNT] = {1024, 1792, 3072, 2304};

/* D_801F043C */
u8 g_BMagicSuddenDeathWedgePhases[BMAGIC_SUDDEN_DEATH_WEDGE_PHASE_COUNT] = {0, 255, 0, 255};

/* D_801F0440 */
static PORT(const) Callback s_BMagicSuddenDeathOrbitStepHandlers[BMAGIC_SUDDEN_DEATH_ORBIT_STEP_COUNT] = {
    BMagic_SuddenDeathOrbitStart, BMagic_SuddenDeathOrbitBrighten, BMagic_SuddenDeathOrbitCircle,
    BMagic_SuddenDeathOrbitSpin, BMagic_SuddenDeathOrbitFade};

/* D_801F0454 */
BMagicOrbitRow g_BMagicSuddenDeathOrbits[BMAGIC_ORBIT_ROW_COUNT] = {{{{0}}}};

/* D_801F1054 */
BMagicOrbit* g_BMagicOrbit ALIGNED(4) = NULL;

/* func_801EF40C */
