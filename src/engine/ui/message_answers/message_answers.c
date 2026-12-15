#include "engine/slus/slus.h"

/* func_80152370 */
/* Stores the answer message of choice slot 0 (row 0) and latches the mode flag for choice 0 or 1. */
/* func_80152370 */
MATCH void UI_MessageAnswerSet0(void) {
    g_UIMessageState.request = g_AnswerMessages[g_UIMessageWindow.selection_index];
    switch (g_UIMessageWindow.selection_index) {
        case 0:
            g_MenuYesNoCursor = 1;
            break;
        case 1:
            g_MenuYesNoCursor = 0;
            break;
        default:
            break;
    }
}

/* func_801523D0 */
/* Stores the answer message of choice slot 1 (row 2). */
/* func_801523D0 */
MATCH void UI_MessageAnswerSet1(void) {
    SLUS_SELECT_ANSWER_MESSAGE(2, 0x1E, 0x28);
}

/* func_80152420 */
/* Stores the answer message of choice slot 2 (row 4). */
/* func_80152420 */
MATCH void UI_MessageAnswerSet2(void) {
    SLUS_SELECT_ANSWER_MESSAGE(4, 0x1E, 0x32);
}

/* func_80152470 */
/* Stores the answer message of choice slot 3 (row 6). */
/* func_80152470 */
MATCH void UI_MessageAnswerSet3(void) {
    SLUS_SELECT_ANSWER_MESSAGE(6, 0x3C, 0x46);
}

/* func_801524C0 */
/* Stores the answer message of choice slot 4 (row 8). */
/* func_801524C0 */
MATCH void UI_MessageAnswerSet4(void) {
    SLUS_SELECT_ANSWER_MESSAGE(8, 0x1E, 0x32);
}

/* Stores table entry g_UIMessageChoice of the 0x8017F63C row in g_UIMessageRequest. */
/* func_80152510 */
MATCH void UI_MessageAnswerSet5(void) {
    g_UIMessageState.request = g_AnswerMessages[10 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the 0x8017F640 row in g_UIMessageRequest. */
/* func_8015253C */
MATCH void UI_MessageAnswerSet6(void) {
    g_UIMessageState.request = g_AnswerMessages[12 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the 0x8017F644 row in g_UIMessageRequest. */
/* func_80152568 */
MATCH void UI_MessageAnswerSet7(void) {
    g_UIMessageState.request = g_AnswerMessages[14 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the D_8017F648 row in g_UIMessageRequest. */
/* func_80152594 */
MATCH void UI_MessageAnswerSet8(void) {
    g_UIMessageState.request = g_AnswerMessages[16 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the D_8017F64C row in g_UIMessageRequest. */
/* func_801525C0 */
MATCH void UI_MessageAnswerSet9(void) {
    g_UIMessageState.request = g_AnswerMessages[18 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the D_8017F650 row in g_UIMessageRequest. */
/* func_801525EC */
MATCH void UI_MessageAnswerSet10(void) {
    g_UIMessageState.request = g_AnswerMessages[20 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the D_8017F654 row in g_UIMessageRequest. */
/* func_80152618 */
MATCH void UI_MessageAnswerSet11(void) {
    g_UIMessageState.request = g_AnswerMessages[22 + g_UIMessageWindow.selection_index];
}

/* Requests the answer message the selection picks from the D_8017F658 row. */
/* func_80152644 */
MATCH void UI_MessageAnswerSet12(void) {
    g_UIMessageState.request = g_AnswerMessages[24 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the D_8017F65C row in g_UIMessageRequest. */
/* func_80152670 */
MATCH void UI_MessageAnswerSet13(void) {
    g_UIMessageState.request = g_AnswerMessages[26 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the D_8017F660 row in g_UIMessageRequest. */
/* func_8015269C */
MATCH void UI_MessageAnswerSet14(void) {
    g_UIMessageState.request = g_AnswerMessages[28 + g_UIMessageWindow.selection_index];
}

/* Stores table entry g_UIMessageChoice of the D_8017F664 row in g_UIMessageRequest. */
/* func_801526C8 */
MATCH void UI_MessageAnswerSet15(void) {
    g_UIMessageState.request = g_AnswerMessages[30 + g_UIMessageWindow.selection_index];
}
