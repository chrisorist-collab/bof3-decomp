/* The option, action and task panels: run, slide and position. */
#include "engine/game/00/game_00.h"

/* func_801996A8 */
/* Runs the option panel step of its state, then draws it. */
/* func_801996A8 */
MATCH void UI_PanelUpdateOption(void) {
    g_MenuOptionStepHandlers[g_UIPanelCurrent->state]();
    func_801D7AD0(g_UIPanelCurrent);
}

/* func_801996FC */
/* Moves the option panel right by 32 pixels to the screen width, then returns it to state 0. */
/* func_801996FC */
MATCH void UI_PanelSlideOutOption(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* Shared code, placed here for link order. */
#include "shared/UI_PanelSlideLeft.inc.c"

/* func_8019973C */
MATCH void UI_PanelSlideLeft(void) {
    MENU_SLIDE_PANEL_LEFT();
}

/* func_8019977C */
/* Runs the action panel step of its state, then draws its item table. */
/* func_8019977C */
MATCH void UI_PanelUpdateAction(void) {
    MenuPanelTask* task;

    g_MenuActionStepHandlers[((MenuPanelTask*)g_UIPanelCurrent)->state]();
    task = (MenuPanelTask*)g_UIPanelCurrent;
    func_801D5634(7, task->pos.vx, task->pos.vy, (u8*)task->item_table, task->flags, task);
}

/* func_801997EC */
/* Moves the action panel left by 32 pixels to x -170, then returns it to state 0. */
/* func_801997EC */
MATCH void UI_PanelSlideOutMenu_801997EC(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_FLOOR_X);
}

/* Menu step that sets the cursor x position. */
/* func_8019982C */
MATCH void UI_PanelSetPosX(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_8019986C */
/* Runs the task panel step of its state, then draws its window and message text. */
/* func_8019986C */
MATCH void UI_PanelUpdateTask(void) {
    s16 message_id;
    u8* color;

    g_UIPanelTaskStepHandlers[g_UIPanelCurrent->state]();
    func_801D50E8(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, (s16)g_UIPanelCurrent->u.message.w, 0x13,
                  (s32)GAME_WINDOW_STYLE);
    message_id = g_UIPanelCurrent->u.message.id;
    if (message_id != 0) {
        color = UI_MessageGetText((u32)(u16)message_id);
        UI_TextDraw((s16)(g_UIPanelCurrent->pos.vx + 7), (s16)(g_UIPanelCurrent->pos.vy + 3), UI_TEXT_NORMAL,
                    TEXT_LENGTH_MAX, color);
    }
}

/* func_80199938 */
/* Moves the task panel up by 16 pixels to y -20, then returns it to state 0. */
/* func_80199938 */
MATCH void UI_PanelSlideOutTask(void) {
    MENU_RETREAT_PANEL(pos.vy, MENU_PANEL_STEP_Y, MENU_PANEL_HIDDEN_Y);
}

/* func_80199978 */
/* Moves the task panel down by 16 pixels to y 16, then returns it to state 0. */
/* func_80199978 */
MATCH void UI_PanelSlideInTaskTop(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 16);
}

/* func_801999B8 */
/* Moves the task panel down by 16 pixels to y 40, then returns it to state 0. */
/* func_801999B8 */
MATCH void UI_PanelSlideInTaskLow(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 40);
}

/* func_801999F8 */
MATCH void UI_DrawItemListPanel(MenuPanelTask* task) {
    u8   row;
    u8   count;
    u8   byte;
    s32  visible;
    u8   i;
    u8   shade;
    u8   flag;
    s16  y;
    u8   value;
    s32  flip;
    u8   flip8;
    s32  slot;
    u8** slotp;
    u8*  src;
    u8*  dest;
    u16  field;
    s32  offset;

    UI_WindowDraw((u16)(task->pos.vx + 3), (u16)(task->pos.vy + 3), 153, 154, task->v.items.dimmed,
                  g_SaveData.window_style);
    value = UI_ScrollList(&task->v.items.first, &row, &count, (u8*)&task->u.list.scroll) & BYTE_MASK;
    y     = task->pos.vy + (s8)row;
    src   = g_ItemCategoryIds[task->v.items.group] + value;
    dest  = g_ItemCategoryCounts[task->v.items.group] + value;
    for (i = 0; i < count + 9; i++) {
        byte = *src;
        if (byte != 0) {
            flag = 0;
            if (task->v.items.dimmed != 0 ||
                (Item_PassesTest(task->v.items.type, g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][D_80148656]],
                                 task->v.items.group, byte) &
                 BYTE_MASK) == 0) {
                flag = 1;
            }
            visible = flag;
            flip    = (-visible) & 0x7;
            slot    = task->v.items.first + i;
            if (slot == task->flags) {
                flip = 2;
            }
            flip8 = flip;
            shade = 1;
            if (task->v.items.group != ITEM_CATEGORY_VITAL) {
                shade = *dest;
            }
            if (slot == task->flags || slot == task->v.items.cursor) {
                if (flip8 != 7) {
                    UI_ListDrawItemRow((task->pos.vx + 7), (s16)(y + 0x1A), 7, task->v.items.group, *src, shade, 1);
                }
                UI_ListDrawItemRow((task->pos.vx + 7), (s16)(y + 0x18), flip8, task->v.items.group, *src, shade,
                                   visible);
            } else {
                UI_ListDrawItemRow((task->pos.vx + 7), (s16)(y + 0x1A), flip8, task->v.items.group, *src, shade,
                                   visible);
            }
        }
        src++;
        dest++;
        y += 13;
    }
    /* FAKE: retail reads g_WindowStyle as s8. */
    UI_WindowDraw((u16)(task->pos.vx + 3), (u16)(task->pos.vy + 3), 153, 20, task->v.items.dimmed,
                  *(u8*)((s8*)&g_SaveData.window_style));
    UI_WindowDraw((u16)(task->pos.vx + 3), (u16)(task->pos.vy + 146), 153, 8, task->v.items.dimmed,
                  *(u8*)((s8*)&g_SaveData.window_style));
    slotp  = &g_ItemCategoryLabelPointers[task->v.items.group];
    value  = Game_ReadCommand(*slotp) & BYTE_MASK;
    offset = (value * 4) - 0x4E;
    UI_TextDraw((task->pos.vx - offset), (task->pos.vy + 0x7), -(task->v.items.dimmed != 0) & 7, MENU_LABEL_LENGTH,
                *slotp);
    TEXT_Format(g_UITextFormatBuffer, g_ItemCapacityFormat, Item_CountHeld(task->v.items.group) & BYTE_MASK,
                (task->v.items.group != ITEM_CATEGORY_VITAL) ? INV_SLOTS_PER_CATEGORY : INV_VITAL_ITEM_SLOTS);
    UI_TextDrawGlyphString((task->pos.vx + 85), (task->pos.vy + 146), -(task->v.items.dimmed != 0) & 0x7,
                           g_UITextFormatBuffer);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, (task->u.list.tabs & 0x2) != 0 ? s_MenuLine1FlagRun : s_MenuLine1Run,
                     UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, (task->u.list.tabs & 0x1) != 0 ? s_MenuLine2FlagRun : s_MenuLine2Run,
                     UI_SPRITE_ALT_PAGE);
    field = task->u.list.tabs;
    if ((field & 0xF0) == 0) {
        task->u.list.tabs = 0;
    } else {
        task->u.list.tabs = field - 0x10;
    }
    for (i = 0; i < 10; i++) {
        UI_SpriteDraw((task->pos.vx + (i + 5) * 8), task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 15; i++) {
        UI_SpriteDraw(task->pos.vx, (task->pos.vy + (i + 3) * 8), UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw((task->pos.vx + 144), (task->pos.vy + 24), UI_SPRITE_LIST_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 12; i++) {
        UI_SpriteDraw((task->pos.vx + 144), (task->pos.vy + (i + 5) * 8), UI_SPRITE_LIST_RIGHT_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw((task->pos.vx + 144), (task->pos.vy + 136), UI_SPRITE_LIST_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(task->pos.vx, (task->pos.vy + 144), UI_SPRITE_LIST_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 9; i++) {
        UI_SpriteDraw((task->pos.vx + (i + 1) * 8), (task->pos.vy + 144), UI_SPRITE_LIST_BOTTOM_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw((task->pos.vx + 80), (task->pos.vy + 144), UI_SPRITE_LIST_BOTTOM_JOIN, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 6; i++) {
        UI_SpriteDraw((task->pos.vx + (i + 11) * 8), (task->pos.vy + 144), UI_SPRITE_LIST_COUNT_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw((task->pos.vx + 136), (task->pos.vy + 144), UI_SPRITE_LIST_COUNT_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_ListDrawScrollbar(
        g_ItemCategoryIds[task->v.items.group], task->v.items.first, (task->pos.vx + 0x90), (task->pos.vy + 0x18), 9,
        (task->v.items.group != ITEM_CATEGORY_VITAL) ? INV_SLOTS_PER_CATEGORY : INV_VITAL_ITEM_SLOTS, 0x74);
}
