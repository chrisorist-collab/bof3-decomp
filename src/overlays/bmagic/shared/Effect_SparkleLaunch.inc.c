/* The launch offset row of the sparkle record being updated: the table has 32 rows, selected by the sparkle index. */
#define EFFECT_SPARKLE_ROW_MASK 0x1F
#define EFFECT_SPARKLE_OFFSET() (EFFECT_SPARKLE_OFFSETS[EFFECT_SPARKLE_TASK->unk_07 & EFFECT_SPARKLE_ROW_MASK])

/* Waits out the launch delay of the current sparkle. */
/* Effect_SparkleLaunch (magic070, magic071, magic072, magic073, magic074, magic162, magic168) */
/* func_801EF478 (magic162, magic168), func_801EF47C (magic070, magic071, magic072), func_801EF850 (magic074), func_801EF864 (magic073) */
MATCH void Effect_SparkleLaunch(void) {
    PartyMember* battler;

    if (--EFFECT_SPARKLE_TASK->timer_05 == 0) {
        battler                       = g_BattleEffectBattler;
        EFFECT_SPARKLE_TASK->pos.x    = battler->pos.x;
        EFFECT_SPARKLE_TASK->pos.y    = battler->pos.y;
        EFFECT_SPARKLE_TASK->pos.z    = battler->pos.z;
        EFFECT_SPARKLE_TASK->screen_x = battler->screen_x.value;
        EFFECT_SPARKLE_TASK->screen_y = battler->screen_y.value;
        if (EFFECT_SPARKLE_OFFSET().vx < 0) {
            EFFECT_SPARKLE_TASK->screen_x += EFFECT_SPARKLE_OFFSET().vx - RANDOM_MASK(7);
        } else {
            EFFECT_SPARKLE_TASK->screen_x += EFFECT_SPARKLE_OFFSET().vx + RANDOM_MASK(7);
        }
        EFFECT_SPARKLE_TASK->screen_y -= EFFECT_SPARKLE_OFFSET().vy + RANDOM_MASK(7);
        /* FAKE: reread the work pointer after the y store. */
        FAKE_BARRIER();
        EFFECT_SPARKLE_TASK->base_screen_x = EFFECT_SPARKLE_TASK->screen_x;
        EFFECT_SPARKLE_TASK->unk_0A        = RANDOM_MASK(1);
        EFFECT_SPARKLE_TASK->phase_0C      = rand();
        EFFECT_SPARKLE_TASK->unk_07        = EFFECT_SPARKLE_RISE[EFFECT_SPARKLE_TASK->sparkle_type] + RANDOM_MASK(6);
        EFFECT_SPARKLE_TASK->timer_05      = 16;
        EFFECT_SPARKLE_TASK->unk_06        = 0;
        EFFECT_SPARKLE_TASK->header.step++;
    }
}
