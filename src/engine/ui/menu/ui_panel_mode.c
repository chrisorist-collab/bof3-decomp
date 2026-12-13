/* The panel modes: run, idle, menu slide and cursor. */
#include "engine/game/00/game_00.h"

/* func_80199558 */
/* Runs the panel handler of the current task's mode. */
/* func_80199558 */
MATCH void UI_PanelUpdateMode(void) {
    u8 index;

    index = g_UIPanelCurrent->mode;
    g_UIPanelModeHandlers[index]();
}

/* func_8019959C */
/* Does nothing: state 0 of every panel step table. */
/* func_8019959C */
MATCH void UI_PanelStepIdle(void) {
}

/* func_801995A4 */
/* Runs the menu panel step of its state, then draws its item list. */
/* func_801995A4 */
MATCH void UI_PanelUpdateMenu(void) {
    g_UIPanelStepHandlers[g_UIPanelCurrent->state]();
    UI_DrawItemListPanel(g_UIPanelCurrent);
}

/* func_801995F8 */
/* Moves the menu panel left by 32 pixels to x -170, then returns it to state 0. */
/* func_801995F8 */
MATCH void UI_PanelSlideOutMenu(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_FLOOR_X);
}

/* func_80199638 */
/* Moves the menu panel right by 32 pixels to x 80, then returns it to state 0. */
/* func_80199638 */
MATCH void UI_PanelSlideInMenu(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 80);
}

/* func_80199678 */
MATCH void UI_CursorDrawPanel(void) {
    UI_CursorDraw(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, 0);
}
