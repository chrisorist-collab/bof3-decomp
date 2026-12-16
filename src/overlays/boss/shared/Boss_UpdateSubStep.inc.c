/* Copies the overlay three-entry step table D_800C1804 and calls the entry the scratchpad step index selects. */
/* func_800C1D98 (boss052), func_800C1EE4 (boss036) */
MATCH static void Boss_UpdateSubStep(void) {
    Callback steps[BOSS_SUB_STEP_COUNT];

    memcpy(steps, g_BossSubStepHandlers, sizeof(steps));
    steps[SELF(Actor)->header.step]();
}
