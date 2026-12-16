/* The shop panel modes: message, commands, zenny, equipment stat, items and cue panels. */
#include "shop_00.h"
#include "hooks/mods.h"

static void Shop_DrawItems(MenuListPanel* panel);
static void Shop_DrawSortWindow(MenuPanelTask* panel);
static void Shop_DrawTypeList(MenuPanelTask* task);
static void Menu_DrawCuePanel(MenuPanelTask* panel_task);
static void Shop_DrawPortraitPanel(MenuPanelTask* panel_task);
static s32  Shop_IsTypeEnabled(s32 item_class);
static bool Party_HasSkill(s32 item_id);
static void Shop_DrawPortraitSprite(s32 sprite_x, s32 sprite_y, u8 atlas_index, s32 shade_mode);

/* func_801E2800 */
MATCH void Menu_IdleStep(void) {
}

/* File-local declarations: the shared fill-style byte, the panel state handler table and the icon draw helpers owned by this target or the executable. */

/* func_801E2808 */
MATCH void Menu_MessagePanel(void) {
    g_ShopMessageStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawHeaderBar((u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy, MENU_HEADER_WIDTH,
                       MENU_HEADER_HEIGHT, g_SaveData.window_style);
    if (g_UIPanelCurrent->u.message.id != 0) {
        WinDrawCueText((g_UIPanelCurrent->pos.vx + 7), (g_UIPanelCurrent->pos.vy + 3),
                       (u16)g_UIPanelCurrent->u.message.id);
        if (g_UIPanelCurrent->u.message.id == 0x36 || (u16)(g_UIPanelCurrent->u.message.id - 0x49) < 2 ||
            g_UIPanelCurrent->u.message.id == 0x52) {
            WinDrawCueText((g_UIPanelCurrent->pos.vx + 7), (g_UIPanelCurrent->pos.vy + 3), 0xF);
        }
    }
}

/* func_801E2948 */
MATCH void Shop_MessagePanelSlideOut(void) {
    MENU_RETREAT_PANEL(pos.vy, MENU_PANEL_STEP_Y, MENU_PANEL_HIDDEN_Y);
}

/* func_801E2988 */
MATCH void Shop_MessagePanelSlideIn(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 16);
}

/* func_801E29C8 */
MATCH void Menu_CommandsPanel(void) {
    g_ShopCommandsStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawCommandRow(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.commands.row,
                        g_UIPanelCurrent->v.commands.selected, 0);
}

/* func_801E2A30 */
MATCH void Shop_CommandsPanelSlideOut(void) {
    MENU_RETREAT_PANEL(pos.vy, MENU_PANEL_STEP_Y, MENU_PANEL_HIDDEN_Y);
}

/* func_801E2A70 */
MATCH void Menu_AdvancePanelY(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 38);
}

/* func_801E2AB0 */
MATCH void Menu_ZennyPanel(void) {
    g_ShopZennyStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawZennyWindow((u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy, 0, g_SaveData.zenny);
}

/* func_801E2B14 */
MATCH void Shop_ZennyPanelSlideOut(void) {
    MenuPanelTask* task_root;
    u16            next_val;
    s16            clamped;

    task_root         = g_UIPanelCurrent;
    next_val          = task_root->pos.vy - MENU_PANEL_STEP_Y;
    task_root->pos.vy = next_val;
    if ((s16)next_val >= -0x13) {
        clamped           = MENU_PANEL_HIDDEN_Y;
        task_root->pos.vy = clamped;
        task_root->state  = 0;
    }
}

/* func_801E2B54 */
MATCH void Shop_ZennyPanelAdvanceY(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 38);
}

/* func_801E2B94 */
MATCH void UI_CursorDrawPanel(void) {
    UI_CursorDraw(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, 0);
}

/* File-local declaration. */

/* func_801E2BC4 */
MATCH void Menu_CursorFramePanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;
    u8*            bytes = (u8*)panel;

    Menu_DrawCursorFrame(panel->pos.vx, panel->pos.vy, g_ShopCursorFrameWidths[bytes[0xA]], 52, bytes[0xB], 6);
}

/* func_801E2C18 */
MATCH void Menu_EquipStatPanel(void) {
    g_ShopEquipStatStepHandlers[g_UIPanelCurrent->state]();
    /* FAKE: retail reads g_CharSlot as u8[]. */
    Menu_DrawEquipStatWindow(
        g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy,
        ((u8*)g_CharSlot)[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelCurrent->v.equip_stat.order]],
        g_UIPanelCurrent->v.equip_stat.item_type, g_UIPanelCurrent->v.equip_stat.item_id);
}

/* func_801E2C9C */
MATCH void Shop_EquipStatPanelRetreatX(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_HIDDEN_X);
}

/* func_801E2CDC */
MATCH void Shop_EquipStatPanelSlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_801E2D1C */
MATCH void Shop_EquipStatPanelSlideUp(void) {
    MenuPanelTask* task_root;
    u16            next_val;

    task_root         = g_UIPanelCurrent;
    next_val          = task_root->pos.vy - 0x10;
    task_root->pos.vy = next_val;
    if ((s16)next_val < 0x3E) {
        task_root->pos.vy = 62;
        task_root->state  = 0;
    }
}

/* func_801E2D5C */
MATCH void Shop_EquipStatPanelSlideToMember(void) {
    MenuPanelTask* panel;
    u8*            bytes;
    u16            next;

    panel         = g_UIPanelCurrent;
    bytes         = (u8*)panel;
    next          = panel->pos.vy + 0x10;
    panel->pos.vy = next;
    if ((s16)next > bytes[10] * 0x36 + 0x3E) {
        panel->pos.vy = bytes[10] * 54 + 62;
        panel->state  = 0;
    }
}

/* func_801E2DB4 */
MATCH void Menu_EquipmentPanel(void) {
    g_ShopEquipmentStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawEquipmentPanel(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy,
                            g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelCurrent->v.member.order]]);
}

/* func_801E2E30 */
MATCH void Menu_RetreatPanelX(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_HIDDEN_X);
}

/* func_801E2E70 */
MATCH void Shop_EquipmentPanelSlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 15);
}

/* func_801E2EB0 */
MATCH void Menu_ItemsPanel(void) {
    g_ShopItemsStepHandlers[g_UIPanelCurrent->state]();
    Shop_DrawItems((MenuListPanel*)g_UIPanelCurrent);
}

/* Layout in pixels: the window, the rows inside it and the frame cells around it. */
#define SHOP_ITEM_LIST_SHADOW_OFFSET 3
#define SHOP_ITEM_LIST_WINDOW_WIDTH  173
#define SHOP_ITEM_LIST_WINDOW_HEIGHT 159
#define SHOP_ITEM_LIST_FIRST_ROW_Y   8
#define SHOP_ITEM_LIST_ROW_HEIGHT    13
#define SHOP_ITEM_LIST_ICON_X        4
#define SHOP_ITEM_LIST_NAME_X        14
#define SHOP_ITEM_LIST_PRICE_X       113
#define SHOP_ITEM_LIST_TEXT_DY       3
#define SHOP_ITEM_LIST_SELECTED_RISE 2
#define SHOP_ITEM_LIST_FRAME_WIDTH   20
#define SHOP_ITEM_LIST_FRAME_HEIGHT  19

/* The dim flag of the row's item icon. */
#define SHOP_ITEM_ICON_ENABLED       0
#define SHOP_ITEM_ICON_DIMMED        1

/* func_801E2F04 */
MATCH static void Shop_DrawItems(MenuListPanel* panel) {
    u8* names;
    u8* entry;
    s32 y;
    u8  index;
    s32 price;
    s32 icon;
    u8* resource;
    u8  group;
    u8  item;
    u8  color;
    u8  dim;

    UI_WindowDraw(panel->pos.x + SHOP_ITEM_LIST_SHADOW_OFFSET, panel->pos.y + SHOP_ITEM_LIST_SHADOW_OFFSET,
                  SHOP_ITEM_LIST_WINDOW_WIDTH, SHOP_ITEM_LIST_WINDOW_HEIGHT, panel->source.items.dimmed,
                  g_SaveData.window_style);

    names = panel->names;
    y     = panel->pos.y + SHOP_ITEM_LIST_FIRST_ROW_Y;
    for (index = 0; index < names[0]; index++) {
        entry = names + index * 2;
        group = entry[1];
        item  = entry[2];
        price =
            HOOK_VALUE(HOOK_PRICE_BUY, Shop_ApplyPercent(Item_GetPrice(group, item), panel->source.items.price_percent),
                       group, item);
        icon     = Item_GetIcon(group, item);
        resource = Item_GetRecord(group, item);
        if (panel->source.items.dimmed != 0 || g_SaveData.zenny < price) {
            color = UI_TEXT_DIM;
            dim   = SHOP_ITEM_ICON_DIMMED;
        } else {
            color = UI_TEXT_NORMAL;
            dim   = SHOP_ITEM_ICON_ENABLED;
        }

        TEXT_Format(g_UITextFormatBuffer, g_ShopUnitPriceFormat, price);
        if (index == panel->cursor) {
            if (color == UI_TEXT_NORMAL) {
                UI_IconDraw((u16)(panel->pos.x + SHOP_ITEM_LIST_ICON_X), (u16)(y + SHOP_ITEM_LIST_TEXT_DY),
                            g_ShopBuyListItemIcons[(u8)icon], SHOP_ITEM_ICON_DIMMED);
                UI_TextDraw(panel->pos.x + SHOP_ITEM_LIST_NAME_X, y, UI_TEXT_DIM, (u8)Game_ReadCommand(resource),
                            resource);
                UI_TextDrawGlyphString(panel->pos.x + SHOP_ITEM_LIST_PRICE_X, y + SHOP_ITEM_LIST_TEXT_DY, UI_TEXT_DIM,
                                       g_UITextFormatBuffer);
            }
            y -= SHOP_ITEM_LIST_SELECTED_RISE;
        }

        UI_IconDraw((u16)(panel->pos.x + SHOP_ITEM_LIST_ICON_X), (u16)(y + SHOP_ITEM_LIST_TEXT_DY),
                    g_ShopBuyListItemIcons[(u8)icon], dim);
        UI_TextDraw(panel->pos.x + SHOP_ITEM_LIST_NAME_X, y, color, (u8)Game_ReadCommand(resource), resource);
        UI_TextDrawGlyphString(panel->pos.x + SHOP_ITEM_LIST_PRICE_X, y + SHOP_ITEM_LIST_TEXT_DY, color,
                               g_UITextFormatBuffer);
        if (index == panel->cursor) {
            y += SHOP_ITEM_LIST_SELECTED_RISE;
        }
        y += SHOP_ITEM_LIST_ROW_HEIGHT;
    }

    Menu_DrawPanelFrame(panel->pos.x, panel->pos.y, SHOP_ITEM_LIST_FRAME_WIDTH, SHOP_ITEM_LIST_FRAME_HEIGHT);
}

/* func_801E31C4 */
MATCH void Shop_ItemsPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E3204 */
MATCH void Shop_ItemsPanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 132);
}

/* func_801E3244 */
MATCH void Shop_ItemsPanelSlideLeft2(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 70);
}

/* Layout in pixels: the window, the lines inside it and the frame cells around it. */
#define SHOP_COUNTS_SHADOW_OFFSET    3
#define SHOP_COUNTS_WINDOW_WIDTH     170
#define SHOP_COUNTS_WINDOW_HEIGHT    60
#define SHOP_COUNTS_ICON_X           4
#define SHOP_COUNTS_ICON_Y           7
#define SHOP_COUNTS_NAME_X           14
#define SHOP_COUNTS_NAME_Y           4
#define SHOP_COUNTS_TOTAL_X          105
#define SHOP_COUNTS_TOTAL_Y          18
#define SHOP_COUNTS_NUMBER_X         137
#define SHOP_COUNTS_QUANTITY_Y       7
#define SHOP_COUNTS_HELD_LABEL_Y     32
#define SHOP_COUNTS_HELD_Y           35
#define SHOP_COUNTS_EQUIPPED_LABEL_Y 45
#define SHOP_COUNTS_EQUIPPED_Y       48
#define SHOP_COUNTS_FRAME_COLUMNS    20
#define SHOP_COUNTS_FRAME_ROWS       6
#define SHOP_COUNTS_FRAME_CELL       8
#define SHOP_COUNTS_FRAME_BOTTOM_Y   56
#define SHOP_COUNTS_FRAME_RIGHT_X    168

/* The text resources labelling the two count lines, and the Item_Count mode of each. */
#define SHOP_TEXT_HELD_LABEL         0x27
#define SHOP_TEXT_EQUIPPED_LABEL     0x28
#define ITEM_COUNT_MODE_HELD         0
#define ITEM_COUNT_MODE_EQUIPPED     1

/* func_801E3284 */
MATCH static void Shop_DrawBuyCountWindow(MenuPanelTask* task) {
    u8* entry;
    u8* icon;
    u8  group;
    u8  key;
    u8  index;
    s32 price;
    u8* text;

    entry = (u8*)task->item_table + task->v.buy.index * 2;
    group = entry[1];
    key   = entry[2];

    price = HOOK_VALUE(HOOK_PRICE_BUY, Shop_ApplyPercent(Item_GetPrice(group, key) & HALF_MASK, task->v.buy.percent),
                       group, key);
    icon  = Item_GetRecord(group, key);

    UI_WindowDraw((task->pos.vx + SHOP_COUNTS_SHADOW_OFFSET) & HALF_MASK,
                  (task->pos.vy + SHOP_COUNTS_SHADOW_OFFSET) & HALF_MASK, SHOP_COUNTS_WINDOW_WIDTH,
                  SHOP_COUNTS_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    UI_IconDraw(((u16)task->pos.vx + SHOP_COUNTS_ICON_X) & HALF_MASK,
                ((u16)task->pos.vy + SHOP_COUNTS_ICON_Y) & HALF_MASK,
                g_ShopBuyCountItemIcons[Item_GetIcon(group, key) & BYTE_MASK], 0);
    UI_TextDraw((task->pos.vx + SHOP_COUNTS_NAME_X), (task->pos.vy + SHOP_COUNTS_NAME_Y), UI_TEXT_NORMAL,
                Game_ReadCommand(icon) & BYTE_MASK, icon);

    text = g_UITextFormatBuffer;
    TEXT_Format(text, g_ShopTotalPriceFormat, price * task->v.buy.count);
    UI_TextDrawGlyphString((task->pos.vx + SHOP_COUNTS_TOTAL_X), (task->pos.vy + SHOP_COUNTS_TOTAL_Y), UI_TEXT_NORMAL,
                           text);

    TEXT_Format(text, g_ShopCountFormat, task->v.buy.count);
    UI_TextDrawGlyphString((task->pos.vx + SHOP_COUNTS_NUMBER_X), (task->pos.vy + SHOP_COUNTS_QUANTITY_Y),
                           UI_TEXT_NORMAL, text);
    UI_TextDraw((task->pos.vx + SHOP_COUNTS_NAME_X), (task->pos.vy + SHOP_COUNTS_HELD_LABEL_Y), UI_TEXT_NORMAL,
                TEXT_LENGTH_MAX, UI_MessageGetText(SHOP_TEXT_HELD_LABEL));

    TEXT_Format(text, g_ShopCountFormat, Item_Count(group, key, ITEM_COUNT_MODE_HELD) & HALF_MASK);
    UI_TextDrawGlyphString((task->pos.vx + SHOP_COUNTS_NUMBER_X), (task->pos.vy + SHOP_COUNTS_HELD_Y), UI_TEXT_NORMAL,
                           text);
    UI_TextDraw((task->pos.vx + SHOP_COUNTS_NAME_X), (task->pos.vy + SHOP_COUNTS_EQUIPPED_LABEL_Y), UI_TEXT_NORMAL,
                TEXT_LENGTH_MAX, UI_MessageGetText(SHOP_TEXT_EQUIPPED_LABEL));

    TEXT_Format(text, g_ShopCountFormat, Item_Count(group, key, ITEM_COUNT_MODE_EQUIPPED) & HALF_MASK);
    UI_TextDrawGlyphString((task->pos.vx + SHOP_COUNTS_NUMBER_X), (task->pos.vy + SHOP_COUNTS_EQUIPPED_Y),
                           UI_TEXT_NORMAL, text);

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256) & HALF_MASK);

    for (index = 0; index < SHOP_COUNTS_FRAME_COLUMNS; index++) {
        UI_SpriteDraw((task->pos.vx + (index + 1) * SHOP_COUNTS_FRAME_CELL), task->pos.vy, MENU_FRAME_SPRITE_TOP, 0);
        UI_SpriteDraw((task->pos.vx + (index + 1) * SHOP_COUNTS_FRAME_CELL),
                      (task->pos.vy + SHOP_COUNTS_FRAME_BOTTOM_Y), MENU_FRAME_SPRITE_FLAT_BOTTOM, 0);
    }
    for (index = 0; index < SHOP_COUNTS_FRAME_ROWS; index++) {
        UI_SpriteDraw(task->pos.vx, (task->pos.vy + (index + 1) * SHOP_COUNTS_FRAME_CELL), MENU_FRAME_SPRITE_LEFT, 0);
        UI_SpriteDraw((task->pos.vx + SHOP_COUNTS_FRAME_RIGHT_X), (task->pos.vy + (index + 1) * SHOP_COUNTS_FRAME_CELL),
                      MENU_FRAME_SPRITE_RIGHT, 0);
    }

    UI_SpriteDraw(task->pos.vx, task->pos.vy, MENU_FRAME_SPRITE_TOP_LEFT, 0);
    UI_SpriteDraw((task->pos.vx + SHOP_COUNTS_FRAME_RIGHT_X), task->pos.vy, MENU_FRAME_SPRITE_TOP_RIGHT, 0);
    UI_SpriteDraw(task->pos.vx, (task->pos.vy + SHOP_COUNTS_FRAME_BOTTOM_Y), MENU_FRAME_SPRITE_FLAT_BOTTOM_LEFT, 0);
    UI_SpriteDraw((task->pos.vx + SHOP_COUNTS_FRAME_RIGHT_X), (task->pos.vy + SHOP_COUNTS_FRAME_BOTTOM_Y),
                  MENU_FRAME_SPRITE_FLAT_BOTTOM_RIGHT, 0);
}

/* func_801E36F8 */
MATCH void Shop_PanelMode8(void) {
    Shop_DrawBuyCountWindow(g_UIPanelCurrent);
}

/* func_801E3720 */
MATCH void Menu_InventoryPanel(void) {
    g_ShopInventoryStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawInventoryWindow(g_UIPanelCurrent);
}

/* func_801E3774 */
MATCH void Shop_InventoryPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E37B4 */
MATCH void Shop_InventoryPanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 75);
}

#define SHOP_DESC_PANEL_WIDTH    0xAA
#define SHOP_DESC_PANEL_HEIGHT   0x1C
/* The border sprite rows along the panel's top and bottom edges. */
#define SHOP_DESC_BORDER_COLUMNS 20
#define SHOP_DESC_BORDER_ROWS    2
#define SHOP_DESC_BORDER_STRIDE  8
/* Layout in pixels: the window, the lines inside it and the frame edges. */
#define SHOP_DESC_SHADOW_OFFSET  3
#define SHOP_DESC_ICON_X         7
#define SHOP_DESC_ICON_Y         6
#define SHOP_DESC_NAME_X         17
#define SHOP_DESC_NAME_Y         4
#define SHOP_DESC_PRICE_X        113
#define SHOP_DESC_PRICE_Y        7
#define SHOP_DESC_TOTAL_X        105
#define SHOP_DESC_LINE2_Y        18
#define SHOP_DESC_QUANTITY_X     14
#define SHOP_DESC_BOTTOM_Y       24
#define SHOP_DESC_RIGHT_X        168

/* The shared panel task names the shop fields only by offset. */

/* func_801E37F4 */
MATCH static void Shop_DrawSaleWindow(MenuPanelTask* task) {
    char* buffer;
    u8*   record;
    u32   price;
    u8    category;
    u8    item_id;
    u8    discount;
    u8    i;
    s16   offset;

    discount = task->flags;
    category = task->v.sale.category;
    item_id  = task->v.sale.item_id;
    price    = Shop_GetSellPrice(category, item_id, discount);
    record   = Item_GetRecord(category, item_id);
    UI_WindowDraw((task->pos.vx + SHOP_DESC_SHADOW_OFFSET) & HALF_MASK,
                  (task->pos.vy + SHOP_DESC_SHADOW_OFFSET) & HALF_MASK, SHOP_DESC_PANEL_WIDTH, SHOP_DESC_PANEL_HEIGHT,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    UI_IconDraw(((u16)task->pos.vx + SHOP_DESC_ICON_X) & HALF_MASK, ((u16)task->pos.vy + SHOP_DESC_ICON_Y) & HALF_MASK,
                g_ShopSellCountItemIcons[Item_GetIcon(category, item_id) & BYTE_MASK], 0);
    UI_TextDraw(task->pos.vx + SHOP_DESC_NAME_X, task->pos.vy + SHOP_DESC_NAME_Y, UI_TEXT_NORMAL,
                Game_ReadCommand(record) & BYTE_MASK, record);
    buffer = (char*)g_UITextFormatBuffer;
    TEXT_Format(buffer, g_ShopUnitPriceFormat, price);
    UI_TextDrawGlyphString(task->pos.vx + SHOP_DESC_PRICE_X, task->pos.vy + SHOP_DESC_PRICE_Y, UI_TEXT_NORMAL, buffer);
    TEXT_Format(buffer, g_ShopTotalPriceFormat, price * task->v.sale.count);
    UI_TextDrawGlyphString(task->pos.vx + SHOP_DESC_TOTAL_X, task->pos.vy + SHOP_DESC_LINE2_Y, UI_TEXT_NORMAL, buffer);
    TEXT_Format(buffer, g_ShopCountFormat, task->v.sale.count);
    UI_TextDrawGlyphString(task->pos.vx + SHOP_DESC_QUANTITY_X, task->pos.vy + SHOP_DESC_LINE2_Y, UI_TEXT_NORMAL,
                           buffer);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256) & HALF_MASK);
    for (i = 0; i < SHOP_DESC_BORDER_COLUMNS; i++) {
        offset = (i + 1) * SHOP_DESC_BORDER_STRIDE;
        UI_SpriteDraw(task->pos.vx + offset, task->pos.vy, MENU_FRAME_SPRITE_TOP, 0);
        UI_SpriteDraw(task->pos.vx + offset, task->pos.vy + SHOP_DESC_BOTTOM_Y, MENU_FRAME_SPRITE_FLAT_BOTTOM, 0);
    }
    for (i = 0; i < SHOP_DESC_BORDER_ROWS; i++) {
        offset = (i + 1) * SHOP_DESC_BORDER_STRIDE;
        UI_SpriteDraw(task->pos.vx, task->pos.vy + offset, MENU_FRAME_SPRITE_LEFT, 0);
        UI_SpriteDraw(task->pos.vx + SHOP_DESC_RIGHT_X, task->pos.vy + offset, MENU_FRAME_SPRITE_RIGHT, 0);
    }
    UI_SpriteDraw(task->pos.vx, task->pos.vy, MENU_FRAME_SPRITE_TOP_LEFT, 0);
    UI_SpriteDraw(task->pos.vx + SHOP_DESC_RIGHT_X, task->pos.vy, MENU_FRAME_SPRITE_TOP_RIGHT, 0);
    UI_SpriteDraw(task->pos.vx, task->pos.vy + SHOP_DESC_BOTTOM_Y, MENU_FRAME_SPRITE_FLAT_BOTTOM_LEFT, 0);
    UI_SpriteDraw(task->pos.vx + SHOP_DESC_RIGHT_X, task->pos.vy + SHOP_DESC_BOTTOM_Y,
                  MENU_FRAME_SPRITE_FLAT_BOTTOM_RIGHT, 0);
}

/* Shop panel task helper (not yet lifted; lives in this target's reviewed asm). */

/* func_801E3B7C */
MATCH void Shop_PanelMode10(void) {
    Shop_DrawSaleWindow(g_UIPanelCurrent);
}

/* func_801E3BA4 */
MATCH void Shop_AbilityStockPanel(void) {
    g_ShopAbilityStockStepHandlers[g_UIPanelCurrent->state]();
    Shop_DrawAbilityStock(g_UIPanelCurrent);
}

/* func_801E3BF8 */
MATCH void Shop_AbilityStockPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E3C38 */
MATCH void Shop_AbilityStockPanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 150);
}

/* func_801E3C78 */
MATCH void Shop_AbilityStockPanelSlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 40);
}

/* func_801E3CB8 */
MATCH void UI_PanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_FLOOR_X);
}

/* func_801E3CF8 */
MATCH void Shop_SkillListPanel(void) {
    g_ShopSkillListStepHandlers[g_UIPanelCurrent->state]();
    Shop_DrawSkillList(g_UIPanelCurrent);
}

/* func_801E3D4C */
MATCH void Shop_SkillListPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E3D8C */
MATCH void Shop_SkillListPanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 150);
}

/* func_801E3DCC */
MATCH void Shop_SkillListPanelSlideEdge(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_801E3E0C */
MATCH void Shop_SkillListPanelSlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 150);
}

/* File-local declarations: the panel handler table selected by panel-task byte 3 and the shop draw helper are owned by this overlay. */

/* func_801E3E4C */
MATCH void Menu_CharacterPanel(void) {
    g_ShopCharacterStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawCharacterWindow((u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy,
                             g_UIPanelCurrent->v.member.order, 0, 0);
}

/* func_801E3EB4 */
MATCH void Shop_CharacterPanelRetreatX(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_HIDDEN_X);
}

/* func_801E3EF4 */
MATCH void Shop_CharacterPanelSlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_801E3F34 */
MATCH void Shop_PanelMode14(void) {
    Shop_DrawSortWindow(g_UIPanelCurrent);
}

/* func_801E3F5C */
MATCH static void Shop_DrawSortWindow(MenuPanelTask* panel) {
    uptr color;
    u8   i;
    u8*  count;
    s16  row;

    count = &g_ShopSortLabels.count;

    UI_WindowDraw(((u16)panel->pos.vx + 3), ((u16)panel->pos.vy + 3), 101, *count * 16 + 25, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    UI_TextDraw(((u16)panel->pos.vx + 39), ((u16)panel->pos.vy + 7), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                (u8*)g_ShopSortOptionLabels[0]);
    UI_SpriteDrawRun((u16)panel->pos.vx, (u16)panel->pos.vy, g_MenuSortWindowHeader, UI_SPRITE_ALT_PAGE);
    i = 0;
    if (*count != 0) {
        do {
            color = g_ShopSortOptionLabels[g_ShopSortLabels.indices[i]];
            if (i == panel->v.pick.prev) {
                row = i * 0x10 + 0x1A;
                UI_TextDraw(((u16)panel->pos.vx + 7), ((u16)panel->pos.vy + row), UI_TEXT_DIM, TEXT_LENGTH_MAX,
                            (u8*)color);
                UI_TextDraw(((u16)panel->pos.vx + 7), ((u16)panel->pos.vy + row - 2), UI_TEXT_HIGHLIGHT,
                            TEXT_LENGTH_MAX, (u8*)color);
            } else if (i == panel->v.pick.cursor) {
                row = i * 0x10 + 0x1A;
                UI_TextDraw(((u16)panel->pos.vx + 7), ((u16)panel->pos.vy + row), UI_TEXT_DIM, TEXT_LENGTH_MAX,
                            (u8*)color);
                UI_TextDraw(((u16)panel->pos.vx + 7), ((u16)panel->pos.vy + row - 2), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            (u8*)color);
            } else {
                row = i * 0x10 + 0x1A;
                UI_TextDraw(((u16)panel->pos.vx + 7), ((u16)panel->pos.vy + row), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                            (u8*)color);
            }
            UI_SpriteDrawRun((u16)panel->pos.vx, ((u16)panel->pos.vy + (i * 2 + 3) * 8), g_MenuSortRowFrame,
                             UI_SPRITE_ALT_PAGE);
            UI_SpriteDrawRun((u16)panel->pos.vx, ((u16)panel->pos.vy + (i * 2 + 4) * 8), g_MenuSortRowFrame,
                             UI_SPRITE_ALT_PAGE);
            i++;
        } while (i < g_ShopSortLabels.count);
    }
    row = i * 0x10 + 0x18;
    UI_SpriteDrawRun((u16)panel->pos.vx, ((u16)panel->pos.vy + row), g_MenuSortWindowFooter, UI_SPRITE_ALT_PAGE);
}

/* func_801E4224 */
MATCH void Shop_PanelMode15(void) {
    g_ShopPanel15StepHandlers[g_UIPanelCurrent->state]();
    Shop_DrawTypeList(g_UIPanelCurrent);
}

/* func_801E4278 */
MATCH void Shop_Panel15Step1(void) {
    MenuPanelTask* task_root;
    u16            next_val;
    s16            clamp_val;

    task_root         = g_UIPanelCurrent;
    next_val          = (task_root->pos.vx - 0x20);
    task_root->pos.vx = next_val;
    if ((s16)next_val < -120) {
        clamp_val         = -120;
        task_root->pos.vx = clamp_val;
        task_root->state  = 0;
    }
}

/* func_801E42B8 */
MATCH void Shop_Panel15SlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 100);
}

/* func_801E42F8 */
MATCH void Shop_Panel15SlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_801E4338 */
MATCH void Shop_CuePanel(void) {
    g_ShopCueStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawCuePanel(g_UIPanelCurrent);
}

/* func_801E438C */
MATCH void Shop_CuePanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E43CC */
MATCH void Shop_CuePanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 140);
}

/* func_801E440C */
MATCH void Shop_PanelMode17(void) {
    g_ShopPanel17StepHandlers[g_UIPanelCurrent->state]();
    Shop_DrawPortraitPanel(g_UIPanelCurrent);
}

/* func_801E4460 */
MATCH void Shop_Panel17SlideDown(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, SCREEN_HEIGHT);
}

/* func_801E44A0 */
MATCH void Shop_Panel17Step2(void) {
    MenuPanelTask* task_root;
    u16            next_val;

    task_root         = g_UIPanelCurrent;
    next_val          = task_root->pos.vy - 0x10;
    task_root->pos.vy = next_val;
    if ((s16)next_val < 0x80) {
        task_root->pos.vy = 128;
        task_root->state  = 0;
    }
}

/* func_801E44E0 */
MATCH void Shop_SkillInkCountPanel(void) {
    g_ShopSkillInkCountStepHandlers[g_UIPanelCurrent->state]();
    Shop_DrawSkillInkCount(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
}

/* func_801E4540 */
MATCH void Shop_SkillInkCountPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E4580 */
MATCH void Shop_SkillInkCountPanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 210);
}

/* func_801E45C0 */
MATCH static void Shop_DrawTypeList(MenuPanelTask* task) {
    u8  entries[MASTER_COUNT];
    u8  row_offset;
    u8  count;
    u8  i;
    u8  packed;
    u8  first;
    u8  current;
    u8  shade;
    u8  start;
    s16 row_y;
    s32 title_x;
    s32 enabled;
    s32 rows;

    /* The list shows nine rows at a time. */
    rows    = 9;
    first   = 0x7F;
    current = 0x7F;
    packed  = 0;
    for (i = 0; i < 0x11; i++) {
        if (((g_MastersApprenticed[i >> 3] >> (i & 7)) & 1) != 0) {
            if (task->v.rows.cursor == packed) {
                first       = packed;
                task->flags = i;
            }
            if (task->v.rows.mark == packed) {
                current = packed;
            }
            entries[packed++] = i + 1;
        }
    }
    for (i = packed; i < 0x11; i++) {
        entries[i] = 0;
    }
    if (first == 0x7F) {
        task->flags = 0xFF;
    }

    UI_WindowDraw(((u16)task->pos.vx + 3) & HALF_MASK, ((u16)task->pos.vy + 3) & HALF_MASK, 113, 154,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);

    start = UI_ScrollList(&task->v.rows.first, &row_offset, &count, &task->v.rows.scroll);
    row_y = (s8)row_offset + ((u16)task->pos.vy + 0x1A);
    for (i = start; i < start + (count + rows); i++) {
        if (entries[i] != 0) {
            enabled = Shop_IsTypeEnabled((entries[i] - 1) & BYTE_MASK);
            if (first == i) {
                UI_TextDraw(((u16)task->pos.vx + 19), (s16)row_y, UI_TEXT_DIM, TEXT_LENGTH_MAX,
                            UI_MessageGetText(entries[i] + 0x110));
                if ((enabled & BYTE_MASK) == 0) {
                    UI_IconDraw(((u16)task->pos.vx + 8) & HALF_MASK, ((u16)row_y + 2) & HALF_MASK, 6, 1);
                } else {
                    UI_TextDraw(((u16)task->pos.vx + 8), (s16)row_y, UI_TEXT_DIM, TEXT_LENGTH_MAX,
                                (u8*)&g_ShopMasterClearedGlyph);
                }
                row_y -= 2;
            }
            UI_TextDraw(((u16)task->pos.vx + 19), (s16)row_y, shade = (current == i) * 2, TEXT_LENGTH_MAX,
                        UI_MessageGetText(entries[i] + 0x110));
            if ((enabled & BYTE_MASK) == 0) {
                UI_IconDraw(((u16)task->pos.vx + 8) & HALF_MASK, ((u16)row_y + 2) & HALF_MASK, 6, 0);
            } else {
                UI_TextDraw(((u16)task->pos.vx + 8), (s16)row_y, shade, TEXT_LENGTH_MAX,
                            (u8*)&g_ShopMasterClearedGlyph);
            }
            if (first == i) {
                row_y += 2;
            }
        }
        row_y += 0xD;
    }

    UI_WindowDraw(((u16)task->pos.vx + 3) & HALF_MASK, ((u16)task->pos.vy + 3) & HALF_MASK, 113, 20,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    UI_WindowDraw(((u16)task->pos.vx + 3) & HALF_MASK, ((u16)task->pos.vy + 0x92) & HALF_MASK, 113, 8,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);

    title_x = (Game_ReadCommand((u8*)g_ShopMasterListTitle) & BYTE_MASK) * 4 - 0x3A;
    UI_TextDraw(((u16)task->pos.vx - title_x), ((u16)task->pos.vy + 7), UI_TEXT_NORMAL, MENU_LABEL_LENGTH,
                (u8*)g_ShopMasterListTitle);

    UI_SpriteDrawRun((u16)task->pos.vx, (u16)task->pos.vy, g_ShopMasterLine1Run, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun((u16)task->pos.vx, (u16)task->pos.vy, g_ShopMasterLine2Run, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 5; i++) {
        UI_SpriteDraw(((u16)task->pos.vx + (i + 5) * 8), (u16)task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 15; i++) {
        UI_SpriteDraw((u16)task->pos.vx, ((u16)task->pos.vy + (i + 3) * 8), UI_SPRITE_FRAME_LEFT_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(((u16)task->pos.vx + 104), ((u16)task->pos.vy + 24), UI_SPRITE_LIST_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 12; i++) {
        UI_SpriteDraw(((u16)task->pos.vx + 104), ((u16)task->pos.vy + (i + 5) * 8), UI_SPRITE_LIST_RIGHT_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(((u16)task->pos.vx + 104), ((u16)task->pos.vy + 136), UI_SPRITE_LIST_BOTTOM_RIGHT,
                  UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw((u16)task->pos.vx, ((u16)task->pos.vy + 144), UI_SPRITE_LIST_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 12; i++) {
        UI_SpriteDraw(((u16)task->pos.vx + (i + 1) * 8), ((u16)task->pos.vy + 144), UI_SPRITE_LIST_BOTTOM_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(((u16)task->pos.vx + 8), (u16)task->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(((u16)task->pos.vx + 104), (u16)task->pos.vy, UI_SPRITE_MARK_TOP_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_ListDrawScrollbar(entries, task->v.rows.first, ((u16)task->pos.vx + 104), ((u16)task->pos.vy + 24), 9, 0x11,
                         0x74);
}

/* func_801E4C2C */
MATCH static s32 Shop_IsTypeEnabled(s32 item_class) {
    u8* entry;
    u8  value;
    s32 enabled;

    switch (item_class & BYTE_MASK) {
        case 11:
            enabled = g_SaveData.party.menu_flags & 0x8;
            break;
        case 12:
            enabled = SYS_TestFlag(g_SaveData.scene_event_flags, 108);
            break;
        case 13:
            enabled = g_SaveData.party.menu_flags & 0x10;
            break;
        case 14:
            enabled = g_SaveData.party.menu_flags & 0x20;
            break;
        default:
            goto scan;
    }
    if (enabled == 0) {
        /* Shares the scan's return-0 block, as retail does. */
        goto fail;
    }
    return 1;

scan:
    entry = g_ShopMasterSkillLists[item_class & BYTE_MASK];
    value = *entry;
    if (value == GAME_NONE) {
        return 1;
    }
    do {
        if ((Party_HasSkill(value) & BYTE_MASK) == 0) {
            goto fail;
        }
        entry++;
        value = *entry;
    } while (value != GAME_NONE);
    return 1;
fail:
    return 0;
}

/* File-local declarations. */

/* func_801E4D4C */
MATCH static bool Party_HasSkill(s32 item_id) {
    u8* abilities;
    u8  i;
    u8  j;

    for (j = 0; j < CHAR_INDEX_WHELP; j++) {
        abilities = g_SaveData.characters[0].abilities.skill + j * sizeof(Character);
        for (i = 0; i < CHARACTER_ABILITY_COUNT; i++) {
            if (*abilities == (item_id & BYTE_MASK)) {
                return 1;
            }
            abilities++;
        }
    }
    abilities = g_SaveData.ability_stock;
    for (i = 0; i < ABILITY_STOCK_SLOT_COUNT; i++) {
        if (*abilities == (item_id & BYTE_MASK)) {
            return 1;
        }
        abilities++;
    }
    return 0;
}

/* func_801E4DF4 */
MATCH static void Menu_DrawCuePanel(MenuPanelTask* panel_task) {
    u8* bytes;

    bytes = (u8*)panel_task;
    UI_WindowDraw((u16)(panel_task->pos.vx + 3), (u16)(panel_task->pos.vy + 3), 154, 57, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    Menu_DrawPanelFrame(panel_task->pos.vx, panel_task->pos.vy, 18, 6);
    WinDrawCueText((panel_task->pos.vx + 14), (panel_task->pos.vy + 4), bytes[0xA] | 0x100);
}

/* func_801E4E9C */
MATCH static void Shop_DrawPortraitPanel(MenuPanelTask* panel_task) {
    s16          col;
    s32          row;
    s32          i;
    u8*          base;
    /* FAKE: volatile pointer stops extra IV. */
    volatile u8* slot;

    base = &g_SaveData.window_style;
    UI_WindowDraw((u16)(panel_task->pos.vx + 3), (u16)(panel_task->pos.vy + 3), 114, 88, UI_WINDOW_STYLE_PLAIN,
                  base[0]);
    col  = 0;
    row  = 0;
    i    = 0;
    slot = base + 0x1B;
    do {
        /* FAKE: steer item read through base. */
        base = (u8*)slot;
        if ((slot[2] & 0x1) && (slot[0x16] == g_UIPanelTasks[1].flags)) {
            Shop_DrawPortraitSprite((u16)(panel_task->pos.vx + col + 4), (u16)(panel_task->pos.vy + row + 5), base[0],
                                    0);
            col += 0x25;
            if (col >= 75) {
                col = 0;
                row += 42;
            }
        }
        i += 1;
        slot += 164;
    } while ((i & BYTE_MASK) < 8U);
    Menu_DrawPanelFrame(panel_task->pos.vx, panel_task->pos.vy, 13, 10);
}

/* Shop sprite atlas records: u, v, clut x, clut y (4-byte stride). */

/* func_801E4FC8 */
MATCH static void Shop_DrawPortraitSprite(s32 sprite_x, s32 sprite_y, u8 atlas_index, s32 shade_mode) {
    SPRT*               sprt;
    MenuPortraitSprite* entry;
    s32                 shade;
    s32                 tpage;
    u16                 clut;

    if (atlas_index == 4 && g_ScenarioState.scenario_id >= SCENARIO_ADULT_DAUNA) {
        atlas_index = 11;
    }
    entry = &g_ShopPortraitAtlas[atlas_index & BYTE_MASK];

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256);
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, tpage);

    sprt = GFX_CURSOR(SPRT);
    SetSprt(sprt);

    shade = shade_mode & BYTE_MASK;
    if (shade == 0) {
        sprt->b0 = GFX_COLOR_NEUTRAL;
        sprt->g0 = GFX_COLOR_NEUTRAL;
        sprt->r0 = GFX_COLOR_NEUTRAL;
    } else if (shade == 1) {
        sprt->b0 = 48;
        sprt->g0 = 48;
        sprt->r0 = 48;
    } else {
        sprt->g0 = 64;
        sprt->r0 = 64;
        sprt->b0 = GFX_COLOR_NEUTRAL;
    }

    setXY0(sprt, sprite_x, sprite_y);
    setUV0(sprt, entry->u + 3, entry->v + 5);
    clut = getClut(entry->clut_x, entry->clut_y + 0x1E0);
    setWH(sprt, 36, 40);
    sprt->clut = clut;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}
