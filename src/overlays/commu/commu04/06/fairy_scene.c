#include "commu04_06.h"

static void Fairy_SetupCopyItemPanel(void);

/* The commu04 overlay entry: the shared commu step byte selects the handler,
 * then the menu panels refresh while the game state is still zero. */
/* func_801D0C04 */
MATCH static void Fairy_UpdateCopyShop(void) {
    g_Commu04StepHandlers[g_CommuStep]();
    if (g_GameRequest == GAME_REQUEST_IDLE) {
        UI_PanelUpdateTasks();
    }
}

/* func_801D0C5C */
MATCH static void Fairy_UpdateCopyShopSteps(void) {
    SYS_DISPATCH_BYTE(g_Commu04Step0StepHandlers, g_CommuSubStep);
}

/* func_801D0C98 */
MATCH static void Fairy_AskCopyItem(void) {
    u8* state = &g_GameRequest;

    if (*state != GAME_REQUEST_MESSAGE) {
        UI_MessageStartArea(MSG_AREA175_PICK_ITEM);
        *state = GAME_REQUEST_MESSAGE;
        g_CommuSubStep += 1;
    }
}

/* func_801D0CF4 */
MATCH static void Fairy_OpenCopyItemPanel(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        UI_PanelResetTasks();
        Fairy_SetupCopyItemPanel();
        g_FairyCopyHeaderSlide = 4;
        g_CommuSubStep += 1;
    }
}

/* The fairy job picker: the choice panel walks the item list and confirm stores the pick. */
/* func_801D0D4C */
MATCH static void Fairy_PickCopyItem(void) {
    s32 buttons;
    u32 row_limit;
    u32 row_count;
    u8  old_cursor;
    u8  new_row;
    u8  item_entry;
    u8* selection;

    if (g_FairyCopyHeaderSlide != 0) {
        g_FairyCopyHeaderSlide--;
    }
    UI_WindowDraw(20, (0x12 - (g_FairyCopyHeaderSlide * 12)) & 0xFFFE, 280, 19,
                  UI_WINDOW_OPEN_ALL | UI_WINDOW_STYLE_TRANSLUCENT, g_SaveData.window_style);
    UI_WindowDrawOutline(22, 20 - (g_FairyCopyHeaderSlide * 12), 275, 15, UI_WINDOW_OUTLINE_PLAIN);
    if (g_UIPanelTasks[0].state != 0) {
        return;
    }
    g_UIPanelTasks[1].active = 1;
    g_UIPanelTasks[1].pos.vx = g_UIPanelTasks[0].pos.vx + 7;
    g_UIPanelTasks[1].pos.vy = (u16)(g_UIPanelTasks[0].pos.vy +
                                     ((g_Commu04ItemPanel.group_cursor - g_Commu04ItemPanel.group_first) * 0xD + 0x1A));
    buttons                  = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    if (buttons & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_Commu04ItemPanel.message_id = 0x32;
        g_Commu04ItemPanel.group--;
        if ((s8)g_Commu04ItemPanel.group < 0) {
            g_Commu04ItemPanel.group = 3;
        }
    } else if (buttons & PADLright) {
        g_Commu04ItemPanel.message_id = 0x31;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_Commu04ItemPanel.group++;
        if (g_Commu04ItemPanel.group >= 4U) {
            g_Commu04ItemPanel.group = 0;
        }
    }
    old_cursor = g_Commu04ItemPanel.group_cursor;
    if (buttons & PADLup) {
        if (old_cursor != 0) {
            g_Commu04ItemPanel.group_cursor = (g_Commu04ItemPanel.group_cursor - 1);
        }
        if (g_Commu04ItemPanel.group_cursor < g_Commu04ItemPanel.group_first) {
            g_Commu04ItemPanel.confirm_timer = MENU_LIST_SCROLL_UP_STEP;
        }
    } else if (buttons & PADLdown) {
        if (old_cursor < 0x7FU) {
            g_Commu04ItemPanel.group_cursor = (g_Commu04ItemPanel.group_cursor + 1);
        }
        if (g_Commu04ItemPanel.group_cursor >= g_Commu04ItemPanel.group_first + 9) {
            g_Commu04ItemPanel.confirm_timer = MENU_LIST_SCROLL_DOWN_STEP;
        }
    } else if (buttons & PADL1) {
        row_limit = g_Commu04ItemPanel.group_first & BYTE_MASK;
        if (row_limit == 0) {
            g_Commu04ItemPanel.group_cursor = 0U;
        } else if (row_limit < 9U) {
            g_Commu04ItemPanel.group_cursor = (g_Commu04ItemPanel.group_cursor - g_Commu04ItemPanel.group_first);
            g_Commu04ItemPanel.group_first  = 0U;
        } else {
            g_Commu04ItemPanel.group_cursor = (g_Commu04ItemPanel.group_cursor - 9);
            g_Commu04ItemPanel.group_first  = g_Commu04ItemPanel.group_first - 9;
        }
    } else if (buttons & PADR1) {
        row_count = g_Commu04ItemPanel.group_first & BYTE_MASK;
        if (row_count == 119) {
            g_Commu04ItemPanel.group_cursor = 0x7FU;
        } else if (row_count >= 111U) {
            new_row                         = g_Commu04ItemPanel.group_cursor + 0x77;
            g_Commu04ItemPanel.group_cursor = new_row - g_Commu04ItemPanel.group_first;
            g_Commu04ItemPanel.group_first  = 0x77;
        } else {
            g_Commu04ItemPanel.group_cursor = (g_Commu04ItemPanel.group_cursor + 9);
            g_Commu04ItemPanel.group_first  = g_Commu04ItemPanel.group_first + 9;
        }
    }
    if (old_cursor != g_Commu04ItemPanel.group_cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_Commu04ItemPanel.confirm_timer == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
            g_UIPanelTasks[1].active = 0;
            g_UIPanelTasks[0].state  = 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_CommuSubStep += 1;
        } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
            item_entry = g_ItemCategoryIds[g_Commu04ItemPanel.group][g_Commu04ItemPanel.group_cursor];
            if (item_entry == 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
            selection                                         = &g_SaveData.scene_event.selection;
            g_SaveData.fairy_jobs[*selection].record_state    = item_entry;
            g_SaveData.fairy_jobs[*selection].copy_slot_state = g_Commu04ItemPanel.group;
            g_UIPanelTasks[0].state                           = 1;
            g_UIPanelTasks[1].active                          = 0;
            g_CommuSubStep                                    = 4;
        }
        item_entry = g_ItemCategoryIds[g_Commu04ItemPanel.group][g_Commu04ItemPanel.group_cursor];
        if (item_entry != 0) {
            UI_TextDraw(29, 21, UI_TEXT_NORMAL, 0xFF,
                        UI_MessageGetText(Item_GetDescription(g_Commu04ItemPanel.group, item_entry) & HALF_MASK));
        }
    }
}

/* func_801D11DC */
MATCH static void Fairy_CloseCopyItemPanel(void) {
    if (g_FairyCopyHeaderSlide < 4U) {
        g_FairyCopyHeaderSlide += 1;
    }
    UI_WindowDraw(20, (0x12 - (g_FairyCopyHeaderSlide * 12)) & 0xFFFE, 280, 19,
                  UI_WINDOW_OPEN_ALL | UI_WINDOW_STYLE_TRANSLUCENT, g_SaveData.window_style);
    UI_WindowDrawOutline(22, 20 - (g_FairyCopyHeaderSlide * 12), 275, 15, UI_WINDOW_OUTLINE_PLAIN);
    if (g_UIPanelTasks[0].state == 0) {
        UI_PanelResetTasks();
        MESSAGE_START_WAIT(MSG_AREA175_SEE_YOU_LATER);
        g_CommuStep += 1;
    }
}

/* func_801D12C8 */
MATCH static void Fairy_ConfirmCopyItem(void) {
    u8* record;
    s32 i;
    u8  flags;

    if (g_FairyCopyHeaderSlide < 4U) {
        g_FairyCopyHeaderSlide += 1;
    }
    UI_WindowDraw(20, (0x12 - (g_FairyCopyHeaderSlide * 12)) & 0xFFFE, 280, 19,
                  UI_WINDOW_OPEN_ALL | UI_WINDOW_STYLE_TRANSLUCENT, g_SaveData.window_style);
    UI_WindowDrawOutline(22, 20 - (g_FairyCopyHeaderSlide * 12), 275, 15, UI_WINDOW_OUTLINE_PLAIN);
    if (g_UIPanelTasks[0].state != 0) {
        return;
    }

    UI_PanelResetTasks();
    /* kept: retail indexes g_FairyJobs by the selection at every use; a FairyJob local shrinks the image by 0x50 bytes. */
    switch (g_SaveData.fairy_jobs[g_SaveData.scene_event.selection].copy_slot_state & 0xF) {
        case ITEM_CATEGORY_ITEM:
            flags = g_Items[g_SaveData.fairy_jobs[g_SaveData.scene_event.selection].record_state].flags;
            break;
        case ITEM_CATEGORY_WEAPON:
            flags = g_Weapons[g_SaveData.fairy_jobs[g_SaveData.scene_event.selection].record_state].header.flags;
            break;
        case ITEM_CATEGORY_ARMOR:
            flags = g_Armors[g_SaveData.fairy_jobs[g_SaveData.scene_event.selection].record_state].header.flags;
            break;
        default:
            flags = g_Accessories[g_SaveData.fairy_jobs[g_SaveData.scene_event.selection].record_state].header.flags;
            break;
    }

    /* The copy shop handles the unsellable rows like the vital items. */
    if (flags & ITEM_UNSELLABLE) {
        UI_MessageStartArea(MSG_AREA175_COPY_CANNOT_HELP);
        g_CommuSubStep = 6;
    } else {
        record = Item_GetRecord(g_SaveData.fairy_jobs[g_SaveData.scene_event.selection].copy_slot_state,
                                g_SaveData.fairy_jobs[g_SaveData.scene_event.selection].record_state);
        for (i = 0; i < ITEM_NAME_LENGTH; i++) {
            g_TextVariables[0][i] = record[i];
        }
        g_TextVariables[0][ITEM_NAME_LENGTH] = 0;
        UI_MessageStartArea(MSG_AREA175_CONFIRM_ITEM);
        g_FairyCopyHeaderSlide = 0;
        g_CommuSubStep += 1;
    }
    g_GameRequest = GAME_REQUEST_MESSAGE;
}

/* func_801D1568 */
MATCH static void Fairy_StartCopyJob(void) {
    u8* selection;
    u8  step;
    u8  job_index;

    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        selection = &g_SaveData.scene_event.selection;
        Item_Remove(g_SaveData.fairy_jobs[*selection].copy_slot_state, g_SaveData.fairy_jobs[*selection].record_state,
                    1, 0);
        g_SaveData.fairy_jobs[*selection].copy_slot_state |= 0x10;
        step      = g_CommuStep;
        job_index = *selection;
        step += 1;
        g_SaveData.fairy_jobs[job_index].progress_anchor = g_SaveData.battle_count;
        g_CommuStep                                      = step;
    }
}

/* func_801D1628 */
MATCH static void Fairy_AskChooseOtherItem(void) {
    u8* state = &g_GameRequest;

    if (*state != GAME_REQUEST_MESSAGE) {
        UI_MessageStartArea(MSG_AREA175_ASK_CHOOSE_OTHER);
        *state = GAME_REQUEST_MESSAGE;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/commu/shared/Fairy_EndCommuScene.inc.c"

/* func_801D16A4 */
MATCH static void Fairy_SetupCopyItemPanel(void) {
    g_UIPanelTasks[0].panel     = 2;
    g_UIPanelTasks[0].mode      = 0;
    g_UIPanelTasks[0].state     = 2;
    g_UIPanelTasks[0].active    = 1;
    g_UIPanelTasks[0].pos.vx    = -0xAA;
    g_UIPanelTasks[0].pos.vy    = 0x3E;
    g_UIPanelTasks[0].v.vars[2] = 0;
    g_UIPanelTasks[0].v.vars[3] = 0;
    g_UIPanelTasks[0].v.vars[4] = 0;
    g_UIPanelTasks[0].flags     = 0xFF;
    g_UIPanelTasks[0].v.vars[0] = 0;
    g_UIPanelTasks[0].v.vars[1] = 0;
    g_UIPanelTasks[0].u.grow.w  = 0;
    g_UIPanelTasks[0].u.grow.h  = 0;

    g_UIPanelTasks[1].panel  = 2;
    g_UIPanelTasks[1].mode   = 1;
    g_UIPanelTasks[1].state  = 0;
    g_UIPanelTasks[1].active = 0;
}

void Fairy_EndCommuScene(void);
void Fairy_UpdateCopyShopSteps(void);
void Fairy_AskCopyItem(void);
void Fairy_OpenCopyItemPanel(void);
void Fairy_PickCopyItem(void);
void Fairy_CloseCopyItemPanel(void);
void Fairy_ConfirmCopyItem(void);
void Fairy_StartCopyJob(void);
void Fairy_AskChooseOtherItem(void);

/* D_801D1750 */
Callback g_Commu04StepHandlers[2]      = {Fairy_UpdateCopyShopSteps, Fairy_EndCommuScene};
/* D_801D1758 */
Callback g_Commu04Step0StepHandlers[7] = {Fairy_AskCopyItem,        Fairy_OpenCopyItemPanel, Fairy_PickCopyItem,
                                          Fairy_CloseCopyItemPanel, Fairy_ConfirmCopyItem,   Fairy_StartCopyJob,
                                          Fairy_AskChooseOtherItem};
/* D_801D1774 */
u8       g_FairyCopyHeaderSlide        = 0x00;
