/* The start menu panels: character, zenny, play time, icons, title, stats, equipment and message. */
#include "start_08.h"

static void Menu_DrawGenePanel(MenuPanelTask* task);

static void Menu_DrawCharacterPanel(MenuPanelTask* task);
static void Menu_DrawCampIcons(void);
static void Menu_DrawSortPanel(MenuPanelTask* task);
static void Menu_DrawPartyListPanel(MenuPanelTask* task);

/* func_801E8D14 */
MATCH void Menu_UpdateStartPanel(void) {
    g_MenuStartPanelModeHandlers[g_UIPanelCurrent->mode]();
}

/* func_801E8D58 */
MATCH void Menu_PanelIdle(void) {
}

/* func_801E8D60 */
MATCH void Menu_CharacterPanel(void) {
    g_MenuStartCharacterStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawCharacterPanel(g_UIPanelCurrent);
}

/* func_801E8DB4 */
MATCH static void Menu_DrawCharacterPanel(MenuPanelTask* task) {
    u8* table;
    u8* order;

    table = g_SaveData.party.order[PARTY_ORDER_FIELD];
    order = table + task->v.member.row * 3;
    Menu_DrawCharacterWindow((u16)task->pos.vx, (u16)task->pos.vy, g_CharSlot[order[task->v.member.order]],
                             task->v.member.shaded, 0);
    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    Menu_DrawPanelIcon((task->pos.vx + 9) & HALF_MASK, (task->pos.vy + 5) & HALF_MASK,
                       (task->v.member.order + 3) & BYTE_MASK, 0x1E, (GetClut(16, STAGE_PALETTE_Y) & HALF_MASK), 128);
}

/* func_801E8EA8 */
MATCH void Menu_CharacterPanelSlideRight(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx += MENU_PANEL_STEP_X;
    if (task->pos.vx >= 183) {
        task->pos.vx = 182;
        task->state  = 0;
    }
}

/* func_801E8EE8 */
MATCH void Menu_CharacterPanelSlideEdge(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_801E8F28 */
MATCH void Menu_CharacterPanelSlideLeft(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < 92) {
        task->pos.vx = 92;
        task->state  = 0;
    }
}

/* func_801E8F68 */
MATCH void Menu_CharacterPanelSlideRight2(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx += MENU_PANEL_STEP_X;
    if (task->pos.vx >= 93) {
        task->pos.vx = 92;
        task->state  = 0;
    }
}

/* func_801E8FA8 */
MATCH void Menu_CharacterPanelSlideUp(void) {
    MenuPanelTask* task;

    MENU_STEP_PANEL_UP();
}

/* func_801E8FE8 */
MATCH void Menu_CharacterPanelAdvanceY(void) {
    Menu_AdvancePanelYField6();
}

/* func_801E9040 */
MATCH void Menu_CharacterPanelSlideOut(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx <= -0x12C) {
        task->pos.vx = -0x12C;
        task->state  = 0;
    }
}

/* func_801E9080 */
MATCH void Menu_CharacterPanelClamp(void) {
    MENU_CLAMP_PANEL(17);
}

/* func_801E90C0 */
MATCH void Menu_CharacterPanelSlideOutRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E9100 */
MATCH void Menu_CharacterPanelSlideLeft2(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < 182) {
        task->pos.vx = 182;
        task->state  = 0;
    }
}

/* Panel handler table selected by the shared panel task's state byte; draw helper owned by this overlay. */

/* func_801E9140 */
MATCH void Menu_ZennyPanel(void) {
    g_MenuStartZennyStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawZennyWindow((u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy, 0, g_SaveData.zenny);
}

/* func_801E91A4 */
MATCH void Menu_ZennyPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E91E4 */
MATCH void Menu_ZennyPanelSlideLeft(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < 200) {
        task->pos.vx = 200;
        task->state  = 0;
    }
}

/* func_801E9224 */
MATCH void Menu_PlayTimePanel(void) {
    g_MenuStartPlayTimeStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawPlayTimeWindow(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
}

/* func_801E9284 */
MATCH void Menu_PlayTimePanelSlideOut(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < -0x64) {
        task->pos.vx = -0x64;
        task->state  = 0;
    }
}

/* func_801E92C4 */
MATCH void Menu_PlayTimePanelClamp(void) {
    MENU_CLAMP_PANEL(16);
}

/* func_801E9304 */
MATCH void Menu_CampIconsPanel(void) {
    g_MenuStartCampIconsStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawCampIcons();
}

/* func_801E9350 */
MATCH static void Menu_DrawCampIcons(void) {
    s32 i;
    u16 grow;
    u16 current;

    if (g_UIPanelCurrent->v.pick.prev != g_UIPanelCurrent->v.pick.cursor) {
        ((s16*)g_UIPanelCurrent)[8] = 0;
    }
    if (((s16*)g_UIPanelCurrent)[8] < 3) {
        ((s16*)g_UIPanelCurrent)[8]++;
    }
    for (i = 0; (u8)i < 7; i++) {
        if ((u8)i != g_UIPanelCurrent->v.pick.cursor) {
            UI_IconDrawCell(s_CampMenuPanelIds[(u8)i], ((u16)g_UIPanelCurrent->pos.vx + (u8)i * 16) & HALF_MASK,
                            (u16)g_UIPanelCurrent->pos.vy, UI_ICON_CELL_SIZE, UI_ICON_CELL_SIZE,
                            ((u8)i == 6 && g_UIPanelCurrent->v.pick.disabled) ? 0x40 : 0x80);
        }
    }
    current = g_UIPanelCurrent->v.pick.cursor;
    grow    = g_UIPanelCurrent->u.icons_grow;
    UI_IconDrawCell(s_CampMenuPanelIds[(u8)current],
                    ((u16)g_UIPanelCurrent->pos.vx + current * 0x10 - grow) & HALF_MASK,
                    ((u16)g_UIPanelCurrent->pos.vy - grow) & HALF_MASK, (grow * 2 + 0x10) & BYTE_MASK,
                    (grow * 2 + 0x10) & BYTE_MASK,
                    (g_UIPanelCurrent->v.pick.cursor == 6 && g_UIPanelCurrent->v.pick.disabled) ? 0x40 : 0x80);
    g_UIPanelCurrent->v.pick.prev = g_UIPanelCurrent->v.pick.cursor;
}

/* func_801E94D4 */
MATCH void Menu_CampIconsPanelSlideOut(void) {
    MENU_RETREAT_PANEL(pos.vy, MENU_PANEL_STEP_Y, MENU_PANEL_HIDDEN_Y);
}

/* func_801E9514 */
MATCH void Menu_CampIconsPanelSlideDown(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 42);
}

/* Menu_TitlePanel */
/* func_801E9554 */
MATCH void Menu_TitlePanel(void) {
    u8* resource;
    s32 panel_x;
    u32 label_dx;

    g_MenuStartTitleStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawHeaderBar((u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy, MENU_HEADER_SHORT_WIDTH,
                       MENU_HEADER_HEIGHT, g_SaveData.window_style);
    resource = UI_MessageGetText((u16)g_UIPanelCurrent->u.message.id);
    label_dx = (Game_ReadCommand(resource) & BYTE_MASK) * 4 - 0x25;
    panel_x  = (s16)(g_UIPanelCurrent->pos.vx - label_dx);
    UI_TextDraw(panel_x, g_UIPanelCurrent->pos.vy + 3, UI_TEXT_NORMAL, Game_ReadCommand(resource) & BYTE_MASK,
                resource);
}

/* func_801E964C */
MATCH void Menu_TitlePanelSlideOut(void) {
    MENU_RETREAT_PANEL(pos.vy, MENU_PANEL_STEP_Y, MENU_PANEL_HIDDEN_Y);
}

/* func_801E968C */
MATCH void Menu_TitlePanelSlideIn(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 16);
}

/* func_801E96CC */
MATCH void Menu_StatsPanel(void) {
    g_MenuStartStatsStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawStatPanel(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy,
                       g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelCurrent->v.member.order]]);
}

/* func_801E9748 */
MATCH void Menu_StatsPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E9788 */
MATCH void Menu_StatsPanelSlideToCard(void) {
    MenuPanelTask* task;
    u16            next;

    task         = g_UIPanelCurrent;
    next         = task->pos.vx - MENU_PANEL_STEP_X;
    task->pos.vx = next;
    if ((s16)next < g_UIPanelTasks[4].pos.vx + 120) {
        task->pos.vx = g_UIPanelTasks[4].pos.vx + 120;
        task->state  = 0;
    }
}

/* func_801E97E0 */
MATCH void Menu_StatsPanelSlideUp(void) {
    MenuPanelTask* task;

    MENU_STEP_PANEL_UP();
}

/* func_801E9820 */
MATCH void Menu_StatsPanelAdvanceY(void) {
    Menu_AdvancePanelYField6();
}

/* func_801E9878 */
MATCH void Menu_StatsPanelSlideLeft(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx <= -180) {
        task->pos.vx = -180;
        task->state  = 0;
    }
}

/* func_801E98B8 */
MATCH void Menu_StatsPanelSlideRight(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx += MENU_PANEL_STEP_X;
    if (task->pos.vx >= 137) {
        task->pos.vx = 137;
        task->state  = 0;
    }
}

/* Panel handler table selected by the shared panel task's state byte, the two byte lookup tables and the draw helper owned by this overlay. */

/* func_801E98F8 */
MATCH void Menu_EquipmentPanel(void) {
    g_MenuStartEquipmentStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawEquipmentPanel(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy,
                            g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelCurrent->v.member.order]]);
}

/* func_801E9974 */
MATCH void Menu_EquipmentPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801E99B4 */
MATCH void Menu_EquipmentPanelSlideLeft(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < 166) {
        task->pos.vx = 166;
        task->state  = 0;
    }
}

/* func_801E99F4 */
MATCH void Menu_ExperiencePanel(void) {
    g_MenuExperienceStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawExpWindow(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy,
                       g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelCurrent->v.member.order]], 0);
}

/* func_801E9A70 */
MATCH void Menu_ExperiencePanelSlideLeft(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < -110) {
        task->pos.vx = -110;
        task->state  = 0;
    }
}

/* func_801E9AB0 */
MATCH void Menu_ExperiencePanelSlideRight(void) {
    MenuPanelTask* task;

    MENU_STEP_PANEL_RIGHT();
}

/* Panel handler table selected by the shared panel task's state byte, the two byte lookup tables and the draw helper owned by this overlay. */

/* func_801E9AF0 */
MATCH void Menu_ExperienceNextPanel(void) {
    g_MenuExperienceNextStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawExpWindow(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy,
                       g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelCurrent->v.member.order]], 1);
}

/* func_801E9B6C */
MATCH void Menu_ExperienceNextPanelSlideOut(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= MENU_PANEL_STEP_X;
    if (task->pos.vx < -0x6E) {
        task->pos.vx = -0x6E;
        task->state  = 0;
    }
}

/* func_801E9BAC */
MATCH void Menu_ExperienceNextPanelSlideRight(void) {
    MenuPanelTask* task;

    MENU_STEP_PANEL_RIGHT();
}

/* func_801E9BEC */
MATCH void Menu_MessagePanel(void) {
    g_MenuStartMessageStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawHeaderBar((u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy, MENU_HEADER_WIDTH,
                       MENU_HEADER_HEIGHT, g_SaveData.window_style);
    if (g_UIPanelCurrent->u.message.id != 0) {
        WinDrawCueText((g_UIPanelCurrent->pos.vx + 7), (g_UIPanelCurrent->pos.vy + 3),
                       (u16)g_UIPanelCurrent->u.message.id);
        if (g_UIPanelCurrent->u.message.id == 0x1A || g_UIPanelCurrent->u.message.id == 0x31) {
            WinDrawCueText((g_UIPanelCurrent->pos.vx + 7), (g_UIPanelCurrent->pos.vy + 3), 0xF);
        }
    }
}

/* func_801E9D18 */
MATCH void Menu_MessagePanelSlideOut(void) {
    MENU_RETREAT_PANEL(pos.vy, MENU_PANEL_STEP_Y, MENU_PANEL_HIDDEN_Y);
}

/* func_801E9D58 */
MATCH void Menu_MessagePanelSlideIn(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 16);
}

/* func_801E9D98 */
MATCH void Menu_CursorFramePanel(void) {
    MenuPanelTask* panel;

    panel = g_UIPanelCurrent;
    Menu_DrawCursorFrame(panel->pos.vx, panel->pos.vy, g_MenuStartCursorFrames[panel->v.frame.size].x,
                         g_MenuStartCursorFrames[panel->v.frame.size].y, panel->v.frame.color, 6);
}

/* Panel handler table and draw helpers owned by this overlay. */

/* func_801E9DF4 */
MATCH void Menu_FormationPanel(void) {
    g_MenuFormationPanelStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawFormationPreview(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.formation.index,
                              g_UIPanelCurrent->v.formation.blink, ((s16*)g_UIPanelCurrent)[8]);
    if (g_UIPanelCurrent->v.formation.blink != 0) {
        g_UIPanelCurrent->u.addr.cells[0] = (g_UIPanelCurrent->u.addr.cells[0] + 0x40);
        Menu_DrawCursorFrame((g_UIPanelCurrent->pos.vx + 4), g_UIPanelCurrent->pos.vy, 68, 52, 0, 6);
    }
}

/* func_801E9EAC */
MATCH void Menu_FormationPanelSlideOut(void) {
    MenuPanelTask* panel;
    u8*            bytes;
    u16            next;

    panel         = g_UIPanelCurrent;
    bytes         = (u8*)panel;
    next          = panel->pos.vx + MENU_PANEL_STEP_X;
    panel->pos.vx = next;
    if ((s16)next > (bytes[0xB] & 0x1) * 75 + SCREEN_WIDTH) {
        panel->pos.vx = (bytes[11] & 0x1) * 75 + SCREEN_WIDTH;
        panel->state  = 0;
    }
}

/* func_801E9F04 */
MATCH void Menu_FormationPanelSlideIn(void) {
    MenuPanelTask* panel;
    u8*            bytes;
    u16            next;

    panel         = g_UIPanelCurrent;
    bytes         = (u8*)panel;
    next          = panel->pos.vx - MENU_PANEL_STEP_X;
    panel->pos.vx = next;
    if ((s16)next < (bytes[0xB] & 0x1) * 75 + 150) {
        panel->pos.vx = (bytes[11] & 0x1) * 75 + 150;
        panel->state  = 0;
    }
}

/* func_801E9F5C */
MATCH void Menu_InventoryPanel(void) {
    g_MenuStartInventoryStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawInventoryWindow(g_UIPanelCurrent);
}

/* func_801E9FB0 */
MATCH void Menu_InventoryPanelSlideOut(void) {
    Menu_RetreatPanelXToMinus200();
}

/* func_801E9FF0 */
MATCH void Menu_InventoryPanelSlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_801EA030 */
MATCH void Menu_InventoryPanelSlideOutRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* Shared code, placed here for link order. */
#include "shared/UI_PanelSlideLeft.inc.c"

/* func_801EA070 */
MATCH void UI_PanelSlideLeft(void) {
    MENU_SLIDE_PANEL_LEFT();
}

/* Panel handler table selected by the shared panel task's state byte; draw helper owned by this overlay. */

/* func_801EA0B0 */
MATCH void Menu_CommandsPanel(void) {
    g_MenuStartCommandsStepHandlers[g_UIPanelCurrent->state]();
    /* clang-format off */
    Menu_DrawCommandRow(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy,
                        g_UIPanelCurrent->v.commands.row, g_UIPanelCurrent->v.commands.selected, 0);
    /* clang-format on */
}

/* func_801EA118 */
MATCH void Menu_CommandsPanelSlideOut(void) {
    MENU_RETREAT_PANEL(pos.vy, MENU_PANEL_STEP_Y, MENU_PANEL_HIDDEN_Y);
}

/* Menu step that advances the panel y position toward its step. */
/* func_801EA158 */
MATCH void Menu_AdvancePanelY(void) {
    MENU_ADVANCE_PANEL(pos.vy, MENU_PANEL_STEP_Y, 38);
}

/* func_801EA198 */
MATCH void UI_CursorDrawPanel(void) {
    UI_CursorDraw(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, 0);
}

/* func_801EA1C8 */
MATCH void Menu_SortPanel(void) {
    Menu_DrawSortPanel(g_UIPanelCurrent);
}

/* func_801EA1F0 */
MATCH static void Menu_DrawSortPanel(MenuPanelTask* task) {
    u8  group_index;
    s16 row;
    u8  i;
    u8* color;
    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, 101,
                  (g_MenuSortLists[task->v.sort.list][0] * 16) + 25, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    UI_TextDraw((task->pos.vx + 39), (task->pos.vy + 7), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuSortLabels[0]);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_MenuSortWindowHeader, UI_SPRITE_ALT_PAGE);
    group_index = task->v.sort.list;
    i           = 0;
    if (g_MenuSortLists[group_index][0] != 0) {
        do {
            color = g_MenuSortLabels[g_MenuSortLists[group_index][i + 1]];
            if (i == task->v.sort.cursor) {
                row = i * 0x10 + 0x1A;
                UI_TextDraw((task->pos.vx + 7), (task->pos.vy + row), UI_TEXT_DIM, TEXT_LENGTH_MAX, color);
                UI_TextDraw((task->pos.vx + 7), (task->pos.vy + row - 2), UI_TEXT_HIGHLIGHT, TEXT_LENGTH_MAX, color);
            } else if (i == task->v.sort.mark) {
                row = i * 0x10 + 0x1A;
                UI_TextDraw((task->pos.vx + 7), (task->pos.vy + row), UI_TEXT_DIM, TEXT_LENGTH_MAX, color);
                UI_TextDraw((task->pos.vx + 7), (task->pos.vy + row - 2), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, color);
            } else {
                row = i * 0x10 + 0x1A;
                UI_TextDraw((task->pos.vx + 7), (task->pos.vy + row), UI_TEXT_NORMAL, TEXT_LENGTH_MAX, color);
            }
            UI_SpriteDrawRun(task->pos.vx, (task->pos.vy + (i * 2 + 3) * 8), g_MenuSortRowFrame, UI_SPRITE_ALT_PAGE);
            UI_SpriteDrawRun(task->pos.vx, (task->pos.vy + (i * 2 + 4) * 8), g_MenuSortRowFrame, UI_SPRITE_ALT_PAGE);
            group_index = task->v.sort.list;
            i++;
        } while (i < g_MenuSortLists[group_index][0]);
    }
    row = i * 0x10 + 0x18;
    UI_SpriteDrawRun(task->pos.vx, (task->pos.vy + row), g_MenuSortWindowFooter, UI_SPRITE_ALT_PAGE);
}

/* func_801EA50C */
MATCH void Menu_EquipComparePanel(void) {
    g_MenuStartEquipCompareStepHandlers[g_UIPanelCurrent->state]();
    /* FAKE: retail reads g_CharSlot as u8[]. */
    Menu_DrawEquipCompareWindow(
        ((u8*)g_CharSlot)[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelCurrent->v.selection.member]],
        (u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy, (u8*)g_UIPanelCurrent->item_table,
        g_UIPanelCurrent->flags, g_UIPanelCurrent);
}

/* func_801EA598 */
MATCH void Menu_EquipComparePanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801EA5D8 */
MATCH void Menu_EquipComparePanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 165);
}

/* func_801EA618 */
MATCH void Menu_EquipComparePanelSlideEdge(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_801EA658 */
MATCH void Menu_EquipComparePanelSlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 165);
}

/* func_801EA698 */
MATCH void Menu_AbilitiesPanel(void) {
    g_MenuStartAbilitiesStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawAbilitiesPanel(g_UIPanelCurrent);
}

/* func_801EA6EC */
MATCH void Menu_AbilitiesPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_801EA72C */
MATCH void Menu_AbilitiesPanelSlideLeft(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 150);
}

/* func_801EA76C */
MATCH void Menu_AbilitiesPanelSlideRight(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 150);
}

/* func_801EA7AC */
MATCH void Menu_AbilitiesPanelSlideEdge(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_801EA7EC */
MATCH void Menu_EquipChoicePanel(void) {
    g_MenuEquipChoiceStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawEquipChoiceWindow(g_UIPanelCurrent);
}

/* func_801EA840 */
MATCH void Menu_EquipChoicePanelSlideOut(void) {
    Menu_RetreatPanelXToMinus200();
}

/* func_801EA880 */
MATCH void Menu_EquipChoicePanelSlideRight(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx += MENU_PANEL_STEP_X;
    if (task->pos.vx >= 18) {
        task->pos.vx = 17;
        task->state  = 0;
    }
}

/* func_801EA8C0 */
MATCH void Menu_EquipChoicePanelSlideOutRight(void) {
    Menu_SlidePanelIn();
}

/* Shared code, placed here for link order. */
#include "shared/UI_PanelSlideLeft.inc.c"

/* func_801EA900 */
MATCH void Menu_MasterPanelSlideLeft(void) {
    MENU_SLIDE_PANEL_LEFT();
}

/* func_801EA940 */
MATCH void Menu_PartyListPanel(void) {
    g_MenuPartyListStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawPartyListPanel(g_UIPanelCurrent);
}

/* func_801EA994 */
MATCH void Menu_PartyListPanelSlideOut(void) {
    Menu_SlidePanelIn();
}

/* func_801EA9D4 */
MATCH void Menu_PartyListPanelSlideLeft(void) {
    MenuPanelTask* task;

    MENU_STEP_PANEL_LEFT();
}

/* Draws the party summary rows of the character panel. */
/* func_801EAA14 */
MATCH static void Menu_DrawPartyListPanel(MenuPanelTask* task) {
    Character* character;
    u8*        item;
    u8         count;
    u16        portrait_x;
    s16        label_x;
    s16        stat_x;
    u16        x;
    u16        y;
    u8         color;
    u8         text_color;
    u8         shaded;

    Menu_DrawWindowFrame(task->pos.vx, task->pos.vy, 0x12, 0x15);
    count = 0;
    x     = task->pos.vx + 7;
    y     = task->pos.vy + 6;
    item  = (u8*)task->item_table;
    if (task->v.vars[2] == 0) {
        return;
    }
    portrait_x = (task->pos.vx + 0x5D) & HALF_MASK;
    label_x    = task->pos.vx + 0x37;
    stat_x     = task->pos.vx + 0x1F;
    do {
        character = &g_SaveData.characters[g_CharSlot[*item]];
        shaded    = 1;
        if (character->party_flags & 2) {
            color = UI_TEXT_DIM;
        } else {
            shaded = 0;
            color  = 0;
        }
        UI_WindowDraw(x, y, MENU_CHARACTER_WINDOW_WIDTH, MENU_CHARACTER_WINDOW_HEIGHT, (u8)(shaded + 0x80),
                      g_SaveData.window_style);
        Menu_DrawCharacterPortrait(portrait_x, y, character->character_id,
                                   shaded == 0 ? (character->status >> 6) & 2 : 1);
        text_color = color;
        UI_TextDraw((s16)(x + 20), (s16)(y + 1), text_color, CHARACTER_NAME_LENGTH, (u8*)character);
        Menu_DrawIcon((x + 2) & HALF_MASK, (y + 0x15) & HALF_MASK, 3, shaded);
        TEXT_Format(g_UITextFormatBuffer, g_StartLevelFormat, character->level);
        UI_TextDrawGlyphString(stat_x, (s16)(y + 21), text_color, g_UITextFormatBuffer);
        if ((LOWU(character->status) & (STATUS_CONFUSED | STATUS_POISONED)) == (STATUS_CONFUSED | STATUS_POISONED)) {
            if (g_FrameCount & 0x20) {
                UI_TextDrawString(label_x, (s16)(y + 21), text_color != 0 ? text_color : 1, MENU_LABEL_LENGTH,
                                  g_StartStatusLabelPoison);
            } else {
                UI_TextDrawString(label_x, (s16)(y + 21), text_color != 0 ? text_color : 1, MENU_LABEL_LENGTH,
                                  g_StartStatusLabelConfusion);
            }
        } else if (character->status & STATUS_POISONED) {
            UI_TextDrawString(label_x, (s16)(y + 21), text_color != 0 ? text_color : 1, MENU_LABEL_LENGTH,
                              g_StartStatusLabelPoison);
        } else if (character->status & STATUS_CONFUSED) {
            UI_TextDrawString(label_x, (s16)(y + 21), text_color != 0 ? text_color : 1, MENU_LABEL_LENGTH,
                              g_StartStatusLabelConfusion);
        }
        Menu_DrawIcon((x + 2) & HALF_MASK, (y + 0x1D) & HALF_MASK, 0, shaded);
        if (shaded == 0) {
            if (character->status & STATUS_LOW_HP) {
                color = 4;
            }
            if (character->hp < 2) {
                color = 2;
            }
        } else {
            color = UI_TEXT_DIM;
        }
        TEXT_Format(g_UITextFormatBuffer, g_StartRatioCurrentFormat, character->hp);
        UI_TextDrawGlyphString(stat_x, (s16)(y + 29), color, g_UITextFormatBuffer);
        if (shaded == 0) {
            color = (character->fatigue != 0) * 4;
        } else {
            color = UI_TEXT_DIM;
        }
        TEXT_Format(g_UITextFormatBuffer, g_StartRatioMaxFormat, character->stats.max_hp);
        UI_TextDrawGlyphString(stat_x, (s16)(y + 29), color, g_UITextFormatBuffer);
        Menu_DrawIcon((x + 2) & HALF_MASK, (y + 0x25) & HALF_MASK, 1, shaded);
        color = shaded ? UI_TEXT_DIM : 0;
        if (shaded == 0) {
            if ((character->stats.max_ap >> 2) >= character->ap) {
                color = 4;
            }
            if (character->ap == 0) {
                color = 2;
            }
        } else {
            color = UI_TEXT_DIM;
        }
        item++;
        TEXT_Format(g_UITextFormatBuffer, g_StartRatioCurrentFormat, character->ap);
        count++;
        UI_TextDrawGlyphString(stat_x, (s16)(y + 37), color, g_UITextFormatBuffer);
        color = shaded ? UI_TEXT_DIM : 0;
        TEXT_Format(g_UITextFormatBuffer, g_StartRatioMaxFormat, character->stats.max_ap);
        UI_TextDrawGlyphString(stat_x, (s16)(y + 37), color, g_UITextFormatBuffer);
        y += 0x34;
    } while (count < task->v.vars[2]);
}

/* func_801EAEC4 */
MATCH void Menu_GenePanel(void) {
    g_MenuGeneStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawGenePanel(g_UIPanelCurrent);
}

/* func_801EAF18 */
MATCH void Menu_GenePanelSlideOut(void) {
    Menu_SlidePanelIn();
}

/* func_801EAF58 */
MATCH void Menu_GenePanelSlideLeft(void) {
    MenuPanelTask* task;

    MENU_STEP_PANEL_LEFT();
}

/* Draws the gene list panel of the character menu. */
/* func_801EAF98 */
MATCH static void Menu_DrawGenePanel(MenuPanelTask* task) {
    u8   scroll_y;
    u8   scroll_rows;
    u8   first;
    u8   i;
    u8   count;
    s32  y;
    s32  dy;
    s32  base_y;
    s32  title_x;
    u8*  title;
    u32* flags;
    u8*  style;

    count = 0;
    for (i = 0, flags = &g_SaveData.found_genes; i < 0x12; i++) {
        if (*flags & (1 << i)) {
            g_StartFoundGenes[count++] = i + 1;
        }
    }
    while (count < 0x12) {
        g_StartFoundGenes[count] = 0;
        count++;
    }
    UI_WindowDraw(((u16)task->pos.vx + 3) & HALF_MASK, ((u16)task->pos.vy + 3) & HALF_MASK, MENU_INVENTORY_WINDOW_WIDTH,
                  MENU_INVENTORY_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    first  = UI_ScrollList(&task->v.rows.first, &scroll_y, &scroll_rows, &task->v.rows.scroll);
    /* FAKE: retail reads the scroll byte with lbu and sign-extends it by shifts; pure C best 6 hunks. */
    dy     = (s8)FAKE_VOLATILE(u8, scroll_y);
    base_y = (u16)task->pos.vy + 0x1A;
    y      = dy + base_y;
    for (i = first; i < first + (s16)(scroll_rows + 9); i++) {
        if (g_StartFoundGenes[i] == 0) {
            break;
        }
        if (task->v.rows.cursor == i) {
            UI_IconDraw(((u16)task->pos.vx + 7) & HALF_MASK, (y + 2) & HALF_MASK, 6, 1);
            UI_TextDraw(((u16)task->pos.vx + 17), (s16)y, UI_TEXT_DIM, TEXT_LENGTH_MAX,
                        UI_MessageGetText(g_StartFoundGenes[i] + GAME_TEXT_GENE_NAME_BASE));
            y -= 2;
        }
        UI_IconDraw(((u16)task->pos.vx + 7) & HALF_MASK, (y + 2) & HALF_MASK, 6, 0);
        UI_TextDraw(((u16)task->pos.vx + 17), (s16)y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    UI_MessageGetText(g_StartFoundGenes[i] + GAME_TEXT_GENE_NAME_BASE));
        if (task->v.rows.cursor == i) {
            y += 2;
        }
        y += 0xD;
    }
    task->v.rows.mark = g_StartFoundGenes[task->v.rows.cursor];
    /* FAKE: keeps the window-style address in a saved register for both draws, as retail; pure C best 6 hunks. */
    style             = &g_SaveData.window_style;
    UI_WindowDraw(((u16)task->pos.vx + 3) & HALF_MASK, ((u16)task->pos.vy + 3) & HALF_MASK, MENU_INVENTORY_WINDOW_WIDTH,
                  MENU_INVENTORY_TOP_HEIGHT, UI_WINDOW_STYLE_PLAIN, *style);
    UI_WindowDraw(((u16)task->pos.vx + 3) & HALF_MASK, ((u16)task->pos.vy + 146) & HALF_MASK,
                  MENU_INVENTORY_WINDOW_WIDTH, MENU_INVENTORY_BOTTOM_HEIGHT, UI_WINDOW_STYLE_PLAIN, *style);
    title   = g_MenuGeneTitle;
    title_x = (Game_ReadCommand(title) & BYTE_MASK) * 4 - 78;
    UI_TextDraw(((u16)task->pos.vx - title_x), ((u16)task->pos.vy + 7), UI_TEXT_NORMAL, MENU_LABEL_LENGTH, title);
    UI_SpriteDrawRun((u16)task->pos.vx, (u16)task->pos.vy, g_MenuGeneBarLeft, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun((u16)task->pos.vx, (u16)task->pos.vy, g_MenuGeneBarRight, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 0xA; i++) {
        UI_SpriteDraw(((u16)task->pos.vx + (i + 5) * 8), (u16)task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 0xF; i++) {
        UI_SpriteDraw((u16)task->pos.vx, ((u16)task->pos.vy + (i + 3) * 8), UI_SPRITE_FRAME_LEFT_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(((u16)task->pos.vx + 144), ((u16)task->pos.vy + 24), UI_SPRITE_LIST_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 0xC; i++) {
        UI_SpriteDraw(((u16)task->pos.vx + 144), ((u16)task->pos.vy + (i + 5) * 8), UI_SPRITE_LIST_RIGHT_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(((u16)task->pos.vx + 144), ((u16)task->pos.vy + 136), UI_SPRITE_LIST_BOTTOM_RIGHT,
                  UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw((u16)task->pos.vx, ((u16)task->pos.vy + 144), UI_SPRITE_LIST_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 0x11; i++) {
        UI_SpriteDraw(((u16)task->pos.vx + (i + 1) * 8), ((u16)task->pos.vy + 144), UI_SPRITE_LIST_BOTTOM_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(((u16)task->pos.vx + 8), (u16)task->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(((u16)task->pos.vx + 144), (u16)task->pos.vy, UI_SPRITE_MARK_TOP_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_ListDrawScrollbar(g_StartFoundGenes, task->v.rows.first, ((u16)task->pos.vx + 144), ((u16)task->pos.vy + 24), 9,
                         0x12, 0x74);
}
