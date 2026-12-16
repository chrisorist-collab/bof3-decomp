#include "engine/slus/slus.h"

/* Decrements g_UIMessageChoiceStep when the D_801490BA countdown is 2, and steps the countdown up by two otherwise. */
/* func_80151A48 */
MATCH void UI_MessagePrevChoice(void) {
    s8 value;

    value = g_UIChoiceBobOffsetBytes[0];
    if (value == 2) {
        g_UIMessageChoiceStep = g_UIMessageChoiceStep - 1;
    } else {
        g_UIChoiceBobOffsetBytes[0] = value + 2;
    }
}
