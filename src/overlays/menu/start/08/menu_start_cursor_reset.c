#define FAKE_DECL_START08_TIMER_VOLATILE
#define FAKE_DECL_START08_PENDING_CURSOR_VOLATILE
#include "start_08.h"

/* func_801D7240 */
MATCH void Menu_StartCursorReset(void) {
    u8 state;
    u8 pending;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_SkillsOpenPanels();
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    /* Volatile on the timer and the latched byte keeps the retail store order: plain loads are hoisted above the timer store. */
    g_MenuSelectValue          = 5;
    state                      = g_MenuPhaseSubStep;
    pending                    = g_MenuSkillsPartyCursor;
    g_StartSkillsCommandCursor = 0;
    g_PartyCursor              = pending;
    g_MenuPhaseSubStep         = state + 1;
}
