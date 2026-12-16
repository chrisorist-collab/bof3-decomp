#include "bate_00.h"

/* The bate overlay entry: the shared menu step byte selects the handler. */
/* func_801D0D9C */
MATCH void Menu_UpdateBateStep(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStepHandlers, g_MenuStep.step);
}

/* func_801D0DD8 */
MATCH void Menu_BateStep0(void) {
    g_MenuStep.sub_step = 0;
    g_MenuStep.state    = 0;
    g_MenuStep.step     = g_MenuBateMode + 2;
}

/* func_801D0E04 */
MATCH void Menu_ResetPanels(void) {
    u16* count;

    UI_PanelResetTasks();
    count = &g_GameEntrySubstate;
    *count += 1;
}

/* func_801D0E38 */
MATCH void Menu_UpdateBateStep2(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep2SubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D0E74 */
MATCH void Menu_UpdateBateStep2Sub0(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep2Sub0StepHandlers, g_MenuStep.state);
}

/* func_801D0EB0 */
MATCH void Menu_StartFadeIn(void) {
    u8* count;

    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    count = &g_MenuStep.state;
    *count += 1;
}

/* func_801D0EE4 */
MATCH void Menu_BateOpenEquipPanels(void) {
    u8* base = &g_SaveData.window_clut;
    Menu_DrawClutStrip(*base);
    if (WINDOW_EFFECT_BUSY()) {
        return;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    Menu_BateInitEquipPanels();
    g_MenuSelectValue = 4;
    g_MenuPhaseState++;
    strncpy((char*)g_SaveData.characters[CHAR_INDEX_WHELP].name, (char*)g_BateBeydName, 5);
}

/* func_801D0F70 */
MATCH void Menu_BateWaitPanelsOpen(void) {
    u8* timer;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        g_BateEquipState.unk_00 = 0;
        g_BateEquipState.unk_04 = 1;
        g_BateEquipState.unk_08 = 0;
        g_MenuStep.state        = 0;
        g_MenuStateSlot3        = 0;
        g_MenuStep.sub_step += 1;
    }
}

/* func_801D0FF8 */
MATCH void Menu_UpdateBateStep2Sub1(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep2Sub1StepHandlers, g_MenuStep.state);
    Menu_DrawClutStrip(g_SaveData.window_clut);
}

/* func_801D1044 */
MATCH void Menu_BateSelectEquipSlot(void) {
    s32 pressed;
    u8* item;
    u8* step;
    s32 category;

    g_UIPanelTasks[4].active = 1;
    g_UIPanelTasks[4].pos.vx = g_MenuSubPanelX + 6;
    g_UIPanelTasks[4].pos.vy = (u16)(g_MenuSubPanelY + (g_UIPanelTasks[1].v.selection.cursor * 13 + 0x57));
    pressed = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & INPUT_DIRECTIONAL) & (PADLup | PADLdown);
    g_UIPanelTasks[1].v.selection.selected = GAME_NONE;
    g_UIPanelTasks[1].flags                = 1;
    if (pressed != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x01));
        g_UIPanelTasks[1].v.selection.cursor ^= 3;
    }
    g_UIPanelTasks[0].v.vars[1] = g_UIPanelTasks[1].v.selection.cursor;
    if (g_UIPanelTasks[1].v.selection.cursor == 0 || g_UIPanelTasks[1].v.selection.cursor != 3) {
        item     = &g_SaveData.characters[7].equip.weapon;
        category = 1;
    } else {
        item     = &g_SaveData.characters[7].equip.armor;
        category = 2;
    }
    g_BateDescriptionMessageId = Item_GetDescription(category, *item);
    g_BatePromptMessageId      = 0xDC;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x03));
        step                                   = &g_MenuStep.state;
        g_UIPanelTasks[0].v.vars[3]            = g_BattleOwners->type;
        g_UIPanelTasks[1].v.selection.selected = g_UIPanelTasks[1].v.selection.cursor;
        (*step)++;
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x06));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_UIPanelTasks[0].state   = 1;
        g_UIPanelTasks[1].state   = 1;
        g_UIPanelTasks[2].state   = 1;
        g_UIPanelTasks[3].state   = 1;
        g_UIPanelTasks[4].active  = 0;
        g_UIPanelTasks[21].active = 0;
        g_MenuSelectValue         = 5;
        g_MenuStep.state          = 0;
        g_MenuStep.sub_step += 1;
    }
}
