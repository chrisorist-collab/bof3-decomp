/* magic063: code that recurs in other battle magic overlays. */
#include "magic063_03.h"

#define BMAGIC_SUDDEN_DEATH_ORBIT_STEP_COUNT 5

static PORT(const) Callback s_BMagicSuddenDeathOrbitStepHandlers[BMAGIC_SUDDEN_DEATH_ORBIT_STEP_COUNT];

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

/* D_801F0440 */
static PORT(const) Callback s_BMagicSuddenDeathOrbitStepHandlers[BMAGIC_SUDDEN_DEATH_ORBIT_STEP_COUNT] = {
    BMagic_SuddenDeathOrbitStart, BMagic_SuddenDeathOrbitBrighten, BMagic_SuddenDeathOrbitCircle,
    BMagic_SuddenDeathOrbitSpin, BMagic_SuddenDeathOrbitFade};

/* D_801F0454 */
BMagicOrbitRow g_BMagicSuddenDeathOrbits[BMAGIC_ORBIT_ROW_COUNT] = {{{{0}}}};
