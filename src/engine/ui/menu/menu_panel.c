/* The menu panel. */
#include "engine/slus/slus.h"

/* Copies the nine menu-panel handlers to the stack, then dispatches active panel tasks whose mode is at or above the current menu mode. */
/* func_80158C80 */
MATCH void UI_PanelUpdateTasks(void) {
    CallbackHandlers9 handlers;
    Callback*         funcs;
    u8*               task_base;
    u8*               task;
    s32               mode;
    s32               i;
    s32               offset;

    handlers = g_UIPanels;
    mode     = g_UIPanelMode;
    if (mode < 3) {
        funcs     = handlers.handlers;
        task_base = (u8*)g_UIPanelTasks;
        i         = 0;
        do {
            task   = task_base;
            offset = 0;
            do {
                if ((((u8*)g_UIPanelTasks)[offset] != 0) && (*((u8*)&g_UIPanelTasks[0].layer + offset) == mode)) {
                    g_UIPanelCurrent = (MenuPanelTask*)task;
                    funcs[task[1]]();
                }
                task += sizeof(MenuPanelTask);
                i++;
                offset += sizeof(MenuPanelTask);
            } while (i < MENU_PANEL_COUNT);
            mode++;
            i = 0;
        } while (mode < 3);
    }
}

/* Arms the panel task selected by the panel index and reports 0xFF when it is already armed, otherwise the panel index. */
/* func_80158DB8 */
MATCH u8 UI_PanelOpenTask(u8 panel_index, u8 panel) {
    u32 index;

    index = panel_index & BYTE_MASK;
    if (g_UIPanelTasks[index].active == 0) {
        g_UIPanelTasks[index].active = 1;
        g_UIPanelTasks[index].panel  = panel;
        g_UIPanelTasks[index].mode   = 0;
        g_UIPanelTasks[index].state  = 0;
        return panel_index;
    }
    return 0xFF;
}

/* Clears the two leading bytes and the state byte of the menu panel task. */
/* func_80158E20 */
MATCH void UI_PanelClear(void) {
    g_UIPanelCurrent->active = 0;
    g_UIPanelCurrent->mode   = 0;
    g_UIPanelCurrent->state  = 0;
}

/* Clears the 22 front-end slots field by field and the trailing flag byte g_UIPanelMode. */
/* func_80158E50 */
MATCH void UI_PanelResetTasks(void) {
    s32 i;

    for (i = 0; i < MENU_PANEL_COUNT; i++) {
        g_UIPanelTasks[i].active          = 0;
        g_UIPanelTasks[i].panel           = 0;
        g_UIPanelTasks[i].mode            = 0;
        g_UIPanelTasks[i].state           = 0;
        g_UIPanelTasks[i].layer           = 0;
        g_UIPanelTasks[i].pos.vx          = 0;
        g_UIPanelTasks[i].pos.vy          = 0;
        g_UIPanelTasks[i].v.vars[0]       = 0;
        g_UIPanelTasks[i].v.vars[1]       = 0;
        g_UIPanelTasks[i].v.vars[2]       = 0;
        g_UIPanelTasks[i].v.vars[3]       = 0;
        g_UIPanelTasks[i].v.vars[4]       = 0;
        g_UIPanelTasks[i].flags           = 0;
        g_UIPanelTasks[i].ap_extra_bar    = 0;
        g_UIPanelTasks[i].u.addr.cells[0] = 0;
        g_UIPanelTasks[i].u.addr.cells[1] = 0;
        g_UIPanelTasks[i].u.addr.cells[2] = 0;
        g_UIPanelTasks[i].u.addr.cells[3] = 0;
        g_UIPanelTasks[i].u.addr.cells[4] = 0;
        g_UIPanelTasks[i].u.addr.cells[5] = 0;
        g_UIPanelTasks[i].u.addr.cells[6] = 0;
        g_UIPanelTasks[i].u.addr.cells[7] = 0;
    }
    g_UIPanelMode = 0;
}

/* Dispatches through a stack copy of the three-entry g_UIMessagePanelModeHandlers table, using the menu panel task's byte at +2. */
/* func_80158F80 */
MATCH void UI_MessageUpdatePanel(void) {
    ModeHandlers3 table;

    table = g_UIMessagePanelModeHandlers;
    table.modes[g_UIPanelCurrent->mode]();
}

/* Dispatches through a stack copy of the five-entry table using the menu panel task's state byte at +3. */
/* func_80158FE0 */
MATCH void UI_MessageUpdateWindow(void) {
    StepHandlers5 table;

    table = g_UIMessageWindowStepHandlers;
    table.steps[g_UIPanelCurrent->state]();
}

/* Latches the pending flags into the panel flag byte, arms the two half-centres and 12.4 slide targets from the flag-keyed centre tables, clears both remaining distances, steps the panel state and derives each per-frame step as a fifth of its centre. */
/* func_80159050 */
MATCH void UI_MessageOpenPanel(void) {
    volatile u8* flags;
    /* FAKE: the merged panel pointer must survive the if/else in v1; the allocator otherwise moves the branch stores off v1 (measured: a0, three sites). */
    FAKE_REG(MenuPanelTask*, task, "v1");
    u8  flag_byte;
    s32 next_y;

    flags = &g_UIPanelPlacement;

    g_UIPanelCurrent->flags = 0;
    flag_byte               = *flags;
    if ((flag_byte & 0x80) != 0) {
        *flags = flag_byte & 0x7F;
        g_UIPanelCurrent->flags |= 1;
        flag_byte = *flags;
    }
    if ((flag_byte & 0x40) != 0) {
        *flags = flag_byte & 0xBF;
        g_UIPanelCurrent->flags |= 2;
        g_UIPanelCurrent->v.box.w = 0x78;
        g_UIPanelCurrent->v.box.h = 0x36;
        task                      = g_UIPanelCurrent;
        task->pos.vx              = (((u8*)&D_8017F91C)[*flags * 2] + 60) * 16;
        next_y                    = ((u8*)&D_8017F91D)[*flags * 2] + 0x1B;
    } else {
        g_UIPanelCurrent->v.box.w = 0xC8;
        g_UIPanelCurrent->v.box.h = 0x36;
        task                      = g_UIPanelCurrent;
        task->pos.vx              = (((u8*)&g_UIPanelOrigins)[*flags * 2] + 100) * 16;
        next_y                    = ((u8*)&D_8017F90D)[*flags * 2] + 0x1B;
    }
    task->pos.vy = next_y * 16;

    task           = g_UIPanelCurrent;
    task->u.grow.w = 0;
    task->u.grow.h = 0;
    task->state += 1;
    task->u.grow.width_delta  = ((task->v.box.w * 0x10) / 5);
    task->u.grow.height_delta = ((task->v.box.h * 0x10) / 5);
}

/* Advances the panel's two scroll axes toward the pending values. */
/* func_8015920C */
MATCH void UI_MessageGrowPanel(void) {
    MenuPanelTask* panel;
    u16            next_x;
    u16            next_y;
    u8             advanced;

    panel = g_UIPanelCurrent;

    panel->u.grow.w = panel->u.grow.w + panel->u.grow.width_delta;
    panel->pos.vx -= (s16)panel->u.grow.width_delta / 2;

    advanced = 0;
    if (panel->v.box.w < ((s16)panel->u.grow.w >> 4)) {
        switch (panel->mode) {
            case 0:
                if (panel->flags & 0x2) {
                    next_x = g_UIPanelOrigins[1][g_UIPanelPlacement].x * 0x10;
                } else {
                    next_x = g_UIPanelOrigins[0][g_UIPanelPlacement].x * 0x10;
                }
                panel->pos.vx = next_x;
                break;
            case 1:
                panel->pos.vx = panel->u.grow.target_x * 16;
                break;
            default:
                g_UIPanelCurrent->pos.vx = g_UIPresetPanelOrigins[g_UIPanelPlacement].x * 16;
                break;
        }
        advanced++;
        g_UIPanelCurrent->u.grow.w = (g_UIPanelCurrent->v.box.w * 0x10);
    }

    panel = g_UIPanelCurrent;

    panel->u.grow.h = panel->u.grow.h + panel->u.grow.height_delta;
    panel->pos.vy -= (s16)panel->u.grow.height_delta / 2;

    if (panel->v.box.h < ((s16)panel->u.grow.h >> 4)) {
        switch (panel->mode) {
            case 0:
                if (panel->flags & 0x2) {
                    next_y = g_UIPanelOrigins[1][g_UIPanelPlacement].y * 0x10;
                } else {
                    next_y = g_UIPanelOrigins[0][g_UIPanelPlacement].y * 0x10;
                }
                panel->pos.vy = next_y;
                break;
            case 1:
                panel->pos.vy = panel->u.grow.target_y * 16;
                break;
            default:
                g_UIPanelCurrent->pos.vy = g_UIPresetPanelOrigins[g_UIPanelPlacement].y * 16;
                break;
        }
        advanced++;
        g_UIPanelCurrent->u.grow.h = (g_UIPanelCurrent->v.box.h * 0x10);
    }

    if ((g_UIPanelCurrent->flags & 0x1) == 0) {
        u32 width  = (g_UIPanelCurrent->u.grow.w >> 4) & BYTE_MASK;
        u32 height = (g_UIPanelCurrent->u.grow.h >> 4) & BYTE_MASK;

        UI_WindowDrawBoxOutline(g_UIPanelCurrent->pos.vx >> 4, g_UIPanelCurrent->pos.vy >> 4, width, height);
    }

    if ((advanced & BYTE_MASK) == 2) {
        g_UIPanelCurrent->state += 1;
    }
}

/* func_80159510 */
MATCH void UI_MessageDrawPanel(void) {
    MenuPanelTask* task;
    task = g_UIPanelCurrent;
    if (!(task->flags & 0x1)) {
        UI_WindowDrawPanelBox(task->pos.vx >> 4, task->pos.vy >> 4, (u8)(task->u.grow.w >> 4),
                              (u8)(task->u.grow.h >> 4));
    }
    UI_MessageUpdateLayout();
}

/* Completing both axes steps the panel state, otherwise the box is redrawn through UI_WindowDrawBoxOutline. */
/* func_80159580 */
MATCH void UI_MessageShrinkPanel(void) {
    MenuPanelTask* task;
    s32            count;

    count          = 0;
    task           = (MenuPanelTask*)g_UIPanelCurrent;
    task->u.grow.w = (task->u.grow.w - task->u.grow.width_delta);
    task->pos.vx   = (task->pos.vx + (s16)task->u.grow.width_delta / 2);
    if ((task->u.grow.w << 16) < 0) {
        switch (task->mode) {
            case 0:
                if (task->flags & 0x2) {
                    task->pos.vx = ((g_UIPanelOrigins[1][g_UIPanelPlacement].x + (task->v.box.w >> 1)) << 4);
                } else {
                    task->pos.vx = ((g_UIPanelOrigins[0][g_UIPanelPlacement].x + (task->v.box.w >> 1)) << 4);
                }
                break;
            case 1:
                task->pos.vx =
                    ((g_UIMessagePanelOrigins[g_UIMessageWindow.panel_index * 4] + (task->v.box.w >> 1)) << 4);
                break;
            default:
                g_UIPanelCurrent->pos.vx =
                    ((g_UIPresetPanelOrigins[g_UIPanelPlacement].x + (g_UIPanelCurrent->v.box.w >> 1)) << 4);
                break;
        }
        count++;
        g_UIPanelCurrent->u.grow.w = 0;
    }
    task           = (MenuPanelTask*)g_UIPanelCurrent;
    task->u.grow.h = (task->u.grow.h - task->u.grow.height_delta);
    task->pos.vy   = (task->pos.vy + (s16)task->u.grow.height_delta / 2);
    if ((task->u.grow.h << 16) < 0) {
        switch (task->mode) {
            case 0:
                if (task->flags & 0x2) {
                    task->pos.vy = ((g_UIPanelOrigins[1][g_UIPanelPlacement].y + (task->v.box.h >> 1)) << 4);
                } else {
                    task->pos.vy = ((g_UIPanelOrigins[0][g_UIPanelPlacement].y + (task->v.box.h >> 1)) << 4);
                }
                break;
            case 1:
                task->pos.vy =
                    ((g_UIMessagePanelOrigins[1 + g_UIMessageWindow.panel_index * 4] + (task->v.box.h >> 1)) << 4);
                break;
            default:
                g_UIPanelCurrent->pos.vy =
                    ((g_UIPresetPanelOrigins[g_UIPanelPlacement].y + (g_UIPanelCurrent->v.box.h >> 1)) << 4);
                break;
        }
        count++;
        g_UIPanelCurrent->u.grow.h = 0;
    }
    if ((count & BYTE_MASK) == 2) {
        g_UIPanelCurrent->state++;
        return;
    }
    if (!(g_UIPanelCurrent->flags & 0x1)) {
        UI_WindowDrawBoxOutline(g_UIPanelCurrent->pos.vx >> 4, g_UIPanelCurrent->pos.vy >> 4,
                                (g_UIPanelCurrent->u.grow.w >> 4), (g_UIPanelCurrent->u.grow.h >> 4));
    }
    if (g_UIPanelCurrent->mode == 0) {
        UI_MessageUpdateLayout();
    }
}

/* When the front-end frame helper (UI_MessageUpdateLayout) reports zero, clears g_UIPanelMode and resets the menu panel task. */
/* func_801598B8 */
MATCH void UI_PanelClose(void) {
    if ((UI_MessageUpdateLayout() & BYTE_MASK) == 0) {
        g_UIPanelMode = 0;
        UI_PanelClear();
    }
}

/* Dispatches through a stack copy of the five-entry table using the menu panel task's state byte at +3. */
/* func_801598F4 */
MATCH void UI_MessageUpdateChoicePanel(void) {
    StepHandlers5 table;

    table = g_UIMessageChoiceStepHandlers;
    table.steps[g_UIPanelCurrent->state]();
}

/* Calls UI_MessageLayoutChoicePanel, then increments the panel task's state byte. */
/* func_80159964 */
MATCH void UI_MessageOpenChoicePanel(void) {
    UI_MessageLayoutChoicePanel();
    g_UIPanelCurrent->state += 1;
}

/* Draws the panel box at the record's 12.4 position words and size words (>> 4), then the D_801490C6 + 1 glyph writes of UI_MessageDrawTextRows and the g_UIMessageChoice glyph of UI_MessageDrawChoiceCursor. */
/* func_8015999C */
MATCH void UI_MessageDrawChoicePanel(void) {
    Slus_DrawPanelBox();
    UI_MessageDrawTextRows();
    UI_MessageDrawChoiceCursor();
}

/* func_80159A00 */
MATCH void UI_MessageReleasePanel(void) {
    UI_PanelClear();
}

/* Dispatches through a stack copy of the five-entry table using the menu panel task's state byte at +3. */
/* func_80159A20 */
MATCH void UI_MessageUpdatePresetPanel(void) {
    StepHandlers5 table;

    table = g_UIMessagePresetStepHandlers;
    table.steps[g_UIPanelCurrent->state]();
}

/* Sets the menu panel's position from the g_UIPresetPanelOrigins/g_UIPresetPanelOriginsY lookup keyed by the g_UIPanelPlacement byte, packs the panel's window fields and advances its state byte. */
/* func_80159A90 */
MATCH void UI_MessageOpenPresetPanel(void) {
    /* FAKE: pins panel to v1. */
    FAKE_REG(MenuPanelTask*, panel, "v1");
    u8* mode;
    u16 x;
    u16 y;

    mode  = &g_UIPanelPlacement;
    panel = g_UIPanelCurrent;

    x             = *(u16*)((u8*)&g_UIPresetPanelOrigins + (*mode * 4));
    panel->pos.vx = ((x + 35) << 4);

    y                          = *(u16*)((u8*)&g_UIPresetPanelOriginsY + (FAKE_VOLATILE(u8, *mode) * 4));
    panel->u.grow.width_delta  = 0xE3;
    panel->u.grow.height_delta = 0x66;
    panel->u.grow.w            = 0;
    panel->u.grow.h            = 0;
    panel->v.box.w             = 0x47;
    panel->pos.vy              = ((y + 16) << 4);

    panel          = g_UIPanelCurrent;
    panel->v.box.h = 0x20;

    panel = g_UIPanelCurrent;
    panel->state++;
}

/* Draws the panel box at the record's 12.4 position words and size words (>> 4), then the D_801490C5 glyph writes of UI_MessageDrawPresetRows and the g_UIMessageChoice scaled glyph of UI_MessageDrawPresetCursor. */
/* func_80159B38 */
MATCH void UI_MessageDrawPresetPanel(void) {
    Slus_DrawPanelBox();
    UI_MessageDrawPresetRows();
    UI_MessageDrawPresetCursor();
}
