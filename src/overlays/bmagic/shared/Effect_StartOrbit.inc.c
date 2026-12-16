/* Starts the effect's next orbit once its delay runs out. */
/* func_801EEFAC (magic106), func_801EF40C (magic063) */
MATCH static void Effect_StartOrbit(void) {
    u8 phase;

    if (--g_BMagicOrbit->step.delay == 0) {
        g_ScratchPad.cells.halves[0] = (g_BMagicOrbit->orbit_index >> 5) * 16 + 0x60;
        phase                        = g_BMagicOrbit->orbit_index & 0x1F;
        g_ScratchPad.cells.halves[2] = phase << 7;
        g_BMagicOrbit->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + rsin(phase << 7) * g_ScratchPad.cells.halves[0];
        g_BMagicOrbit->pos.y.fixed =
            g_BattleEffectBattler->pos.y.fixed + rcos(g_ScratchPad.cells.halves[2]) * g_ScratchPad.cells.halves[0];
        g_BMagicOrbit->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        g_BMagicOrbit->angle       = g_ScratchPad.cells.halves[2];
        g_BMagicOrbit->timer_05    = RANDOM_MASK(7) + 5;
        g_BMagicOrbit->timer_06    = RANDOM_MASK(7) + 5;
        g_BMagicOrbit->timer_07    = RANDOM_MASK(7) + 5;
        g_BMagicOrbit->roll_step   = 0;
        g_BMagicOrbit->fade_level  = 0;
        g_BMagicOrbit->step.z_step = RANDOM_MASK(3) << 3;
        g_BMagicOrbit->wedge_phase = rand();
        g_BMagicOrbit->radius      = g_ScratchPad.cells.halves[0];
        g_BMagicOrbit->header.step++;
    }
}
