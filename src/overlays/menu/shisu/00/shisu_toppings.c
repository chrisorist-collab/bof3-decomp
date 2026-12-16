/* The shisu base and topping steps and the panel tasks of the shisu menu. */
#include "shisu_00.h"

static void Shisu_Task3PanelDraw(MenuPanelTask* task);

/* Slide the master panel up to y -20 and stop it there. */
static inline void Menu_SlidePanelUp(void) {
    MenuPanelTask* task;
    u16            y;

    task         = g_UIPanelCurrent;
    y            = task->pos.vy - MENU_PANEL_STEP_Y;
    task->pos.vy = y;
    if ((s16)y < MENU_PANEL_HIDDEN_Y) {
        task->pos.vy = MENU_PANEL_HIDDEN_Y;
        task->state  = 0;
    }
}

/* func_801D2ADC */
MATCH static void Shisu_UpdateToppingScale(void) {
    u8  saved[PARTY_MEMBER_RGB_COUNT];
    s8  shade;
    u8* green;
    u8* blue;

    g_ShisuToppingActor.scale.x = g_ShisuScales[g_ShisuIngredients.topping_size];
    saved[0]                    = g_ShisuToppingActor.tint.rgb.r;
    saved[1]                    = g_ShisuToppingActor.tint.rgb.g;
    saved[2]                    = g_ShisuToppingActor.tint.rgb.b;
    if (g_ShisuToppingActor.tint.rgb.r > g_ShisuIngredients.used[3] * 3) {
        g_ShisuToppingActor.tint.rgb.r -= g_ShisuIngredients.used[3] * 3;
    } else {
        g_ShisuToppingActor.tint.rgb.r = 0;
    }
    green = &g_ShisuToppingActor.tint.rgb.g;
    if (0xFF - *green > g_ShisuIngredients.used[3] * 3) {
        shade  = *green + g_ShisuIngredients.used[3] * 3;
        *green = shade;
    } else {
        shade  = -1;
        *green = shade;
    }
    blue = &g_ShisuToppingActor.tint.rgb.b;
    if (*blue > g_ShisuIngredients.used[3] * 3) {
        *blue -= g_ShisuIngredients.used[3] * 3;
    } else {
        *blue = 0;
    }
    Shisu_DrawDishModel(&g_ShisuToppingActor);
    g_ShisuToppingActor.tint.rgb.r = saved[0];
    g_ShisuToppingActor.tint.rgb.g = saved[1];
    g_ShisuToppingActor.tint.rgb.b = saved[2];
}

/* func_801D2C0C */
MATCH void Shisu_UpdateBase(void) {
    SYS_DISPATCH_BYTE(g_ShisuBaseModeHandlers, g_ShisuBaseActor.header.mode);
}

/* func_801D2C48 */
MATCH void Menu_DoNothing(void) {
}

/* func_801D2C50 */
MATCH void Shisu_TurnBaseRight(void) {
    s32* angle;

    angle = &g_ShisuBaseActor.angle.z;
    *angle += 0x20;
    Shisu_UpdateBaseScale();
}

/* func_801D2C84 */
MATCH void Shisu_TurnBaseStep(void) {
    s32* angle = &g_ShisuBaseActor.angle.z;

    if ((*angle & ANGLE_MASK) != 0) {
        *angle                   = (*angle + 0x40) & 0xFC0;
        g_ShisuBaseActor.vars[3] = 0;
    } else {
        g_ShisuBaseActor.vars[3] = 1;
    }
    Shisu_UpdateBaseScale();
}

/* func_801D2CE4 */
MATCH void Shisu_DropBase(void) {
    s32* p;
    s32  h;

    p = &g_ShisuBaseActor.pos.z.fixed;
    *p += 0x200000;
    h = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
    if ((h << 16) < *p) {
        *p                       = TO_COORD(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY));
        g_ShisuBaseActor.vars[3] = 1;
    } else {
        g_ShisuBaseActor.vars[3] = 0;
    }
    Shisu_UpdateBaseScale();
}

/* func_801D2D88 */
MATCH void Shisu_BaseHold(void) {
    Shisu_UpdateBaseScale();
}

/* func_801D2DA8 */
MATCH void Shisu_UpdateTopping(void) {
    SYS_DISPATCH_BYTE(g_ShisuToppingModeHandlers, g_ShisuToppingActor.header.mode);
}

/* func_801D2DE4 */
MATCH void Shisu_ToppingIdle(void) {
}

/* func_801D2DEC */
MATCH void Shisu_TurnToppingLeft(void) {
    s32* angle;

    angle = &g_ShisuToppingActor.angle.z;
    *angle -= 0x20;
    Shisu_UpdateToppingScale();
}

/* func_801D2E20 */
MATCH void Shisu_TurnToppingStep(void) {
    s32* angle = &g_ShisuToppingActor.angle.z;

    if ((*angle & ANGLE_MASK) != 0) {
        *angle                      = (*angle - 0x40) & 0xFC0;
        g_ShisuToppingActor.vars[3] = 0;
    } else {
        g_ShisuToppingActor.vars[3] = 1;
    }
    Shisu_UpdateToppingScale();
}

/* func_801D2E80 */
MATCH void Shisu_ToppingFall(void) {
    s32* follow;
    s32  target;
    s32  delta;

    target = TO_COORD(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY)) + g_ShisuBaseActor.scale.x * 0xA00;
    delta  = TO_COORD(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY)) + SHISU_HEIGHT_BIAS - target;
    follow = &g_ShisuToppingActor.pos.z.fixed;
    *follow -= delta / 16;
    if (*follow < target) {
        *follow                     = target;
        g_ShisuToppingActor.vars[3] = 1;
    } else {
        g_ShisuToppingActor.vars[3] = 0;
    }
    Shisu_UpdateToppingScale();
}

/* func_801D2F48 */
MATCH void Shisu_ToppingHold(void) {
    Shisu_UpdateToppingScale();
}

/* func_801D2F68 */
MATCH void Shisu_TurnToppingRight(void) {
    s32* angle;

    angle = &g_ShisuToppingActor.angle.z;
    *angle += 0x20;
    Shisu_UpdateToppingScale();
}

/* func_801D2F9C */
MATCH void Menu_UpdateShisuTask(void) {
    SYS_DISPATCH_TASK(g_ShisuTaskStepHandlers, step, g_UIPanelCurrent);
}

/* func_801D2FE0 */
MATCH void Shisu_TaskPanelIdle(void) {
}

/* func_801D2FE8 */
MATCH void UI_CursorDrawPanel(void) {
    UI_CursorDraw(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, 0);
}

/* func_801D3018 */
MATCH void Menu_UpdateShisuTask1(void) {
    s16 id;

    g_ShisuTask1StepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawHeaderBar((u16)g_UIPanelCurrent->pos.vx, (u16)g_UIPanelCurrent->pos.vy, MENU_HEADER_WIDTH,
                       MENU_HEADER_HEIGHT, g_SaveData.window_style);
    id = g_UIPanelCurrent->u.message.id;
    if (id != 0) {
        UI_TextDraw((s16)(g_UIPanelCurrent->pos.vx + 7), (s16)(g_UIPanelCurrent->pos.vy + 3), UI_TEXT_NORMAL,
                    TEXT_LENGTH_MAX, MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, id));
    }
}

/* func_801D30E4 */
MATCH void Shisu_Task1PanelSlideOut(void) {
    Menu_SlidePanelUp();
}

/* func_801D3124 */
MATCH void Shisu_Task1PanelSlideIn(void) {
    u16 next_pos;

    next_pos                 = g_UIPanelCurrent->pos.vy + 0x10;
    g_UIPanelCurrent->pos.vy = next_pos;
    if ((s16)next_pos >= 0x11) {
        g_UIPanelCurrent->pos.vy = 16U;
        g_UIPanelCurrent->state  = 0;
    }
}

/* func_801D3164 */
MATCH void Shisu_UpdateCommandPanel(void) {
    g_ShisuTask2StepHandlers[g_UIPanelCurrent->state]();
    Menu_DrawCommandRow(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.commands.row,
                        g_UIPanelCurrent->v.commands.selected, 0);
}

/* func_801D31CC */
MATCH void Shisu_Task2PanelSlideOut(void) {
    Menu_SlidePanelUp();
}

/* func_801D320C */
MATCH void Menu_AdvancePanelY(void) {
    u16 next_pos;

    next_pos                 = g_UIPanelCurrent->pos.vy + 0x10;
    g_UIPanelCurrent->pos.vy = next_pos;
    if ((s16)next_pos >= 0x27) {
        g_UIPanelCurrent->pos.vy = 38U;
        g_UIPanelCurrent->state  = 0;
    }
}

/* func_801D324C */
MATCH void Menu_UpdateShisuTask3(void) {
    g_ShisuTask3StepHandlers[g_UIPanelCurrent->state]();
    Shisu_Task3PanelDraw(g_UIPanelCurrent);
}

/* func_801D32A0 */
MATCH void Shisu_Task3PanelSlideOut(void) {
    u16 x;

    x                        = g_UIPanelCurrent->pos.vx - 0x20;
    g_UIPanelCurrent->pos.vx = x;
    if ((s16)x < -200) {
        g_UIPanelCurrent->pos.vx = -0xC8;
        g_UIPanelCurrent->state  = 0;
    }
}

/* func_801D32E0 */
MATCH void Shisu_Task3PanelSetPosX(void) {
    u16 next_pos;

    next_pos                 = g_UIPanelCurrent->pos.vx + 0x20;
    g_UIPanelCurrent->pos.vx = next_pos;
    if ((s16)next_pos >= 0x12) {
        g_UIPanelCurrent->pos.vx = 17U;
        g_UIPanelCurrent->state  = 0;
    }
}

/* func_801D3320 */
MATCH static void Shisu_Task3PanelDraw(MenuPanelTask* task) {
    u8 i;

    UI_WindowDraw((u16)(task->pos.vx + 3), (u16)(task->pos.vy + 3), 149, 160, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    i = 0;
    do {
        u8 shade;
        u8 flag;

        if (task->item_table[i] != 0) {
            shade = 0;
            flag  = 0;
        } else {
            shade = 7;
            flag  = 1;
        }
        if (i != task->v.vars[2]) {
            UI_ListDrawItemRow((s16)(task->pos.vx + 7), (s16)((u32)task->pos.vy + (i * 13 + 26)), shade, 0,
                               g_ShisuIngredientItemIds[i], task->item_table[i], flag);
        } else {
            if (task->item_table[i] != 0) {
                UI_ListDrawItemRow((s16)(task->pos.vx + 7), (s16)((u32)task->pos.vy + (i * 13 + 26)), 7, 0,
                                   g_ShisuIngredientItemIds[i], task->item_table[i], 1);
            }
            UI_ListDrawItemRow((s16)(task->pos.vx + 7), (s16)(task->pos.vy + i * 13 + 24), shade, 0,
                               g_ShisuIngredientItemIds[i], task->item_table[i], flag);
        }
        i++;
    } while (i < 4);
    UI_TextDraw((s16)((u16)task->pos.vx + 78 - strlen((char*)g_ShisuMenuTitle) * 4), (s16)(task->pos.vy + 7),
                UI_TEXT_NORMAL, MENU_LABEL_LENGTH, g_ShisuMenuTitle);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_ShisuLine1Run, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_ShisuLine2Run, UI_SPRITE_ALT_PAGE);
    i = 0;
    do {
        UI_SpriteDraw((s16)(task->pos.vx + (i + 5) * 8), task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
        i++;
    } while (i < 0xA);
    i = 0;
    do {
        UI_SpriteDraw(task->pos.vx, (s16)(task->pos.vy + (i + 3) * 8), UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
        i++;
    } while (i < 0x11);
    UI_SpriteDraw((s16)(task->pos.vx + 144), (s16)(task->pos.vy + 24), UI_SPRITE_FRAME_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    i = 0;
    do {
        UI_SpriteDraw((s16)(task->pos.vx + 144), (s16)(task->pos.vy + (i + 4) * 8), UI_SPRITE_FRAME_RIGHT_EDGE,
                      UI_SPRITE_ALT_PAGE);
        i++;
    } while (i < 0xF);
    UI_SpriteDraw(task->pos.vx, (s16)(task->pos.vy + 160), UI_SPRITE_FRAME_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw((s16)(task->pos.vx + 144), (s16)(task->pos.vy + 152), UI_SPRITE_FRAME_BOTTOM_RIGHT,
                  UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw((s16)(task->pos.vx + 8), task->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw((s16)(task->pos.vx + 144), task->pos.vy, UI_SPRITE_MARK_RIGHT, UI_SPRITE_ALT_PAGE);
    i = 0;
    do {
        UI_SpriteDraw((s16)(task->pos.vx + (i + 1) * 8), (s16)(task->pos.vy + 160), UI_SPRITE_FRAME_BOTTOM_EDGE,
                      UI_SPRITE_ALT_PAGE);
        i++;
    } while (i < 0x11);
}
