#ifndef MENU_PANEL_H
#define MENU_PANEL_H

#include "common/geometry.h"
#include "gfx/prim.h"
#include "match/match.h"
#include "platform/platform.h"
#include "types.h"

/* The menu system: a screen is a set of panel task records animated into place,
 * with a choice list (group, page and cursor) driving the menu screens. The
 * shop and start-menu overlays share the choice-panel view and the animation
 * macros below; the party, inventory and save headers own the data those
 * screens read. */

/* retail addresses */
#define MENU_PANEL_COUNT       22

/* Shared panel-animation quantities. */
#define MENU_PANEL_STEP_X      32
#define MENU_PANEL_STEP_Y      16
#define MENU_PANEL_FLOOR_X     (-170)
#define MENU_PANEL_HIDDEN_X    (-150)
#define MENU_PANEL_HIDDEN_Y    (-20)

#define MENU_PANEL_TASK_SIZE   sizeof(MenuPanelTask)
#define MENU_CHOICE_PANEL_SIZE MENU_PANEL_TASK_SIZE

/* One panel animation body: the panel moves along the member in fixed pixel
 * steps toward a bound and stops there, clearing its state. An advance tests
 * above the limit after the overshooting step; a retreat tests below the bound,
 * so the two directions are two bodies. Kept as macros: as inlines 38 of 67
 * members diverge (the limit moves to $a0 and a label is added).
 *
 * Usage:
 *   MATCH void func_800B2218(void) { MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 320); }
 *   MATCH void UI_PanelSlideLeft(void) { MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_FLOOR_X); }
 */
#define MENU_ADVANCE_PANEL(member, step, limit) \
    do {                                        \
        MenuPanelTask* panel;                   \
        s16            next;                    \
                                                \
        panel         = g_UIPanelCurrent;       \
        next          = panel->member + (step); \
        panel->member = next;                   \
        if (next >= (limit) + 1) {              \
            panel->member = (limit);            \
            panel->state  = 0;                  \
        }                                       \
    } while (0)

#define MENU_RETREAT_PANEL(member, step, limit) \
    do {                                        \
        MenuPanelTask* panel;                   \
        s16            next;                    \
                                                \
        panel         = g_UIPanelCurrent;       \
        next          = panel->member - (step); \
        panel->member = next;                   \
        if (next < (limit)) {                   \
            next          = (limit);            \
            panel->member = next;               \
            panel->state  = 0;                  \
        }                                       \
    } while (0)

/* The choice-list view of a panel slot. The shop panel (slot 7 of
 * g_UIPanelTasks, 0x8014842C) and the start-menu panel (slot 13,
 * 0x80148504) walk the same group tables with this record, so the field names
 * and the layout are one record and the overlays include this view instead of
 * redeclaring it.
 *
 * Writers and readers: `emi/etc/shop/00@0x801D2828` and `@0x801D334C` build the shop
 * panel (group 0, the group's first entry, the cursor, the drawn cursor 0xFF);
 * `emi/etc/start/08@0x801D3D00` reads the same four fields of the start panel
 * through g_ItemCategoryIds and g_ItemCategoryCounts and clears the drawn cursor with 0xFF.
 * The x and y are the panel's screen position: the draw calls take x + 7 and
 * y + 7, and the panel animation slides x (MENU_ADVANCE_PANEL). The battle choice panel is
 * slot 16; its setup steps the same pointer three records on to the cursor frame. */
#define MENU_CHOICE_PAD_0E_BYTES         2
#define MENU_CHOICE_PAD_16_BYTES         0x0E
#define MENU_LIST_PAD_00_BYTES           4
#define MENU_LIST_PAD_0E_BYTES           2
#define MENU_LIST_PAD_12_BYTES           0xE
#define MENU_PANEL_BATTLE_PAD_HALVES     2
#define MENU_PANEL_CELL_PAD_BYTES        2
#define MENU_PANEL_CELL_VAR_COUNT        5
#define BATTLE_ABILITY_PAD_0E_BYTES      2
#define BATTLE_ABILITY_PANEL_HEADER_SIZE 0x16
#define MENU_PANEL_TAIL_SPAN_BYTES       0x2A8

typedef struct MenuChoicePanel {
    u8   active;       /* 0x00: set while the panel is armed */
    u8   panel;        /* 0x01: the panel handler, as MenuPanelTask.panel */
    u8   mode;         /* 0x02 */
    u8   state;        /* 0x03: the panel's step; non-zero while it opens or closes */
    Pos2 pos;          /* 0x04 */
    u8   type;         /* 0x08: the panel's type, the first argument of Item_PassesTest */
    u8   flags;        /* 0x09: mirrors MenuListPanel.flags (tab bits and frame countdown) */
    u8   group;        /* 0x0A: the group the cursor walks */
    u8   group_first;  /* 0x0B: the group's first entry, the page start */
    u8   group_cursor; /* 0x0C: the cursor's entry */
    u8   drawn_cursor; /* 0x0D: the drawn cursor, 0xFF when none */
    u8   pad_0E[MENU_CHOICE_PAD_0E_BYTES];
    s16  message_id; /* 0x10: the message the header bar draws (MenuPanelMessage.id); 0x31 or 0x32 after a group step */
    s16  confirm_timer; /* 0x12: non-zero closes the confirm step */
    u16  tab_switchable;
    u8   pad_16[MENU_CHOICE_PAD_16_BYTES];
} MenuChoicePanel;

ASSERT_OFFSET(MenuChoicePanel, state, 0x03);
ASSERT_OFFSET(MenuChoicePanel, pos, 0x04);
ASSERT_OFFSET(MenuChoicePanel, group, 0x0A);
ASSERT_OFFSET(MenuChoicePanel, group_first, 0x0B);
ASSERT_OFFSET(MenuChoicePanel, group_cursor, 0x0C);
ASSERT_OFFSET(MenuChoicePanel, drawn_cursor, 0x0D);
ASSERT_OFFSET(MenuChoicePanel, confirm_timer, 0x12);
ASSERT_SIZE(MenuChoicePanel, 0x24);

/* List panel row scroll offsets written to MenuChoicePanel.confirm_timer. */
enum {
    MENU_LIST_SCROLL_UP_STEP   = 0xF0,
    MENU_LIST_SCROLL_DOWN_STEP = 16
};

/* What a list panel lists: the shop's item list reads a price discount (and
 * dims the whole list when it is set), the ability lists read whose abilities
 * and which type (Party_GetAbilities' arguments). */
typedef union MenuListParams {
    struct {
        u8 dimmed;        /* non-zero draws every row greyed out */
        u8 price_percent; /* Shop_ApplyPercent's percent */
    } items;

    struct {
        u8 member; /* the party formation index */
        u8 type;   /* AbilityType: also the index of the list name */
    } abilities;
} MenuListParams;

ASSERT_SIZE(MenuListParams, 2);

/* The widest menu label or title, in glyphs. */
#define MENU_LABEL_LENGTH 16

/* The frame sprites of a panel border: top, side, rounded/flat bottom edges, and the completed-save star badge. */
enum {
    MENU_FRAME_SPRITE_TOP_LEFT          = 0x28,
    MENU_FRAME_SPRITE_TOP               = 0x29,
    MENU_FRAME_SPRITE_TOP_RIGHT         = 0x2A,
    MENU_FRAME_SPRITE_LEFT              = 0x2B,
    MENU_FRAME_SPRITE_RIGHT             = 0x2C,
    MENU_FRAME_SPRITE_BOTTOM_LEFT       = 0x2D,
    MENU_FRAME_SPRITE_BOTTOM            = 0x2E,
    MENU_FRAME_SPRITE_BOTTOM_RIGHT      = 0x2F,
    MENU_FRAME_SPRITE_FLAT_BOTTOM_LEFT  = 0x3A,
    MENU_FRAME_SPRITE_FLAT_BOTTOM       = 0x3B,
    MENU_FRAME_SPRITE_FLAT_BOTTOM_RIGHT = 0x3C,
    MENU_SAVE_SLOT_CLEAR_MARK           = 0x3D,
};

/* MenuListPanel.flags: two cursor-tab bits, and a frame countdown in the high nibble that the drawer steps down once per draw. */
#define MENU_LIST_FLAG_TAB_1 0x01
#define MENU_LIST_FLAG_TAB_2 0x02
#define MENU_LIST_FRAME_MASK 0xF0
#define MENU_LIST_FRAME_STEP 0x10

/* The list panel record, handed to the panel drawers as a pointer: the
 * shop's ability and item lists (Menu_DrawAbilityList, Shop_DrawItems) and the
 * ability list of the bate overlay read the same cells. The record's extent
 * is unknown; 0x24, the names pointer, is the last known cell. */
typedef struct MenuListPanel {
    u8             pad_00[MENU_LIST_PAD_00_BYTES];
    Vec2U16        pos;      /* 0x04 */
    u8             type;     /* 0x08 the ability list passes it to Char_CanUseAbility: 1 outside battle, 2 in battle */
    u8             flags;    /* 0x09 bit 0 and bit 1 pick the cursor; the high nibble counts the frame down */
    MenuListParams source;   /* 0x0A */
    u8             cursor;   /* 0x0C a row the drawer draws an icon for */
    u8             selected; /* 0x0D the selected row; the drawer shades it 2 */
    u8             pad_0E[MENU_LIST_PAD_0E_BYTES];
    s16            tabs; /* 0x10 tested against zero for the extra frame marks */
    u8             pad_12[MENU_LIST_PAD_12_BYTES];
    u8*            names; /* 0x20 the name table: a row count, then 2-byte rows */
} MenuListPanel;

ASSERT_OFFSET(MenuListPanel, pos, 0x04);
ASSERT_OFFSET(MenuListPanel, type, 0x08);
ASSERT_OFFSET(MenuListPanel, flags, 0x09);
ASSERT_OFFSET(MenuListPanel, source, 0x0A);
ASSERT_OFFSET(MenuListPanel, cursor, 0x0C);
ASSERT_OFFSET(MenuListPanel, selected, 0x0D);
ASSERT_OFFSET(MenuListPanel, tabs, 0x10);
ASSERT_OFFSET(MenuListPanel, names, 0x20);
ASSERT_PSX_SIZE(MenuListPanel, 0x24);

/* Views of MenuPanelTask cells 0x10..0x1F. */
typedef struct MenuPanelGrow {
    u16 w;            /* 0x00 current width, 12.4 fixed point */
    u16 h;            /* 0x02 current height, 12.4 fixed point */
    u16 width_delta;  /* 0x04 width added per frame */
    u16 height_delta; /* 0x06 height added per frame */
    u16 target_x;     /* 0x08 the x the panel settles at */
    u16 target_y;     /* 0x0A the y the panel settles at */
} MenuPanelGrow;

ASSERT_OFFSET(MenuPanelGrow, w, 0x00);
ASSERT_OFFSET(MenuPanelGrow, h, 0x02);
ASSERT_OFFSET(MenuPanelGrow, width_delta, 0x04);
ASSERT_OFFSET(MenuPanelGrow, height_delta, 0x06);
ASSERT_OFFSET(MenuPanelGrow, target_x, 0x08);
ASSERT_OFFSET(MenuPanelGrow, target_y, 0x0A);
ASSERT_SIZE(MenuPanelGrow, 0xc);

typedef struct MenuPanelMessage {
    s16 id; /* 0x00 the message the bar draws, 0 for none; the bars read it signed */
    u16 w;  /* 0x02 the bar's width */
} MenuPanelMessage;

ASSERT_SIZE(MenuPanelMessage, 0x4);

typedef struct MenuPanelList {
    u16 tabs;   /* 0x00 the tab marks; the high nibble counts the frame down */
    u16 scroll; /* 0x02 the scroll position, row in the high nibbles */
} MenuPanelList;

ASSERT_SIZE(MenuPanelList, 0x4);

typedef struct MenuPanelBattle {
    u16 cursor;                               /* 0x00 */
    s16 row_base;                             /* 0x02 the list's first row */
    u16 hp;                                   /* 0x04 */
    u16 ap;                                   /* 0x06 */
    u16 pad_08[MENU_PANEL_BATTLE_PAD_HALVES]; /* 0x08 */
    u16 max_hp;                               /* 0x0C */
    u16 max_ap;                               /* 0x0E */
} MenuPanelBattle;

ASSERT_OFFSET(MenuPanelBattle, cursor, 0x00);
ASSERT_OFFSET(MenuPanelBattle, row_base, 0x02);
ASSERT_OFFSET(MenuPanelBattle, hp, 0x04);
ASSERT_OFFSET(MenuPanelBattle, ap, 0x06);
ASSERT_OFFSET(MenuPanelBattle, max_hp, 0x0C);
ASSERT_OFFSET(MenuPanelBattle, max_ap, 0x0E);
ASSERT_SIZE(MenuPanelBattle, 0x10);

#define MENU_PANEL_EXTRA_CELL_COUNT 8

/* Where a message panel opens: x and y in screen units, 16 per panel position step. Bank 0 is for the wide panels
 * (UI_MessageOpenPanel gives them width 0xC8), bank 1 for the narrow ones (width 0x78, panel flags & 2). */
#define UI_PANEL_ORIGIN_BANKS       2
#define UI_PANEL_ORIGIN_COUNT       8

/* Cells 0x08..0x0C. Each panel type keeps its own state there; the user reads the view of its type. */
typedef struct MenuPanelBox {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 w; /* the message panel's width in pixels */
    u8 h; /* the message panel's height in pixels */
} MenuPanelBox;

ASSERT_SIZE(MenuPanelBox, 0x4);

/* The item list: Menu_DrawInventoryWindow and the battle item choice. */
typedef struct MenuPanelItems {
    u8 type;   /* the first argument of Item_PassesTest */
    u8 dimmed; /* non-zero greys every row out */
    u8 group;  /* the item group the list walks */
    u8 first;  /* the first row shown */
    u8 cursor; /* the cursor's row */
} MenuPanelItems;

ASSERT_OFFSET(MenuPanelItems, type, 0x00);
ASSERT_OFFSET(MenuPanelItems, dimmed, 0x01);
ASSERT_OFFSET(MenuPanelItems, group, 0x02);
ASSERT_OFFSET(MenuPanelItems, first, 0x03);
ASSERT_OFFSET(MenuPanelItems, cursor, 0x04);
ASSERT_SIZE(MenuPanelItems, 0x5);

/* The ability list: Party_GetAbilities(member, ability_type, ...)[cursor]. */
typedef struct MenuPanelAbilities {
    u8 type;         /* the first argument of Char_CanUseAbility */
    u8 tabs;         /* bit 0 and 1 pick the cursor tab; the high nibble counts the frame down */
    u8 member;       /* the party member */
    u8 ability_type; /* AbilityType: also the index of the list name */
    u8 cursor;       /* the cursor's row */
} MenuPanelAbilities;

ASSERT_OFFSET(MenuPanelAbilities, type, 0x00);
ASSERT_OFFSET(MenuPanelAbilities, tabs, 0x01);
ASSERT_OFFSET(MenuPanelAbilities, member, 0x02);
ASSERT_OFFSET(MenuPanelAbilities, ability_type, 0x03);
ASSERT_OFFSET(MenuPanelAbilities, cursor, 0x04);
ASSERT_SIZE(MenuPanelAbilities, 0x5);

/* The equipment choice window: Menu_DrawEquipChoiceWindow. */
typedef struct MenuPanelEquip {
    u8 category; /* the item category the window lists */
    u8 slot;     /* the equipment slot being changed */
    u8 first;    /* the first row shown */
    u8 cursor;   /* the cursor's row */
    u8 member;   /* the party order index */
} MenuPanelEquip;

ASSERT_OFFSET(MenuPanelEquip, category, 0x00);
ASSERT_OFFSET(MenuPanelEquip, slot, 0x01);
ASSERT_OFFSET(MenuPanelEquip, first, 0x02);
ASSERT_OFFSET(MenuPanelEquip, cursor, 0x03);
ASSERT_OFFSET(MenuPanelEquip, member, 0x04);
ASSERT_SIZE(MenuPanelEquip, 0x5);

/* A scrolling row list. */
typedef struct MenuPanelRowList {
    u8 scroll; /* 0xF0 or 0x10 while the list scrolls a row, as UI_ScrollList's last argument */
    u8 shaded; /* UI_WindowDraw's shaded argument */
    u8 first;  /* the first row shown */
    u8 cursor; /* the cursor's row */
    u8 mark;   /* the row drawn raised beside the cursor */
} MenuPanelRowList;

ASSERT_OFFSET(MenuPanelRowList, scroll, 0x00);
ASSERT_OFFSET(MenuPanelRowList, shaded, 0x01);
ASSERT_OFFSET(MenuPanelRowList, first, 0x02);
ASSERT_OFFSET(MenuPanelRowList, cursor, 0x03);
ASSERT_OFFSET(MenuPanelRowList, mark, 0x04);
ASSERT_SIZE(MenuPanelRowList, 0x5);

/* The battle panels: the frame size, the battler and the bars. The AP panel keeps the frame size only. */
typedef struct MenuPanelGauge {
    u8 w;      /* the frame width in tiles of 8 pixels */
    u8 h;      /* the frame height in tiles of 8 pixels */
    u8 slot;   /* the battler slot (3 and up for the enemies) */
    u8 hp_bar; /* the HP bar length in pixels, at most 0x37 */
    u8 ap_bar; /* the AP bar length in pixels, at most 0x37 */
} MenuPanelGauge;

ASSERT_OFFSET(MenuPanelGauge, w, 0x00);
ASSERT_OFFSET(MenuPanelGauge, h, 0x01);
ASSERT_OFFSET(MenuPanelGauge, slot, 0x02);
ASSERT_OFFSET(MenuPanelGauge, hp_bar, 0x03);
ASSERT_OFFSET(MenuPanelGauge, ap_bar, 0x04);
ASSERT_SIZE(MenuPanelGauge, 0x5);

/* The cursor and the pick of a choice: the battle use or equip choice, the equipment slot list and the equipment compare window. */
typedef struct MenuPanelSelection {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 cursor;   /* the button or slot the cursor is on */
    u8 selected; /* the one picked, 0xFF until then */
    u8 member;   /* the party order index */
} MenuPanelSelection;

ASSERT_OFFSET(MenuPanelSelection, cursor, 0x02);
ASSERT_OFFSET(MenuPanelSelection, selected, 0x03);
ASSERT_OFFSET(MenuPanelSelection, member, 0x04);
ASSERT_SIZE(MenuPanelSelection, 0x5);

/* The skill list of a party member: the shop's skill ink windows. */
typedef struct MenuPanelSkills {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 member; /* the character whose skills are listed */
    u8 cursor; /* the cursor's skill row */
    u8 mark;   /* the skill row picked, 0xFF until then */
} MenuPanelSkills;

ASSERT_OFFSET(MenuPanelSkills, member, 0x02);
ASSERT_OFFSET(MenuPanelSkills, cursor, 0x03);
ASSERT_OFFSET(MenuPanelSkills, mark, 0x04);
ASSERT_SIZE(MenuPanelSkills, 0x5);

/* The battle result windows: Battle_DrawResultWindow's height. */
typedef struct MenuPanelResult {
    u8 pad_08;
    u8 height; /* the window height in pixels */
    u8 column; /* the gene column, Battle_GetLevelUpGain's first argument */
    u8 level;  /* the level gained */
} MenuPanelResult;

ASSERT_OFFSET(MenuPanelResult, height, 0x01);
ASSERT_OFFSET(MenuPanelResult, column, 0x02);
ASSERT_OFFSET(MenuPanelResult, level, 0x03);
ASSERT_SIZE(MenuPanelResult, 0x4);

/* The per-member panels: g_PartyFieldOrder[row * 3 + order] is the member (the status panels keep row 0). */
typedef struct MenuPanelMember {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 order;  /* the member's place in its row of the party order */
    u8 row;    /* the row of three places in g_PartyFieldOrder; Menu_DrawCharacterPanel reads it */
    u8 shaded; /* Menu_DrawCharacterWindow's shaded argument */
} MenuPanelMember;

ASSERT_OFFSET(MenuPanelMember, order, 0x02);
ASSERT_OFFSET(MenuPanelMember, row, 0x03);
ASSERT_OFFSET(MenuPanelMember, shaded, 0x04);
ASSERT_SIZE(MenuPanelMember, 0x5);

/* The command row: Menu_DrawCommandRow(x, y, row, selected, ...). */
typedef struct MenuPanelCommands {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 row;      /* the row of g_MenuCommandRows */
    u8 selected; /* the selected button */
} MenuPanelCommands;

ASSERT_SIZE(MenuPanelCommands, 0x4);

/* The cursor and the place it was on: the shop's command list and the camp icon row. */
typedef struct MenuPanelPick {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 cursor;   /* the row or icon the cursor is on */
    u8 prev;     /* the row or icon it was on */
    u8 disabled; /* the camp icon row: non-zero draws its last icon dim and keeps it from being picked */
} MenuPanelPick;

ASSERT_OFFSET(MenuPanelPick, cursor, 0x02);
ASSERT_OFFSET(MenuPanelPick, prev, 0x03);
ASSERT_OFFSET(MenuPanelPick, disabled, 0x04);
ASSERT_SIZE(MenuPanelPick, 0x5);

/* The shop's sale panel: the item on offer and how many are sold. */
typedef struct MenuPanelSale {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 category; /* the item category, Shop_GetSellPrice's first argument */
    u8 item_id;  /* the item in the category */
    u8 count;    /* how many; the total price is the price times this */
} MenuPanelSale;

ASSERT_OFFSET(MenuPanelSale, category, 0x02);
ASSERT_OFFSET(MenuPanelSale, item_id, 0x03);
ASSERT_OFFSET(MenuPanelSale, count, 0x04);
ASSERT_SIZE(MenuPanelSale, 0x5);

/* The frame drawn around the cursor of the start menu. */
typedef struct MenuPanelFrame {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 size;  /* the row of g_MenuStartCursorFrames that gives the frame's width and height */
    u8 color; /* Menu_DrawCursorFrame's color */
} MenuPanelFrame;

ASSERT_SIZE(MenuPanelFrame, 0x4);

/* The equipment stat window: Menu_DrawEquipStatWindow(x, y, character, item_type, item_id). */
typedef struct MenuPanelEquipStat {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 order;     /* the place in g_PartyFieldOrder of the member shown */
    u8 item_type; /* Menu_DrawEquipStatWindow's item_type */
    u8 item_id;   /* the item whose change the window shows */
} MenuPanelEquipStat;

ASSERT_OFFSET(MenuPanelEquipStat, order, 0x02);
ASSERT_OFFSET(MenuPanelEquipStat, item_type, 0x03);
ASSERT_OFFSET(MenuPanelEquipStat, item_id, 0x04);
ASSERT_SIZE(MenuPanelEquipStat, 0x5);

/* The shop's stock list: Shop_DrawItems reads the task as a MenuListPanel. */
typedef struct MenuPanelStock {
    u8 type;          /* MenuListPanel.type */
    u8 flags;         /* MenuListPanel.flags */
    u8 dimmed;        /* non-zero draws every row greyed out */
    u8 price_percent; /* Shop_ApplyPercent's percent */
    u8 cursor;        /* the stock row the cursor is on, g_ShopStockIndex */
} MenuPanelStock;

ASSERT_OFFSET(MenuPanelStock, type, 0x00);
ASSERT_OFFSET(MenuPanelStock, flags, 0x01);
ASSERT_OFFSET(MenuPanelStock, dimmed, 0x02);
ASSERT_OFFSET(MenuPanelStock, price_percent, 0x03);
ASSERT_OFFSET(MenuPanelStock, cursor, 0x04);
ASSERT_SIZE(MenuPanelStock, 0x5);

/* The shop's price panel: Shop_PanelMode8 draws the item at `index` of the item table, its price at `percent`, times `count`. */
typedef struct MenuPanelBuy {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 percent; /* Shop_ApplyPercent's percent */
    u8 index;   /* the row of the item table, two bytes a row */
    u8 count;   /* how many; the total is the price times this */
} MenuPanelBuy;

ASSERT_OFFSET(MenuPanelBuy, percent, 0x02);
ASSERT_OFFSET(MenuPanelBuy, index, 0x03);
ASSERT_OFFSET(MenuPanelBuy, count, 0x04);
ASSERT_SIZE(MenuPanelBuy, 0x5);

/* The formation preview: Menu_DrawFormationPreview(x, y, index, blink, angle). */
typedef struct MenuPanelFormation {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 index; /* Menu_DrawFormationPreview's index */
    u8 pad_0B;
    u8 blink; /* non-zero blinks the cursor frame over it */
} MenuPanelFormation;

ASSERT_OFFSET(MenuPanelFormation, index, 0x02);
ASSERT_OFFSET(MenuPanelFormation, blink, 0x04);
ASSERT_SIZE(MenuPanelFormation, 0x5);

/* The sort choice window: one row of D_801ED560 lists the sorts. */
typedef struct MenuPanelSort {
    u8 pad_08[MENU_PANEL_CELL_PAD_BYTES];
    u8 list;   /* the row of D_801ED560 the window lists */
    u8 mark;   /* the sort drawn raised beside the cursor */
    u8 cursor; /* the highlighted sort */
} MenuPanelSort;

ASSERT_OFFSET(MenuPanelSort, list, 0x02);
ASSERT_OFFSET(MenuPanelSort, mark, 0x03);
ASSERT_OFFSET(MenuPanelSort, cursor, 0x04);
ASSERT_SIZE(MenuPanelSort, 0x5);

/* The cells 0x08..0x0C mean different things to each panel type; each user reads the view of its type. */
typedef union MenuPanelCells {
    MenuPanelBox       box;                             /* the message panels: the size the panel grows to */
    MenuPanelItems     items;                           /* the item list windows */
    MenuPanelAbilities abilities;                       /* the ability list windows */
    MenuPanelEquip     equip;                           /* the equipment choice window */
    MenuPanelRowList   rows;                            /* the scrolling row lists */
    MenuPanelGauge     gauge;                           /* the battle panels, the AP panel among them */
    MenuPanelSelection selection;                       /* the choices and slot lists that keep a cursor and a pick */
    MenuPanelSkills    skills;                          /* the skill ink windows */
    MenuPanelResult    result;                          /* the battle result windows */
    MenuPanelMember    member;                          /* the per-member panels */
    MenuPanelCommands  commands;                        /* the command row */
    MenuPanelPick      pick;                            /* the shop's command list and the camp icon row */
    MenuPanelSale      sale;                            /* the shop's sale panel */
    MenuPanelFrame     frame;                           /* the cursor frame */
    MenuPanelEquipStat equip_stat;                      /* the equipment stat window */
    MenuPanelStock     stock;                           /* the shop's stock list */
    MenuPanelBuy       buy;                             /* the shop's price panel */
    MenuPanelFormation formation;                       /* the formation preview */
    MenuPanelSort      sort;                            /* the sort choice window */
    u8                 vars[MENU_PANEL_CELL_VAR_COUNT]; /* the cells of a panel type with no view */
} MenuPanelCells;

ASSERT_SIZE(MenuPanelCells, 0x05);

/* One of the 22 panel task records: the panel's position, state, layer and
 * item-table base. The battle overlays read the first 0x0C bytes through
 * BattlePanelTask (battle/records.h). */
typedef struct MenuPanelTask {
    u8   active; /* set to open the panel, cleared to close it */
    u8   panel;  /* UI_PanelUpdateTasks calls g_UIPanels.handlers[panel] */
    u8   mode; /* the panel's own mode: g_UIPanelModeHandlers[mode], the slide target choice, and the battle mode_00 */
    u8   state;
    /* vx and vy are screen positions. Signed so the slides write negatives plainly; a reader that
     * loads them with lhu writes (u16) at the use. */
    Pos2 pos;

    MenuPanelCells v; /* cells 0x08..0x0C: each user reads the view of its panel type */

    u8 flags;        /* bit 0 tested before the box draw; battle reads it as its cursor */
    u8 ap_extra_bar; /* battle: the length in pixels of the red stretch drawn after the AP bar; 0 draws none */
    u8 layer;        /* panel layer, tested against the dispatch mode */

    /* The cells 0x10..0x1F mean different things to each panel mode; each user reads the view that names what the mode keeps there. */
    union {
        MenuPanelGrow    grow;       /* the window-grow animation (slus) */
        MenuPanelMessage message;    /* the header bar that shows a message */
        MenuPanelList    list;       /* the list windows: tab marks and scroll */
        u16              icons_grow; /* the camp menu icon row: pixels the selected icon is grown by, up to 3 */
        MenuPanelBattle  battle;     /* the battle panels: cursor, first row and the HP/AP bars */

        struct {
            u16 cells[MENU_PANEL_EXTRA_CELL_COUNT];
        } addr; /* cells whose purpose is not read yet, by address */
    } u;

    u8* item_table; /* 0x20: the panel's item-table base */
} MenuPanelTask;

ASSERT_OFFSET(MenuPanelTask, pos, 0x04);
ASSERT_OFFSET(MenuPanelTask, v, 0x08);
ASSERT_OFFSET(MenuPanelTask, flags, 0x0D);
ASSERT_OFFSET(MenuPanelTask, ap_extra_bar, 0x0E);
ASSERT_OFFSET(MenuPanelTask, layer, 0x0F);
ASSERT_OFFSET(MenuPanelTask, u, 0x10);
ASSERT_OFFSET(MenuPanelTask, item_table, 0x20);
ASSERT_PSX_SIZE(MenuPanelTask, 0x24);

/* The battle choice panel (panel task 16) while it lists one member's abilities. The setup steps the
 * pointer three records on to the cursor frame (panel task 19). */
typedef struct BattleAbilityPanel {
    u8   active;
    u8   panel;
    u8   mode;
    u8   state;
    Pos2 pos;
    u8   type;         /* 0x08: as MenuChoicePanel.type */
    u8   tabs;         /* 0x09: tab bits and frame countdown, as MenuPanelAbilities.tabs */
    u8   member;       /* 0x0A: the party member; indexes D_801454F4 */
    u8   ability_type; /* 0x0B: Party_GetAbilities' type */
    u8   cursor;       /* 0x0C: the cursor's row */
    u8   drawn_cursor; /* 0x0D: 0xFF when none */
    u8   pad_0E[BATTLE_ABILITY_PAD_0E_BYTES];
    s16  first_row; /* 0x10: the first row shown */
    s16  scroll;    /* 0x12: 0xF0 or 0x10 while the list scrolls a row */
    u16  tab_switchable;
    u8   pad_16[sizeof(MenuPanelTask) - BATTLE_ABILITY_PANEL_HEADER_SIZE];
} BattleAbilityPanel;

ASSERT_OFFSET(BattleAbilityPanel, member, 0x0A);
ASSERT_OFFSET(BattleAbilityPanel, first_row, 0x10);
ASSERT_OFFSET(BattleAbilityPanel, tab_switchable, 0x14);
ASSERT_SIZE(BattleAbilityPanel, MENU_PANEL_TASK_SIZE);

/* Panel task 16 in its two modes. */
typedef union BattleChoicePanel {
    MenuChoicePanel    items;
    BattleAbilityPanel abilities;
} BattleChoicePanel;

ASSERT_SIZE(BattleChoicePanel, MENU_PANEL_TASK_SIZE);

/* The shop's choice panel is slot 7 of g_UIPanelTasks (0x8014842C), built by
 * `emi/etc/shop/00@0x801D2828` and `@0x801D334C`. Its retail symbol is
 * declared in menu/gameui.h, because the same address holds a different byte
 * in the battle overlays (equal addresses in different targets are
 * unrelated); the shop overlay casts it to this record. */

/* First slot of a group of per-member panels in g_UIPanelTasks. */
#define MENU_PANEL_BATTLER_FIRST    0xD /* battle: slot 0xD plus the battler holds the battler's panel */
#define MENU_PANEL_CARD_FIRST       0xC /* start menu: one card per party member; its state follows the cursor */
#define MENU_PANEL_MEMBER_ROW_FIRST 0xD /* start menu: the second per-member group, set to state 9 on cancel */

/* D_80148330 */
extern MenuPanelTask g_UIPanelTasks[MENU_PANEL_COUNT];
FAKE_ALIAS_DECL(MenuChoicePanel g_Commu04ItemPanel);
/* D_80148340 */
FAKE_ALIAS_DECL(s16 g_ShopHeaderMessageId);
/* D_80148364 */
FAKE_ALIAS_DECL(s16 g_ShisuHeaderMessageId);
FAKE_ALIAS_DECL(u8 g_UIPanelTailBytes[MENU_PANEL_TAIL_SPAN_BYTES]);
/* D_801483CB */
FAKE_ALIAS_DECL(u8 g_ShopSkillListCursor);
FAKE_ALIAS_DECL(s8 g_ShopBuyItemCount);
/* D_801484CC */
FAKE_ALIAS_DECL(s16 g_StartDescriptionMessageId);
/* D_80148504 */
FAKE_ALIAS_DECL(MenuChoicePanel g_StartItemPanel);
/* D_80148532 */
FAKE_ALIAS_DECL(u8 g_StartEquipListFirst);
/* D_80148533 */
FAKE_ALIAS_DECL(u8 g_StartEquipListCursor);
FAKE_ALIAS_DECL(BattleChoicePanel g_BattleChoicePanel);
FAKE_ALIAS_DECL(u8 g_BattleListPanelActive);
FAKE_ALIAS_DECL(s16 g_BattleListPanelX);
FAKE_ALIAS_DECL(s16 g_BattleListPanelY);
FAKE_ALIAS_DECL(u8 g_StartSubPanelActive);
FAKE_ALIAS_DECL(u8 g_StartSortPanelId);
FAKE_ALIAS_DECL(u8 g_StartSortPanelMode);
FAKE_ALIAS_DECL(s16 g_BattleEquipPanelX);
FAKE_ALIAS_DECL(s16 g_BattleEquipPanelY);
/* D_801485CA */
FAKE_ALIAS_DECL(s16 g_BattleGeneRowBase);
/* D_801485EC */
FAKE_ALIAS_DECL(volatile u16 g_BattleGeneComboCursor);
/* D_801485EE */
FAKE_ALIAS_DECL(s16 g_BattleGeneComboRowBase);
/* D_80148628 */
FAKE_ALIAS_DECL(s16 g_UICursorPanelX);
/* D_8014862A */
FAKE_ALIAS_DECL(u16 g_UICursorPanelY);
/* Panel-task block bytes 0x80148648..0x80148652; read by etc/game/00 and etc/shop/00. */
/* D_80148648 */
extern MenuPanelTask* g_UIPanelCurrent;
FAKE_ALIAS_DECL(s8 g_MenuFontParam);
/* D_80148699 */
extern u8 g_ShopStockParam;

/* Draw the panel's icon through the PsyQ 8x8 sprite primitive. The panel writes
 * the sprite fields itself at the primitive cursor; SetSprt8 only tags it. */
static inline void UI_DrawPanelIcon(s16 x, s16 y, s32 u, s32 v, u16 clut, u8 color) {
    SPRT_8* icon;

    icon = (SPRT_8*)g_GfxPrimCursor;
    SetSprt8(icon);
    setXY0(icon, x, y);
    setUV0(icon, (u8)(u * 8), (u8)(v * 8));
    icon->clut = clut;
    icon->b0   = color;
    icon->g0   = color;
    icon->r0   = color;
    SetSemiTrans(icon, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT_8));
}

#endif
