/* The battle menu drawing: choice boxes, the gene list, the command list, the inventory and equip windows. */
#include "battle_15.h"

static void Battle_DrawAPPanel(void);
static void Battle_DrawPanelFrame(s16 x, s16 y, u8 width, u8 height);
static void Battle_DrawChoiceBoxes(s16 base_x, s16 base_y);
static void Battle_DrawGeneList(void);
static void Battle_DrawTitledFrame(s16 x, s16 y, s32 unused_a, s32 unused_b, u8 title_index);
static void Battle_DrawAbilityIcon(s16 x, s16 y, u8 ability_type);
static void Battle_DrawCommandList(void);
static void Battle_DrawSelectionFrame(s32 x_in, s32 y_in, s32 width, s32 height_in, s32 color_in, s32 mask_in);
static void Battle_DrawAbilityListPanel(MenuPanelTask* task);
static void Battle_DrawEquipCompareWindow(u8 index, s32 x, s32 y, sptr patch, u8 hide_changes, MenuPanelTask* task);
static void Battle_DrawUseEquipBoxes(s16 x, s16 y, u8 selected);

/* func_800B0058 */
MATCH u8 Battle_SelectAltStepRule(void) {
    BATTLE_BATTLER_STEP_RULE(g_BattleDragonAltStepRules, g_BattlePlayerAltStepRules,
                             (&ENCOUNTER_ENEMIES[0].script_args[3]));
}

/* func_800B0118 */
MATCH void Battle_SetDragonBreathOffset(void) {
    BattleRange* work;
    u8           table_index;

    work        = SELF(BattleRange);
    table_index = g_BattleDragonBreathGroups[g_Battle.dragon_form];
    work->vx    = g_BattleDragonBreathOffsets[table_index].values[work->facing & 0x3].vx;
    work->vy    = g_BattleDragonBreathOffsets[table_index].values[work->facing & 0x3].vy;
}

/* func_800B0180 */
MATCH void Battle_UpdateChoicePanelMode(void) {
    BattleChoicePanelModeHandlers handlers;

    handlers = g_BattleChoicePanelModeHandlers;
    handlers.modes[g_UIPanelCurrent->mode]();
}

/* func_800B01F0 */
MATCH void Battle_RunAPPanelStep(void) {
    BattleChoicePanelStepHandlers handlers;

    handlers = g_BattleAPPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_800B0250 */
MATCH void Battle_APPanelOpen(void) {
    u8  i;
    u8  j;
    u32 slot;

    g_UIPanelCurrent->v.gauge.w = 0x18;
    g_UIPanelCurrent->v.gauge.h = 0x11;
    for (i = 0; i < GENE_ID_COUNT; i++) {
        g_BattleGeneSlotStates[i].state = 0;
    }
    for (j = 0; j < BATTLE_PARTY_CHARACTERS_COUNT; j++) {
        for (i = 0; i < 6; i++) {
            if (g_BattleGeneGrid[j][i] != 0) {
                slot                             = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 9) & BYTE_MASK;
                g_BattleEffects[slot].cell_index = i + j * 6;
                g_BattleEffects[slot].param.vars = i + j * 6;
            }
        }
    }
    Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 10);
    g_UIPanelCurrent->state++;
}

/* func_800B0398 */
MATCH void Battle_APPanelSlideIn(void) {
    BattlePanelTask* panel;

    Battle_DrawAPPanel();
    panel = BATTLE_PANEL_TASK;
    if (panel->selection.mode == 0) {
        if (panel->x.signed_value < 0x43) {
            panel->x.signed_value = 0x42;
        } else {
            panel->x.signed_value = panel->x.signed_value - 0x20;
        }
    } else {
        if (panel->x.signed_value < 0x42) {
            panel->x.signed_value = panel->x.signed_value + 0x20;
        } else {
            panel->x.signed_value = 0x42;
        }
    }
}

/* func_800B0410 */
MATCH void Battle_APPanelSlideOut(void) {
    BattlePanelTask* panel;

    Battle_DrawAPPanel();
    panel = BATTLE_PANEL_TASK;
    if (panel->selection.mode == 0) {
        if (panel->x.signed_value < 0x142) {
            panel->x.signed_value += 0x20;
            return;
        }
        UI_PanelClear();
        return;
    }
    if (panel->x.signed_value < -0xBD) {
        UI_PanelClear();
        return;
    }
    panel->x.signed_value -= 0x20;
}

/* func_800B0498 */
MATCH static void Battle_DrawAPPanel(void) {
    u8*  style;
    s32  sel_substate;
    s32  panel_count;
    /* Removing the addressable slot shrinks the frame from 48 to 40 bytes at +0x8. */
    s32  panel_home;
    s32* panel_sink = &panel_home;
    u8   selection;

    Battle_DrawPanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.gauge.w,
                          g_UIPanelCurrent->v.gauge.h);

    style = &g_SaveData.window_style;
    UI_WindowDraw((u16)(g_UIPanelCurrent->pos.vx + 6u), (u16)(g_UIPanelCurrent->pos.vy + 33u),
                  (u16)(g_UIPanelCurrent->v.gauge.w * 8u - 15u), (u16)(g_UIPanelCurrent->v.gauge.h * 8u - 39u),
                  UI_WINDOW_STYLE_PLAIN, *style);

    UI_WindowDraw((u16)(g_UIPanelCurrent->pos.vx + 54u), (u16)(g_UIPanelCurrent->pos.vy + 6u), 72, 24,
                  UI_WINDOW_STYLE_PLAIN, *style);

    UI_WindowDraw((u16)(g_UIPanelCurrent->pos.vx + 135u), (u16)(g_UIPanelCurrent->pos.vy + 10u), 48, 16,
                  UI_WINDOW_STYLE_PLAIN, *style);

    panel_count = -(g_BattleMessageSlot->chr.ap < g_BattleGeneAPCost[0]) & 0x7;
    UI_TextDrawASCII((u16)(g_UIPanelCurrent->pos.vx + 136u), (u16)(g_UIPanelCurrent->pos.vy + 12u), panel_count,
                     (u8*)(g_BattleAPLabel));

    TEXT_Format(g_UITextFormatBuffer, g_BattleFormatAPCost, g_BattleGeneAPCost[0]);

    UI_TextDrawASCII((u16)(g_UIPanelCurrent->pos.vx + 160u), (u16)(g_UIPanelCurrent->pos.vy + 12u), panel_count,
                     (u8*)(g_UITextFormatBuffer));

    if (g_Battle.ui_step == 4) {
        sel_substate = (s8)g_Battle.cursor.panel_entry;
        selection    = sel_substate;
        if (sel_substate == -1) {
            UI_CursorDraw(g_UIPanelCurrent->pos.vx + 14, g_UIPanelCurrent->pos.vy + 12, 0);
        } else {
            UI_CursorDraw(g_UIPanelCurrent->pos.vx + 14 + g_Battle.cursor.gene.column * 30,
                          g_UIPanelCurrent->pos.vy + 44 + (selection << 5), 0);
        }
    }
}

/* The panel sprite steps this many pixels along each edge. */
#define BATTLE_PANEL_STEP      8
/* The panel texture page. */
#define BATTLE_PANEL_TEXTURE_X 0x340
#define BATTLE_PANEL_TEXTURE_Y 0x100

/* func_800B06F4 */
MATCH static void Battle_DrawPanelFrame(s16 x, s16 y, u8 width, u8 height) {
    s16 px;
    u8  i;
    u8  j;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, BATTLE_PANEL_TEXTURE_X, BATTLE_PANEL_TEXTURE_Y) &
                    HALF_MASK);

    for (i = 1; i < height - 1; i++) {
        for (j = 1; j < width - 1; j++) {
            UI_SpriteDraw(x + j * BATTLE_PANEL_STEP, y + i * BATTLE_PANEL_STEP, UI_SPRITE_BOX_FILL, UI_SPRITE_ALT_PAGE);
        }
    }
    for (i = 2; i < width - 2; i++) {
        px = x + i * BATTLE_PANEL_STEP;
        UI_SpriteDraw(px, y, UI_SPRITE_BOX_TOP_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(px, y + (height - 1) * BATTLE_PANEL_STEP, UI_SPRITE_BOX_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (i = 2; i < height - 2; i++) {
        px = y + i * BATTLE_PANEL_STEP;
        UI_SpriteDraw(x, px, UI_SPRITE_BOX_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(x + (width - 1) * BATTLE_PANEL_STEP, px, UI_SPRITE_BOX_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(x, y, UI_SPRITE_BOX_TOP_LEFT, UI_SPRITE_ALT_PAGE);
    px = x + (width - 2) * BATTLE_PANEL_STEP;
    UI_SpriteDraw(px, y, UI_SPRITE_BOX_TOP_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(x, y + (height - 2) * BATTLE_PANEL_STEP, UI_SPRITE_BOX_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(px, y + (height - 2) * BATTLE_PANEL_STEP, UI_SPRITE_BOX_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
}

/* func_800B09CC */
MATCH void Battle_RunChoiceBoxesStep(void) {
    BattleChoicePanelStepHandlers handlers;

    handlers = g_BattleChoiceBoxesStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_800B0A2C */
MATCH void Battle_ChoiceBoxesOpen(void) {
    BattlePanelTask* panel;
    u8               cursor;

    panel                 = BATTLE_PANEL_TASK;
    panel->x.signed_value = 0x5A;
    cursor                = panel->state;
    panel->y.signed_value = -0x17;
    panel->state          = cursor + 1;
}

/* func_800B0A54 */
MATCH void Battle_ChoiceBoxesSlideIn(void) {
    s16 value;

    value                    = g_UIPanelCurrent->pos.vy;
    g_UIPanelCurrent->pos.vy = (value < 0x29 ? value + 16 : 41);
    Battle_DrawChoiceBoxes(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
}

/* func_800B0AB0 */
MATCH void Battle_ChoiceBoxesSlideOut(void) {
    s16 value;

    value                             = BATTLE_PANEL_TASK->y.signed_value;
    BATTLE_PANEL_TASK->y.signed_value = value < -0x16 ? -0x17 : value - 0x10;
    Battle_DrawChoiceBoxes(BATTLE_PANEL_TASK->x.signed_value, BATTLE_PANEL_TASK->y.signed_value);
}

/* Draws the three choice boxes 48 apart; bit 7 of the selection fixes one, else the hand marks it. */
/* func_800B0B0C */
MATCH static void Battle_DrawChoiceBoxes(s16 base_x, s16 base_y) {
    u8 slot;
    u8 selection;

    slot = 0;
    do {
        UI_WindowDraw(base_x + slot * 48, base_y, 45, 20, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
        selection = g_Battle.selection;
        if (selection & 0x80) {
            if (slot == (selection & 0x7F)) {
                UI_TextDraw(base_x + 4 + slot * 48, base_y + 3, UI_TEXT_NORMAL, MENU_LABEL_LENGTH,
                            g_BattleChoiceLabels[slot]);
                UI_SpriteDrawRun(base_x + slot * 48, base_y, (const SpriteRunPart*)g_BattleChoiceFixedMarker,
                                 UI_SPRITE_ALT_PAGE);
            } else {
                UI_TextDraw(base_x + 4 + slot * 48, base_y + 3, UI_TEXT_DIM, MENU_LABEL_LENGTH,
                            g_BattleChoiceLabels[slot]);
                UI_SpriteDrawRun(base_x + slot * 48, base_y, (const SpriteRunPart*)g_BattleChoiceBoxMarker,
                                 UI_SPRITE_ALT_PAGE);
            }
        } else {
            UI_TextDraw(base_x + 4 + slot * 48, base_y + 3, UI_TEXT_NORMAL, MENU_LABEL_LENGTH,
                        g_BattleChoiceLabels[slot]);
            UI_SpriteDrawRun(base_x + slot * 48, base_y, (const SpriteRunPart*)g_BattleChoiceBoxMarker,
                             UI_SPRITE_ALT_PAGE);
        }
        slot++;
    } while (slot < ARRAY_COUNT(g_BattleChoiceLabels));

    selection = g_Battle.selection;
    if (!(selection & 0x80)) {
        UI_CursorDraw(base_x + (selection & 0x7F) * 0x30, base_y + 4, 0);
    }
}

/* func_800B0CE4 */
MATCH void Battle_RunGeneListStep(void) {
    BattleGeneListStepHandlers handlers;

    handlers = g_BattleGeneListStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_800B0D54 */
MATCH void Battle_GeneListOpen(void) {
    Battle_FillEffectGrid(0xD);
    Battle_SeedQueuedSlotPanel(6, 0x10);
}

/* func_800B0E24 */
MATCH void Battle_GeneListSlideIn(void) {
    s16 current;

    Battle_DrawGeneList();
    current                  = g_UIPanelCurrent->pos.vx;
    g_UIPanelCurrent->pos.vx = (current < 91 ? current + 32 : 91);
}

/* func_800B0E6C */
MATCH void Battle_GeneListSlideOut(void) {
    s16 value;

    Battle_DrawGeneList();
    value = g_UIPanelCurrent->pos.vx;
    if (value < -0xA4) {
        UI_PanelClear();
    } else {
        g_UIPanelCurrent->pos.vx = (value - 32);
    }
}

/* func_800B0EC4 */
MATCH void Battle_GeneListSlideLeft(void) {
    Battle_DrawGeneList();
    if (g_UIPanelCurrent->pos.vx >= 18) {
        g_UIPanelCurrent->pos.vx = g_UIPanelCurrent->pos.vx - 32;
    }
    CLAMP_MIN(g_UIPanelCurrent->pos.vx, 17);
}

/* func_800B0F30 */
MATCH void Battle_GeneListSlideRight(void) {
    Battle_DrawGeneList();
    if (g_UIPanelCurrent->pos.vx < 91) {
        g_UIPanelCurrent->pos.vx = g_UIPanelCurrent->pos.vx + 32;
    }
    if (g_UIPanelCurrent->pos.vx >= 92) {
        g_UIPanelCurrent->pos.vx = 91;
    }
}

/* Draws the dragon gene list: marks the occupied gene rows, draws the panel, then the three visible
 * rows with the gene icon, its name, the AP cost in the affordability color and the cursor box or
 * the party highlight.
 */
/* Battle_DrawGeneList */
/* func_800B0F9C */
MATCH static void Battle_DrawGeneList(void) {
    s32 entry;
    u16 line_y;
    s32 line;
    s32 i;
    u8  clut;
    u8  slot_b;
    u8  slot_a;
    u8  slot_c;
    u8  sum;
    u8  step;
    s16 cursor;

    Battle_DrawTitledFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.gauge.w,
                           g_UIPanelCurrent->v.gauge.h, 0);
    for (i = 0; (i & BYTE_MASK) < 6U; i++) {
        g_BattleGeneListScrollItems[i & BYTE_MASK] = g_BattleTargetRows[i & BYTE_MASK].gate_03 + 1;
    }
    UI_ListDrawScrollbar(g_BattleGeneListScrollItems, ((BattlePanelByteCells*)(void*)g_UIPanelCurrent)->scale,
                         (g_UIPanelCurrent->pos.vx + 128), (g_UIPanelCurrent->pos.vy + 24), 3,
                         ((BattlePanelByteCells*)(void*)g_UIPanelCurrent)->rows, 0x5C);
    for (i = 0; (i & BYTE_MASK) < 3U; i++) {
        line   = i & BYTE_MASK;
        entry  = g_UIPanelCurrent->u.battle.row_base + line;
        slot_b = g_BattleTargetRows[entry].slot_01;
        sum    = g_GeneAPCosts[g_BattleTargetRows[entry].slot_00];
        if (slot_b != GAME_NONE) {
            sum += g_GeneAPCosts[slot_b];
        }
        slot_c = g_BattleTargetRows[entry].slot_02;
        if (slot_c != GAME_NONE) {
            sum += g_GeneAPCosts[slot_c];
        }
        clut = 0;
        if (g_Game.members[g_BattleMessageSlot->slot].chr.ap < (sum & BYTE_MASK)) {
            clut = 7;
        }
        TEXT_Format(g_UITextFormatBuffer, g_BattleFormatCount, entry + 1);
        line_y = line << 5;
        UI_TextDrawASCII((g_UIPanelCurrent->pos.vx + 4), (g_UIPanelCurrent->pos.vy + (line_y + 32)), clut,
                         g_UITextFormatBuffer);
        slot_a = g_BattleTargetRows[g_UIPanelCurrent->u.battle.row_base + line].gate_03;
        if (slot_a != GAME_NONE) {
            Battle_DrawAbilityIcon((g_UIPanelCurrent->pos.vx + 0x10), (g_UIPanelCurrent->pos.vy + (line_y + 0x18)),
                                   slot_a & 0x1F);
            line_y += 0x2D;
            UI_TextDrawString(
                (g_UIPanelCurrent->pos.vx + 16), (g_UIPanelCurrent->pos.vy + line_y), clut, TEXT_LENGTH_MAX,
                UI_MessageGetText(
                    g_DragonFormMessageIds[g_BattleTargetRows[g_UIPanelCurrent->u.battle.row_base + line].gate_03 &
                                           0x1F]));
            TEXT_Format(g_UITextFormatBuffer, g_BattleFormatAP, sum & BYTE_MASK);
            UI_TextDrawGlyphString((g_UIPanelCurrent->pos.vx + 88), (g_UIPanelCurrent->pos.vy + line_y), clut,
                                   g_UITextFormatBuffer);
        }
    }
    step = g_Battle.ui_step;
    if ((step == 6) && (g_Battle.ui_mode != 5)) {
        cursor = g_UIPanelCurrent->u.battle.cursor;
        Battle_DrawSelectionFrame(((u16)g_UIPanelCurrent->pos.vx + 5) & HALF_MASK,
                                  ((u16)g_UIPanelCurrent->pos.vy + (cursor * 32 + 0x18)) & HALF_MASK, 121, 32, 0, step);
    } else {
        cursor = g_UIPanelCurrent->u.battle.cursor;
        UI_CursorDraw((g_UIPanelCurrent->pos.vx + 7) & HALF_MASK,
                      ((u16)g_UIPanelCurrent->pos.vy + 0x20 + cursor * 32) & HALF_MASK, 0);
    }
}

/* func_800B138C */
MATCH void Battle_RunCommandListStep(void) {
    BattleChoicePanelStepHandlers handlers;

    handlers = g_BattleCommandListStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_800B13EC */
MATCH void Battle_CommandListOpen(void) {
    Battle_FillEffectGrid(0xE);
    Battle_SeedQueuedSlotPanel(0xC, 0x18);
}

/* func_800B14BC */
MATCH void Battle_CommandListSlideIn(void) {
    s16 current;

    Battle_DrawCommandList();
    current                  = g_UIPanelCurrent->pos.vx;
    g_UIPanelCurrent->pos.vx = (current >= 92 ? current - 32 : 91);
}

/* func_800B1504 */
MATCH void Battle_CommandListSlideOut(void) {
    MenuPanelTask* task;
    s16            x;

    Battle_DrawCommandList();
    task = g_UIPanelCurrent;
    x    = task->pos.vx;
    if (x >= 347) {
        UI_PanelClear();
    } else {
        task->pos.vx = x + 32;
    }
}

/* func_800B155C */
MATCH void Battle_RunCommandGridStep(void) {
    BattleChoicePanelStepHandlers handlers;

    handlers = g_BattleCommandGridStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_800B15BC */
MATCH void Battle_CommandGridOpen(void) {
    s32 offset;
    s32 slot;
    s32 row;

    for (row = 0; (row & BYTE_MASK) < 3U; row++) {
        for (slot = 0; (slot & BYTE_MASK) < 3U; slot++) {
            offset                          = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 14) & BYTE_MASK;
            g_BattleEffects[offset].timer   = slot;
            g_BattleEffects[offset].arg.row = row;
        }
    }
    g_UIPanelCurrent->u.addr.cells[2] = 0xC;
    g_UIPanelCurrent->state           = (g_UIPanelCurrent->state + 1);
}

/* func_800B1664 */
MATCH void Battle_CommandGridSlideIn(void) {
    Battle_DrawCommandList();
    if (g_UIPanelCurrent->pos.vx >= 164) {
        g_UIPanelCurrent->pos.vx = g_UIPanelCurrent->pos.vx - 32;
    }
    CLAMP_MIN(g_UIPanelCurrent->pos.vx, 163);
}

/* func_800B16D0 */
MATCH void Battle_CommandGridSlideOut(void) {
    s16 value;

    Battle_DrawCommandList();
    value = g_UIPanelCurrent->pos.vx;
    if (value >= 0x143) {
        UI_PanelClear();
    } else {
        g_UIPanelCurrent->pos.vx = (value + 32);
    }
}

/* Draws the battle command list: copies the command page, draws up to three lines with the affordability color
 * and the price text, and the cursor box.
 */
/* func_800B1728 */
MATCH static void Battle_DrawCommandList(void) {
    s32 entry;
    u16 line_y;
    s32 line;
    s32 i;
    u8  clut;
    u8  slot_b;
    u8  slot_a;
    u8  slot_c;
    u8  sum;

    Battle_DrawTitledFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.gauge.w,
                           g_UIPanelCurrent->v.gauge.h, 1);
    for (i = 0; (i & BYTE_MASK) < 12U; i++) {
        g_BattleCommandGridScrollItems[i & BYTE_MASK] = g_GeneCombos[i & BYTE_MASK].gate_03 + 1;
    }
    UI_ListDrawScrollbar(g_BattleCommandGridScrollItems, ((BattlePanelByteCells*)(void*)g_UIPanelCurrent)->scale,
                         (g_UIPanelCurrent->pos.vx + 128), (g_UIPanelCurrent->pos.vy + 24), 3,
                         ((BattlePanelByteCells*)(void*)g_UIPanelCurrent)->rows, 0x5C);
    for (i = 0; (i & BYTE_MASK) < 3U; i++) {
        line   = i & BYTE_MASK;
        entry  = g_UIPanelCurrent->u.battle.row_base + line;
        slot_a = g_GeneCombos[entry].gate_03;
        if (slot_a != GAME_NONE) {
            slot_b = g_GeneCombos[entry].slot_01;
            sum    = g_GeneAPCosts[g_GeneCombos[entry].slot_00];
            if (slot_b != GAME_NONE) {
                sum += g_GeneAPCosts[slot_b];
            }
            slot_c = g_GeneCombos[entry].slot_02;
            if (slot_c != GAME_NONE) {
                sum += g_GeneAPCosts[slot_c];
            }
            line_y = line << 5;
            clut   = 0;
            if (g_Game.members[g_BattleMessageSlot->slot].chr.ap < sum) {
                clut = 7;
            }
            Battle_DrawAbilityIcon((g_UIPanelCurrent->pos.vx + 0x10), (g_UIPanelCurrent->pos.vy + (line_y + 0x18)),
                                   slot_a & 0x1F);
            line_y += 0x2D;
            UI_TextDrawString(
                (g_UIPanelCurrent->pos.vx + 16), (g_UIPanelCurrent->pos.vy + line_y), clut, TEXT_LENGTH_MAX,
                UI_MessageGetText(
                    ((u8*)&g_DragonFormMessageIds)[g_GeneCombos[g_UIPanelCurrent->u.battle.row_base + line].gate_03 &
                                                   0x1F]));
            TEXT_Format(g_UITextFormatBuffer, g_BattleFormatAP, sum & BYTE_MASK);
            UI_TextDrawGlyphString((g_UIPanelCurrent->pos.vx + 88), (g_UIPanelCurrent->pos.vy + line_y), clut,
                                   g_UITextFormatBuffer);
        }
    }
    if ((g_Battle.ui_step != 6) || (g_Battle.ui_mode != 5)) {
        UI_CursorDraw((g_UIPanelCurrent->pos.vx + 7) & HALF_MASK,
                      ((u16)g_UIPanelCurrent->pos.vy + 0x20 + LOH(g_UIPanelCurrent->u.battle.cursor) * 32) & HALF_MASK,
                      0);
    }
}

/* Draws the battle list box: the frame, the DATA/BEST title over the header, the
 * row and column guide lines and the corner posts that close them. The third and
 * fourth arguments are the panel task's bytes 8 and 9 the callers pass through. */
/* func_800B1A74 */
MATCH static void Battle_DrawTitledFrame(s16 x, s16 y, s32 unused_a, s32 unused_b, u8 title_index) {
    u8* title;
    u8  i;
    s32 shift;
    u8* style;

    style = &g_SaveData.window_style;
    UI_WindowDraw(x + 3, y + 3, 137, 130, UI_WINDOW_STYLE_PLAIN, *style);
    UI_WindowDraw(x + 3, y + 3, 137, 20, UI_WINDOW_STYLE_PLAIN, *style);
    UI_WindowDraw(x + 3, y + 122, 137, 8, UI_WINDOW_STYLE_PLAIN, *style);
    title = s_BattleFrameTitles[title_index];
    shift = (u8)Game_ReadCommand(title) * 4 - 70;
    UI_TextDraw(x - shift, y + 7, UI_TEXT_NORMAL, MENU_LABEL_LENGTH, title);
    UI_SpriteDrawRun(x, y, s_BattleFrameLeftRun, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(x, y, s_BattleFrameRightRun, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 8; i++) {
        UI_SpriteDraw(x + (i + 5) * 8, y, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 12; i++) {
        UI_SpriteDraw(x, y + (i + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(x + 128, y + 24, UI_SPRITE_LIST_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 9; i++) {
        UI_SpriteDraw(x + 128, y + (i + 5) * 8, UI_SPRITE_LIST_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(x + 128, y + 112, UI_SPRITE_LIST_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(x, y + 120, UI_SPRITE_LIST_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 15; i++) {
        UI_SpriteDraw(x + (i + 1) * 8, y + 120, UI_SPRITE_LIST_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(x + 8, y, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(x + 128, y, BATTLE_SPRITE_TITLE_MARK_RIGHT, UI_SPRITE_ALT_PAGE);
}

/* func_800B1DAC */
MATCH static void Battle_DrawAbilityIcon(s16 x, s16 y, u8 ability_type) {
    SPRT* sprt;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256) & HALF_MASK);
    sprt = GFX_CURSOR(SPRT);
    setClut(sprt, s_BattleAbilityIcon[ability_type] * 16, STAGE_PALETTE_Y + 26);
    PSX_SET_NEUTRAL_RGB(sprt);
    setXY0(sprt, x, y);
    setUV0(sprt, (s_BattleAbilityIcon[ability_type] % 6) * 40, (s_BattleAbilityIcon[ability_type] / 6) * 24);
    setWH(sprt, 40, 24);
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_800B1F04 */
MATCH static void Battle_DrawSelectionFrame(s32 x_in, s32 y_in, s32 width, s32 height_in, s32 color_in, s32 mask_in) {
    s16      x      = x_in;
    s16      y      = y_in;
    s16      height = height_in;
    u8       color  = color_in;
    u8       mask   = mask_in;
    u8       rgb[PARTY_MEMBER_RGB_COUNT];
    u8       base;
    u8       i;
    s32      width_copy;
    s32      bit;
    s32      state;
    s32      mask_copy;
    LINE_F3* line3;
    LINE_F4* line4;

    width_copy = width; /* FAKE: width_copy steers prologue copy order. */
    mask_copy  = mask;

    if (color != 0) {
        state = g_FrameCount;
        if (state & 0x8) {
            base = (((state & 0x6) << 5) | 0x3F);
        } else {
            base = (((~state & 0x6) << 5) | 0x3F);
        }
    } else {
        base = 0xFF;
    }

    for (bit = 1, i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++, bit <<= 1) {
        if (bit & mask_copy) {
            rgb[i] = base;
        } else {
            rgb[i] = 0;
        }
    }

    line3 = GFX_CURSOR(LINE_F3);
    SetLineF3(line3);
    setXY3(line3, x, y, x, y, x, y + height - 1);
    setRGB0(line3, rgb[2], rgb[1], rgb[0]);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F3));

    line4 = GFX_CURSOR(LINE_F4);
    SetLineF4(line4);
    setXY0(line4, x, y);
    line4->x3 = x;
    line4->y3 = y + height - 1;
    line4->y1 = y;
    line4->y2 = y + height - 1;
    line4->x1 = (line4->x2 = x + width_copy - 1);
    setRGB0(line4, rgb[2], rgb[1], rgb[0]);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F4));
}

/* func_800B2088 */
MATCH void Battle_UpdatePanelMode(void) {
    g_BattlePanelModeHandlers[g_UIPanelCurrent->mode]();
}

/* func_800B20CC */
MATCH static void Battle_MenuPanelIdle(void) {
}

/* func_800B20D4 */
MATCH void UI_CursorDrawPanel(void) {
    UI_CursorDraw(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, 0);
}

/* func_800B2104 */
MATCH static void Battle_DrawInventoryPanel(void) {
    g_BattleInventoryPanelStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawInventoryWindow(g_UIPanelCurrent);
}

/* func_800B2158 */
MATCH static void Battle_PanelSlideLeft(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= 32;
    if (task->pos.vx < -0xC8) {
        task->pos.vx = -0xC8;
        task->state  = 0;
    }
}

/* func_800B2198 */
MATCH static void Battle_InventoryPanelSlideRight(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx += 32;
    if (task->pos.vx >= 84) {
        task->pos.vx = 82;
        task->state  = 0;
    }
}

/* func_800B21D8 */
MATCH static void Battle_InventoryPanelSlideSettle(void) {
    MenuPanelTask* task;

    task = g_UIPanelCurrent;
    task->pos.vx -= 32;
    if (task->pos.vx < 83) {
        task->pos.vx = 82;
        task->state  = 0;
    }
}

/* func_800B2218 */
MATCH static void Battle_PanelSlideOutOption(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_800B2258 */
MATCH static void Battle_UpdateAbilityListPanel(void) {
    g_BattleAbilityListPanelStepHandlers[g_UIPanelCurrent->state]();
    Battle_DrawAbilityListPanel(g_UIPanelCurrent);
}

/* func_800B22AC */
MATCH static void Battle_AbilityListPanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* func_800B22EC */
MATCH static void Battle_AbilityListPanelSlideIn(void) {
    MenuPanelTask* panel;

    panel = g_UIPanelCurrent;
    panel->pos.vx -= 32;
    if (panel->pos.vx < 83) {
        panel->pos.vx = 83;
        panel->state  = 0;
    }
}

/* dispatches the panel handler selected by the panel-task byte at
 * +3, then forwards the task's character/coordinates/state fields to the
 * panel renderer.
 */
/* func_800B232C */
MATCH static void Battle_UpdateEquipComparePanel(void) {
    g_BattleEquipComparePanelStepHandlers[BATTLE_PANEL_TASK->state]();
    /* FAKE: retail reads g_CharSlot as u8[]. */
    Battle_DrawEquipCompareWindow(
        ((u8*)g_CharSlot)[g_SaveData.party.order[PARTY_ORDER_BATTLE][g_UIPanelCurrent->v.selection.member]],
        (u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy, (sptr)g_UIPanelCurrent->item_table,
        BATTLE_PANEL_TASK->cursor, g_UIPanelCurrent);
}

/* func_800B23B8 */
MATCH static void Battle_PanelSlideOutMenu(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_FLOOR_X);
}

/* Menu step that sets the cursor x position. */
/* func_800B23F8 */
MATCH static void Battle_EquipComparePanelSlideToX(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 17);
}

/* func_800B2438 */
MATCH static void Battle_EquipComparePanelSlideIn(void) {
    MenuPanelTask* task = g_UIPanelCurrent;
    s16            value;

    value        = task->pos.vx + 0x20;
    task->pos.vx = value;
    if (value >= 0x63) {
        task->pos.vx = 98;
        task->state  = 0;
    }
}

/* func_800B2478 */
MATCH static void Battle_UpdateEquipChoicePanel(void) {
    g_BattleEquipChoicePanelStepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawEquipChoiceWindow(g_UIPanelCurrent);
}

/* func_800B24CC */
MATCH static void Battle_EquipChoicePanelSlideIn(void) {
    MenuPanelTask* task = g_UIPanelCurrent;
    s16            value;

    value        = task->pos.vx + 0x20;
    task->pos.vx = value;
    if (value >= 0x99) {
        task->pos.vx = 152;
        task->state  = 0;
    }
}

/* func_800B250C */
MATCH static void Battle_EquipChoicePanelSlideOut(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, SCREEN_WIDTH);
}

/* Shared code, placed here for link order. */
#include "shared/UI_PanelSlideLeft.inc.c"

/* func_800B254C */
MATCH void UI_PanelSlideLeft(void) {
    MENU_SLIDE_PANEL_LEFT();
}

/* func_800B258C */
MATCH static void Battle_RunUseEquipPanel(void) {
    MenuPanelTask* task = g_UIPanelCurrent;
    Battle_DrawUseEquipBoxes(task->pos.vx, task->pos.vy, task->v.selection.selected);
}

/* Draws the outer sprite border of a battle inventory or equipment-choice list panel. */
#define BATTLE_DRAW_LIST_WINDOW_FRAME(task, i)                                                                        \
    for ((i) = 0; (i) < 10; (i)++) {                                                                                  \
        UI_SpriteDraw((task)->pos.vx + ((i) + 5) * 8, (task)->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);  \
    }                                                                                                                 \
    for ((i) = 0; (i) < 12; (i)++) {                                                                                  \
        UI_SpriteDraw((task)->pos.vx, (task)->pos.vy + ((i) + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE); \
    }                                                                                                                 \
    UI_SpriteDraw((task)->pos.vx + 144, (task)->pos.vy + 24, UI_SPRITE_LIST_RIGHT_TOP, UI_SPRITE_ALT_PAGE);           \
    for ((i) = 0; (i) < 9; (i)++) {                                                                                   \
        UI_SpriteDraw((task)->pos.vx + 144, (task)->pos.vy + ((i) + 5) * 8, UI_SPRITE_LIST_RIGHT_EDGE,                \
                      UI_SPRITE_ALT_PAGE);                                                                            \
    }                                                                                                                 \
    UI_SpriteDraw((task)->pos.vx + 144, (task)->pos.vy + 112, UI_SPRITE_LIST_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);       \
    UI_SpriteDraw((task)->pos.vx, (task)->pos.vy + 120, UI_SPRITE_LIST_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);              \
    for ((i) = 0; (i) < 9; (i)++) {                                                                                   \
        UI_SpriteDraw((task)->pos.vx + ((i) + 1) * 8, (task)->pos.vy + 120, UI_SPRITE_LIST_BOTTOM_EDGE,               \
                      UI_SPRITE_ALT_PAGE);                                                                            \
    }                                                                                                                 \
    UI_SpriteDraw((task)->pos.vx + 80, (task)->pos.vy + 120, UI_SPRITE_LIST_BOTTOM_JOIN, UI_SPRITE_ALT_PAGE);         \
    for ((i) = 0; (i) < 6; (i)++) {                                                                                   \
        UI_SpriteDraw((task)->pos.vx + ((i) + 11) * 8, (task)->pos.vy + 120, UI_SPRITE_LIST_COUNT_EDGE,               \
                      UI_SPRITE_ALT_PAGE);                                                                            \
    }                                                                                                                 \
    UI_SpriteDraw((task)->pos.vx + 136, (task)->pos.vy + 120, UI_SPRITE_LIST_COUNT_RIGHT, UI_SPRITE_ALT_PAGE)

/* The battle copy of the menu inventory panel: seven visible lines and a shorter frame, without the vital-tab marks. */
/* func_800B25C0 */
MATCH void Menu_DrawInventoryWindow(MenuPanelTask* task) {
    u8   scroll_y;
    u8   line_count;
    u8   item;
    s32  dim;
    u8   i;
    u8   held;
    u8   unusable;
    s16  y;
    u8   first;
    s32  shade;
    u8   line_shade;
    s32  line;
    u8** title;
    u8*  ids;
    u8*  counts;
    u16  tabs;
    u8   length;
    s32  title_x;

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, 153, 130, task->v.items.dimmed, g_SaveData.window_style);
    first  = UI_ScrollList(&task->v.items.first, &scroll_y, &line_count, (u8*)&task->u.list.scroll);
    y      = task->pos.vy + (s8)scroll_y;
    ids    = g_ItemCategoryIds[task->v.items.group] + first;
    counts = g_ItemCategoryCounts[task->v.items.group] + first;
    for (i = 0; i < line_count + 7; i++) {
        item = *ids;
        if (item != 0) {
            unusable = false;
            if (task->v.items.dimmed != 0 ||
                (Item_PassesTest(task->v.items.type,
                                 g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][(s8)g_InoculationState[0]]],
                                 task->v.items.group, item) &
                 BYTE_MASK) == 0) {
                unusable = true;
            }
            dim   = unusable;
            shade = -dim & UI_TEXT_DIM;
            line  = task->v.items.first + i;
            if (line == task->flags) {
                shade = UI_TEXT_HIGHLIGHT;
            }
            line_shade = shade;
            held       = 1;
            if (task->v.items.group != ITEM_CATEGORY_VITAL) {
                held = *counts;
            }
            if (line == task->flags || line == task->v.items.cursor) {
                if (line_shade != UI_TEXT_DIM) {
                    UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 26), UI_TEXT_DIM, task->v.items.group, *ids, held,
                                       true);
                }
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 24), line_shade, task->v.items.group, *ids, held, dim);
            } else {
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 26), line_shade, task->v.items.group, *ids, held, dim);
            }
        }
        ids++;
        counts++;
        y += 13;
    }

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, 153, 20, task->v.items.dimmed, g_SaveData.window_style);
    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 122, 153, 8, task->v.items.dimmed, g_SaveData.window_style);
    title   = &g_MenuInventoryTitles[task->v.items.group];
    length  = Game_ReadCommand(*title);
    title_x = length * 4 - 78;
    UI_TextDraw(task->pos.vx - title_x, task->pos.vy + 7, -(task->v.items.dimmed != 0) & UI_TEXT_DIM, MENU_LABEL_LENGTH,
                *title);
    TEXT_Format(g_UITextFormatBuffer, g_MenuInventoryCountFormat, Item_CountHeld(task->v.items.group) & BYTE_MASK,
                task->v.items.group != ITEM_CATEGORY_VITAL ? INV_SLOTS_PER_CATEGORY : INV_VITAL_ITEM_SLOTS);
    UI_TextDrawGlyphString(task->pos.vx + 85, task->pos.vy + 122, -(task->v.items.dimmed != 0) & UI_TEXT_DIM,
                           g_UITextFormatBuffer);

    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->u.list.tabs & MENU_LIST_FLAG_TAB_2) ? s_BattleAbilityLine1FlagRun : s_BattleAbilityLine1Run,
                     UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->u.list.tabs & MENU_LIST_FLAG_TAB_1) ? s_BattleAbilityLine2FlagRun : s_BattleAbilityLine2Run,
                     UI_SPRITE_ALT_PAGE);
    tabs = task->u.list.tabs;
    if ((tabs & MENU_LIST_FRAME_MASK) == 0) {
        task->u.list.tabs = 0;
    } else {
        task->u.list.tabs = tabs - MENU_LIST_FRAME_STEP;
    }

    BATTLE_DRAW_LIST_WINDOW_FRAME(task, i);

    UI_ListDrawScrollbar(g_ItemCategoryIds[task->v.items.group], task->v.items.first, task->pos.vx + 144,
                         task->pos.vy + 24, 7, INV_SLOTS_PER_CATEGORY, 92);
}

/* Draws the ability panel: the ability icons of every row, their
 * names and the frame behind them.
 */
/* func_800B2C90 */
MATCH static void Battle_DrawAbilityListPanel(MenuPanelTask* task) {
    Ability* ability_obj;
    u8*      types;
    u8       scroll_y;
    u8       count;
    u8       ability_type;
    u8       ability_id;
    s16      line_y;
    u16      selection;
    u8       icon;
    s32      icon_x;
    u8       index;
    s32      has_icon;
    char*    text_table;
    u8       flags;

    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, 153, 130, UI_WINDOW_STYLE_PLAIN,
                  (s32)g_SaveData.window_style);
    index     = 0;
    selection = UI_ScrollList((u8*)&task->u.battle.cursor, &scroll_y, &count, (u8*)&task->u.battle.row_base);
    types  = Party_GetAbilities((u32)task->v.abilities.member, (u32)task->v.abilities.ability_type, 1U) + (u8)selection;
    line_y = task->pos.vy + (s8)scroll_y;
    if ((count + 7) != 0) {
        do {
            if (*types != 0) {
                has_icon = (Char_CanUseAbility(task->v.abilities.type, g_InoculationState[0], *types) & BYTE_MASK) == 0;
                icon     = has_icon ? 7 : 0;
                if (index == task->flags) {
                    icon = 2;
                }
                ability_type = Char_AbilityGetCost(g_InoculationState[0], *types, 1U);
                ability_id   = (u8)(Char_AbilityGetElement((s32)*types));
                ability_obj  = (Ability*)&g_Abilities[*types];
                icon_x       = (s16)task->u.battle.cursor + index;
                if ((icon_x == task->flags) || (icon_x == task->v.abilities.cursor)) {
                    if (icon != 7) {
                        UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(line_y + 0x1A), UI_TEXT_DIM,
                                              ability_id & BYTE_MASK, (u8*)ability_obj, ability_type & BYTE_MASK, 1);
                    }
                    UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(line_y + 0x18), icon, ability_id & BYTE_MASK,
                                          (u8*)ability_obj, ability_type & BYTE_MASK, has_icon);
                } else {
                    UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(line_y + 0x1A), icon, ability_id & BYTE_MASK,
                                          (u8*)ability_obj, ability_type & BYTE_MASK, has_icon);
                }
            }
            index += 1;
            types += 1;
            line_y += 0xD;
        } while (index < count + 7);
    }
    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, 153, 20, UI_WINDOW_STYLE_PLAIN,
                  (s32)g_SaveData.window_style);
    if ((s16)task->u.addr.cells[2] != 0) {
        text_table = g_BattleDragonTitle;
    } else {
        text_table = g_BattleAbilityTitles[task->v.abilities.ability_type];
    }
    UI_TextDraw((s16)((u16)task->pos.vx + 78 - strlen(text_table) * 4), (s16)(task->pos.vy + 7), UI_TEXT_NORMAL,
                MENU_LABEL_LENGTH, text_table);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->v.abilities.tabs & 2) ? s_BattleAbilityLine1FlagRun : s_BattleAbilityLine1Run,
                     UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->v.abilities.tabs & 1) ? s_BattleAbilityLine2FlagRun : s_BattleAbilityLine2Run,
                     UI_SPRITE_ALT_PAGE);
    flags = task->v.abilities.tabs;
    if (!(flags & 0xF0)) {
        task->v.abilities.tabs = 0;
    } else {
        task->v.abilities.tabs = flags - 0x10;
    }
    index = 0;
    do {
        UI_SpriteDraw((s16)(task->pos.vx + ((index + 5) * 8)), task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE,
                      UI_SPRITE_ALT_PAGE);
        index++;
    } while (index < 10);
    index = 0;
    do {
        UI_SpriteDraw(task->pos.vx, (s16)(task->pos.vy + ((index + 3) * 8)), UI_SPRITE_FRAME_LEFT_EDGE,
                      UI_SPRITE_ALT_PAGE);
        index++;
    } while (index < 12);
    UI_SpriteDraw((s16)(task->pos.vx + 144), (s16)(task->pos.vy + 24), UI_SPRITE_LIST_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    index = 0;
    do {
        UI_SpriteDraw((s16)(task->pos.vx + 144), (s16)(task->pos.vy + ((index + 5) * 8)), UI_SPRITE_LIST_RIGHT_EDGE,
                      UI_SPRITE_ALT_PAGE);
        index++;
    } while (index < 9);
    UI_SpriteDraw((s16)(task->pos.vx + 144), (s16)(task->pos.vy + 112), UI_SPRITE_LIST_BOTTOM_RIGHT,
                  UI_SPRITE_ALT_PAGE);
    index = 0;
    UI_SpriteDraw(task->pos.vx, (s16)(task->pos.vy + 120), UI_SPRITE_LIST_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    do {
        UI_SpriteDraw((s16)(task->pos.vx + ((index + 1) * 8)), (s16)(task->pos.vy + 120), UI_SPRITE_LIST_BOTTOM_EDGE,
                      UI_SPRITE_ALT_PAGE);
        index++;
    } while (index < 17);
    if ((s16)task->u.addr.cells[2] != 0) {
        UI_SpriteDraw((s16)(task->pos.vx + 8), task->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw((s16)(task->pos.vx + 144), task->pos.vy, BATTLE_SPRITE_TITLE_MARK_RIGHT, UI_SPRITE_ALT_PAGE);
    }
    UI_ListDrawScrollbar(Party_GetAbilities((u32)task->v.abilities.member, (u32)task->v.abilities.ability_type, 1U),
                         (u8)task->u.battle.cursor, (s16)(task->pos.vx + 144), (s16)(task->pos.vy + 24), 7, 0xA, 0x5C);
}

/* func_800B326C */
MATCH static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color) {
    UI_DrawPanelIcon(x, y, u, v, clut, color);
}

/* Char_PreviewEquipStats and Menu_DrawPanelIcon are not declared by the shared headers. */

/* Battle_DrawEquipCompareWindow */
/* The equipped-item compare window: the member's name and four stats, the four stats the
 * equipped items would give (Char_PreviewEquipStats), and the six equipment rows with their icons.
 * The labels, slot icons and slot categories come from the panel tables object. */
/* func_800B3324 */
MATCH static void Battle_DrawEquipCompareWindow(u8 index, s32 x, s32 y, sptr patch, u8 hide_changes,
                                                MenuPanelTask* task) {
    struct {
        u8  pad[BATTLE_EQUIP_COMPARE_PAD_BYTES];
        u8  flags[BATTLE_EQUIP_COMPARE_FLAG_COUNT];
        u16 values[EQUIP_PREVIEW_STAT_COUNT];
    } compare;

    Character* chr;
    Stats*     stats;
    u8*        record;
    u8         items[EQUIP_SLOT_COUNT];
    u8         i;
    u8         shade;
    s32        icon;
    s32        draw_y;
    s32        left;
    s32        top;

    UI_WindowDraw((u16)(x + 4), (u16)(y + 4), 120, 163, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    chr = &g_SaveData.characters[index];

    shade = (u8)Game_ReadCommand((u8*)chr);
    left  = x;
    top   = y;
    stats = &chr->stats;
    if (shade > CHARACTER_NAME_LENGTH) {
        shade = CHARACTER_NAME_LENGTH;
    }
    UI_TextDraw((s16)(x + (62 - shade * 6)), (s16)(y + 7), UI_TEXT_NORMAL, CHARACTER_NAME_LENGTH, (u8*)chr);
    for (i = 0; i < ARRAY_COUNT(s_BattlePanelEquipTables.stat_labels); i++) {
        UI_TextDraw((s16)(x + 5), (s16)(y + (i * 13 + 26)), UI_TEXT_NORMAL, 4, s_BattlePanelEquipTables.stat_labels[i]);
    }

    Char_RebuildStats(chr);
    TEXT_Format(g_UITextFormatBuffer, g_BattleFormatValue, stats->power);
    UI_TextDrawGlyphString((s16)(left + 49), (s16)(top + 28), UI_TEXT_NORMAL, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_BattleFormatValue, stats->defense);
    UI_TextDrawGlyphString((s16)(left + 49), (s16)(top + 41), UI_TEXT_NORMAL, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_BattleFormatValue, stats->intelligence);
    UI_TextDrawGlyphString((s16)(left + 49), (s16)(top + 54), UI_TEXT_NORMAL, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_BattleFormatValue, stats->agility);
    UI_TextDrawGlyphString((s16)(left + 49), (s16)(top + 67), UI_TEXT_NORMAL, g_UITextFormatBuffer);

    if ((hide_changes & 1) == 0) {
        Char_PreviewEquipStats(index, (u8*)patch, compare.flags, compare.values);
        for (i = 0; i < 4; i++) {
            if (compare.flags[i] == 4) {
                icon = 0x11;
            } else if (compare.flags[i] == 1) {
                icon = 0x12;
            } else {
                icon = 0x13;
            }
            GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
            Menu_DrawPanelIcon((u16)(left + 0x51), (u16)(top + (i * 13 + 0x1A) + 2), icon, 0x1C,
                               GetClut(0, STAGE_PALETTE_Y), GFX_COLOR_NEUTRAL);
            TEXT_Format(g_UITextFormatBuffer, g_BattleFormatValue, compare.values[i]);
            UI_TextDrawGlyphString((s16)(left + 89), (s16)(top + (i * 13 + 26) + 2), compare.flags[i],
                                   g_UITextFormatBuffer);
        }
    }

    items[EQUIP_SLOT_WEAPON]      = chr->equip.weapon;
    items[EQUIP_SLOT_SHIELD]      = chr->equip.shield;
    items[EQUIP_SLOT_HELMET]      = chr->equip.helmet;
    items[EQUIP_SLOT_ARMOR]       = chr->equip.armor;
    items[EQUIP_SLOT_ACCESSORY_1] = chr->equip.accessories[0];
    items[EQUIP_SLOT_ACCESSORY_2] = chr->equip.accessories[1];
    draw_y                        = top + 0x55;
    task->u.addr.cells[0]         = 0;
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        record = Item_GetRecord(s_BattlePanelEquipTables.slot_categories[i], items[i]);
        shade  = (i == task->v.selection.selected) ? UI_TEXT_HIGHLIGHT : UI_TEXT_NORMAL;
        if ((task->flags & 2) != 0) {
            if ((Item_PassesTest(ITEM_TEST_SELECTABLE,
                                 g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][(s8)g_InoculationState[0]]],
                                 s_BattlePanelEquipTables.slot_categories[i], items[i]) &
                 BYTE_MASK) == 0) {
                shade = UI_TEXT_DIM;
            } else if (i == task->v.selection.cursor) {
                task->u.addr.cells[0] = (s_BattlePanelEquipTables.slot_categories[i] << 8) + items[i];
            }
        }
        if (shade != UI_TEXT_DIM) {
            UI_IconDraw((u16)(left + 6), (u16)(draw_y + 2), s_BattlePanelEquipTables.slot_icons[i], 1);
            UI_TextDraw((s16)(left + 17), (s16)draw_y, UI_TEXT_DIM, Game_ReadCommand(record) & BYTE_MASK, record);
        }
        if (i == task->v.selection.selected || i == task->v.selection.cursor) {
            draw_y -= 2;
        }
        UI_IconDraw((u16)(left + 6), (u16)(draw_y + 2), s_BattlePanelEquipTables.slot_icons[i], shade == UI_TEXT_DIM);
        UI_TextDraw((s16)(left + 17), (s16)draw_y, shade, Game_ReadCommand(record) & BYTE_MASK, record);
        if (i == task->v.selection.selected || i == task->v.selection.cursor) {
            draw_y += 2;
        }
        draw_y += 13;
    }

    UI_SpriteDrawRun((s16)left, (s16)top, s_BattlePanelValueRun, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 7; i++) {
        UI_SpriteDraw((s16)left, (s16)(top + (i + 3) * 8), UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw((s16)(left + 120), (s16)(top + (i + 3) * 8), BATTLE_SPRITE_COMPARE_RIGHT_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 9; i++) {
        UI_SpriteDraw((s16)left, (s16)(top + (i + 11) * 8), UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw((s16)(left + 120), (s16)(top + (i + 11) * 8), BATTLE_SPRITE_COMPARE_RIGHT_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 14; i++) {
        UI_SpriteDraw((s16)(left + (i + 1) * 8), (s16)(top + 80), BATTLE_SPRITE_COMPARE_MID_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw((s16)(left + (i + 1) * 8), (s16)(top + 160), BATTLE_SPRITE_COMPARE_BOTTOM_EDGE,
                      UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw((s16)left, (s16)(top + 80), BATTLE_SPRITE_COMPARE_MID_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw((s16)(left + 120), (s16)(top + 80), BATTLE_SPRITE_COMPARE_MID_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw((s16)left, (s16)(top + 160), BATTLE_SPRITE_COMPARE_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    x = left + 0x78;
    y = top + 0xA0;
    UI_SpriteDraw((s16)x, (s16)y, BATTLE_SPRITE_COMPARE_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
}

/* The battle copy of the equip list: seven visible rows and a shorter frame. */
/* func_800B3AE8 */
MATCH void Menu_DrawEquipChoiceWindow(MenuPanelTask* task) {
    u8   scroll_y;
    u8   scroll_rows;
    u8   slot;
    u8   choices;
    u8   i;
    u8*  ids;
    u8*  counts;
    s16  y;
    u8   first;
    u8** title;
    u8   length;
    s32  title_x;

    switch (task->v.equip.slot) {
        case EQUIP_SLOT_WEAPON:
        default:
            task->v.equip.category = ITEM_CATEGORY_WEAPON;
            break;
        case EQUIP_SLOT_SHIELD:
        case EQUIP_SLOT_HELMET:
        case EQUIP_SLOT_ARMOR:
            task->v.equip.category = ITEM_CATEGORY_ARMOR;
            break;
        case EQUIP_SLOT_ACCESSORY_1:
        case EQUIP_SLOT_ACCESSORY_2:
            task->v.equip.category = ITEM_CATEGORY_ACCESSORY;
            break;
    }

    i       = 0;
    choices = 0;
    ids     = g_ItemCategoryIds[task->v.equip.category];
    counts  = g_ItemCategoryCounts[task->v.equip.category];
    for (slot = 0; slot < INV_SLOTS_PER_CATEGORY; slot++) {
        if ((Item_PassesTest(ITEM_TEST_EQUIPPABLE,
                             g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][task->v.equip.member]],
                             task->v.equip.category, *ids) &
             BYTE_MASK) &&
            (task->v.equip.category != ITEM_CATEGORY_ARMOR ||
             task->v.equip.slot - EQUIP_SLOT_SHIELD ==
                 (Item_GetIcon(ITEM_CATEGORY_ARMOR, *ids) & BYTE_MASK) - ITEM_TYPE_SHIELD)) {
            choices++;
            g_MenuEquipChoiceIds[i]    = *ids;
            g_MenuEquipChoiceCounts[i] = *counts;
            i++;
        }
        ids++;
        counts++;
    }
    for (; i < INV_SLOTS_PER_CATEGORY; i++) {
        g_MenuEquipChoiceIds[i]    = 0;
        g_MenuEquipChoiceCounts[i] = 0;
    }
    task->flags = g_MenuEquipChoiceIds[task->v.equip.cursor];

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, 153, 130, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    first  = UI_ScrollList(&task->v.equip.first, &scroll_y, &scroll_rows, (u8*)&task->u.addr.cells[0]);
    ids    = &g_MenuEquipChoiceIds[first];
    counts = &g_MenuEquipChoiceCounts[first];
    y      = task->pos.vy + (s8)scroll_y;
    for (i = 0; i < scroll_rows + 7; i++) {
        if (*ids != 0) {
            if (task->v.equip.first + i == task->v.equip.cursor) {
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 26), UI_TEXT_DIM, task->v.equip.category, *ids, *counts,
                                   true);
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 24), UI_TEXT_NORMAL, task->v.equip.category, *ids,
                                   *counts, false);
            } else {
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 26), UI_TEXT_NORMAL, task->v.equip.category, *ids,
                                   *counts, false);
            }
        }
        ids++;
        counts++;
        y += 13;
    }

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, 153, 20, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 122, 153, 8, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    title   = &g_MenuEquipTitles[task->v.equip.category];
    length  = Game_ReadCommand(*title);
    title_x = length * 4 - 78;
    UI_TextDraw(task->pos.vx - title_x, task->pos.vy + 7, UI_TEXT_NORMAL, MENU_LABEL_LENGTH, *title);
    TEXT_Format(g_UITextFormatBuffer, g_MenuInventoryCountFormat, choices, INV_SLOTS_PER_CATEGORY);
    UI_TextDrawGlyphString(task->pos.vx + 85, task->pos.vy + 122, UI_TEXT_NORMAL, g_UITextFormatBuffer);

    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, s_BattleAbilityLine1Run, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, s_BattleAbilityLine2Run, UI_SPRITE_ALT_PAGE);

    BATTLE_DRAW_LIST_WINDOW_FRAME(task, i);
    UI_SpriteDraw(task->pos.vx + 8, task->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(task->pos.vx + 144, task->pos.vy, BATTLE_SPRITE_TITLE_MARK_RIGHT, UI_SPRITE_ALT_PAGE);

    UI_ListDrawScrollbar(g_MenuEquipChoiceIds, task->v.equip.first, task->pos.vx + 144, task->pos.vy + 24, 7,
                         INV_SLOTS_PER_CATEGORY, 92);
}

/* Sprite and palette blocks for the two panel slots. Not declared by headers;
 * the addresses are the binary's own. */

/* func_800B4220 */
MATCH static void Battle_DrawUseEquipBoxes(s16 x, s16 y, u8 selected) {
    s16 slot_x;
    u8* style;

    style = &g_SaveData.window_style;
    UI_WindowDraw((u16)x, (u16)y, 45u, 20u, UI_WINDOW_STYLE_PLAIN, *style);
    UI_TextDraw((x + 12), (y + 3), selected != GAME_NONE && selected != 0 ? 7 : 0, MENU_LABEL_LENGTH,
                (u8*)&s_BattlePanelUseLabel);
    UI_SpriteDrawRun(x, y, selected == 0 ? s_BattlePanelUnselectedMarker : s_BattlePanelSelectedMarker,
                     UI_SPRITE_ALT_PAGE);

    slot_x = (x + 0x30);
    UI_WindowDraw((u16)slot_x, (u16)y, 45u, 20u, UI_WINDOW_STYLE_PLAIN, *style);
    UI_TextDraw((x + 55), (y + 3), selected != GAME_NONE && selected != 1 ? 7 : 0, MENU_LABEL_LENGTH,
                (u8*)&s_BattlePanelEquipLabel);
    UI_SpriteDrawRun(slot_x, y, selected == 1 ? s_BattlePanelUnselectedMarker : s_BattlePanelSelectedMarker,
                     UI_SPRITE_ALT_PAGE);
}

/* D_800B6C68 */
u8 g_BattlePlayerAltStepRules[BATTLE_PLAYER_STEP_RULE_COUNT] = {0x09, 0x19, 0x11, 0x0B, 0x18, 0x01,
                                                                0x30, 0x03, 0x25, 0x00, 0x21, 0x00};
/* D_800B6C74 */
u8 g_BattleDragonAltStepRules[BATTLE_DRAGON_STEP_RULE_COUNT] = {
    0x21, 0x16, 0x14, 0x1F, 0x03, 0x16, 0x21, 0x03, 0x03, 0x21, 0x00, 0x16, 0x14, 0x1F,
    0x0D, 0x17, 0x17, 0x11, 0x11, 0x00, 0x00, 0x30, 0x30, 0x12, 0x12, 0x00, 0x00, 0x00};
/* D_800B6C90 */
BattleLocalOffsets g_BattleDragonBreathOffsets[BATTLE_DRAGON_BREATH_GROUP_COUNT] = {
    {0x0018, 0xFFFF, 0xFFE8, 0xFFFF, 0xFFEF, 0xFFF9, 0x0011, 0xFFF9},
    {0x0033, 0xFFF5, 0xFFCD, 0xFFF5, 0xFFCC, 0xFFEC, 0x0034, 0xFFEC},
    {0xFFFA, 0xFFD0, 0x0006, 0xFFD0, 0x0000, 0xFFD1, 0x0000, 0xFFD1},
    {0x001C, 0xFFFE, 0xFFE4, 0xFFFE, 0xFFCB, 0xFFDD, 0x0035, 0xFFDD},
    {0x001B, 0xFFF8, 0xFFE5, 0xFFF8, 0xFFE2, 0xFFE9, 0x001E, 0xFFE9},
    {0x0021, 0x000B, 0xFFDF, 0x000B, 0xFFE4, 0xFFF2, 0x001C, 0xFFF2},
    {0x000A, 0x0000, 0xFFF6, 0x0000, 0xFFEE, 0xFFF6, 0x0012, 0xFFF6}
};
/* D_800B6D00 */
u8 g_BattleDragonBreathGroups[BATTLE_DRAGON_BREATH_FORM_COUNT] = {
    0x00, 0x01, 0x02, 0x03, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x03,
    0x04, 0x00, 0x00, 0x06, 0x06, 0x00, 0x00, 0x05, 0x05, 0x00, 0x00, 0x38, 0x34, 0x66};
/* D_800B6D1C */
volatile u32  g_BattleAPLabel[BATTLE_AP_LABEL_WORD_COUNT]                    = {0x5041};
/* D_800B6D20 */
volatile u16  g_BattleChoiceBoxMarker[BATTLE_CHOICE_MARKER_HALFWORD_COUNT]   = {0x0000, 0x0031, 0xFF00, 0x0000};
/* D_800B6D28 */
volatile u16  g_BattleChoiceFixedMarker[BATTLE_CHOICE_MARKER_HALFWORD_COUNT] = {0x0000, 0x0030, 0xFF00, 0x0000};
/* D_800B6D30 */
u8            g_BattleChoiceLabels[BATTLE_CHOICE_LABEL_COUNT][BATTLE_CHOICE_LABEL_SIZE] = {"Data", "Pick", "Best"};
/* D_800B6D44 */
SpriteRunPart s_BattleFrameLeftRun[BATTLE_FRAME_RUN_PART_COUNT]                         = {
    {0, 0, 11            },
    {1, 0, 20            },
    {2, 0, 12            },
    {0, 0, SPRITE_RUN_END}
};
/* D_800B6D50 */
SpriteRunPart s_BattleFrameRightRun[BATTLE_FRAME_RUN_PART_COUNT] = {
    {13, 0, 9             },
    {15, 0, 10            },
    {16, 0, 21            },
    {0,  0, SPRITE_RUN_END}
};
/* D_800B6D5C */
u8        s_BattleFrameTitles[BATTLE_FRAME_TITLE_COUNT][BATTLE_FRAME_TITLE_SIZE] = {"DATA", "BEST"};
/* Ability-panel icon indices, one per ability type: Battle_DrawAbilityIcon derives the
 * CLUT and the 6-column sprite cell from the value. */
/* D_800B6D68 */
u8        s_BattleAbilityIcon[BATTLE_ABILITY_ICON_COUNT] = {0x02, 0x05, 0x07, 0x08, 0x03, 0x0A, 0x00, 0x0B, 0x0C,
                                                            0x02, 0x0D, 0x06, 0x01, 0x09, 0x04, 0x0D, 0x0D, 0x0D,
                                                            0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D};
static u8 s_gap_800B6D81_0                               = 0x00;
static u8 s_gap_800B6D81_1                               = 0x00;
static u8 s_gap_800B6D81_2                               = 0x80;

/* Ability-panel glyph runs: x, y, glyph triples read by UI_SpriteDrawRun and
 * ending in a 0xFF glyph. Battle_DrawAbilityListPanel picks the flag variants by
 * task->v.abilities.tabs. */
/* D_800B6D84 */
SpriteRunPart s_BattleAbilityLine1Run[BATTLE_ABILITY_LINE_RUN_PART_COUNT] = {
    {0, 0, 11            },
    {1, 0, 20            },
    {2, 0, 12            },
    {0, 0, SPRITE_RUN_END},
};
/* D_800B6D90 */
SpriteRunPart s_BattleAbilityLine2Run[BATTLE_ABILITY_LINE_RUN_PART_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 21            },
    {0,  0, SPRITE_RUN_END},
};
/* D_800B6D9C */
SpriteRunPart s_BattleAbilityLine1FlagRun[BATTLE_ABILITY_LINE_RUN_PART_COUNT] = {
    {0, 0, 11            },
    {1, 0, 45            },
    {2, 0, 12            },
    {0, 0, SPRITE_RUN_END},
};
/* D_800B6DA8 */
SpriteRunPart s_BattleAbilityLine2FlagRun[BATTLE_ABILITY_LINE_RUN_PART_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 46            },
    {0,  0, SPRITE_RUN_END},
};
static SpriteRunPart s_BattleAbilityLine3Run[BATTLE_ABILITY_LINE_RUN_PART_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 31            },
    {0,  0, SPRITE_RUN_END},
};
static SpriteRunPart s_BattleAbilityLine3FlagRun[BATTLE_ABILITY_LINE_RUN_PART_COUNT] = {
    {15, 0, 9             },
    {17, 0, 10            },
    {18, 0, 47            },
    {0,  0, SPRITE_RUN_END},
};
/* Panel-slot glyph runs for the selected (1) and unselected (0) slot labels. */
/* D_800B6DCC */
SpriteRunPart s_BattlePanelSelectedMarker[BATTLE_PANEL_MARKER_PART_COUNT] = {
    {0, 0, 49            },
    {0, 0, SPRITE_RUN_END},
};
/* D_800B6DD4 */
SpriteRunPart s_BattlePanelUnselectedMarker[BATTLE_PANEL_MARKER_PART_COUNT] ALIGNED(4) = {
    {0, 0, 48            },
    {0, 0, SPRITE_RUN_END},
};
/* Panel value glyph run passed to UI_SpriteDrawRun by Battle_DrawEquipCompareWindow. */
/* D_800B6DDC */
SpriteRunPart s_BattlePanelValueRun[BATTLE_PANEL_VALUE_RUN_PART_COUNT] ALIGNED(4) = {
    {0,  0, 11            },
    {1,  0, 12            },
    {4,  0, 1             },
    {5,  0, 1             },
    {6,  0, 1             },
    {7,  0, 1             },
    {8,  0, 1             },
    {9,  0, 1             },
    {10, 0, 1             },
    {11, 0, 1             },
    {12, 0, 9             },
    {14, 0, 10            },
    {15, 0, 3             },
    {0,  0, SPRITE_RUN_END},
};
/* D_800B6E08 */
Callback g_BattlePanelModeHandlers[BATTLE_PANEL_MODE_COUNT] ALIGNED(4) = {UI_CursorDrawPanel,
                                                                          Battle_DrawInventoryPanel,
                                                                          Battle_UpdateAbilityListPanel,
                                                                          Battle_UpdateEquipComparePanel,
                                                                          Battle_UpdateEquipChoicePanel,
                                                                          Battle_RunUseEquipPanel};
/* D_800B6E20 */
PORT(const)
Callback g_BattleInventoryPanelStepHandlers[BATTLE_INVENTORY_PANEL_STEP_COUNT] = {
    Battle_MenuPanelIdle, Battle_PanelSlideLeft, Battle_InventoryPanelSlideRight, Battle_InventoryPanelSlideSettle,
    Battle_PanelSlideOutOption};
/* D_800B6E34 */
PORT(const)
Callback g_BattleAbilityListPanelStepHandlers[BATTLE_ABILITY_LIST_PANEL_STEP_COUNT] = {
    Battle_MenuPanelIdle, Battle_AbilityListPanelSlideOut, Battle_AbilityListPanelSlideIn};
/* D_800B6E40 */
PORT(const)
Callback g_BattleEquipComparePanelStepHandlers[BATTLE_EQUIP_COMPARE_PANEL_STEP_COUNT] = {
    Battle_MenuPanelIdle, Battle_PanelSlideOutMenu, Battle_EquipComparePanelSlideToX, Battle_EquipComparePanelSlideIn};
/* D_800B6E50 */
PORT(const)
Callback g_BattleEquipChoicePanelStepHandlers[BATTLE_EQUIP_CHOICE_PANEL_STEP_COUNT] = {
    Battle_MenuPanelIdle, Battle_EquipChoicePanelSlideIn, Battle_EquipChoicePanelSlideOut, UI_PanelSlideLeft};
static u8 s_BattleInvTitleItem[BATTLE_MENU_TITLE_SIZE]   = "ITEM";
static u8 s_BattleInvTitleWeapon[BATTLE_MENU_TITLE_SIZE] = "WEAPON";
static u8 s_BattleInvTitleArmor[BATTLE_MENU_TITLE_SIZE]  = "ARMOR";
static u8 s_BattleInvTitleOption[BATTLE_MENU_TITLE_SIZE] = "OPTION";
static u8 s_BattleInvTitleVital[BATTLE_MENU_TITLE_SIZE]  = "VITAL";
/* D_800B6E88 */
u8*       g_MenuInventoryTitles[ITEM_CATEGORY_COUNT]     = {
    s_BattleInvTitleItem, s_BattleInvTitleWeapon, s_BattleInvTitleArmor, s_BattleInvTitleOption, s_BattleInvTitleVital,
};
static char s_BattleAbilTitleHeal[BATTLE_MENU_TITLE_SIZE]     = "HEAL";
static char s_BattleAbilTitleAssist[BATTLE_MENU_TITLE_SIZE]   = "ASSIST";
static char s_BattleAbilTitleAttack[BATTLE_MENU_TITLE_SIZE]   = "ATTACK";
static char s_BattleAbilTitleSkill[BATTLE_MENU_TITLE_SIZE]    = "SKILL";
static char s_BattleAbilTitleDragon[BATTLE_MENU_TITLE_SIZE]   = "DRAGON";
/* D_800B6EC4 */
char*       g_BattleAbilityTitles[BATTLE_ABILITY_TITLE_COUNT] = {
    s_BattleAbilTitleHeal,
    s_BattleAbilTitleAssist,
    s_BattleAbilTitleAttack,
    s_BattleAbilTitleSkill,
};
/* D_800B6ED4 */
char* g_BattleDragonTitle = s_BattleAbilTitleDragon;

BattlePanelEquipTables s_BattlePanelEquipTables = {
    {
     0x50, 0x77, 0x72, 0x00, 0x00, 0x00, 0x44, 0x65, 0x66, 0x00, 0x00, 0x00,
     0x49, 0x6E, 0x74, 0x00, 0x00, 0x00, 0x41, 0x67, 0x6C, 0x00, 0x00, 0x00,
     },
    {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00},
    {0x01, 0x02, 0x02, 0x02, 0x03, 0x03},
    {0x00, 0x00},
};
static u8 s_BattleEquipTitleItem[BATTLE_MENU_TITLE_SIZE]   = "ITEM";
static u8 s_BattleEquipTitleWeapon[BATTLE_MENU_TITLE_SIZE] = "WEAPON";
static u8 s_BattleEquipTitleArmor[BATTLE_MENU_TITLE_SIZE]  = "ARMOR";
static u8 s_BattleEquipTitleOption[BATTLE_MENU_TITLE_SIZE] = "OPTION";
static u8 s_BattleEquipTitleVital[BATTLE_MENU_TITLE_SIZE]  = "VITAL";
/* D_800B6F28 */
u8*       g_MenuEquipTitles[ITEM_CATEGORY_COUNT]           = {
    s_BattleEquipTitleItem,   s_BattleEquipTitleWeapon, s_BattleEquipTitleArmor,
    s_BattleEquipTitleOption, s_BattleEquipTitleVital,
};
/* D_800B6F3C */
char      s_BattlePanelUseLabel[BATTLE_PANEL_USE_LABEL_SIZE]      = "Use";
/* D_800B6F40 */
char      s_BattlePanelEquipLabel[BATTLE_PANEL_EQUIP_LABEL_SIZE]  = "Eqip";
static u8 s_gap_800B6F45_0                                        = 0x8C;
static u8 s_gap_800B6F45_1                                        = 0x1B;
static u8 s_gap_800B6F45_2                                        = 0x1D;
static u8 s_gap_800B6F48[BATTLE_EQUIP_LABEL_GAP_BYTES] ALIGNED(4) = {0};

/* D_800B6F50 */
u8                               s_BattleEquipment[EQUIP_SLOT_COUNT]                                      = {0x00};
/* D_800B6F58 */
u8 g_BattleDragonId              ALIGNED(4)                                                               = 0x00;
/* D_800B6F5C */
u8 g_BattleSelectedDragonPalette ALIGNED(4)                                                               = 0x00;
/* D_800B6F60 */
s8                               g_BattleGeneAffinity[GENE_AFFINITY_COUNT] ALIGNED(4)                     = {0x00};
/* D_800B6F70 */
u8                               g_MenuEquipChoiceIds[INV_SLOTS_PER_CATEGORY] ALIGNED(4)                  = {0x00};
/* D_800B6FF0 */
u8                               g_MenuEquipChoiceCounts[INV_SLOTS_PER_CATEGORY]                          = {0x00};
/* D_800B7070 */
u8                               g_BattleGeneGrid[BATTLE_GENE_GRID_ROW_COUNT][BATTLE_GENE_GRID_COL_COUNT] = {{0x00}};
/* D_800B7088 */
BattleGeneSlotState              g_BattleGeneSlotStates[GENE_ID_COUNT]                                    = {{0x00}};
/* D_800B70AC */
u8                               g_BattleGeneListScrollItems[BATTLE_GENE_LIST_SCROLL_COUNT]               = {0x00};
/* D_800B70B8 */
u8                               g_BattleCommandGridScrollItems[BATTLE_COMMAND_GRID_SCROLL_COUNT]         = {0x00};
