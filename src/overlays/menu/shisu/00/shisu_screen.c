#include "shisu_00.h"

static void Shisu_CountIngredients(void);
static s32  Shisu_GetToppingSize(void);
static void Shisu_InitModels(void);
static void Shisu_OpenPanels(void);
static void Shisu_ClosePanels(void);
static u8   Shisu_ScoreDish(void);

/* The shisu overlay entry: the shared menu step byte selects the handler. */
/* func_801D0D80 */
MATCH void Menu_UpdateShisuStep(void) {
    SYS_DISPATCH_BYTE(g_ShisuStepHandlers, g_MenuStep.step);
}

/* func_801D0DBC */
MATCH void Shisu_Begin(void) {
    Shisu_CountIngredients();
    g_ShisuIngredients.command      = 0;
    g_ShisuIngredients.cursor       = 0;
    g_ShisuIngredients.rounds       = 0;
    g_ShisuIngredients.used[0]      = 0;
    g_ShisuIngredients.used[1]      = 0;
    g_ShisuIngredients.used[2]      = 0;
    g_ShisuIngredients.used[3]      = 0;
    g_ShisuIngredients.topping_size = Shisu_GetToppingSize();
    Shisu_InitModels();
    {
        u8* step    = &g_MenuStep.step;
        u8  current = *step;

        g_MenuStep.sub_step = 0;
        g_MenuStep.state    = 0;
        *step               = current + 1;
    }
}

/* func_801D0E4C */
MATCH void Menu_UpdateShisuStep1(void) {
    SYS_DISPATCH_BYTE(g_ShisuStep1SubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D0E88 */
MATCH void Shisu_FadeInStart(void) {
    u8* counter;

    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    Shisu_OpenPanels();
    counter = &g_MenuStep.sub_step;
    *counter += 1;
}

/* func_801D0EC4 */
MATCH void Shisu_FadeInWait(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    if (WINDOW_EFFECT_IDLE()) {
        u8* step = &g_MenuStep.step;

        g_MenuStep.sub_step    = 0;
        g_ShisuHeaderMessageId = 0x2B;
        *step += 1;
    }
}

/* func_801D0F24 */
MATCH void Menu_UpdateShisuStep3(void) {
    SYS_DISPATCH_BYTE(g_ShisuStep3SubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D0F60 */
MATCH void Shisu_FadeOutStart(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    UI_ModeSet(UI_MODE_FAST_FADE_OUT);
    Shisu_ClosePanels();
    {
        u8* step = &g_MenuStep.sub_step;

        *step += 1;
    }
}

/* func_801D0FAC */
MATCH void Shisu_FadeOutWait(void) {
    if (WINDOW_EFFECT_IDLE()) {
        u8* step = &g_MenuStep.step;

        g_MenuStep.sub_step      = 0;
        g_UIPanelTasks[1].active = 0;
        *D_80148378              = 0;
        g_UIPanelTasks[3].active = 0;
        *step += 1;
        return;
    }
    Menu_DrawClutStrip(g_SaveData.window_clut);
}

/* func_801D1018 */
MATCH void Shisu_End(void) {
    if (g_ShisuIngredients.rounds != 0) {
        Item_Remove(ITEM_CATEGORY_ITEM, ITEM_MACKEREL, g_ShisuIngredients.used[0], 0);
        Item_Remove(ITEM_CATEGORY_ITEM, ITEM_SHALY_SEED, g_ShisuIngredients.used[1], 0);
        Item_Remove(ITEM_CATEGORY_ITEM, ITEM_VINEGAR, g_ShisuIngredients.used[2], 0);
        Item_Remove(ITEM_CATEGORY_ITEM, ITEM_HORSERADISH, g_ShisuIngredients.used[3], 0);
        g_ScenarioState.sub_step = 0x14;
        Shisu_ScoreDish();
        if (g_ShisuDishScore >= 0x33) {
            g_ScriptVars[3] = 2;
            if (g_ShisuDishScore < 0x5A) {
                g_ShisuDishRank = 0;
            } else if (g_ShisuDishScore < 0x78) {
                g_ShisuDishRank = 1;
            } else if (g_ShisuDishScore < 0x96) {
                g_ShisuDishRank = 2;
            } else if (g_ShisuDishScore < 0xAA) {
                g_ShisuDishRank = 3;
            } else if (g_ShisuDishScore < 0xB4) {
                g_ShisuDishRank = 4;
            } else {
                g_ShisuDishRank = 5;
            }
        } else {
            g_ScriptVars[3] = 1;
        }
    } else {
        g_ScenarioState.sub_step = 5;
    }
    UI_PanelResetTasks();
    {
        u16* sub = &g_GameEntrySubstate;

        *sub += 1;
    }
}

/* func_801D11A4 */
MATCH void Menu_UpdateShisuStep2(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_ShisuStep2SubStepHandlers[g_MenuStep.sub_step]();
}

/* Reads the command row input: left and right flip mix or leave, up and down open the ingredient list. */
/* func_801D11F4 */
MATCH void Shisu_RunCommandMenu(void) {
    u16* input;
    u8*  step;
    u8   current;
    u16  buttons;

    input   = &g_PadStates[0].pressed;
    buttons = INPUT_REPEATED(*input, INPUT_DIRECTIONAL);
    if (buttons & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_ShisuIngredients.command ^= 1;
        g_ShisuHeaderMessageId = g_ShisuIngredients.command + 0x2B;
    } else if (buttons & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_ShisuHeaderMessageId    = 0x2A;
        g_ShisuIngredients.cursor = 3;
        g_MenuStep.sub_step++;
    } else if (buttons & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_ShisuHeaderMessageId    = 0x2A;
        g_ShisuIngredients.cursor = 0;
        g_MenuStep.sub_step++;
    } else if (*input & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_ShisuIngredients.command != 0) {
            goto advance;
        }
        if (g_ShisuIngredients.rounds < 8) {
            if (g_ShisuIngredients.rounds == 0) {
                if (g_ShisuIngredients.used[0] != 0 && g_ShisuIngredients.used[1] != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_MenuStep.sub_step += 2;
                    g_MenuStep.state = g_MenuStep.state; /* FAKE: retail reloads and stores state. */
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    g_ShisuHeaderMessageId = 0x31;
                }
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_ShisuIngredients.rounds++;
            }
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    } else if (*input & g_InputMasks[MENU_INPUT_CANCEL]) {
    advance:
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        step                     = &g_MenuStep.step;
        current                  = *step;
        g_UIPanelTasks[0].active = 0;
        g_MenuStep.sub_step      = 0;
        *step                    = current + 1;
    }

    g_UIPanelTasks[0].active = 1;
    g_MenuHeaderPanelX       = g_MenuCommandPanelX + g_ShisuIngredients.command * 48;
    g_UIPanelTasks[0].pos.vy = g_MenuCommandPanelY + 4;
    if (g_ShisuIngredients.rounds != 0) {
        g_ShisuToppingActor.pos.z.fixed = g_ShisuBaseActor.pos.z.fixed + g_ShisuBaseActor.scale.x * 0xA00;
    }
    Shisu_UpdateBase();
    Shisu_UpdateTopping();
}

/* func_801D14C0 */
MATCH void Shisu_RunIngredientMenu(void) {
    volatile u16* input;
    s32           buttons;
    u8            cursor;

    input   = &g_PadStates[0].pressed;
    buttons = INPUT_REPEATED(*input, PADLup | PADLdown);
    if (*input != 0) {
        g_ShisuHeaderMessageId = 0x2A;
    }
    if (buttons & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_ShisuIngredients.cursor--;
        if ((s8)g_ShisuIngredients.cursor < 0) {
            g_ShisuIngredients.cursor = 0xFF;
            g_ShisuHeaderMessageId    = g_ShisuIngredients.command + 0x2B;
            g_MenuStep.sub_step--;
        }
    } else if (buttons & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_ShisuIngredients.cursor++;
        if (g_ShisuIngredients.cursor >= 4) {
            g_ShisuIngredients.cursor = 0xFF;
            g_ShisuHeaderMessageId    = g_ShisuIngredients.command + 0x2B;
            g_MenuStep.sub_step--;
        }
    } else {
        buttons = g_PadStates[0].pressed;
        if (!(g_InputMasks[MENU_INPUT_CANCEL] & buttons) && (g_InputMasks[MENU_INPUT_CONFIRM] & buttons)) {
            switch (g_ShisuIngredients.cursor) {
                case 0:
                    if (g_ShisuIngredients.held[0] == 0) {
                        g_ShisuHeaderMessageId = 0x2E;
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    } else if (g_ShisuIngredients.used[0] == 0) {
                        g_ShisuToppingActor.header.mode = 1;
                        g_ShisuIngredients.used[0]++;
                        g_ShisuIngredients.held[0]--;
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    } else {
                        g_ShisuHeaderMessageId = 0x2D;
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    }
                    break;
                case 1:
                    if (g_ShisuIngredients.held[1] == 0) {
                        g_ShisuHeaderMessageId = 0x2E;
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    } else if (g_ShisuIngredients.used[1] < 20) {
                        if (g_ShisuIngredients.used[1] == 0) {
                            g_ShisuBaseActor.header.mode = 1;
                        }
                        g_ShisuIngredients.used[1]++;
                        g_ShisuIngredients.held[1]--;
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    } else {
                        g_ShisuHeaderMessageId = 0x2D;
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    }
                    break;
                case 2:
                    if (g_ShisuIngredients.used[1] != 0) {
                        if (g_ShisuIngredients.held[2] == 0) {
                            g_ShisuHeaderMessageId = 0x2E;
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                        } else if (g_ShisuIngredients.used[2] < 20) {
                            g_ShisuIngredients.used[2]++;
                            g_ShisuIngredients.held[2]--;
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                        } else {
                            g_ShisuHeaderMessageId = 0x2D;
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                        }
                    } else {
                        g_ShisuHeaderMessageId = 0x2F;
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    }
                    break;
                case 3:
                    if (g_ShisuIngredients.used[0] != 0) {
                        if (g_ShisuIngredients.held[3] == 0) {
                            g_ShisuHeaderMessageId = 0x2E;
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                        } else if (g_ShisuIngredients.used[3] < 20) {
                            g_ShisuIngredients.used[3]++;
                            g_ShisuIngredients.held[3]--;
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                        } else {
                            g_ShisuHeaderMessageId = 0x2D;
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                        }
                    } else {
                        g_ShisuHeaderMessageId = 0x30;
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    }
                    break;
            }
        }
    }
    cursor                               = g_ShisuIngredients.cursor;
    g_UIPanelTasks[0].active             = 1;
    g_UIPanelTasks[0].v.selection.cursor = cursor;
    g_UIPanelTasks[0].pos.vx             = g_UIPanelTasks[3].pos.vx + 7;
    g_UIPanelTasks[0].pos.vy             = g_UIPanelTasks[3].pos.vy + cursor * 13 + 26;
    g_UIPanelTasks[3].v.selection.cursor = cursor;
    if (g_ShisuIngredients.rounds != 0) {
        g_ShisuToppingActor.pos.z.fixed = g_ShisuBaseActor.pos.z.fixed + g_ShisuBaseActor.scale.x * 0xA00;
    }
    Shisu_UpdateBase();
    Shisu_UpdateTopping();
}

/* func_801D1898 */
MATCH void Menu_RunShisuStep2Sub2(void) {
    Callback handler;

    handler = g_ShisuStep2Sub2StepHandlers[g_MenuStep.state];
    handler();
    Shisu_UpdateBase();
    Shisu_UpdateTopping();
}

/* func_801D18E4 */
MATCH void Menu_SetState(void) {
    u8* count;
    u8  state;

    count                           = &g_MenuStep.state;
    state                           = *count;
    g_ShisuToppingActor.header.mode = 2;
    g_ShisuBaseActor.header.mode    = 2;
    *count                          = state + 1;
}

/* func_801D1910 */
MATCH void Shisu_WaitModelsReady(void) {
    if ((g_ShisuToppingActor.vars[3] != 0) && (g_ShisuBaseActor.vars[3] != 0)) {
        g_ShisuToppingActor.header.mode = 3;
        g_ShisuBaseActor.header.mode    = 3;
        {
            u8* step = &g_MenuStep.state;

            *step += 1;
        }
    }
}

/* Copies the equipped item's status values onto the equip list's title row. */
/* func_801D1964 */
MATCH void Shisu_StartColorFade(void) {
    if ((g_ShisuToppingActor.vars[3] != 0) && (g_ShisuBaseActor.vars[3] != 0)) {
        g_ShisuToppingActor.header.mode = 4;
        g_ShisuBaseActor.header.mode    = 4;
        g_MenuSelectValue               = 0;
        g_ShisuSavedToppingRGB[0]       = g_ShisuToppingActor.tint.delta.r;
        g_ShisuSavedToppingRGB[1]       = g_ShisuToppingActor.tint.delta.g;
        g_ShisuSavedToppingRGB[2]       = g_ShisuToppingActor.tint.delta.b;
        g_ShisuSavedBaseRGB[0]          = g_ShisuBaseActor.tint.delta.r;
        g_ShisuSavedBaseRGB[1]          = g_ShisuBaseActor.tint.delta.g;
        g_ShisuSavedBaseRGB[2]          = g_ShisuBaseActor.tint.delta.b;
        g_MenuPhaseState++;
    }
}

/* Fades the six tint channels up to the fade level. */
/* func_801D1A20 */
MATCH void Shisu_FadeColorsUp(void) {
    u8  base2;
    u8  base1;
    u8  base0;
    u8  topping2;
    u8  topping1;
    u8  topping0;
    u8  level;
    u8* fade;

    fade     = &g_MenuSelectValue;
    level    = *fade;
    topping0 = g_ShisuSavedToppingRGB[0];
    if (topping0 < level) {
        topping0 = level;
    }
    g_ShisuToppingActor.tint.delta.r = topping0;
    topping1                         = g_ShisuSavedToppingRGB[1];
    CLAMP_MIN(topping1, level);
    g_ShisuToppingActor.tint.delta.g = topping1;
    topping2                         = g_ShisuSavedToppingRGB[2];
    CLAMP_MIN(topping2, level);
    g_ShisuToppingActor.tint.delta.b = topping2;
    base0                            = g_ShisuSavedBaseRGB[0];
    CLAMP_MIN(base0, level);
    g_ShisuBaseActor.tint.delta.r = base0;
    base1                         = g_ShisuSavedBaseRGB[1];
    CLAMP_MIN(base1, level);
    g_ShisuBaseActor.tint.delta.g = base1;
    base2                         = g_ShisuSavedBaseRGB[2];
    CLAMP_MIN(base2, level);
    g_ShisuBaseActor.tint.delta.b = base2;
    if (level == 0x80) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    }
    *fade = *fade + 8;
    if (*fade == 0) {
        *fade = 0xF8;
        g_MenuPhaseState += 1;
    }
}

/* Fades the topping and base tints down to their own colours, 8 levels a frame, then opens the next round. */
/* func_801D1B58 */
MATCH void Shisu_StepColorFade(void) {
    u8* fade;
    u8  level;

    fade                             = &g_MenuSelectValue;
    level                            = *fade;
    g_ShisuToppingActor.tint.delta.r = (g_ShisuSavedToppingRGB[0] < level) ? level : g_ShisuSavedToppingRGB[0];
    g_ShisuToppingActor.tint.delta.g = (g_ShisuSavedToppingRGB[1] < level) ? level : g_ShisuSavedToppingRGB[1];
    g_ShisuToppingActor.tint.delta.b = (g_ShisuSavedToppingRGB[2] < level) ? level : g_ShisuSavedToppingRGB[2];
    g_ShisuBaseActor.tint.delta.r    = (g_ShisuSavedBaseRGB[0] < level) ? level : g_ShisuSavedBaseRGB[0];
    g_ShisuBaseActor.tint.delta.g    = (g_ShisuSavedBaseRGB[1] < level) ? level : g_ShisuSavedBaseRGB[1];
    g_ShisuBaseActor.tint.delta.b    = (g_ShisuSavedBaseRGB[2] < level) ? level : g_ShisuSavedBaseRGB[2];
    *fade                            = level - 8;
    if (*fade == 0) {
        g_ShisuToppingActor.header.mode  = 5;
        g_ShisuBaseActor.header.mode     = 1;
        g_MenuPhaseState                 = 0;
        g_ShisuToppingActor.tint.delta.r = g_ShisuSavedToppingRGB[0];
        g_ShisuToppingActor.tint.delta.g = g_ShisuSavedToppingRGB[1];
        g_ShisuToppingActor.tint.delta.b = g_ShisuSavedToppingRGB[2];
        g_ShisuBaseActor.tint.delta.r    = g_ShisuSavedBaseRGB[0];
        g_ShisuBaseActor.tint.delta.g    = g_ShisuSavedBaseRGB[1];
        g_ShisuBaseActor.tint.delta.b    = g_ShisuSavedBaseRGB[2];
        g_ShisuIngredients.rounds++;
        g_MenuPhaseSubStep -= 2;
    }
}

/* func_801D1CA4 */
MATCH static void Shisu_CountIngredients(void) {
    g_ShisuIngredients.held[0] = Item_Count(ITEM_CATEGORY_ITEM, ITEM_MACKEREL, 0);
    g_ShisuIngredients.held[1] = Item_Count(ITEM_CATEGORY_ITEM, ITEM_SHALY_SEED, 0);
    g_ShisuIngredients.held[2] = Item_Count(ITEM_CATEGORY_ITEM, ITEM_VINEGAR, 0);
    g_ShisuIngredients.held[3] = Item_Count(ITEM_CATEGORY_ITEM, ITEM_HORSERADISH, 0);
}

/* Places the four shisu panels and points the ingredient list at the item counts. */
/* func_801D1D1C */
MATCH static void Shisu_OpenPanels(void) {
    g_UIPanelTasks[0].active               = 0;
    g_UIPanelTasks[0].panel                = 1;
    g_UIPanelTasks[0].mode                 = 0;
    g_UIPanelTasks[0].state                = 2;
    g_UIPanelTasks[0].pos.vx               = 0;
    g_UIPanelTasks[0].pos.vy               = 0;
    g_UIPanelTasks[1].active               = 1;
    g_UIPanelTasks[1].panel                = 1;
    g_UIPanelTasks[1].mode                 = 1;
    g_UIPanelTasks[1].state                = 2;
    g_UIPanelTasks[1].pos.vx               = 0x14;
    g_UIPanelTasks[1].pos.vy               = -0x64;
    g_UIPanelTasks[2].active               = 1;
    g_UIPanelTasks[2].panel                = 1;
    g_UIPanelTasks[2].mode                 = 2;
    g_UIPanelTasks[2].state                = 2;
    g_UIPanelTasks[2].pos.vx               = 0x70;
    g_UIPanelTasks[2].pos.vy               = -0x64;
    g_UIPanelTasks[2].v.selection.cursor   = 8;
    g_UIPanelTasks[2].v.selection.selected = GAME_NONE;
    g_UIPanelTasks[3].active               = 1;
    g_UIPanelTasks[3].panel                = 1;
    g_UIPanelTasks[3].mode                 = 3;
    g_UIPanelTasks[3].state                = 2;
    g_UIPanelTasks[3].pos.vx               = -0x78;
    g_UIPanelTasks[3].pos.vy               = 0x3F;
    g_UIPanelTasks[3].v.selection.cursor   = 0xFF;
    g_UIPanelTasks[3].item_table           = (u8*)&g_ShisuIngredients;
}

/* func_801D1E34 */
MATCH static void Shisu_ClosePanels(void) {
    g_UIPanelTasks[0].active = 0;
    g_UIPanelTasks[1].state  = 1;
    g_UIPanelTasks[2].state  = 1;
    g_UIPanelTasks[3].state  = 1;
}

/* func_801D1E60 */
MATCH static s32 Shisu_GetToppingSize(void) {
    u32 value = g_MackerelBestCatch;

    if (value < 0x26) {
        return 9;
    }
    if (value - 0x26 < 2) {
        return 10;
    }
    if (value - 0x28 < 5) {
        return 11;
    }
    if (value - 0x2D < 5) {
        return 12;
    }
    if (value - 0x32 < 10) {
        return 13;
    }
    if (value - 0x3C < 5) {
        return 14;
    }
    if (value - 0x41 < 3) {
        return 15;
    }
    return 16;
}

/* Scores the mix: four ratios clamped at 0, then their weighted total in g_ShisuDishScore. */
/* func_801D1EE8 */
MATCH static u8 Shisu_ScoreDish(void) {
    s32  denominator;
    s32  numerator;
    s32* score;

    denominator = g_ShisuIngredients.topping_size * 4;
    numerator   = (g_ShisuIngredients.used[1] - g_ShisuIngredients.rounds) * 5;
    if (denominator == 0) {
        g_ShisuToppingRatioScore = 0;
    } else if (denominator - numerator > 0) {
        g_ShisuToppingRatioScore = numerator * PERCENT_FULL / denominator;
    } else {
        g_ShisuToppingRatioScore = 200 - numerator * PERCENT_FULL / denominator;
    }
    {
        s32* score = &g_ShisuToppingRatioScore;
        if (*score < 0) {
            *score = 0;
        }
    }

    denominator = g_ShisuIngredients.used[1];
    numerator   = g_ShisuIngredients.used[2] * 4;
    if (denominator == 0) {
        g_ShisuSeasoningRatioScore = 0;
    } else if (denominator - numerator > 0) {
        g_ShisuSeasoningRatioScore = numerator * PERCENT_FULL / denominator;
    } else {
        g_ShisuSeasoningRatioScore = 200 - numerator * PERCENT_FULL / denominator;
    }
    {
        s32* score = &g_ShisuSeasoningRatioScore;
        if (*score < 0) {
            *score = 0;
        }
    }

    denominator = 2;
    numerator   = g_ShisuIngredients.rounds;
    if (denominator - numerator > 0) {
        g_ShisuRoundScore = numerator * 25 + 50;
    } else {
        g_ShisuRoundScore = 150 - numerator * 25;
    }
    {
        s32* score = &g_ShisuRoundScore;
        if (*score < 0) {
            *score = 0;
        }
    }

    denominator = g_ShisuIngredients.topping_size + g_ShisuIngredients.used[2];
    numerator   = g_ShisuIngredients.used[1] - g_ShisuIngredients.rounds + g_ShisuIngredients.used[3];
    if (denominator == 0) {
        g_ShisuBalanceScore = 0;
    } else if (denominator - numerator > 0) {
        g_ShisuBalanceScore = numerator * PERCENT_FULL / denominator;
    } else {
        g_ShisuBalanceScore = 200 - numerator * PERCENT_FULL / denominator;
    }
    score = &g_ShisuBalanceScore;
    if (*score < 0) {
        *score = 0;
    }

    g_ShisuDishScore = 0;
    g_ShisuDishScore = g_ShisuIngredients.topping_size * 10 * g_ShisuToppingRatioScore;
    g_ShisuDishScore += g_ShisuIngredients.used[1] * (g_ShisuSeasoningRatioScore * g_ShisuRoundScore / PERCENT_FULL);
    g_ShisuDishScore = (g_ShisuDishScore + *score * 16) / 100;
    return g_ShisuDishScore;
}

/* func_801D2308 */
MATCH void Shisu_DrawDishModel(void* record) {
    CVECTOR        color;
    VECTOR         unused;
    VECTOR         normal;
    MATRIX         light;
    MATRIX         m;
    MATRIX         light_mtx;
    s32            depth;
    s32            flag;
    u8             abr;
    u16            i;
    u16            count;
    u16            tpage;
    PanelPiece*    piece;
    PanelQuadPrim* quad;

    /* Swaps the record into the task cell; record keeps the caller's task. */
    record = (void*)((uptr)record ^ (uptr)g_Self);
    g_Self = (void*)((uptr)g_Self ^ (uptr)record);
    /* FAKE: the block's weight ranks the caller's task over the first corner address (s8); pure C best 284 rows. */
    do {
        record = (void*)((uptr)record ^ (uptr)g_Self);
    } while (0);
    PushMatrix();
    count = SELF(Actor)->range_54.table[0];
    Actor_BuildTransformMatrix(&m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (SELF(Actor)->scale_flag == 0) {
        normal.vx = normal.vy = normal.vz = SELF(Actor)->scale.x;
        ScaleMatrix(&m, &normal);
    }
    light = m;
    SYS_TransformLightVector(light_mtx.m[0], &SELF(Actor)->angle.x);
    Camera_ApplyMatrix(&light);
    SetLightMatrix(&light_mtx);

    abr = SELF(Actor)->range_54.table[3];
    if ((abr & 0x40) == 0) {
        abr = 2;
    }
    piece = (PanelPiece*)SELF(Actor)->script;
    tpage = GetTPage(TPAGE_DEPTH_4BIT, abr & 0x3, 704, 256);
    i     = 0;
    if (count != 0) {
        do {
            quad = (PanelQuadPrim*)g_GfxPrimCursor;
            SetPolyFT4(&quad->ft4);

            setVector(&g_ScratchPadVectors[0], piece->vertices[0][0], piece->vertices[0][1], piece->vertices[0][2]);
            setVector(&g_ScratchPadVectors[1], piece->vertices[1][0], piece->vertices[1][1], piece->vertices[1][2]);
            setVector(&g_ScratchPadVectors[2], piece->vertices[2][0], piece->vertices[2][1], piece->vertices[2][2]);
            setVector(&g_ScratchPadVectors[3], piece->vertices[3][0], piece->vertices[3][1], piece->vertices[3][2]);
            setVector(&normal, piece->normal[0], piece->normal[1], piece->normal[2]);
            quad->halves.uv0 = piece->uv[0];
            quad->halves.uv1 = piece->uv[1];
            quad->halves.uv2 = piece->uv[2];
            quad->halves.uv3 = piece->uv[3];

            RotTransPers(&g_ScratchPadVectors[0], (s32*)&quad->ft4.x0, &depth, &flag);
            RotTransPers(&g_ScratchPadVectors[1], (s32*)&quad->ft4.x1, &depth, &flag);
            RotTransPers(&g_ScratchPadVectors[2], (s32*)&quad->ft4.x2, &depth, &flag);
            RotTransPers(&g_ScratchPadVectors[3], (s32*)&quad->ft4.x3, &depth, &flag);

            {
                /* The panel's left edge as a fixed-point word; the top edge fits the bytes as well. */
                Coord left = {88};

                quad->ft4.x0 += left.fixed;
                quad->ft4.y0 += 40;
                quad->ft4.x1 += left.fixed;
                quad->ft4.y1 += 40;
                quad->ft4.x2 += left.fixed;
                quad->ft4.y2 += 40;
                quad->ft4.x3 += left.fixed;
                quad->ft4.y3 += 40;
            }

            setRGB0(&quad->ft4, SELF(Actor)->tint.rgb.r, SELF(Actor)->tint.rgb.g, SELF(Actor)->tint.rgb.b);
            if ((SELF(Actor)->range_54.table[3] & 0x80) != 0) {
                VectorNormalS(&normal, g_ScratchPadVectors);
                color.r  = SELF(Actor)->tint.rgb.r;
                color.g  = SELF(Actor)->tint.rgb.g;
                color.b  = SELF(Actor)->tint.rgb.b;
                color.cd = quad->ft4.code;
                NormalColorCol(g_ScratchPadVectors, &color, (CVECTOR*)&quad->ft4.r0);
            }

            quad->ft4.tpage = tpage;
            quad->ft4.clut  = GetClut(piece->clut * 16, STAGE_PALETTE_Y + 3);
            SetSemiTrans(&quad->ft4, (abr >> 6) & 1);
            if (MATH_TriangleWinding((Pos2*)&quad->ft4.x0, (Pos2*)&quad->ft4.x1, (Pos2*)&quad->ft4.x2) > 0) {
                GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
            }

            piece++;
            i++;
        } while ((u16)i < count);
    }
    PopMatrix();
    SELF_SET(record);
}

/* Sets the base and topping models at the scroll target, full size, unturned and neutral-tinted. */
/* func_801D27BC */
MATCH static void Shisu_InitModels(void) {
    s32*  scroll_x;
    s32*  scroll_y;
    s32** record_cell;

    record_cell                     = &D_801F501C;
    scroll_x                        = &g_AreaScrollTargetX;
    scroll_y                        = &g_AreaScrollTargetY;
    g_ShisuBaseActor.range_54.words = *record_cell;
    g_ShisuBaseActor.script         = MEM_PTR(u8, g_ShisuBaseActor.range_54.words[1]);
    g_ShisuBaseActor.header.mode    = 0;
    g_ShisuBaseActor.scale_flag     = 0;
    g_ShisuBaseActor.scale.x        = ONE;
    g_ShisuBaseActor.angle.x        = 0;
    g_ShisuBaseActor.angle.y        = 0;
    g_ShisuBaseActor.angle.z        = 0;
    g_ShisuBaseActor.tint.delta.r   = -0x80;
    g_ShisuBaseActor.tint.delta.g   = -0x80;
    g_ShisuBaseActor.tint.delta.b   = -0x80;
    g_ShisuBaseActor.pos.x.fixed    = *scroll_x;
    g_ShisuBaseActor.pos.y.fixed    = *scroll_y;
    g_ShisuBaseActor.pos.z.fixed =
        TO_COORD(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY)) - SHISU_HEIGHT_BIAS;

    g_ShisuToppingActor.range_54.words = *record_cell + 2;
    g_ShisuToppingActor.script         = MEM_PTR(u8, g_ShisuToppingActor.range_54.words[1]);
    g_ShisuToppingActor.header.mode    = 0;
    g_ShisuToppingActor.scale_flag     = 0;
    g_ShisuToppingActor.scale.x        = ONE;
    g_ShisuToppingActor.angle.x        = 0;
    g_ShisuToppingActor.angle.y        = 0;
    g_ShisuToppingActor.angle.z        = 0;
    g_ShisuToppingActor.tint.delta.r   = -0x80;
    g_ShisuToppingActor.tint.delta.g   = -0x80;
    g_ShisuToppingActor.tint.delta.b   = -0x80;
    g_ShisuToppingActor.pos.x.fixed    = *scroll_x;
    g_ShisuToppingActor.pos.y.fixed    = *scroll_y;
    g_ShisuToppingActor.pos.z.fixed =
        TO_COORD(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY)) + SHISU_HEIGHT_BIAS;
}

/* Draws the base model with its tint shifted by the vinegar used, then restores the tint. */
/* func_801D2978 */
MATCH void Shisu_UpdateBaseScale(void) {
    s8  amount;
    u8  saved[PARTY_MEMBER_RGB_COUNT];
    s8  shade;
    u8* green;
    u8* blue;

    amount = g_ShisuIngredients.used[1] - g_ShisuIngredients.rounds;
    if (amount <= 0) {
        amount = 1;
    }
    if (amount > 20) {
        amount = 20;
    }
    g_ShisuBaseActor.scale.x = g_ShisuScales[amount];
    saved[0]                 = g_ShisuBaseActor.tint.rgb.r;
    saved[1]                 = g_ShisuBaseActor.tint.rgb.g;
    saved[2]                 = g_ShisuBaseActor.tint.rgb.b;
    if (0xFF - g_ShisuBaseActor.tint.rgb.r > g_ShisuIngredients.used[2] * 3) {
        g_ShisuBaseActor.tint.rgb.r += g_ShisuIngredients.used[2] * 3;
    } else {
        shade                       = -1;
        g_ShisuBaseActor.tint.rgb.r = shade;
    }
    green = &g_ShisuBaseActor.tint.rgb.g;
    if (0xFF - *green > g_ShisuIngredients.used[2] * 3) {
        shade  = *green + g_ShisuIngredients.used[2] * 3;
        *green = shade;
    } else {
        shade  = -1;
        *green = shade;
    }
    blue = &g_ShisuBaseActor.tint.rgb.b;
    if (*blue > g_ShisuIngredients.used[2] * 3) {
        *blue -= g_ShisuIngredients.used[2] * 3;
    } else {
        *blue = 0;
    }
    Shisu_DrawDishModel(&g_ShisuBaseActor);
    g_ShisuBaseActor.tint.rgb.r = saved[0];
    g_ShisuBaseActor.tint.rgb.g = saved[1];
    g_ShisuBaseActor.tint.rgb.b = saved[2];
}
