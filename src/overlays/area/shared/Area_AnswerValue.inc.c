/* Shared by 2 units; verify every image after a change. */
/* func_801F2C04 */
MATCH static void Area_AnswerSelectValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFF, 0x64, 0x65);
}

/* Shared by 2 units; verify every image after a change. */
/* func_801F2C44 */
MATCH static void Area_AnswerValueAlt(void) {
    Area_WorldMapSelectAnswerValue(0xFFFF, 0xC8, 0xC9);
}

/* Shared by 2 units; verify every image after a change. */
/* func_801F2C84 */
MATCH static void Area_AnswerPickMessage(void) {
    g_UIMessageState.request = g_AreaAnswerMessages[g_UIMessageChoice];
}
