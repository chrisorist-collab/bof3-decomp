#include "engine/slus/slus.h"

/* func_801519F8 */
MATCH void UI_MessageNextChoice(void) {
    s8 value;

    value = g_UIChoiceBobOffsetBytes[0];
    if (value == -2) {
        g_UIMessageChoiceStep = g_UIMessageChoiceStep + 1;
    } else {
        g_UIChoiceBobOffsetBytes[0] = value - 2;
    }
}
