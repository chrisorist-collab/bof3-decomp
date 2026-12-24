/* The name entry steps. */
#include "start_08.h"
#include "hooks/online.h"

/* Start-overlay state byte and the prompt/effect hooks this state runs. */

/* func_801E4670 */
MATCH void Menu_NameEntryInit(void) {
#ifdef BOF3_GODOT_ONLINE
    if (Online_SetupStage() == SETUP_NAME) {
        int slot;
        for (slot = 0; slot < CHARACTER_NAME_LENGTH; ++slot) g_NameEntryDraft[slot] = 0xFF;
        g_NameEntryDimmed = 0;
    } else
#endif
    Party_InitDefaults();
    g_NameEntryBuffer    = g_NameEntryDraft;
    g_AreaDrawFlags      = AREA_DRAW_SORTED_RECORDS;
    g_NameEntryCharIndex = 0;
    g_NameEntryGridRow   = 0;
    g_NameEntryGridCol   = 0;
    g_NameEntryGridPage  = 2;
    Menu_DrawNameEntryScreen();
    UI_ModeSet(UI_MODE_FADE_IN);
    g_MenuCampStep += 1;
}

/* func_801E46F8 */
MATCH void Menu_NameEntryFadeIn(void) {
    Menu_DrawNameEntryScreen();
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep += 1;
    }
}

/* func_801E4744 */
MATCH void Menu_NameEntryPick(void) {
    u8  cell_index;
    u8  col;
    u8  row;
    u8* cell;
    s8  slot;
    u16 count;
    s32 input;

    Menu_DrawNameEntryScreen();
#ifdef BOF3_GODOT_ONLINE
    Online_SetupInput();
#endif
    input = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADL2 | PADR1 | PADR2));
    cell  = &g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol];
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            row                = g_NameEntryGridRow - 1;
            g_NameEntryGridRow = row;
            if ((s8)row < 0) {
                g_NameEntryGridRow = 7;
            }
        } while (g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol] == 0);
    } else if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            row                = g_NameEntryGridRow + 1;
            g_NameEntryGridRow = row;
            if ((s8)row >= 8) {
                g_NameEntryGridRow = 0;
            }
        } while (g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol] == 0);
    } else if (input & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            g_NameEntryGridCol = 9;
        } else {
            do {
                col                = g_NameEntryGridCol - 1;
                g_NameEntryGridCol = col;
                if ((s8)col < 0) {
                    g_NameEntryGridCol = 0xB;
                }
            } while (g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol] == 0);
        }
    } else if (input & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            g_NameEntryGridCol = 0;
        } else {
            do {
                col                = g_NameEntryGridCol + 1;
                g_NameEntryGridCol = col;
                if ((s8)col >= 0xC) {
                    g_NameEntryGridCol = 0;
                }
            } while (g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol] == 0);
        }
    }
    if (g_PadStates[0].pressed & PADRdown) {
        cell = &g_NameEntryGrid[g_NameEntryGridPage][(s8)g_NameEntryGridRow][(s8)g_NameEntryGridCol];
        switch (*cell) {
            case NAME_ENTRY_NEXT:
                if (g_NameEntryCharIndex < 4) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_NameEntryCharIndex += 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case NAME_ENTRY_BACK:
                if (g_NameEntryCharIndex != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_NameEntryCharIndex -= 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case NAME_ENTRY_QUIT:
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_MenuCampStep      = 0;
#ifdef BOF3_GODOT_ONLINE
                if (Online_SetupStage() == SETUP_NAME) {
                    Online_SetupChoose(Online_SetupCharacter(), SETUP_SELECT);
                    return;
                }
#endif
                g_GameEntrySubstate = 1;
                break;
            case NAME_ENTRY_START:
                g_PadStates[0].pressed |= PADstart;
                break;
            default:
                g_NameEntryDimmed = 0;
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_NameEntryDraft[g_NameEntryCharIndex] = *cell;
                if (g_NameEntryCharIndex < 4) {
                    g_NameEntryCharIndex += 1;
                }
                break;
        }
    }
    if ((g_PadStates[0].pressed & PADRright) || (input & (PADR1 | PADR2))) {
        if (g_NameEntryCharIndex < 4) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryCharIndex += 1;
        }
    } else if (g_PadStates[0].pressed & PADRleft) {
        if (g_NameEntryCharIndex != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryCharIndex -= 1;
        }
    } else if (input & PADL1) {
        if (g_NameEntryCharIndex != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryCharIndex -= 1;
        }
    } else if (input & PADL2) {
        if (g_NameEntryCharIndex != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryCharIndex -= 1;
        }
    } else {
        if (g_PadStates[0].pressed & PADRup) {
            g_NameEntryDimmed = 0;
            cell_index        = g_NameEntryCharIndex & BYTE_MASK;
            if (cell_index != 0 && (g_NameEntryDraft[cell_index] == 0xFF || g_NameEntryDraft[cell_index] == 0)) {
                g_NameEntryCharIndex -= 1;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_NameEntryDraft[g_NameEntryCharIndex] = 0xFF;
            return;
        }
        if (g_PadStates[0].pressed & PADstart) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
            count = 5;
            for (slot = 4; slot >= 0; slot--) {
                if (g_NameEntryDraft[slot] != 0xFF) {
                    break;
                }
                count--;
            }
            if (count == 0) {
                for (slot = 0; slot < 5; slot++) {
                    #ifdef BOF3_GODOT_ONLINE
                    g_NameEntryDraft[slot] = g_SaveData.characters[g_CharSlot[Online_SetupCharacter()]].name[slot];
#else
                    g_NameEntryDraft[slot] = g_SaveData.characters[0].name[slot];
#endif
                }
            } else if (count < 5) {
                for (slot = 4; slot >= 0; slot--) {
                    if (g_NameEntryDraft[slot] != 0xFF) {
                        break;
                    }
                    g_NameEntryDraft[slot] = 0;
                }
            }
            for (slot = 0; slot < 5; slot++) {
#ifdef BOF3_GODOT_ONLINE
                g_SaveData.characters[g_CharSlot[Online_SetupCharacter()]].name[slot] = g_NameEntryDraft[slot];
#else
                g_SaveData.characters[0].name[slot] = g_NameEntryDraft[slot];
#endif
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_MenuCampStep += 1;
        }
    }
}

/* func_801E4E8C */
MATCH void Menu_NameEntryEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = 4;
#ifdef BOF3_GODOT_ONLINE
        if (Online_SetupStage() == SETUP_NAME) Online_SetupChoose(Online_SetupCharacter(), SETUP_CONFIG);
#endif
    } else {
        Menu_DrawNameEntryScreen();
    }
}
