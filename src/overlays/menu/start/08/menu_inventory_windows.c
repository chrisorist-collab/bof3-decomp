/* The inventory window and the save slot row shared by the menu overlays. */
#include "start_08.h"

/* func_801DFBF4 */
#include "overlays/menu/shared/Menu_DrawInventoryWindow.inc.c"

/* Draws the ten-row ability list panel. */
/* func_801E0354 */
MATCH void Menu_DrawAbilitiesPanel(MenuPanelTask* task) {
    u8* text;
    u8* entry;
    s32 disabled;
    s32 color;
    s32 level;
    s32 ability;
    s16 label_x;
    u16 y;
    u8  flags;
    u8  n;

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, 154, 160, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    text = Party_GetAbilities(task->v.abilities.member, task->v.abilities.ability_type, 0);
    y    = task->pos.vy;
    for (n = 0; n < 10; n++, y += 13, text++) {
        if (*text != 0) {
            disabled = (u8)Char_CanUseAbility(task->v.abilities.type, (u8)g_PartyCursor, *text) == 0;
            color    = -disabled & 0x7;
            if (n == task->flags) {
                color = 2;
            }
            level = Char_AbilityGetElement(*text);
            entry = (u8*)&g_Abilities[*text];
            ability =
                Char_AbilityGetCost(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_PartyCursor]], *text, 0);
            if (n == task->flags || n == task->v.abilities.cursor) {
                if ((u8)color != 7) {
                    UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x1A), UI_TEXT_DIM, level, entry, ability,
                                          1);
                }
                UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x18), color, level, entry, ability, disabled);
            } else {
                UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x1A), color, level, entry, ability, disabled);
            }
        }
    }
    label_x = (u16)task->pos.vx + 0x4E - strlen(g_MenuAbilityListNames[task->v.abilities.ability_type]) * 4;
    UI_TextDraw(label_x, (task->pos.vy + 7), UI_TEXT_NORMAL, MENU_LABEL_LENGTH,
                g_MenuAbilityListNames[task->v.abilities.ability_type]);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->v.abilities.tabs & 0x2) ? g_MenuListTab2OnSprites : g_MenuListTab2OffSprites,
                     UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->v.abilities.tabs & 0x1) ? g_MenuListTab1OnSprites : g_MenuListTab1OffSprites,
                     UI_SPRITE_ALT_PAGE);
    flags = task->v.abilities.tabs;
    if (!(flags & MENU_LIST_FRAME_MASK)) {
        task->v.abilities.tabs = 0;
    } else {
        task->v.abilities.tabs = flags - MENU_LIST_FRAME_STEP;
    }
    for (n = 0; n < 10; n++) {
        UI_SpriteDraw(task->pos.vx + (n + 5) * 8, task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (n = 0; n < 17; n++) {
        UI_SpriteDraw(task->pos.vx, task->pos.vy + (n + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + 24, UI_SPRITE_FRAME_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (n = 0; n < 15; n++) {
        UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + (n + 4) * 8, UI_SPRITE_FRAME_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx, task->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + 152, UI_SPRITE_FRAME_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    if ((s16)task->u.list.tabs != 0) {
        UI_SpriteDraw(task->pos.vx + 8, task->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(task->pos.vx + 144, task->pos.vy, UI_SPRITE_MARK_RIGHT, UI_SPRITE_ALT_PAGE);
    }
    for (n = 0; n < 17; n++) {
        UI_SpriteDraw(task->pos.vx + (n + 1) * 8, task->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawPanelFrame.inc.c"

/* func_801E0A70 */
/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawEquipChoiceWindow.inc.c"

#include "overlays/menu/shared/SAVE_DrawSlot.inc.c"

/* Draws the start-menu row and its two flag indicators. */
/* func_801E14A8 */
MATCH void Menu_DrawCardPanel(s32 x, s32 y, u8 flags, u8 row, u8 active) {
    u8  color;
    s32 col;
    u8* resource;

    Menu_DrawFilledPanel(x, y, 7, 4);
    UI_IconDrawCell(20, (x + 7) & HALF_MASK, (y + 5) & HALF_MASK, UI_ICON_CELL_SIZE, UI_ICON_CELL_SIZE,
                    GFX_COLOR_NEUTRAL);
    WinDrawCueText((x + 42), (y + 7), active == 0 ? 0x1B : 0x1C);
    color    = -((flags & 0x1) == 0) & 0x7;
    resource = UI_MessageGetText(GAME_TEXT_MEMORY_CARD);
    col      = x + 6;
    UI_TextDraw(col, (y + 25), color, TEXT_LENGTH_MAX, resource);
    UI_TextDrawASCII((x + 94), (y + 25), color, g_SaveCardPortLabelFirst);
    color = -((flags & 0x2) == 0) & 0x7;
    UI_TextDraw(col, (y + 41), color, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_MEMORY_CARD));
    UI_TextDrawASCII((x + 94), (y + 41), color, g_SaveCardPortLabelSecond);
    UI_CursorDraw((x + 8) & HALF_MASK, (((row & BYTE_MASK) * 0x10) + y + 0x1C) & HALF_MASK, 0);
}
