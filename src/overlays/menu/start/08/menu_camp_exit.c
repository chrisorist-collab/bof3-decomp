/* Leaving the camp. */
#include "start_08.h"

/* func_801E62A8 */
MATCH void Menu_ExitCamp(void) {
    u16* count;
    u8   i;

    if (WINDOW_EFFECT_IDLE()) {
        for (i = 0; i < CHAR_INDEX_COUNT; i++) {
            Menu_RollPanelIcons(i);
            Char_RebuildStats(&g_SaveData.characters[i]);
        }
        if (g_TitleChoiceCursor != 0) {
            count               = &g_GameMode;
            g_GameEntrySubstate = MENU_CAMP_STEP_INIT;
            (*count)++;
        } else {
            SYS_ThreadReplace(Game_UpdateMain);
        }
        g_MenuStep.state = 0;
        D_80148653       = 0;
        g_MenuSelectRow  = 0;
    }
}
