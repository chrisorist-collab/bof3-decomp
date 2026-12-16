/* Shared by 29 units; verify every image after a change. */
/* func_800C18A0 (boss014, boss015, boss024, boss029, boss030), func_800C18B8 (boss050), func_800C18BC (boss007), func_800C18C4 (boss035), func_800C18E0 (boss054), func_800C1934 (boss023), func_800C1964 (boss017), func_800C1978 (boss031, boss032), func_800C1984 (boss052), func_800C198C (boss021), func_800C19B8 (boss022), func_800C19C4 (boss051), func_800C19C8 (boss002), func_800C19E4 (boss038), func_800C1AF0 (boss028), func_800C1B14 (boss013), func_800C1B18 (boss012), func_800C1B24 (boss036), func_800C1BBC (boss004), func_800C1CA4 (boss033), func_800C1D60 (boss034) */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}
