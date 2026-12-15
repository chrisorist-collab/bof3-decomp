/* Installs the enemy work script, mode and table pointers D_800C1990, Boss_EnemyScriptMode and D_800C199C, raises its 0x8 flag and moves the task work to mode 2. */
/* func_800C1848 */
MATCH static void Boss_InitEnemy(void) {
    Boss_StartEnemyScriptAction(g_BossEnemyScript, Boss_EnemyScriptMode, g_BossEnemyActions);
}
