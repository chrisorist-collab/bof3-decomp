/* The new game start: the countdown, then the first scene. */
#include "start_08.h"

/* func_801E2584 */
MATCH void Menu_StartNewGame(void) {
    u32* p;
    u8*  counter;
    u8   count;
    s32  i;

    counter  = &D_8014865F;
    count    = *counter;
    *counter = count - 1;
    if (count == 0) {
        g_SceneStep[0]     = 0;
        g_GameArea.area_id = 0xFFFF;
        Scene_Start(SCENARIO_NEW_GAME);
        i = 0x13;
        p = (u32*)(g_SceneStep + 0x636);
        for (; i >= 0; i--) {
            *p = 0;
            p -= 2;
        }
        SYS_ThreadReplace(Game_UpdateMain);
    }
    if (WINDOW_EFFECT_BUSY()) {
        Menu_DrawClutStrip(g_SaveData.window_clut);
        Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
        Menu_DrawConfigWindow(0x1C, 0x40);
        Menu_DrawConfigCommandRow(0, 0x70, 0x26);
    }
}
