/* func_801F3348 */
MATCH void Area_PinActorToScrollX(void) {
    if (g_AreaScrollTargetX <= TO_COORD(46)) {
        SELF(Actor)->pos.x.fixed = g_AreaScrollTargetX;
    }
}

/* func_801F3378 */
MATCH s32 Area_FairyVillageCheckEventCell(u16 handler_x, u16 handler_y) {
    if (handler_x == 0x3F && handler_y == 0xE && g_Game.members[0].facing == FACING_UP) {
        if (g_ScenarioState.scenario_id >= SCENARIO_ADULT_DAUNA) {
            g_SaveData.scene_event.mode = 0x1A;
        } else {
            g_SaveData.scene_event.mode = SCENE_EVENT_MESSAGE;
        }
        return 1;
    }
    return 0;
}

/* func_801F33E4 */
MATCH u16 Area_FairyVillageDolphinReturnFromCell(s32 entry_x, s32 entry_y) {
    u8* flag;

    if ((u32)(FIX_INT(entry_x) - 65) < 4 && (u32)(FIX_INT(entry_y) - 20) < 4) {
        flag = &g_FairyReturnArmed;
        if (*flag != 0) {
            *flag = 0;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
            Game_RequestAreaChange(g_SaveData.return_point.area_id, g_SaveData.return_point.x,
                                   g_SaveData.return_point.y, FACING_DOWN_RIGHT);
        }
    } else {
        g_FairyReturnArmed = 1;
    }
    return 0;
}
