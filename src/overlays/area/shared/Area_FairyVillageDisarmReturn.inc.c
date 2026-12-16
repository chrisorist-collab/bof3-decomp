/* func_801F32D8 */
MATCH void Area_FairyVillageResetReturn(void) {
    if (g_ScenarioState.scenario_id >= SCENARIO_ADULT_DAUNA) {
        Fairy_InitVillage();
    }
    g_FairyReturnArmed = 0;
    if (g_GameArea.cell_type != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
    }
}
