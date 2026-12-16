/* The window kit of the shisu menu: character, stat, equipment, item and save windows. */
#include "shisu_00.h"

void Menu_DrawCharacterPortrait(u16 sprite_x, u16 sprite_y, u8 atlas_index, u8 shade_mode);

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCharacterWindow.inc.c"

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawStatPanels.inc.c"

s32         Char_GetExpForLevel(s32 character, s32 level);
static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color);

/* func_801D4158 */
MATCH static void Menu_DrawExpWindow(s16 x, s16 y, u8 index, u8 flag) {
    Character* character;
    s16        label_x;
    s32        text_x;
    s32        exp_value;
    /* FAKE: retail reserves 24 frame bytes between the outgoing arguments and the saved registers that no statement in the body uses. */
    FAKE_STACK_PADS(u8, 24);

    UI_WindowDraw((u16)(x + 3), (u16)(y + 3), 101, 37, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    character = &g_SaveData.characters[index];
    text_x    = x;
    label_x   = text_x + 0x26;
    UI_TextDraw((flag == 0) ? text_x + 44 : label_x, (s16)(y + 7), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                (flag == 0) ? g_MenuLabelExp : g_MenuLabelNext);
    if (flag == 0) {
        exp_value = character->exp;
    } else {
        exp_value = Char_GetExpForLevel(index, (character->level + 1) & BYTE_MASK);
    }
    if (exp_value != -1) {
        TEXT_Format(g_UITextFormatBuffer, g_MenuExperienceFormat, exp_value);
    } else {
        TEXT_FormatLiteral(g_UITextFormatBuffer, g_MenuExperienceBlank);
    }
    UI_TextDrawASCII((s16)(x + 21), (s16)(y + 26), UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_SpriteDrawRun(x, y, g_MenuExperienceSprites, UI_SPRITE_ALT_PAGE);
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCursorFrame.inc.c"

#include "shared/Menu_DrawPortrait.inc.c"

#include "overlays/menu/shared/Menu_DrawPortraitLine.inc.c"

#include "overlays/menu/shared/Menu_DrawEquipmentRows.inc.c"

/* func_801D5620 */
MATCH static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color) {
    UI_DrawPanelIcon(x, y, u, v, clut, color);
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCommandWindows.inc.c"

#include "overlays/menu/shared/Char_GetExpForLevel.inc.c"

#include "overlays/menu/shared/Char_GetExpProgress.inc.c"

#include "shared/Menu_DrawHeaderBar.inc.c"

#include "overlays/menu/shared/Menu_DrawEquipCompare.inc.c"

#include "overlays/menu/shared/Menu_DrawEquipStatWindow.inc.c"

/* D_801D0D40 */
const char g_MenuInventoryCountFormat[MENU_INVENTORY_COUNT_FORMAT_SIZE] = "%3d/%3d";
const u8   D_801D0D48[MENU_FORMAT_SHORT_SIZE]                           = {0, 0, 0, 0};

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawWindowFrames.inc.c"

#include "overlays/menu/shared/Menu_DrawInventoryWindow.inc.c"

/* func_801D835C */
MATCH static void Menu_ShisuDrawAbilityWindow(MenuChoicePanel* panel) {
    Ability* ability;
    u8*      list;
    s32      level;
    s32      count;
    s32      locked;
    u8       shade;
    s32      x;
    u16      y;
    u8       flags;
    u8       n;

    UI_WindowDraw((panel->pos.vx + 3) & HALF_MASK, (panel->pos.vy + 3) & HALF_MASK, 154, 160, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    n    = 0;
    list = Party_GetAbilities(panel->group, panel->group_first, 0);
    y    = panel->pos.vy;
    do {
        if (*list != 0) {
            locked = (u8)Char_CanUseAbility(panel->type, g_InoculationState[0], *list) == 0;
            shade  = locked ? UI_TEXT_DIM : UI_TEXT_NORMAL;
            if (n == panel->drawn_cursor) {
                shade = UI_TEXT_HIGHLIGHT;
            }
            level   = Char_AbilityGetElement(*list);
            ability = (Ability*)&g_Abilities[*list];
            count   = Char_AbilityGetCost(
                g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][(s8)g_InoculationState[0]]], *list, 0);
            if (n == panel->drawn_cursor || n == panel->group_cursor) {
                if (shade != UI_TEXT_DIM) {
                    UI_ListDrawAbilityRow((s16)(panel->pos.vx + 7), (s16)(y + 0x1A), UI_TEXT_DIM, level, (u8*)ability,
                                          count, 1);
                }
                UI_ListDrawAbilityRow((s16)(panel->pos.vx + 7), (s16)(y + 0x18), shade, level, (u8*)ability, count,
                                      locked);
            } else {
                UI_ListDrawAbilityRow((s16)(panel->pos.vx + 7), (s16)(y + 0x1A), shade, level, (u8*)ability, count,
                                      locked);
            }
        }
        n++;
        y += 13;
        list++;
    } while (n < 10);
    x = (u16)panel->pos.vx + 0x4E;
    UI_TextDraw((x - strlen(g_MenuAbilityListNames[panel->group_first]) * 4), (panel->pos.vy + 7), UI_TEXT_NORMAL,
                MENU_LABEL_LENGTH, g_MenuAbilityListNames[panel->group_first]);
    UI_SpriteDrawRun(panel->pos.vx, panel->pos.vy,
                     (panel->flags & MENU_LIST_FLAG_TAB_2) ? g_MenuListTab2OnSprites : g_MenuListTab2OffSprites,
                     UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(panel->pos.vx, panel->pos.vy,
                     (panel->flags & MENU_LIST_FLAG_TAB_1) ? g_MenuListTab1OnSprites : g_MenuListTab1OffSprites,
                     UI_SPRITE_ALT_PAGE);
    flags = panel->flags;
    if (!(flags & MENU_LIST_FRAME_MASK)) {
        panel->flags = 0;
    } else {
        panel->flags = flags - MENU_LIST_FRAME_STEP;
    }
    for (n = 0; n < 10; n++) {
        UI_SpriteDraw(panel->pos.vx + (n + 5) * 8, panel->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (n = 0; n < 17; n++) {
        UI_SpriteDraw(panel->pos.vx, panel->pos.vy + (n + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(panel->pos.vx + 144, panel->pos.vy + 24, UI_SPRITE_FRAME_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (n = 0; n < 15; n++) {
        UI_SpriteDraw(panel->pos.vx + 144, panel->pos.vy + (n + 4) * 8, UI_SPRITE_FRAME_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(panel->pos.vx, panel->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(panel->pos.vx + 144, panel->pos.vy + 152, UI_SPRITE_FRAME_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    if (panel->message_id != 0) {
        UI_SpriteDraw(panel->pos.vx + 8, panel->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(panel->pos.vx + 144, panel->pos.vy, UI_SPRITE_MARK_RIGHT, UI_SPRITE_ALT_PAGE);
    }
    for (n = 0; n < 17; n++) {
        UI_SpriteDraw(panel->pos.vx + (n + 1) * 8, panel->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
}

#include "overlays/menu/shared/Menu_DrawPanelFrame.inc.c"

/* func_801D8A78 */
#include "overlays/menu/shared/Menu_DrawEquipChoiceWindow.inc.c"

static void SAVE_DrawSlot(u8 index, s32 left, s32 top, SaveSlotRow* slot);
#include "overlays/menu/shared/SAVE_DrawSlot.inc.c"

#include "overlays/menu/shared/SAVE_DrawPortTabs.inc.c"
