/* area021: one source file; the bytes show no boundary inside this image. */
#include "area021_13.h"
#include "hooks/mods.h"

/* func_801F2C08 */
MATCH void Area_DoNothing(void) {
}

/* func_801F2C10 */
MATCH void Area_AnswerPayZenny(void) {
    s8  sel;
    u16 request;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        if (g_SaveData.zenny < 20) {
            request = 0x17;
        } else {
            Party_SpendZenny(20, 0);
            request = 0x11;
        }
    } else {
        request = 0x18;
    }
    g_UIMessageState.request = request;
}

/* func_801F2C6C */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* func_801F2C98 */
MATCH void Area_AnswerSellHerb(void) {
    u16 value;
    s32 amount;
    u8  count;

    if (g_UIMessageChoice == 0) {
        if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 0) != 0) {
            amount = HOOK_VALUE(HOOK_PRICE_SELL, (g_ScriptVars[3] != 0) ? (g_ScriptVars[3] * 10 + 10) : 10,
                                ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB);
            TEXT_Format(g_TextVariables[1], g_AreaPriceFormat, amount);
            g_UIMessageState.request = MSG_AREA021_SOLD_HERB_THANKS;
            Party_AddZenny(amount, 0);
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 1, 0);
            SYS_SetFlag(g_SceneFlags, 0x12);
            return;
        }
        value = MSG_AREA021_NO_HERB;
    } else {
        count           = g_ScriptVars[3] + 1;
        g_ScriptVars[3] = count;
        if (count == 8) {
            value           = MSG_AREA021_HELP_REFUSED;
            g_ScriptVars[3] = 0;
        } else {
            value = MSG_AREA021_ASK_HELP_HERB;
        }
    }
    g_UIMessageState.request = value;
}
