#define FAKE_DECL_START08_TIMER_VOLATILE
#define FAKE_DECL_START08_PENDING_CURSOR_VOLATILE
#include "start_08.h"

/* func_801D7240 */
MATCH void Menu_StartCursorReset(void) {
    EXTERN_PARTY_CURSOR_U8;
    u8 state;
    u8 pending;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    func_801D9110();
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    /* Volatile on the timer and the latched byte keeps the retail store order: plain loads are hoisted above the timer store. */
    D_80148654         = 5;
    state              = g_MenuPhaseSubStep;
    pending            = D_80148665;
    D_801ED648         = 0;
    D_80148656         = pending;
    g_MenuPhaseSubStep = state + 1;
}
