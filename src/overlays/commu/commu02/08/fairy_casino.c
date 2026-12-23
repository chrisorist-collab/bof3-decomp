#include "commu02_08.h"
#include "platform/seams.h"

/* The commu02 overlay entry: the shared commu step byte selects the handler. */
/* func_801D0C50 */
MATCH void FairyCasino_UpdateHighLow(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0StepHandlers, g_CommuStep);
}

/* func_801D0C8C */
MATCH void FairyCasino_HighLowUpdateStart(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0Step0StepHandlers, g_CommuSubStep);
}

/* func_801D0CC8 */
MATCH void FairyCasino_StartBGM(void) {
    u8* cues;
    u8* sequences;
    u8* dest;
    s32 i;
    u8  space = STRING_SPACE;

    i    = 9;
    dest = &g_Commu02Scratch.bytes[9];
    while (i >= 0) {
        *dest-- = space;
        i--;
    }
    g_Commu02SavedBGM = g_SaveData.snd_bgm_id;
    cues              = (u8*)g_SelectionSepSlots + g_SaveData.snd_bgm_id * BGM_TRACK_SIZE;
    sequences         = (u8*)g_SelectionSequences + g_SaveData.snd_bgm_id * BGM_TRACK_SIZE;
    SND_SeqStop(*cues, *sequences);
    SND_BGMRequest(BGM_COMMU02);
    g_CommuSubStep += 1;
}

/* func_801D0D54 */
MATCH void FairyCasino_PlayBGM(void) {
    if (EMI_IsReady() != 0) {
        SND_BGMPlay(BGM_COMMU02, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        g_CommuSubStep = 0;
        g_CommuStep += 1;
    }
}

/* func_801D0DA4 */
MATCH void FairyCasino_HighLowUpdateRound(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0Step1StepHandlers, g_CommuSubStep);
}

/* func_801D0DE0 */
MATCH void FairyCasino_HighLowOpenBetWindows(void) {
    s8 count;
    u8 check;

    if (g_CommuSubSubStep == 0) {
        g_Commu02Tick = 4;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_CommuSubSubStep += 1;
        return;
    }
    count         = g_Commu02Tick - 1;
    g_Commu02Tick = count;
    FairyCasino_DrawZennyWindow(0x6E - ((count & BYTE_MASK) * 40), 0x48);
    FairyCasino_DrawValueWindow(0x6E - ((u8)g_Commu02Tick * 0x28), 0x74, 1);
    check = g_Commu02Tick;
    if (check == 0) {
        MESSAGE_START_WAIT(MSG_AREA175_ASK_HOW_MUCH_BET);
        g_CasinoStake      = 0;
        g_Commu02Selection = 0;
        g_CommuSubSubStep  = 0;
        g_CommuSubStep += 1;
    }
}

/* func_801D0EEC */
MATCH void FairyCasino_HighLowWaitBetMessage(void) {
    FairyCasino_DrawZennyWindow(0x6E, 0x48);
    FairyCasino_DrawValueWindow(0x6E, 0x74, 1);
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        g_CommuSubStep += 1;
    }
}

/* func_801D0F4C */
MATCH void FairyCasino_HighLowUpdateBet(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0Step1Sub2StepHandlers, g_CommuSubSubStep);
}

/* The bet row: the three digit cells, the row cursor, and the confirm and cancel steps.
 * The split row starts after the bin that holds the function's head. */
/* func_801D0F88 */
MATCH void FairyCasino_HighLowEditBet(void) {
    u16 input;
    s32 price;
    s32 clamped;
    s8  rest;

    g_ScratchPad.cells.bytes[2] = (s8)g_CasinoStake / 100;
    rest                        = (s8)g_CasinoStake % 100;
    g_ScratchPad.cells.bytes[1] = rest / 10;
    g_ScratchPad.cells.bytes[0] = rest % 10;

    input = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (input == 0) {
        goto confirm;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    if (input & PADLleft) {
        g_Commu02Selection += 1;
        if ((s8)g_Commu02Selection >= 3) {
            g_Commu02Selection = 0;
        }
    } else if (input & PADLright) {
        g_Commu02Selection -= 1;
        if ((s8)g_Commu02Selection < 0) {
            g_Commu02Selection = 2;
        }
    } else if (input & PADLdown) {
        g_ScratchPad.cells.bytes[(s8)g_Commu02Selection] -= 1;
        if ((s8)g_ScratchPad.cells.bytes[(s8)g_Commu02Selection] < 0) {
            g_ScratchPad.cells.bytes[(s8)g_Commu02Selection] = 9;
        }
    } else if (input & PADLup) {
        g_ScratchPad.cells.bytes[(s8)g_Commu02Selection] += 1;
        if ((s8)g_ScratchPad.cells.bytes[(s8)g_Commu02Selection] >= 10) {
            g_ScratchPad.cells.bytes[(s8)g_Commu02Selection] = 0;
        }
    }

    price =
        (s8)g_ScratchPad.cells.bytes[2] * 100 + (s8)g_ScratchPad.cells.bytes[1] * 10 + (s8)g_ScratchPad.cells.bytes[0];
    g_CasinoStake = price;
    clamped       = price < 0 ? 0 : price > 100 ? 100 : price;
    g_CasinoStake = clamped;
    if (g_SaveData.zenny < (u32)clamped) {
        g_CasinoStake = (s16)g_SaveData.zenny;
    }
    goto draw;

confirm:
    if (g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        if (g_CasinoStake != 0) {
            g_Commu02Tick = 4;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_SaveData.zenny -= g_CasinoStake;
            g_CommuSubSubStep++;
            goto draw;
        }
    } else if ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) == 0) {
        goto draw;
    } else {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    g_Commu02Tick = 0;
    g_CommuSubSubStep += 2;

draw:
    if (g_CommuStep == 1 && g_CommuSubStep == 2) {
        FairyCasino_DrawZennyWindow(0x6E, 0x48);
        FairyCasino_DrawValueWindow(0x6E, 0x74, (u8)(g_Commu02Selection + 1));
        FairyCasino_DrawCellUnderline(0xB4 - (s8)g_Commu02Selection * 8, 0x99);
    }
}

#include "overlays/commu/shared/Commu_CursorTriangle.inc.c"

static void FairyCasino_HighLowDecline(void);
static void FairyCasino_ShuffleCards(void);
static void FairyCasino_DrawCard(s32 x, s32 y, s32 icon);
static void FairyCasino_DrawCardRow(s32 count, s32 shown, s32 chosen);
static void FairyCasino_DrawColumnPanel(s16 x, s16 y, u8 column, u8 style);
static void FairyCasino_DrawColumnPanels(s16 x, s16 y, u8 mode);
static void FairyCasino_DrawGuessRecord(s16 x, s16 y, u8 flag);
static void FairyCasino_DrawAnswerTiles(s32 x, s32 y, s32 show_values);
static void FairyCasino_DrawGuessTiles(s16 left, s16 top, u8 icon_row, u8 raised);
static void Fairy_DrawCellSprite(s32 x_in, s32 y_in, s32 index);
static s32  Fairy_RollWordIndex(s32 limit);
static void Fairy_DrawWordPhrase(void);
static void Fairy_DrawFairyBox(s32 x, s32 y, u8 fairy_id, u8 mode);
static void Fairy_DrawFairyCountBar(s32 left, s32 top);
static void Fairy_GenerateName(void);
static void Fairy_DrawStatBar(s16 x, s16 y, s32 width, u8 index);
static void FairyCasino_DrawCursorTriangle(s32 x, s32 y);
static void FairyCasino_DrawFramePiece(s32 x, s32 y, s32 index);
static void Fairy_DrawHeaderMessage(void);
static void Fairy_DrawCursorTriangle(s32 x, s32 y, s32 bright);

/* Slides the zenny and value windows one step; the count reaching 0 ends the step. */
/* func_801D136C */
MATCH void FairyCasino_HighLowSlideInWindows(void) {
    s32 zenny_x_step;
    s32 zenny_y_step;
    s32 value_x_step;
    s32 value_y_step;
    s8  tick;

    tick          = g_Commu02Tick - 1;
    g_Commu02Tick = tick;
    zenny_x_step  = -0x12;
    zenny_y_step  = -0xE;
    FairyCasino_DrawZennyWindow(0x26 - ((tick & BYTE_MASK) * zenny_x_step), 0x10 - ((tick & BYTE_MASK) * zenny_y_step));
    value_x_step = 0xE;
    value_y_step = -0x19;
    FairyCasino_DrawValueWindow(0xA8 - ((u8)g_Commu02Tick * value_x_step), 0x10 - ((u8)g_Commu02Tick * value_y_step),
                                0);
    if ((u8)g_Commu02Tick == 0) {
        g_CommuSubSubStep = 0;
        g_CommuSubStep += 1;
    }
}

/* func_801D143C */
MATCH void FairyCasino_HighLowSlideOutBetWindows(void) {
    s8 tick;

    tick          = g_Commu02Tick + 1;
    g_Commu02Tick = tick;
    FairyCasino_DrawZennyWindow(0x6E - ((tick & BYTE_MASK) * 40), 0x48);
    FairyCasino_DrawValueWindow(0x6E - ((u8)g_Commu02Tick * 0x28), 0x74, 1);
    if ((u8)g_Commu02Tick == 4) {
        FairyCasino_HighLowDecline();
    }
}

/* func_801D14D0 */
MATCH void FairyCasino_HighLowUpdateCards(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event0Step1Sub3StepHandlers, g_CommuSubSubStep);
}

/* func_801D150C */
MATCH void FairyCasino_HighLowShuffleCards(void) {
    s32 i;
    s8* ptr;

    FairyCasino_DrawZennyWindow(38, 16);
    FairyCasino_DrawValueWindow(168, 16, 0);
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        Seam_ClearHighLowGuesses(i, ptr, g_HighLowGuesses, HIGH_LOW_GUESS_COUNT, &g_HighLowCardsEnd);
        FairyCasino_ShuffleCards();
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_Commu02Tick      = 3;
        g_Commu02Selection = 0;
        g_CommuSubSubStep += 1;
    }
}

/* func_801D15A4 */
MATCH void FairyCasino_HighLowDealCards(void) {
    s32 i;
    u8  n;
    u32 r;
    s32 bit;
    s32 off;
    s32 base;

    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    g_Commu02Tick -= 1;
    for (i = 0; i < (s8)g_Commu02Selection; i++) {
        FairyCasino_DrawCard((i * 0x200000 + 0x100000) >> 16, 0x6C, 0xFF);
    }
    base = (s8)g_Commu02Selection * 32;
    off  = g_Commu02Tick * 16 - 16;
    FairyCasino_DrawCard(base - off, 0x6C, 0xFF);
    if (g_Commu02Tick == 0) {
        g_Commu02Selection += 1;
        if ((s8)g_Commu02Selection == 9) {
            g_Commu02ChoiceCursor = 0;
            if (RANDOM_MASK(3) == 0) {
                r = RANDOM_MASK(0xF);
                if (r < 8) {
                    n = 1;
                } else if (r < 0xE) {
                    n = 2;
                } else {
                    n = 3;
                }
                while (n != 0) {
                    bit = RANDOM_MASK(7);
                    if (((g_Commu02ChoiceCursor >> bit) & 1) == 0) {
                        g_Commu02ChoiceCursor |= 1 << bit;
                        n--;
                    }
                }
            }
            g_CommuSubSubStep += 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_Commu02Tick = 2;
        }
    }
}

/* func_801D1774 */
MATCH void FairyCasino_HighLowShowBonusCards(void) {
    s32 i;
    s32 j;
    s32 x;

    FairyCasino_DrawCardRow(9, 1, 0);
    for (i = 0; i < 8; i++) {
        if ((g_Commu02ChoiceCursor >> i) & 1) {
            j = i + 1;
            x = (s16)(0x30 + i * 0x20);
            FairyCasino_DrawCard(x, 0x6C, g_Commu02Scratch.bytes[j]);
        }
    }
    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    MESSAGE_START_WAIT(MSG_AREA175_ASK_HIGH_OR_LOW);
    g_CommuSubSubStep += 1;
}

/* func_801D184C */
MATCH void FairyCasino_HighLowWaitGuessMessage(void) {
    s32 i;
    s32 j;
    s32 x;

    FairyCasino_DrawCardRow(9, 1, 0);
    for (i = 0; i < 8; i++) {
        if ((g_Commu02ChoiceCursor >> i) & 1) {
            j = i + 1;
            x = (s16)(0x30 + i * 0x20);
            FairyCasino_DrawCard(x, 0x6C, g_Commu02Scratch.bytes[j]);
        }
    }
    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x102));
        g_Commu02Tick = 4;
        g_CommuSubSubStep += 1;
    }
}

/* func_801D1938 */
MATCH void FairyCasino_HighLowSlideInPanels(void) {
    s8 count;
    u8 check;

    FairyCasino_DrawCardRow(9, 1, 0);
    count         = g_Commu02Tick - 1;
    g_Commu02Tick = count;
    FairyCasino_DrawColumnPanel(0x58, 0x44 - ((count & BYTE_MASK) * 30), 0, 0);
    FairyCasino_DrawColumnPanel(0x88, 0x44 - ((u8)g_Commu02Tick * 0x1E), 1, 0);
    FairyCasino_DrawColumnPanel(0xB8, 0x44 - ((u8)g_Commu02Tick * 0x1E), 2, 0);
    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    check = g_Commu02Tick;
    if (check == 0) {
        g_Commu02Selection    = 0;
        g_Commu02ChoiceCursor = 0;
        g_CommuSubSubStep     = 0;
        g_CommuSubStep += 1;
    }
}

/* func_801D1A50 */
MATCH void FairyCasino_HighLowEditGuesses(void) {
    u16* input;
    u16  repeated;
    s32  slot;
    s8   scnt;

    input    = &g_PadStates[0].pressed;
    repeated = INPUT_GetRepeatedButtons(*input & (PADLleft | PADLright));
    if (repeated != 0) {
        if ((s8)g_Commu02Selection < 8) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
            if (LOB(g_Commu02Selection) != 0) {
                if (repeated & PADLleft) {
                    g_Commu02ChoiceCursor = (u8)g_Commu02ChoiceCursor - 1;
                    if (g_Commu02ChoiceCursor < 0) {
                        g_Commu02ChoiceCursor = 2;
                    }
                } else if (repeated & PADLright) {
                    g_Commu02ChoiceCursor = (u8)g_Commu02ChoiceCursor + 1;
                    if (g_Commu02ChoiceCursor >= 3) {
                        g_Commu02ChoiceCursor = 0;
                    }
                }
            } else {
                g_Commu02ChoiceCursor ^= 1;
            }
        }
    } else if (*input & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_Commu02ChoiceCursor == 2) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_Commu02Tick = 0;
            g_CommuSubStep++;
        } else if ((slot = LOB(g_Commu02Selection)) < 8) {
            g_Commu02Scratch.bytes[10 + slot] = (u8)g_Commu02ChoiceCursor;
            g_Commu02Selection++;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            if ((s8)g_Commu02Selection == 8) {
                g_Commu02ChoiceCursor = 2;
            }
        }
    } else if (*input & g_InputMasks[MENU_INPUT_CANCEL]) {
        if (LOB(g_Commu02Selection) == 0) {
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            scnt               = LOBU(g_Commu02Selection) - 1;
            g_Commu02Selection = scnt;
            if (scnt == 0 && g_Commu02ChoiceCursor == 2) {
                g_Commu02ChoiceCursor = 0;
            }
        }
    }

    if (LOB(g_Commu02Selection) <= 0) {
        FairyCasino_DrawColumnPanels(0x58, 0x44, 2);
    } else if (LOB(g_Commu02Selection) >= 8) {
        FairyCasino_DrawColumnPanels(0x58, 0x44, 3);
    } else {
        FairyCasino_DrawColumnPanels(0x58, 0x44, 0xFF);
    }
    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    FairyCasino_DrawCardRow(9, 1, g_Commu02Selection);
    if ((s8)g_Commu02Selection < 8) {
        FairyCasino_DrawCursorTriangle(((s8)g_Commu02Selection << 5) + 0x40, 0x6E);
    }
    UI_CursorDraw(((g_Commu02ChoiceCursor * 3) << 4) + 0x5E & 0xFFFE, 74, 0);
}

/* Slides the casino card row up and flips the step after four frames. */
/* func_801D1D68 */
MATCH void FairyCasino_HighLowSlideCardRow(void) {
    s32 i;
    u8  cnt;

    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    FairyCasino_DrawCardRow((u8)(g_Commu02Selection + 1), 1, g_Commu02Selection);
    cnt           = g_Commu02Tick + 1;
    i             = (s8)g_Commu02Selection + 1;
    g_Commu02Tick = cnt;
    for (; i < 9; i++) {
        FairyCasino_DrawCard(((i * 2 + 1) << 20) >> 16, g_Commu02Tick * 40 + 0x6C, 0xFF);
    }
    FairyCasino_DrawColumnPanels(0x58, 0x44 - g_Commu02Tick * 40, 2);
    if (g_Commu02Tick == 4) {
        g_Commu02Tick      = 0x1E;
        g_HighLowCardIndex = 1;
        g_CommuSubStep += 1;
    }
}

/* func_801D1E98 */
MATCH void FairyCasino_HighLowRevealCard(void) {
    s32 index;
    u8  old;
    s32 lt;

    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    g_Commu02Tick -= 1;
    if (g_Commu02Tick == 0) {
        index = (s8)g_HighLowCardIndex;
        lt    = g_Commu02Scratch.bytes[index - 1] < g_Commu02Scratch.bytes[index];
        if (g_Commu02Scratch.bytes[index + 9] == (lt ^ 1)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            old                = g_HighLowCardIndex;
            g_HighLowCardIndex = old + 1;
            if ((s8)g_HighLowCardIndex == (s8)g_Commu02Selection + 1) {
                g_HighLowCardIndex = old;
                g_HighLowLost      = 0;
                g_Commu02Tick      = 0x3C;
                g_CommuSubStep += 1;
            } else {
                g_Commu02Tick = 0x1E;
            }
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            g_HighLowLost = 1;
            g_Commu02Tick = 0x3C;
            g_CommuSubStep += 1;
        }
    }
    FairyCasino_DrawCardRow((u8)(g_Commu02Selection + 1), (u8)g_HighLowCardIndex, g_Commu02Selection);
}

/* func_801D1FE4 */
MATCH void FairyCasino_HighLowWaitReveal(void) {
    s32 index;
    s8  count;

    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    index = (g_Commu02Selection + 1) & BYTE_MASK;
    FairyCasino_DrawCardRow(index, index, g_Commu02Selection);
    count         = g_Commu02Tick - 1;
    g_Commu02Tick = count;
    if (!(count & BYTE_MASK)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_CommuSubStep += 1;
    }
}

/* func_801D2078 */
MATCH void FairyCasino_HighLowShowResult(void) {
    s32 i;

    g_Commu02Tick += 1;
    i = 0;
    if ((s8)g_Commu02Selection >= 0) {
        do {
            FairyCasino_DrawCard((i * 0x200000 + 0x100000) >> 16, g_Commu02Tick * 40 + 0x6C, g_Commu02Scratch.bytes[i]);
            i++;
        } while (i <= (s8)g_Commu02Selection);
    }
    if (g_Commu02Tick == 4) {
        if (g_HighLowLost != 0) {
            g_CasinoStake = 0;
            UI_MessageStartArea(MSG_AREA175_HIGH_LOW_LOST);
        } else {
            g_CasinoStake =
                (g_CasinoStake * g_CasinoHighLowMultipliers[g_CasinoPayoutSet][(s8)g_HighLowCardIndex - 1] + 50) /
                PERCENT_FULL;
            UI_MessageStartArea(MSG_AREA175_HIGH_LOW_WON);
        }
        g_GameRequest = GAME_REQUEST_MESSAGE;
        g_CommuSubStep += 1;
    }
    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
}

/* func_801D21FC */
MATCH void FairyCasino_HighLowStartRound(void) {
    u8* state = &g_GameRequest;

    if (*state != GAME_REQUEST_MESSAGE) {
        if (g_CasinoStake >= 10000) {
            UI_MessageStartArea(MSG_AREA175_CANNOT_PAY_BET);
            *state = GAME_REQUEST_MESSAGE;
            g_CommuSubStep += 1;
        } else {
            UI_MessageStartArea(MSG_AREA175_HIGH_LOW_START);
            *state         = GAME_REQUEST_MESSAGE;
            g_CommuSubStep = 3;
        }
    }
    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
}

/* func_801D22A4 */
MATCH void FairyCasino_HighLowPay(void) {
    u8* state = &g_GameRequest;

    if (*state != GAME_REQUEST_MESSAGE) {
        Party_AddZenny(g_CasinoStake, 0);
        UI_MessageStartArea(MSG_AREA175_ASK_PLAY_AGAIN_HIGH_LOW);
        g_CasinoStake = 0;
        *state        = GAME_REQUEST_MESSAGE;
    }
    FairyCasino_DrawZennyWindow(0x26, 0x10);
    FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
}

/* func_801D2320 */
MATCH void FairyCasino_HighLowRestartBet(void) {
    u8* state = &g_GameRequest;
    u8  step;

    if (*state == GAME_REQUEST_MESSAGE) {
        FairyCasino_DrawZennyWindow(0x26, 0x10);
        FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    } else if (g_CommuSubSubStep == 0) {
        FairyCasino_DrawZennyWindow(0x26, 0x10);
        FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_Commu02Tick = 4;
        g_CommuSubSubStep += 1;
    } else {
        s32 x_delta = 0x12;
        s32 y_delta = 0xE;

        step          = g_Commu02Tick - 1;
        g_Commu02Tick = step;
        FairyCasino_DrawZennyWindow(0x6E - step * x_delta, 0x48 - step * y_delta);
        {
            s32 x2_delta = -0xF;
            s32 y2_delta = 0x19;

            FairyCasino_DrawValueWindow(0x6E - g_Commu02Tick * x2_delta, 0x74 - g_Commu02Tick * y2_delta, 0);
        }
        if (g_Commu02Tick == 0) {
            UI_MessageStartArea(MSG_AREA175_ASK_HOW_MUCH_BET);
            *state             = GAME_REQUEST_MESSAGE;
            g_CasinoStake      = 0;
            g_Commu02Selection = 0;
            g_CommuSubStep     = 1;
            g_CommuSubSubStep  = 0;
        }
    }
}

/* func_801D24A8 */
MATCH void FairyCasino_HighLowSlideOutWindows(void) {
    s8 step;

    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_CommuSubSubStep == 0) {
            FairyCasino_DrawZennyWindow(0x26, 0x10);
            FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
            g_Commu02Tick = 0;
            g_CommuSubSubStep += 1;
            return;
        }
        step          = g_Commu02Tick + 1;
        g_Commu02Tick = step;
        FairyCasino_DrawZennyWindow(0x26, 0x10 - ((step & BYTE_MASK) * 20));
        FairyCasino_DrawValueWindow(0xA8, 0x10 - ((u8)g_Commu02Tick * 0x14), 0);
        if ((u8)g_Commu02Tick == 4) {
            g_CommuStep    = 2;
            g_CommuSubStep = 0;
        }
    } else {
        FairyCasino_DrawZennyWindow(0x26, 0x10);
        FairyCasino_DrawValueWindow(0xA8, 0x10, 0);
    }
}

/* func_801D25CC */
MATCH void FairyCasino_RestoreBGM(void) {
    s32 bgm_offset;
    u8* step;

    COMMU02_START_SCENE_BGM();
}

/* func_801D269C */
MATCH static void FairyCasino_DrawCursorTriangle(s32 x, s32 y) {
    POLY_F3* poly;
    u8       color;

    if ((g_FrameCount & 8) != 0) {
        color = ((g_FrameCount & 6) << 5) | 0x3F;
    } else {
        color = ((~g_FrameCount & 6) << 5) | 0x3F;
    }
    poly = GFX_CURSOR(POLY_F3);
    SetPolyF3(poly);
    setXY3(poly, x, y, x - 6, y - 6, x + 6, y - 6);
    setRGB0(poly, 0, color, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F3));
}

/* func_801D2750 */
MATCH static s32 FairyCasino_RollCardValue(s32 limit) {
    s32 roll;

    do {
        roll = RANDOM_MASK(0xF);
    } while (roll == 0 || roll >= ((limit & BYTE_MASK) + 1));
    return roll;
}

/* func_801D2794 */
MATCH static void FairyCasino_DrawCardRow(s32 count, s32 shown, s32 chosen) {
    s32 i;
    s32 y;
    u8  selected;

    selected = chosen;
    for (i = 0; i < (u8)count; i++) {
        y = 0x6C;
        if (i <= selected && selected != 0 && i != 0) {
            if (g_HighLowGuesses[i] == 0) {
                y = 0x64;
            } else {
                y = 0x74;
            }
        }
        if (i < (u8)shown) {
            FairyCasino_DrawCard((s16)(0x10 + i * 0x20), y, g_Commu02Scratch.bytes[i]);
        } else {
            FairyCasino_DrawCard((s16)(0x10 + i * 0x20), y, 0xFF);
        }
    }
}

/* func_801D2870 */
MATCH static void FairyCasino_ShuffleCards(void) {
    s32 i;
    s32 j;
    s32 card;

    g_Commu02Scratch.bytes[0] = FairyCasino_RollCardValue(9);
    for (i = 1; i < 9; i++) {
        do {
            card = FairyCasino_RollCardValue(9);
            for (j = 0; j < i; j++) {
                if ((u8)card == g_Commu02Scratch.bytes[j]) {
                    break;
                }
            }
        } while (j != i);
        g_Commu02Scratch.bytes[i] = card;
    }
}

/* func_801D2908 */
MATCH static void FairyCasino_DrawColumnPanels(s16 x, s16 y, u8 mode) {
    switch (mode) {
        case 0xFF:
            FairyCasino_DrawColumnPanel(x, y, 0, 0);
            FairyCasino_DrawColumnPanel(x + 0x30, y, 1, 0);
            FairyCasino_DrawColumnPanel(x + 0x60, y, 2, 0);
            break;
        case 0:
            FairyCasino_DrawColumnPanel(x, y, 0, 1);
            FairyCasino_DrawColumnPanel(x + 0x30, y, 1, 2);
            FairyCasino_DrawColumnPanel(x + 0x60, y, 2, 0);
            break;
        case 1:
            FairyCasino_DrawColumnPanel(x, y, 0, 2);
            FairyCasino_DrawColumnPanel(x + 0x30, y, 1, 1);
            FairyCasino_DrawColumnPanel(x + 0x60, y, 2, 0);
            break;
        case 2:
            FairyCasino_DrawColumnPanel(x, y, 0, 0);
            FairyCasino_DrawColumnPanel(x + 0x30, y, 1, 0);
            FairyCasino_DrawColumnPanel(x + 0x60, y, 2, 2);
            break;
        case 3:
            FairyCasino_DrawColumnPanel(x, y, 0, 2);
            FairyCasino_DrawColumnPanel(x + 0x30, y, 1, 2);
            FairyCasino_DrawColumnPanel(x + 0x60, y, 2, 0);
            break;
    }
}

/* Draws one fairy casino column panel: its window, frame piece and label, by highlight style. */
/* func_801D2AC4 */
MATCH static void FairyCasino_DrawColumnPanel(s16 x, s16 y, u8 column, u8 style) {
    s32 left;
    s16 text_x;

    UI_WindowDraw(x, y, 42, 20, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    GFX_ADD_DRAW_MODE((GetGraphType() == 1 || GetGraphType() == 2) ? 0x2D : 0x1D);
    switch (style) {
        case 0:
            left = x;
            FairyCasino_DrawFramePiece(left, y, 0xA);
            text_x = left + 6;
            UI_TextDraw(column ? text_x + 4 : text_x, y + 3, UI_TEXT_NORMAL, 4, g_CasinoColumnLabels[column]);
            break;
        case 1:
            left = x;
            FairyCasino_DrawFramePiece(left, y, 9);
            text_x = left + 6;
            UI_TextDraw(column ? text_x + 4 : text_x, y + 3, UI_TEXT_NORMAL, 3, g_CasinoColumnLabels[column]);
            break;
        case 2:
            left = x;
            FairyCasino_DrawFramePiece(left, y, 0xA);
            text_x = left + 6;
            UI_TextDraw(column ? text_x + 4 : text_x, y + 3, UI_TEXT_DIM, 3, g_CasinoColumnLabels[column]);
            break;
    }
}

/* func_801D2CF8 */
MATCH static void FairyCasino_DrawCard(s32 x, s32 y, s32 icon) {
    SPRT* sprite;
    u8    index;

    GFX_ADD_DRAW_MODE(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x, y);
    setWH(sprite, 32, 40);
    PSX_SET_NEUTRAL_RGB(sprite);
    index = icon;
    if (index == GAME_NONE) {
        setUV0(sprite, 0, 0);
        sprite->clut = getClut(128, 495);
    } else {
        setUV0(sprite, (icon & 7) * 32, (index / 8) * 40);
        sprite->clut = getClut(144, 495);
    }
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D2E10 */
MATCH static void FairyCasino_HighLowDecline(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    MESSAGE_START_WAIT(MSG_AREA175_DECLINE_HIGH_LOW);
    g_CommuSubStep = 0;
    g_CommuStep++;
}

/* func_801D2E60 */
MATCH void FairyCasino_DrawCellUnderline(s16 x, s16 y) {
    LINE_F2* prim;

    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    prim->x0 = x;
    prim->x1 = x + 8;
    prim->y0 = y;
    prim->y1 = y;
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Queues the 128-grey sprite whose source rectangle is entry index of the rectangle table. */
/* func_801D2EDC */
MATCH static void FairyCasino_DrawFramePiece(s32 x, s32 y, s32 index) {
    SPRT* sprt;

    sprt = GFX_CURSOR(SPRT);
    SetSprt(sprt);
    index = (u8)index * 4;
    setXY0(sprt, x, y);
    setWH(sprt, g_CasinoFramePieces[index + 2], g_CasinoFramePieces[index + 3]);
    PSX_SET_NEUTRAL_RGB(sprt);
    setUV0(sprt, g_CasinoFramePieces[index], g_CasinoFramePieces[index + 1]);
    sprt->clut = getClut(112, 482);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D2FA4 */
MATCH static void FairyCasino_DrawFrame(s16 x, s16 y) {
    s32 i;
    s32 tpage;
    s16 y2;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256);
    GFX_ADD_DRAW_MODE(tpage);
    FairyCasino_DrawFramePiece(x, y, 0);
    for (i = 0; i < 6; i++) {
        FairyCasino_DrawFramePiece((s16)(x + 0x20 + 8 * i), y, 1);
    }
    FairyCasino_DrawFramePiece((s16)(x + 0x50), y, 2);
    FairyCasino_DrawFramePiece((s16)(x + 0x68), y, 3);
    for (i = 0; i < 2; i++) {
        FairyCasino_DrawFramePiece(x, (s16)(y + 0x18 + 6 * i), 4);
        FairyCasino_DrawFramePiece((s16)(x + 0x68), (s16)(y + 0x18 + 6 * i), 5);
    }
    y2 = y + 0x23;
    FairyCasino_DrawFramePiece(x, y2, 6);
    for (i = 0; i < 12; i++) {
        FairyCasino_DrawFramePiece((s16)(x + 8 + 8 * i), y2, 7);
    }
    FairyCasino_DrawFramePiece((s16)(x + 0x68), (s16)(y + 0x23), 8);
}

/* func_801D3184 */
MATCH void FairyCasino_DrawZennyWindow(s32 x, s32 y) {
    UI_WindowDraw(x + 1, y + 1, 106, 40, UI_WINDOW_OPEN_TOP_LEFT, g_SaveData.window_style);
    FairyCasino_DrawFrame(x, y);
    UI_TextDraw(x + 36, y + 7, UI_TEXT_NORMAL, 4, g_CasinoCashLabel);
    TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat7d, g_SaveData.zenny);
    y = (s16)(y + 0x18);
    UI_TextDrawASCII(x + 22, y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_TextDraw(x + 78, y, UI_TEXT_NORMAL, 1, g_CasinoZennyGlyph);
}

/* Draws the fairy casino value window; mode is the digit width the value is aligned to. */
/* func_801D32A0 */
MATCH void FairyCasino_DrawValueWindow(s32 x, s32 y, u8 mode) {
    s16 x2;
    s16 y2;

    x2 = x;
    y2 = y;
    UI_WindowDraw(x + 1, y + 1, 106, 40, UI_WINDOW_OPEN_TOP_LEFT, g_SaveData.window_style);
    FairyCasino_DrawFrame(x, y);
    UI_TextDraw(x + 44, y + 7, UI_TEXT_NORMAL, 3, g_CasinoPotLabel);
    switch (mode) {
        case 2:
            if (g_CasinoStake < 10) {
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat02d, g_CasinoStake);
                UI_TextDrawASCII(x + 62, y + 24, UI_TEXT_NORMAL, g_UITextFormatBuffer);
            } else {
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat7d, g_CasinoStake);
                UI_TextDrawASCII(x + 22, y + 24, UI_TEXT_NORMAL, g_UITextFormatBuffer);
            }
            break;
        case 3:
            if (g_CasinoStake < 100) {
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat03d, g_CasinoStake);
                UI_TextDrawASCII(x + 54, y + 24, UI_TEXT_NORMAL, g_UITextFormatBuffer);
            } else {
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat7d, g_CasinoStake);
                UI_TextDrawASCII(x + 22, y + 24, UI_TEXT_NORMAL, g_UITextFormatBuffer);
            }
            break;
        case 4:
            if (g_CasinoStake < 1000) {
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat04d, g_CasinoStake);
                UI_TextDrawASCII(x + 46, y + 24, UI_TEXT_NORMAL, g_UITextFormatBuffer);
            } else {
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat7d, g_CasinoStake);
                UI_TextDrawASCII(x + 22, y + 24, UI_TEXT_NORMAL, g_UITextFormatBuffer);
            }
            break;
        default:
            TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat7d, g_CasinoStake);
            UI_TextDrawASCII(x2 + 22, y2 + 24, UI_TEXT_NORMAL, g_UITextFormatBuffer);
            break;
    }
    UI_TextDraw(x2 + 78, y2 + 24, UI_TEXT_NORMAL, 1, g_CasinoPotZennyGlyph);
}

/* func_801D3568 */
MATCH void FairyCasino_UpdateNumbers(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event1StepHandlers, g_CommuStep);
}

/* func_801D35A4 */
MATCH void FairyCasino_NumbersUpdateStart(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event1Step0StepHandlers, g_CommuSubStep);
}

/* func_801D35E0 */
MATCH void FairyCasino_NumbersStartBGM(void) {
    /* Plain pointers: const lifts the two reads above the g_Commu02SavedBGM store. */
    u8* cues;
    u8* sequences;

    g_Commu02SavedBGM = g_SaveData.snd_bgm_id;
    cues              = (u8*)g_SelectionSepSlots + g_SaveData.snd_bgm_id * BGM_TRACK_SIZE;
    sequences         = (u8*)g_SelectionSequences + g_SaveData.snd_bgm_id * BGM_TRACK_SIZE;
    SND_SeqStop(*cues, *sequences);
    SND_BGMRequest(BGM_COMMU02);
    g_CommuSubStep += 1;
}

/* func_801D364C */
MATCH void FairyCasino_NumbersPlayBGM(void) {
    if (EMI_IsReady() != 0) {
        SND_BGMPlay(BGM_COMMU02, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        MESSAGE_START_WAIT(MSG_AREA175_NUMBERS_START);
        g_CommuSubStep += 1;
    }
}

/* func_801D36A8 */
MATCH void FairyCasino_NumbersWaitStartMessage(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_Commu02Tick = 4;
        g_CasinoStake = 0;
        g_CommuSubStep += 1;
    }
}

/* func_801D3700 */
MATCH void FairyCasino_NumbersSlideInPanels(void) {
    s8 count;
    u8 check;

    count         = g_Commu02Tick - 1;
    g_Commu02Tick = count;
    FairyCasino_DrawGuessRecord(0x10 - ((count & BYTE_MASK) * 30), 0x18, 0);
    FairyCasino_DrawZennyWindow(((u8)g_Commu02Tick * 0x1E) + 0xCC, 0x10);
    FairyCasino_DrawValueWindow(((u8)g_Commu02Tick * 0x1E) + 0xCC, 0x3C, 0);
    FairyCasino_DrawCard(0x68, 0x40 - ((u8)g_Commu02Tick * 0x1E), 0xFF);
    check = g_Commu02Tick;
    if (check == 0) {
        g_CommuSubStep = 0;
        g_CommuStep += 1;
    }
}

/* func_801D37EC */
MATCH void FairyCasino_NumbersUpdateRound(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event1Step1StepHandlers, g_CommuSubStep);
}

/* func_801D3828 */
MATCH void FairyCasino_NumbersUpdateDeal(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event1Step1Sub0StepHandlers, g_CommuSubSubStep);
}

/* func_801D3864 */
MATCH void FairyCasino_NumbersPickAnswer(void) {
    s32  i;
    s32  j;
    u8*  p;
    u8   v;
    s32  zenny;
    s32* zp;

    i             = 0;
    p             = g_Commu02Scratch.bytes;
    zp            = &g_SaveData.zenny;
    zenny         = *zp;
    g_CasinoStake = 500;
    *zp           = zenny - 500;
    for (; i < 3; i++, p++) {
        do {
            v  = FairyCasino_RollCardValue(9);
            *p = v;
            if (i == 0) {
                break;
            }
            for (j = 0; j < i; j++) {
                if (g_Commu02Scratch.bytes[j] == v) {
                    break;
                }
            }
        } while (j != i);
    }
    g_Commu02Selection = 0;
    for (i = 3; i < 0x2B; i++) {
        g_Commu02Scratch.bytes[i] = 1;
    }
    FairyCasino_DrawGuessRecord(0x10, 0x18, 0);
    FairyCasino_DrawCard(0x68, 0x40, 0xFF);
    FairyCasino_DrawZennyWindow(0xCC, 0x10);
    FairyCasino_DrawValueWindow(0xCC, 0x3C, 0);
    g_Commu02Tick = 4;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    g_CommuSubSubStep += 1;
}

/* func_801D39A4 */
MATCH void FairyCasino_NumbersDealTiles(void) {
    u8 check;

    g_Commu02Tick = g_Commu02Tick - 1;
    FairyCasino_DrawGuessRecord(0x10, 0x18, 0);
    FairyCasino_DrawZennyWindow(0xCC, 0x10);
    FairyCasino_DrawValueWindow(0xCC, 0x3C, 0);
    FairyCasino_DrawCard(0xA8 - ((u8)g_Commu02Tick * 8), 0x78 - ((u8)g_Commu02Tick * 0xE), 1);
    FairyCasino_DrawCard(0x88 - ((u8)g_Commu02Tick * 8), 0x78 - ((u8)g_Commu02Tick * 0xE), 1);
    FairyCasino_DrawCard(0x68, 0x78 - ((u8)g_Commu02Tick * 0xE), 1);
    FairyCasino_DrawCard(0xA8 - ((u8)g_Commu02Tick * 8), 0x40, 0xFF);
    FairyCasino_DrawCard(0x88 - ((u8)g_Commu02Tick * 8), 0x40, 0xFF);
    FairyCasino_DrawCard(0x68, 0x40, 0xFF);
    check = g_Commu02Tick;
    if (check == 0) {
        g_CommuSubSubStep = 0;
        g_CommuSubStep += 1;
    }
}

/* func_801D3B04 */
MATCH void FairyCasino_NumbersAskGuess(void) {
    MESSAGE_START_WAIT(MSG_AREA175_ASK_NUMBER_GUESS);
    g_CommuSubStep++;
    FairyCasino_DrawGuessRecord(16, 24, 0);
    FairyCasino_DrawAnswerTiles(104, 64, 0);
    FairyCasino_DrawGuessTiles(104, 120, g_Commu02Selection, 0);
    FairyCasino_DrawZennyWindow(204, 16);
    FairyCasino_DrawValueWindow(204, 60, 0);
}

/* func_801D3B98 */
MATCH void FairyCasino_NumbersWaitGuessMessage(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        g_Commu02ChoiceCursor = 0;
        g_CommuSubStep += 1;
    }
    FairyCasino_DrawGuessRecord(0x10, 0x18, 0);
    FairyCasino_DrawAnswerTiles(0x68, 0x40, 0);
    FairyCasino_DrawGuessTiles(0x68, 0x78, g_Commu02Selection, 0);
    FairyCasino_DrawZennyWindow(0xCC, 0x10);
    FairyCasino_DrawValueWindow(0xCC, 0x3C, 0);
}

/* func_801D3C30 */
MATCH void FairyCasino_NumbersEditGuess(void) {
    u16  buttons;
    s32  k;
    u8   val;
    u16* pad;

    pad     = &g_PadStates[0].pressed;
    buttons = INPUT_GetRepeatedButtons(*pad & (PADLup | PADLright | PADLdown | PADLleft));
    if (buttons != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        k = (s8)g_Commu02Selection * 5 + 3;
        k += (u8)g_Commu02ChoiceCursor;
        if (buttons & PADLdown) {
            val                           = g_Commu02Scratch.bytes[(u8)k] - 1;
            g_Commu02Scratch.bytes[(u8)k] = val;
            if ((s8)val <= 0) {
                g_Commu02Scratch.bytes[(u8)k] = 9;
            }
        } else if (buttons & PADLup) {
            val                           = g_Commu02Scratch.bytes[(u8)k] + 1;
            g_Commu02Scratch.bytes[(u8)k] = val;
            if (val >= 10) {
                g_Commu02Scratch.bytes[(u8)k] = 1;
            }
        } else if (buttons & PADLright) {
            g_Commu02ChoiceCursor += 1;
            if (g_Commu02ChoiceCursor >= 3) {
                g_Commu02ChoiceCursor = 0;
            }
        } else if (buttons & PADLleft) {
            g_Commu02ChoiceCursor -= 1;
            if (g_Commu02ChoiceCursor < 0) {
                g_Commu02ChoiceCursor = 2;
            }
        }
    } else if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_CommuSubStep += 1;
    }
    FairyCasino_DrawGuessRecord(0x10, 0x18, 0);
    FairyCasino_DrawAnswerTiles(0x68, 0x40, 0);
    FairyCasino_DrawGuessTiles(0x68, 0x78, g_Commu02Selection, 1);
    FairyCasino_DrawZennyWindow(0xCC, 0x10);
    FairyCasino_DrawValueWindow(0xCC, 0x3C, 0);
}

/* Scores the hits and blows guess, then shows the result or the won prize. */
/* func_801D3E44 */
MATCH void FairyCasino_NumbersScoreGuess(void) {
    u8  hits;
    u8  blows;
    s32 i;
    s32 j;
    s32 index;
    u8* record;

    hits  = 0;
    blows = 0;
    for (i = 0; i < 3; i++) {
        if (g_Commu02Scratch.bytes[i] == g_Commu02Scratch.bytes[(s8)g_Commu02Selection * 5 + 3 + i]) {
            hits++;
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (i != j && g_Commu02Scratch.bytes[(s8)g_Commu02Selection * 5 + 3 + i] == g_Commu02Scratch.bytes[j]) {
                blows++;
            }
        }
    }
    g_Commu02Scratch.bytes[(s8)g_Commu02Selection * 5 + 6] = hits;
    g_Commu02Scratch.bytes[(s8)g_Commu02Selection * 5 + 7] = blows;
    if (hits != 3) {
        TEXT_Format(g_TextVariables[0], g_CasinoFormatInt, hits);
        TEXT_Format(&g_TextVariables[0][0x20], g_CasinoFormatInt, blows);
        UI_MessageStartArea(MSG_AREA175_SHOW_HITS_BLOWS);
        g_CommuSubStep++;
    } else {
        TEXT_Format(g_TextVariables[0], g_CasinoFormatInt, (s8)g_Commu02Selection + 1);
        if ((g_Commu02ChoiceCursor = RANDOM_MASK(3)) >= 3) {
            g_Commu02ChoiceCursor -= RANDOM_MASK(3);
            g_Commu02ChoiceCursor =
                (g_Commu02ChoiceCursor < 0) ? 0 : ((g_Commu02ChoiceCursor < 3) ? g_Commu02ChoiceCursor : 2);
        }
        index  = ((s8)g_Commu02Selection * 3 + g_Commu02ChoiceCursor) * 2 + g_CasinoPayoutSet * 48;
        record = Item_GetRecord(g_CasinoNumbersPrizes[0][index + 1], g_CasinoNumbersPrizes[0][index]);
        for (i = 0; i < 12; i++) {
            g_TextVariables[1][i] = record[i];
        }
        g_TextVariables[1][12] = 0;
        UI_MessageStartArea(MSG_AREA175_NUMBERS_WON_PRIZE);
        g_CommuSubStep = 7;
    }
    g_GameRequest = GAME_REQUEST_MESSAGE;
    FairyCasino_DrawGuessRecord(16, 24, 0);
    FairyCasino_DrawAnswerTiles(104, 64, 0);
    FairyCasino_DrawGuessTiles(104, 120, g_Commu02Selection, 0);
    FairyCasino_DrawZennyWindow(204, 16);
    FairyCasino_DrawValueWindow(204, 60, 0);
}

/* func_801D4158 */
MATCH void FairyCasino_NumbersNextGuess(void) {
    u8*  state;
    sptr src_base;
    u8*  dest_base;
    u8*  src_item;
    u8*  dest_item;
    u8   value;
    s32  i;
    s32  offset;

    state = &g_GameRequest;
    if (*state != 2) {
        g_Commu02Selection += 1;
        if ((s8)g_Commu02Selection < 8) {
            dest_base = &g_Commu02Scratch.bytes[3];
            src_base  = (sptr)dest_base - 5;
            i         = 0;
            do {
                offset    = (s8)g_Commu02Selection * 5;
                dest_item = (u8*)(offset + (sptr)dest_base + i);
                src_item  = (u8*)(offset + src_base + i);
                value     = *src_item;
                i++;
                *dest_item = value;
            } while (i < 3);
            g_CommuSubStep = 1;
        } else {
            UI_MessageStartArea(MSG_AREA175_NUMBERS_SHOW_ANSWER);
            *state = 2;
            g_CommuSubStep += 1;
        }
        FairyCasino_DrawGuessRecord(16, 24, 0);
        FairyCasino_DrawGuessTiles(104, 120, (u8)(g_Commu02Selection - 1), 0);
    } else {
        FairyCasino_DrawGuessRecord(16, 24, 1);
        FairyCasino_DrawGuessTiles(104, 120, g_Commu02Selection, 0);
    }
    FairyCasino_DrawAnswerTiles(104, 64, 0);
    FairyCasino_DrawZennyWindow(204, 16);
    FairyCasino_DrawValueWindow(204, 60, 0);
}

/* func_801D42B4 */
MATCH void FairyCasino_NumbersAskPlayAgain(void) {
    u8* state;

    state = &g_GameRequest;
    if (*state != GAME_REQUEST_MESSAGE) {
        UI_MessageStartArea(MSG_AREA175_ASK_PLAY_AGAIN_NUMBERS);
        *state         = GAME_REQUEST_MESSAGE;
        g_CommuSubStep = 8;
    }
    FairyCasino_DrawGuessRecord(16, 24, 1);
    FairyCasino_DrawAnswerTiles(104, 64, 1);
    if ((s8)g_Commu02Selection == 8) {
        FairyCasino_DrawGuessTiles(104, 120, 7, 0);
    } else {
        FairyCasino_DrawGuessTiles(104, 120, (u8)g_Commu02Selection, 0);
    }
    FairyCasino_DrawZennyWindow(204, 16);
    FairyCasino_DrawValueWindow(204, 60, 0);
}

/* func_801D437C */
MATCH void FairyCasino_NumbersGivePrize(void) {
    u8* state;
    s32 index;

    state = &g_GameRequest;
    if (*state != GAME_REQUEST_MESSAGE) {
        u8 category;
        u8 item;

        index    = ((s8)g_Commu02Selection * 3 + (s8)g_Commu02ChoiceCursor) * 2 + g_CasinoPayoutSet * 48;
        category = g_CasinoNumbersPrizes[0][index + 1];
        item     = g_CasinoNumbersPrizes[0][index];
        if (!(u8)Item_Add(category, item, 1, 0)) {
            UI_MessageStartArea(MSG_AREA175_ITEMS_FULL_DISCARD);
            *state = GAME_REQUEST_MESSAGE;
        }
        g_CommuSubStep = 6;
    }
    FairyCasino_DrawGuessRecord(0x10, 0x18, 1);
    FairyCasino_DrawAnswerTiles(0x68, 0x40, 1);
    FairyCasino_DrawGuessTiles(0x68, 0x78, g_Commu02Selection, 0);
    FairyCasino_DrawZennyWindow(0xCC, 0x10);
    FairyCasino_DrawValueWindow(0xCC, 0x3C, 0);
}

/* func_801D448C */
MATCH void FairyCasino_DrawNumbers(void) {
    s32 pick;
    u8  selected;
    s32 row;
    s32 right_x;
    s32 mid_x;
    s32 top_y;

    FAKE_STACK_PADS(u32, 6); /* FAKE: retail reserves 0x18 unused stack bytes. */

    pick     = (s8)g_Commu02Selection;
    selected = pick;
    if (pick == 8) {
        selected = 7;
    }
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_CommuSubSubStep == 0) {
            g_Commu02Tick = 0;
            FairyCasino_DrawAnswerTiles(0x68, 0x40, 1);
            FairyCasino_DrawGuessTiles(0x68, 0x78, selected, 0);
            FairyCasino_DrawGuessRecord(0x10, 0x18, 1);
            FairyCasino_DrawZennyWindow(0xCC, 0x10);
            FairyCasino_DrawValueWindow(0xCC, 0x3C, 0);
            g_CommuSubSubStep += 1;
        } else if (g_CommuSubSubStep == 1) {
            g_Commu02Tick += 1;
            row = selected * 4;
            row += selected;
            right_x = 0xA8;
            mid_x   = 0x88;
            top_y   = 0x78;
            FairyCasino_DrawCard(right_x - (u8)g_Commu02Tick * 16, top_y - (u8)g_Commu02Tick * 14,
                                 g_Commu02Scratch.bytes[row + 5]);
            FairyCasino_DrawCard(mid_x - g_Commu02Tick * 8, top_y - g_Commu02Tick * 14,
                                 g_Commu02Scratch.bytes[row + 4]);
            FairyCasino_DrawCard(0x68, top_y - g_Commu02Tick * 14, g_Commu02Scratch.bytes[row + 3]);
            FairyCasino_DrawCard(right_x - g_Commu02Tick * 16, 0x40, g_Commu02Scratch.bytes[2]);
            FairyCasino_DrawCard(mid_x - g_Commu02Tick * 8, 0x40, g_Commu02Scratch.bytes[1]);
            FairyCasino_DrawCard(0x68, 0x40, g_Commu02Scratch.bytes[0]);
            FairyCasino_DrawGuessRecord(0x10, 0x18, 1);
            FairyCasino_DrawZennyWindow(0xCC, 0x10);
            FairyCasino_DrawValueWindow(0xCC, 0x3C, 0);
            if (g_Commu02Tick == 4) {
                if (g_CommuExitFlag == 0) {
                    g_CommuSubStep    = 0;
                    g_CommuSubSubStep = 0;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
                    g_Commu02Tick     = 0;
                    g_CommuSubSubStep = 2;
                }
            }
        } else {
            g_Commu02Tick += 1;
            FairyCasino_DrawGuessRecord(0x10 - (u8)g_Commu02Tick * 30, 0x18, 0);
            FairyCasino_DrawZennyWindow(0xCC + g_Commu02Tick * 30, 0x10);
            FairyCasino_DrawValueWindow(0xCC + g_Commu02Tick * 30, 0x3C, 0);
            FairyCasino_DrawCard(0x68, 0x40 - g_Commu02Tick * 30, GAME_NONE);
            if (g_Commu02Tick == 5) {
                g_CommuStep       = 2;
                g_CommuSubStep    = 0;
                g_CommuSubSubStep = 0;
                g_CommuExitFlag   = 0;
            }
        }
    } else {
        FairyCasino_DrawAnswerTiles(0x68, 0x40, 1);
        FairyCasino_DrawGuessTiles(0x68, 0x78, selected, 0);
        FairyCasino_DrawGuessRecord(0x10, 0x18, 1);
        FairyCasino_DrawZennyWindow(0xCC, 0x10);
        FairyCasino_DrawValueWindow(0xCC, 0x3C, 0);
    }
}

/* func_801D4840 */
MATCH void FairyCasino_NumbersRestoreBGM(void) {
    s32 bgm_offset;
    u8* step;

    COMMU02_START_SCENE_BGM();
}

/* Draws the fairy casino board frame from its corner, edge and side pieces. */
/* func_801D4910 */
MATCH static void FairyCasino_DrawRecordFrame(s32 x, s32 y) {
    s32 i;
    s32 tpage;
    s16 y2;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256);
    GFX_ADD_DRAW_MODE(tpage);
    FairyCasino_DrawFramePiece((s16)x, (s16)y, 0xB);
    for (i = 0; i < 9; i++) {
        FairyCasino_DrawFramePiece((s16)(x + 8 + i * 8), (s16)(y - 1), 0xD);
    }
    FairyCasino_DrawFramePiece((s16)(x + 0x4F), (s16)y, 0xC);
    for (i = 0; i < 14; i++) {
        y2 = (s16)(y + 8 + i * 8);
        FairyCasino_DrawFramePiece((s16)x, y2, 0xE);
        FairyCasino_DrawFramePiece((s16)(x + 0x50), y2, 0xF);
    }
    y2 = (s16)(y + 0x78);
    FairyCasino_DrawFramePiece((s16)x, (s16)y2, 0x10);
    for (i = 0; i < 9; i++) {
        FairyCasino_DrawFramePiece((s16)(x + 8 + i * 8), (s16)y2, 0xD);
    }
    FairyCasino_DrawFramePiece((s16)(x + 0x50), (s16)(y + 0x78), 0x11);
}

/* Draws the eight record rows: filled rows up to the current one, dimmed blanks after it. */
/* func_801D4AE0 */
MATCH static void FairyCasino_DrawGuessRecord(s16 x, s16 y, u8 flag) {
    s32 i;
    s32 dy;
    s32 gy;
    s32 ry;
    u8  k;
    s8  sel;

    UI_WindowDraw(x, y, 82, 122, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    FairyCasino_DrawRecordFrame(x, y);
    for (i = 0; i < 8; i++) {
        dy  = i * 14 + 7;
        gy  = i * 14 + 9;
        k   = i * 5 + 3;
        sel = g_Commu02Selection;
        if (i == sel) {
            if (flag == 0) {
                TEXT_FormatLiteral(g_UITextFormatBuffer, g_CasinoBlankGuess);
                ry = (s16)(y + dy);
                UI_TextDrawASCII(x + 6, ry, UI_TEXT_NORMAL, g_UITextFormatBuffer);
                TEXT_FormatLiteral(g_UITextFormatBuffer, g_CasinoBlankScore);
                UI_TextDrawASCII(x + 47, ry, UI_TEXT_HIGHLIGHT, g_UITextFormatBuffer);
                UI_TextDrawASCII(x + 67, ry, UI_TEXT_STATUS, g_UITextFormatBuffer);
            } else {
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat3d, g_Commu02Scratch.bytes[k],
                            g_Commu02Scratch.bytes[k + 1], g_Commu02Scratch.bytes[k + 2]);
                ry = (s16)(y + dy);
                UI_TextDrawASCII(x + 6, ry, UI_TEXT_NORMAL, g_UITextFormatBuffer);
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormatInt, g_Commu02Scratch.bytes[k + 3]);
                UI_TextDrawASCII(x + 47, ry, UI_TEXT_HIGHLIGHT, g_UITextFormatBuffer);
                TEXT_Format(g_UITextFormatBuffer, g_CasinoFormatInt, g_Commu02Scratch.bytes[k + 4]);
                UI_TextDrawASCII(x + 67, ry, UI_TEXT_STATUS, g_UITextFormatBuffer);
            }
            UI_TextDrawGlyphString(x + 57, y + gy, UI_TEXT_NORMAL, g_CasinoDashGlyph);
        } else if (i < sel) {
            TEXT_Format(g_UITextFormatBuffer, g_CasinoFormat3d, g_Commu02Scratch.bytes[k],
                        g_Commu02Scratch.bytes[k + 1], g_Commu02Scratch.bytes[k + 2]);
            ry = (s16)(y + dy);
            UI_TextDrawASCII(x + 6, ry, UI_TEXT_NORMAL, g_UITextFormatBuffer);
            TEXT_Format(g_UITextFormatBuffer, g_CasinoFormatInt, g_Commu02Scratch.bytes[k + 3]);
            UI_TextDrawASCII(x + 47, ry, UI_TEXT_HIGHLIGHT, g_UITextFormatBuffer);
            TEXT_Format(g_UITextFormatBuffer, g_CasinoFormatInt, g_Commu02Scratch.bytes[k + 4]);
            UI_TextDrawASCII(x + 67, ry, UI_TEXT_STATUS, g_UITextFormatBuffer);
            UI_TextDrawGlyphString(x + 57, y + gy, UI_TEXT_NORMAL, g_CasinoDashGlyph);
        } else {
            TEXT_FormatLiteral(g_UITextFormatBuffer, g_CasinoBlankGuess);
            ry = (s16)(y + dy);
            UI_TextDrawASCII(x + 6, ry, UI_TEXT_DIM, g_UITextFormatBuffer);
            TEXT_FormatLiteral(g_UITextFormatBuffer, g_CasinoBlankScore);
            UI_TextDrawASCII(x + 47, ry, UI_TEXT_DIM, g_UITextFormatBuffer);
            UI_TextDrawASCII(x + 67, ry, UI_TEXT_DIM, g_UITextFormatBuffer);
            UI_TextDrawGlyphString(x + 57, y + gy, UI_TEXT_DIM, g_CasinoDashGlyph);
        }
    }
}

/* func_801D4EA4 */
MATCH static void FairyCasino_DrawGuessTiles(s16 left, s16 top, u8 icon_row, u8 raised) {
    s32 i;
    u8  icon;

    icon = icon_row * 5 + 3;
    for (i = 0; i < 3; i++) {
        if (g_Commu02ChoiceCursor == i && raised != 0) {
            FairyCasino_DrawCard((s16)(left + i * 32), (s16)(top - 8), g_Commu02Scratch.bytes[icon + i]);
        } else {
            FairyCasino_DrawCard((s16)(left + i * 32), (s16)top, g_Commu02Scratch.bytes[icon + i]);
        }
    }
}

/* func_801D4F88 */
MATCH static void FairyCasino_DrawAnswerTiles(s32 x, s32 y, s32 show_values) {
    s32 i;
    s32 draw_x;
    s32 draw_y;

    if ((u8)show_values) {
        i      = 0;
        draw_y = TO_COORD(y);
        draw_x = x;
        do {
            FairyCasino_DrawCard((s16)draw_x, FIX_INT(draw_y), g_Commu02Scratch.bytes[i]);
            draw_x += 0x20;
            i++;
        } while (i < 3);
    } else {
        i      = 0;
        draw_y = TO_COORD(y);
        draw_x = x;
        do {
            FairyCasino_DrawCard((s16)draw_x, FIX_INT(draw_y), 0xFF);
            draw_x += 0x20;
            i++;
        } while (i < 3);
    }
}

/* func_801D5034 */
MATCH void Fairy_UpdateWordPhraseEvent(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event2StepHandlers, g_CommuStep);
}

/* func_801D5070 */
MATCH void Fairy_UpdateWordPhraseStart(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event2Step0StepHandlers, g_CommuSubStep);
}

/* func_801D50AC */
MATCH void Fairy_FadeOutForWordPhrase(void) {
    UI_ModeSet(UI_MODE_FADE_OUT);
    g_CommuSubStep += 1;
}

/* func_801D50E4 */
MATCH void Fairy_StartWordPhraseBGM(void) {
    s32 selection_offset;
    u8  bgm;
    u8  state;

    if (WINDOW_EFFECT_BUSY()) {
        return;
    }
    bgm               = g_SaveData.snd_bgm_id;
    g_AreaDrawFlags   = 0;
    g_Commu02SavedBGM = bgm;
    selection_offset  = bgm * BGM_TRACK_SIZE;
    SND_SeqStop(g_SelectionSepSlots[selection_offset], g_SelectionSequences[selection_offset]);
    SND_BGMRequest(0x67);
    while (EMI_IsReady() == 0) {
        SYS_ThreadWait(1);
    }
    SND_BGMPlay(0x67, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
    state          = g_CommuStep;
    g_CommuSubStep = 0;
    g_CommuStep    = state + 1;
}

/* func_801D5194 */
MATCH void Fairy_UpdateWordPhraseShow(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event2Step1StepHandlers, g_CommuSubStep);
}

/* Deals a numbers board round: fills four per-digit rows of the board with the
 * message ids of the digits the round rolled, then picks the two digits the
 * round shows. */
/* func_801D51D0 */
MATCH void Fairy_RollWordPhrase(void) {
    u8* src;
    s32 i;
    s32 row;
    s32 value;
    u8  digit;
    u32 roll;
    s32 id;

    FAKE_STACK_PADS(u8, 0x20); /* FAKE: retail reserves 0x20 unused stack bytes. */

    g_Commu02Selection              = RANDOM_MASK(0x7);
    g_Commu02Scratch.words.count[0] = 0;
    g_Commu02Scratch.words.count[1] = 0;
    g_Commu02Scratch.words.count[2] = 0;
    g_Commu02Scratch.words.count[3] = 0;
    for (row = 0; row < 9; row++) {
        digit = g_WordPhraseLayouts[(s8)g_Commu02Selection][row];
        if (digit == 9) {
            break;
        }
        value = Fairy_RollWordIndex(g_WordPhraseRanges[digit][1]);
        for (;;) {
            for (i = 0; i < g_Commu02Scratch.words.count[digit]; i++) {
                if (g_Commu02Scratch.words.picked[digit * 10 + i] != (u8)value) {
                    break;
                }
            }
            if (i < g_Commu02Scratch.words.count[digit]) {
                break;
            }
            if (g_Commu02Scratch.words.count[digit] == 0) {
                break;
            }
            value++;
            if ((u8)value >= g_WordPhraseRanges[digit][1]) {
                value = 0;
            }
        }
        i                                                                               = 0;
        g_Commu02Scratch.words.picked[digit * 10 + g_Commu02Scratch.words.count[digit]] = value;
        g_Commu02Scratch.words.count[digit]++;

        id  = (u8)value + g_WordPhraseRanges[digit][0];
        src = MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, id + FAIRY_WORD_PHRASE_MESSAGE_BASE);
        for (; i < TEXT_VARIABLE_LENGTH; i++) {
            g_TextVariables[row][i] = *src;
            if (*src == STRING_END && src[-1] != STRING_SKIP && src[-1] != STRING_SKIP_ALT) {
                break;
            }
            src++;
        }
    }

    roll = RANDOM_MASK(0x7);
    for (digit = 0; digit < 3; digit++) {
        if (roll >= g_WordPhrasePatterns[digit][0]) {
            break;
        }
    }
    if ((s8)g_Commu02Selection == 6 && digit == 2) {
        digit = 3;
    } else if ((s8)g_Commu02Selection == 7 && digit == 3) {
        digit = 2;
    }

    if RANDOM_MASK (1) {
        row = 0;
        if (g_Commu02Scratch.words.count[g_WordPhrasePatterns[digit][1]] - 1 > 0) {
            do {
                if RANDOM_MASK (1) {
                    break;
                }
                row++;
            } while (row < g_Commu02Scratch.words.count[g_WordPhrasePatterns[digit][1]] - 1);
        }
        g_WordPhraseFirst = g_WordPhraseRanges[g_WordPhrasePatterns[digit][1]][0] +
                            g_Commu02Scratch.words.picked[g_WordPhrasePatterns[digit][1] * 10 + row];
    } else {
        g_WordPhraseFirst = g_WordPhraseRanges[g_WordPhrasePatterns[digit][1]][0] +
                            Fairy_RollWordIndex(g_WordPhraseRanges[g_WordPhrasePatterns[digit][1]][1]);
    }

    if (g_WordPhrasePatterns[digit][2] == 0xFF) {
        g_WordPhraseSecond = 0xFF;
    } else if RANDOM_MASK (1) {
        row = 0;
        if (g_Commu02Scratch.words.count[g_WordPhrasePatterns[digit][2]] - 1 > 0) {
            do {
                if RANDOM_MASK (1) {
                    break;
                }
                row++;
            } while (row < g_Commu02Scratch.words.count[g_WordPhrasePatterns[digit][2]] - 1);
        }
        g_WordPhraseSecond = g_WordPhraseRanges[g_WordPhrasePatterns[digit][2]][0] +
                             g_Commu02Scratch.words.picked[g_WordPhrasePatterns[digit][2] * 10 + row];
    } else {
        g_WordPhraseSecond = g_WordPhraseRanges[g_WordPhrasePatterns[digit][2]][0] +
                             Fairy_RollWordIndex(g_WordPhraseRanges[g_WordPhrasePatterns[digit][2]][1]);
    }

    g_Commu02Tick = 0;
    g_CommuSubStep += 1;
}

/* func_801D5788 */
MATCH void Fairy_RevealWordPhrase(void) {
    POLY_G4* g4;
    TILE*    tile;
    s32      c;
    s32      d;
    s32      t;
    s32      n;

    Fairy_DrawWordPhrase();
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_TOP, GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 0x140, 0));
    g4 = GFX_CURSOR(POLY_G4);
    SetPolyG4(g4);
    PSX_SET_SEMI_TRANSPARENT(g4);
    d      = 0x140;
    c      = g_Commu02Tick;
    g4->x0 = 0;
    g4->x1 = d;
    g4->x2 = 0;
    g4->x3 = d;
    setRGB0(g4, 0, 0, 0);
    setRGB1(g4, 0, 0, 0);
    setRGB2(g4, 0xFF, 0xFF, 0xFF);
    setRGB3(g4, 0xFF, 0xFF, 0xFF);
    g4->y0 = c;
    g4->y1 = c;
    c += 0x10;
    g4->y2 = c;
    g4->y3 = c;
    GFX_AddPrim(GFX_LAYER_TOP, sizeof(POLY_G4));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    t = g_Commu02Tick;
    setXY0(tile, 0, t + 0x10);
    setWH(tile, d, 0xE0 - t);
    setRGB0(tile, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_TOP, sizeof(TILE));
    n             = g_Commu02Tick;
    g_Commu02Tick = n + 1;
    if (g_PadStates[0].held != 0) {
        g_Commu02Tick = n + 3;
    }
    if (g_Commu02Tick >= 0xC8) {
        g_CommuSubStep += 1;
    }
}

/* func_801D5924 */
MATCH void Fairy_WaitWordPhraseKey(void) {
    Fairy_DrawWordPhrase();
    if (g_PadStates[0].pressed != 0) {
        UI_ModeSet(UI_MODE_FADE_OUT);
        g_CommuSubStep += 1;
    }
}

/* func_801D5978 */
MATCH void Fairy_RestoreWordPhraseBGM(void) {
    if (WINDOW_EFFECT_IDLE()) {
        SND_SeqStop(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot, g_BGMTracks[g_SaveData.snd_bgm_id].sequence);
        SND_BGMRequest(g_Commu02SavedBGM);
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1U);
        }
        SND_BGMPlay(g_Commu02SavedBGM, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
        UI_ModeSet(UI_MODE_FADE_IN);
        g_CommuSubStep += 1;
        return;
    }
    Fairy_DrawWordPhrase();
}

/* func_801D5A48 */
MATCH void Fairy_EndWordPhraseMessage(void) {
    if (WINDOW_EFFECT_IDLE()) {
        MESSAGE_START_WAIT(MSG_AREA175_CANNOT_HELP);
        g_CommuSubStep = 0;
        g_CommuStep += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/commu/shared/Fairy_EndCommuScene.inc.c"

/* func_801D5AD0 */
MATCH static s32 Fairy_RollWordIndex(s32 limit) {
    s32 roll;

    roll = RANDOM_MASK(0x7F);
    do {
    scan_loop:
        if ((roll & BYTE_MASK) >= (u32)(limit & BYTE_MASK)) {
            roll -= RANDOM_MASK(0xF);
            goto scan_loop;
        }
    } while (0);
    return roll & BYTE_MASK;
}

/* func_801D5B2C */
MATCH static void Fairy_DrawWordPhrase(void) {
    u8* src;
    u8  i;
    s32 j;

    g_UITextFormatBuffer[0] = 0x2A;
    i                       = 1;
    src                     = FAIRY_WORD_PHRASE_TEXT(g_WordPhraseFirst);
    while (*src != STRING_END) {
        g_UITextFormatBuffer[i] = *src;
        i++;
        if ((u8)(*src - STRING_SKIP) < 2) {
            src++;
            g_UITextFormatBuffer[i] = *src;
            i++;
        }
        src++;
    }
    if (g_WordPhraseSecond != 0xFF) {
        src = FAIRY_WORD_PHRASE_TEXT(g_WordPhraseSecond);
        while (*src != STRING_END) {
            g_UITextFormatBuffer[i] = *src;
            i++;
            if ((u8)(*src - STRING_SKIP) < 2) {
                src++;
                g_UITextFormatBuffer[i] = *src;
                i++;
            }
            src++;
        }
    }
    g_UITextFormatBuffer[i] = 0x2B;
    i++;
    g_UITextFormatBuffer[i] = STRING_SPACE;
    i++;
    for (j = 0; j < 5; j++) {
        g_UITextFormatBuffer[i] = g_FairySavedNames[g_FairyActiveActor[5]][j];
        i++;
    }
    g_UITextFormatBuffer[i] = STRING_END;
    UI_TextDraw(50, 30, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_UITextFormatBuffer);
    UI_TextDraw(50, 66, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FAIRY_WORD_TITLE_MESSAGE_BASE + (s8)g_Commu02Selection));
}

/* func_801D5D5C */
MATCH void Fairy_UpdateNickname(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event3StepHandlers, g_CommuStep);
}

/* func_801D5D98 */
MATCH void Fairy_StartEventMessage(void) {
    u8* state = &g_GameRequest;

    if (*state != GAME_REQUEST_MESSAGE) {
        UI_MessageStartArea(MSG_AREA175_ASK_NICKNAME_WHO);
        *state = GAME_REQUEST_MESSAGE;
        g_CommuStep += 1;
    }
}

/* func_801D5DF4 */
MATCH void Fairy_UpdateNameFairy(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event3Step1StepHandlers, g_CommuSubStep);
}

/* func_801D5E30 */
MATCH void Fairy_Confirm(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        g_Commu02Tick          = 4;
        g_Commu02Selection     = 0;
        g_Commu02HeaderMessage = 0xF0;
        g_CommuSubStep += 1;
    }
}

/* func_801D5E94 */
MATCH void Fairy_NameFairySlideIn(void) {
    s8 count;
    u8 check;

    count         = g_Commu02Tick - 1;
    g_Commu02Tick = count;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - ((count & BYTE_MASK) * 8)) & 0xFFF8, MENU_HEADER_WIDTH,
                       MENU_HEADER_HEIGHT, g_SaveData.window_style);
    Fairy_DrawFairyBox(0x44 - ((u8)g_Commu02Tick * 0x1E), 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
    Fairy_DrawFairyCountBar(0x4A, 0x64 - ((u8)g_Commu02Tick * 0x1E));
    check = g_Commu02Tick;
    if (check == 0) {
        g_CommuSubStep += 1;
    }
}

/* func_801D5F7C */
MATCH void Fairy_NameFairyPick(void) {
    s32 pressed;

    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        g_Commu02HeaderMessage = 0xF1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x04));
        g_Commu02ChoiceCursor = 0;
        g_CommuSubStep += 1;
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x06));
        g_CommuSubStep = 8;
    } else {
        pressed = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLleft | PADLright));
        if (pressed & HALF_MASK) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        }
        if (pressed & PADLleft) {
            g_Commu02Selection -= 1;
            if ((s8)g_Commu02Selection < 0) {
                g_Commu02Selection = Fairy_CountFairies() - 1;
            }
        } else if (pressed & PADLright) {
            g_Commu02Selection += 1;
            if ((s8)g_Commu02Selection >= (Fairy_CountFairies() & BYTE_MASK)) {
                g_Commu02Selection = 0;
            }
        }
    }
    Fairy_DrawHeaderMessage();
    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
    Fairy_DrawFairyCountBar(0x4A, 0x64);
    Fairy_DrawCursorTriangle(((s8)g_Commu02Selection * 8) + 0x55, 0x6D, 0);
}

/* func_801D6124 */
MATCH void Fairy_NameFairyAsk(void) {
    u16 cue;

    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_Commu02ChoiceCursor == 1) {
            cue = 0x104;
            goto play_cue;
        }
        g_Commu02HeaderMessage = MESSAGE_NONE;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x04));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_Commu02Tick = 0;
        g_CommuSubStep += 1;
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        cue = 0x106;
    play_cue:
        g_Commu02HeaderMessage = 0xF0;
        SND_SEPlay(cue);
        g_CommuSubStep -= 1;
    } else if (INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLleft | PADLright)) & HALF_MASK) {
        g_Commu02ChoiceCursor ^= 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    }
    if (g_Commu02HeaderMessage != MESSAGE_NONE) {
        Fairy_DrawHeaderMessage();
        if (g_Commu02HeaderMessage == 0xF1) {
            UI_CursorDraw(((s32)g_Commu02ChoiceCursor * 32 + 0xF4) & 0xFFFC, 21, 0);
        }
        Fairy_DrawFairyCountBar(0x4A, 0x64);
        Fairy_DrawCursorTriangle(((s8)g_Commu02Selection * 8) + 0x55, 0x6D, 1);
    }
    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
}

/* func_801D62C8 */
MATCH void Fairy_NameFairySlideOut(void) {
    s8 step;

    step          = g_Commu02Tick + 1;
    g_Commu02Tick = step;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - ((step & BYTE_MASK) * 8)) & 0xFFF8, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    Fairy_DrawFairyCountBar(0x4A, ((u8)g_Commu02Tick * 0x28) + 0x64);
    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
    if ((u8)g_Commu02Tick == 4) {
        g_Commu02Tick  = 5;
        g_CommuSubStep = 7;
    }
}

/* func_801D6390 */
MATCH void Fairy_NameFairyWaitPickAnswer(void) {
    u8 step;

    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_CommuChoicePrimary == 0) {
            step = 6;
        } else {
            g_Commu02Tick = 5;
            step          = 7;
        }
        g_CommuSubStep = step;
    }
    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
}

/* func_801D640C */
MATCH void Fairy_UpdateNameFairyConfirm(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event3Step1Sub6StepHandlers, g_CommuSubSubStep);
}

/* func_801D6448 */
MATCH void Fairy_NameFairyStartConfirm(void) {
    s32 i;

    Fairy_GenerateName();
    for (i = 0; i < 6; i++) {
        g_TextVariables[0][i] = g_Commu02Scratch.bytes[i];
    }
    MESSAGE_START_WAIT(MSG_AREA175_CONFIRM_NICKNAME);
    g_CommuSubSubStep++;
    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
}

/* func_801D64E0 */
MATCH void Fairy_NameFairyWaitConfirm(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_CommuChoiceSecondary != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
            g_Commu02Tick = 0;
            g_CommuSubSubStep += 1;
        } else {
            g_CommuSubSubStep = 0;
        }
    }
    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
}

/* func_801D6574 */
MATCH void Fairy_NameFairyApplyGenerated(void) {
    g_Commu02Tick = g_Commu02Tick + 1;
    Fairy_DrawFairyBox(0x44 - ((u8)g_Commu02Tick * 0x1E), 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
    if ((u8)g_Commu02Tick == 4) {
        Fairy_ApplyFairyName();
    }
}

/* func_801D65F8 */
MATCH void Fairy_UpdateNameFairyEntry(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event3Step1Sub7StepHandlers, g_CommuSubSubStep);
}

/* func_801D6634 */
MATCH void Fairy_NameFairyEntrySlideIn(void) {
    s32 i;
    u8* dest;
    u8(*tbl)[5];
    s32 letter;

    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection), 0);
    Fairy_DrawStatLegend(g_NameEntryPage, g_Commu02Tick * 30 + 0xB0, 0x2B);
    Fairy_DrawWindowFrame(0x12, g_Commu02Tick * 30 + 0x61, 0x24, 0x11);
    Fairy_DrawNameGrid(g_NameEntryPage, 0x18, g_Commu02Tick * 30 + 0x67, g_NameEntryColumn, g_NameEntryRow);
    g_Commu02Tick -= 1;
    if (g_Commu02Tick == 0) {
        tbl  = g_FairySavedNames;
        dest = g_Commu02Scratch.bytes;
        for (i = 0; i < 5; i++, dest++) {
            letter = tbl[Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK][i];
            if (letter == 0) {
                letter = 0xFF;
            } else {
                letter = tbl[Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK][i];
            }
            *dest = letter;
        }
        g_NameEntryPosition = 0;
        g_NameEntryColumn   = 0;
        g_NameEntryRow      = 0;
        g_NameEntryPage     = 2;
        g_CommuSubSubStep += 1;
    }
}

/* func_801D67F0 */
MATCH void Fairy_NameFairyEntryEdit(void) {
    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 1);
    UI_CursorDrawName((g_NameEntryPosition * 8) + 74, 66, 8, 0);
    Fairy_DrawStatLegend(g_NameEntryPage, 0xB0, 0x2B);
    Fairy_DrawWindowFrame(0x12, 0x61, 0x24, 0x11);
    Fairy_DrawNameGrid(g_NameEntryPage, 0x18, 0x67, g_NameEntryColumn, g_NameEntryRow);
    g_NameEntryDone = Fairy_UpdateNameEntry();
}

/* func_801D68AC */
MATCH void Fairy_NameFairyEntrySlideOut(void) {
    s32 i;

    g_Commu02Tick = g_Commu02Tick + 1;
    if (g_NameEntryDone != 0) {
        Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 1);
    } else {
        Fairy_DrawFairyBox(0x44 - (g_Commu02Tick * 0x1E), 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 1);
    }
    Fairy_DrawStatLegend(g_NameEntryPage, (g_Commu02Tick * 0x1E) + 0xB0, 0x2B);
    Fairy_DrawWindowFrame(0x12, (g_Commu02Tick * 0x1E) + 0x61, 0x24, 0x11);
    Fairy_DrawNameGrid(g_NameEntryPage, 0x18, (g_Commu02Tick * 0x1E) + 0x67, g_NameEntryColumn, g_NameEntryRow);
    if (g_Commu02Tick == 4) {
        if (g_NameEntryDone != 0) {
            if (g_Commu02Scratch.bytes[0] == 0) {
                for (i = 0; i < 5; i++) {
                    g_Commu02Scratch.bytes[i] = g_Fairies[Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK][i];
                }
            }
            MESSAGE_START_WAIT(MSG_AREA175_ASK_LIKE_NICKNAME);
            g_CommuSubSubStep += 1;
        } else {
            MESSAGE_START_WAIT(MSG_AREA175_BYE_SEE_YOU);
            g_CommuStep    = 4;
            g_CommuSubStep = 0;
        }
    }
}

/* func_801D6AC8 */
MATCH void Fairy_NameFairyWaitLike(void) {
    Fairy_DrawFairyBox(0x44, 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 1);
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_CommuChoiceSecondary == 0) {
            g_Commu02Tick = 0;
            g_CommuSubSubStep += 1;
            return;
        }
        g_Commu02Tick     = 4;
        g_CommuSubSubStep = 0;
    }
}

/* func_801D6B60 */
MATCH void Fairy_NameFairyApplyEntered(void) {
    g_Commu02Tick = g_Commu02Tick + 1;
    Fairy_DrawFairyBox(0x44 - ((u8)g_Commu02Tick * 0x1E), 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 1);
    if ((u8)g_Commu02Tick == 4) {
        Fairy_ApplyFairyName();
    }
}

/* func_801D6BE4 */
MATCH void Fairy_NameFairyQuit(void) {
    s8 step;

    step          = g_Commu02Tick + 1;
    g_Commu02Tick = step;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - ((step & BYTE_MASK) * 8)) & 0xFFF8, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    Fairy_DrawFairyBox(0x20 - ((u8)g_Commu02Tick * 0x1E), 0x32, Fairy_FindActiveJob(g_Commu02Selection) & BYTE_MASK, 0);
    Fairy_DrawFairyCountBar(0x4A, 0x64 - ((u8)g_Commu02Tick * 0x1E));
    if ((u8)g_Commu02Tick == 4) {
        MESSAGE_START_WAIT(MSG_AREA175_BYE_SEE_YOU);
        g_CommuStep    = 4;
        g_CommuSubStep = 0;
    }
}

/* func_801D6CDC */
MATCH void Fairy_UpdateNameMember(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event3Step2StepHandlers, g_CommuSubStep);
}

/* func_801D6D18 */
MATCH void Fairy_NameMemberSlideIn(void) {
    s32 drawn;
    u32 i;
    u8  step;

    drawn         = 0;
    step          = g_Commu02Tick - 1;
    g_Commu02Tick = step;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - step * 8) & 0xFFF8, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    for (i = 0; i < 7; i++) {
        if (g_SaveData.characters[i].party_flags & PARTY_FLAG_JOINED) {
            if ((drawn & 1) == 0) {
                Fairy_DrawMemberWindow(0x20 - g_Commu02Tick * 40, (((u8)drawn >> 1) * 0x38) + 0x2B, (u8)i, 0);
            } else {
                Fairy_DrawMemberWindow(g_Commu02Tick * 40 + 0xA8, (((u8)drawn >> 1) * 0x38) + 0x2B, (u8)i, 0);
            }
            drawn++;
        }
    }
    if (g_Commu02Tick == 0) {
        g_CommuSubStep += 1;
    }
}

/* func_801D6E70 */
MATCH void Fairy_SelectMember(void) {
    u16* pad;
    u16  pressed;
    u16  repeated;
    s32  limit;
    s16  last;
    s8   value;

    pad     = &g_PadStates[0].pressed;
    pressed = *pad;
    if ((pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        g_Commu02HeaderMessage = 0xF1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x04));
        g_Commu02ChoiceCursor = 0;
        g_CommuSubStep += 1;
    } else if ((pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x06));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_Commu02Tick  = 0;
        g_CommuSubStep = 8;
    } else {
        limit    = Fairy_CountJoinedMembers() - 1;
        repeated = INPUT_GetRepeatedButtons(*pad & INPUT_DIRECTIONAL);
        last     = limit;
        if (repeated != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        }
        if ((repeated & (PADLleft | PADLright)) != 0) {
            value = g_Commu02Selection;
            g_Commu02Selection ^= 1;
            if ((s8)g_Commu02Selection > (u8)last) {
                g_Commu02Selection = value;
            }
        } else if ((repeated & PADLup) != 0) {
            value              = g_Commu02Selection - 2;
            g_Commu02Selection = value;
            if (value < 0) {
                g_Commu02Selection = limit & (value | ~1);
            }
        } else if ((repeated & PADLdown) != 0) {
            value              = g_Commu02Selection + 2;
            g_Commu02Selection = value;
            if (value > ((u8)last & (value | 0xFE))) {
                g_Commu02Selection = value & 1;
            }
        }
    }
    Fairy_DrawMemberGrid();
    Fairy_DrawCursorFrame(((g_Commu02Selection & 1) * 0x88) + 0x20,
                          ((((s32)(g_Commu02Selection << 0x18) >> 0x19) * 0x38) + 0x2B) & HALF_MASK, 1, 6);
    Fairy_DrawHeaderMessage();
}

/* func_801D708C */
MATCH void Fairy_NameMemberAsk(void) {
    u16 cue;

    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_Commu02ChoiceCursor == 1) {
            cue = 0x104;
            goto play_cue;
        }
        g_Commu02HeaderMessage = MESSAGE_NONE;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x04));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_Commu02Tick = 0;
        g_CommuSubStep += 1;
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        cue = 0x106;
    play_cue:
        g_Commu02HeaderMessage = 0xF0;
        SND_SEPlay(cue);
        g_CommuSubStep -= 1;
    } else if (INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLleft | PADLright)) & HALF_MASK) {
        g_Commu02ChoiceCursor ^= 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    }
    if (g_Commu02HeaderMessage != MESSAGE_NONE) {
        Fairy_DrawHeaderMessage();
        if (g_Commu02HeaderMessage == 0xF1) {
            UI_CursorDraw(((s32)g_Commu02ChoiceCursor * 32 + 0xF4) & 0xFFFC, 21, 0);
        }
    }
    Fairy_DrawMemberGrid();
    Fairy_DrawCursorFrame(((g_Commu02Selection & 1) * 0x88) + 0x20,
                          ((((s32)(g_Commu02Selection << 0x18) >> 0x19) * 0x38) + 0x2B) & HALF_MASK, 0, 6);
}

/* Slides the joined members apart: the picked one eases into its grid cell, the rest slide out to the sides. */
/* func_801D7234 */
MATCH void Fairy_NameMemberSlideApart(void) {
    s32 drawn;
    s32 i;
    u8  step;
    u8  drawn_index;
    s32 remaining;
    s32 x;

    drawn         = 0;
    step          = g_Commu02Tick + 1;
    g_Commu02Tick = step;
    Menu_DrawHeaderBar(20, (0x10 - step * 8) & 0xFFF8, 280, 19, g_SaveData.window_style);
    for (i = 0; i < 7; i++) {
        if (g_SaveData.characters[i].party_flags & PARTY_FLAG_JOINED) {
            drawn_index = drawn;
            if (drawn_index != (s8)g_Commu02Selection) {
                if ((drawn & 1) == 0) {
                    Fairy_DrawMemberWindow(32 - g_Commu02Tick * 40, ((drawn_index >> 1) * 56) + 43, (u8)i, 0);
                } else {
                    Fairy_DrawMemberWindow(g_Commu02Tick * 40 + 168, ((drawn_index >> 1) * 56) + 43, (u8)i, 0);
                }
            } else {
                x         = (drawn & 1) * 34;
                remaining = 4 - g_Commu02Tick;
                Fairy_DrawMemberWindow((s16)(x * remaining + 32),
                                       (s16)((((drawn_index >> 1) * 14) & BYTE_MASK) * remaining + 43), (u8)i, 0);
            }
            drawn++;
        }
    }
    if (g_Commu02Tick == 4) {
        g_Commu02Tick  = 4;
        g_CommuSubStep = 7;
    }
}

/* func_801D73F8 */
MATCH void Fairy_NameMemberWaitPickAnswer(void) {
    u8 step;

    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_CommuChoicePrimary == 0) {
            step = 6;
        } else {
            g_Commu02Tick = 4;
            step          = 7;
        }
        g_CommuSubStep = step;
    }
    Fairy_DrawMemberWindow(0x20, 0x2B, Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 0);
}

/* func_801D7474 */
MATCH void Fairy_UpdateNameMemberConfirm(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event3Step2Sub6StepHandlers, g_CommuSubSubStep);
}

/* func_801D74B0 */
MATCH void Fairy_NameMemberStartConfirm(void) {
    s32 i;

    Fairy_GenerateName();
    for (i = 0; i < 6; i++) {
        g_TextVariables[0][i] = g_Commu02Scratch.bytes[i];
    }
    MESSAGE_START_WAIT(MSG_AREA175_CONFIRM_NICKNAME);
    g_CommuSubSubStep++;
    Fairy_DrawMemberWindow(0x20, 0x2B, Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 0);
}

/* func_801D7548 */
MATCH void Fairy_NameMemberWaitConfirm(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_CommuChoiceSecondary != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
            g_Commu02Tick = 0;
            g_CommuSubSubStep += 1;
        } else {
            g_CommuSubSubStep = 0;
        }
    }
    Fairy_DrawMemberWindow(0x20, 0x2B, Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 0);
}

/* func_801D75DC */
MATCH void Fairy_NameMemberApplyGenerated(void) {
    g_Commu02Tick = g_Commu02Tick + 1;
    Fairy_DrawMemberWindow(0x20 - ((u8)g_Commu02Tick * 0x28), 0x2B,
                           Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 0);
    if ((u8)g_Commu02Tick == 4) {
        Fairy_ApplyMemberName();
    }
}

/* func_801D7660 */
MATCH void Fairy_UpdateNameMemberEntry(void) {
    SYS_DISPATCH_BYTE(g_Commu02Event3Step2Sub7StepHandlers, g_CommuSubSubStep);
}

/* func_801D769C */
MATCH void Fairy_NameMemberEntrySlideIn(void) {
    s32        i;
    u8*        dest;
    Character* chars;
    s32        letter;

    g_Commu02Tick -= 1;
    Fairy_DrawMemberWindow(0x20, 0x2B, Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 0);
    Fairy_DrawStatLegend(g_NameEntryPage, g_Commu02Tick * 30 + 0xB0, 0x2B);
    Fairy_DrawWindowFrame(0x12, g_Commu02Tick * 30 + 0x61, 0x24, 0x11);
    Fairy_DrawNameGrid(g_NameEntryPage, 0x18, g_Commu02Tick * 30 + 0x67, g_NameEntryColumn, g_NameEntryRow);
    if (g_Commu02Tick == 0) {
        chars = g_SaveData.characters;
        dest  = g_Commu02Scratch.bytes;
        for (i = 0; i < 5; i++, dest++) {
            letter = chars[Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK].name[i];
            if (letter == 0) {
                letter = 0xFF;
            } else {
                letter = chars[Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK].name[i];
            }
            *dest = letter;
        }
        g_NameEntryPosition = 0;
        g_NameEntryColumn   = 0;
        g_NameEntryRow      = 0;
        g_NameEntryPage     = 2;
        g_CommuSubSubStep += 1;
    }
}

/* func_801D7878 */
MATCH void Fairy_NameMemberEntryEdit(void) {
    Fairy_DrawMemberWindow(0x20, 0x2B, Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 1);
    UI_CursorDrawName((g_NameEntryPosition * 8) + 91, 80, 8, 0);
    Fairy_DrawStatLegend(g_NameEntryPage, 0xB0, 0x2B);
    Fairy_DrawWindowFrame(0x12, 0x61, 0x24, 0x11);
    Fairy_DrawNameGrid(g_NameEntryPage, 0x18, 0x67, g_NameEntryColumn, g_NameEntryRow);
    g_NameEntryDone = Fairy_UpdateNameEntry();
}

/* func_801D7934 */
MATCH void Fairy_NameMemberEntrySlideOut(void) {
    s32 i;

    g_Commu02Tick = g_Commu02Tick + 1;
    if (g_NameEntryDone != 0) {
        Fairy_DrawMemberWindow(0x20, 0x2B, Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 1);
    } else {
        Fairy_DrawMemberWindow(0x20 - (g_Commu02Tick * 0x1E), 0x2B,
                               Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 1);
    }
    Fairy_DrawStatLegend(g_NameEntryPage, (g_Commu02Tick * 0x1E) + 0xB0, 0x2B);
    Fairy_DrawWindowFrame(0x12, (g_Commu02Tick * 0x1E) + 0x61, 0x24, 0x11);
    Fairy_DrawNameGrid(g_NameEntryPage, 0x18, (g_Commu02Tick * 0x1E) + 0x67, g_NameEntryColumn, g_NameEntryRow);
    if (g_Commu02Tick == 4) {
        if (g_NameEntryDone != 0) {
            if (g_Commu02Scratch.bytes[0] == 0) {
                for (i = 0; i < 5; i++) {
                    g_Commu02Scratch.bytes[i] =
                        g_DefaultMemberNames[Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK][i];
                }
            }
            MESSAGE_START_WAIT(MSG_AREA175_ASK_LIKE_NICKNAME);
            g_CommuSubSubStep += 1;
        } else {
            MESSAGE_START_WAIT(MSG_AREA175_BYE_SEE_YOU);
            g_CommuStep    = 4;
            g_CommuSubStep = 0;
        }
    }
}

/* func_801D7B50 */
MATCH void Fairy_NameMemberWaitLike(void) {
    Fairy_DrawMemberWindow(0x20, 0x2B, Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 1);
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        if (g_CommuChoiceSecondary == 0) {
            g_Commu02Tick = 0;
            g_CommuSubSubStep += 1;
            return;
        }
        g_Commu02Tick     = 4;
        g_CommuSubSubStep = 0;
    }
}

/* func_801D7BE8 */
MATCH void Fairy_NameMemberApplyEntered(void) {
    g_Commu02Tick = g_Commu02Tick + 1;
    Fairy_DrawMemberWindow(0x20 - ((u8)g_Commu02Tick * 0x1E), 0x2B,
                           Party_FindJoinedCharacter(g_Commu02Selection) & BYTE_MASK, 1);
    if ((u8)g_Commu02Tick == 4) {
        Fairy_ApplyMemberName();
    }
}

/* func_801D7C6C */
MATCH void Fairy_NameMemberSlideOutBye(void) {
    s32 drawn;
    u32 i;
    u8  step;

    drawn         = 0;
    step          = g_Commu02Tick + 1;
    g_Commu02Tick = step;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - step * 8) & 0xFFF8, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    for (i = 0; i < 7; i++) {
        if (g_SaveData.characters[i].party_flags & PARTY_FLAG_JOINED) {
            if ((drawn & 1) == 0) {
                Fairy_DrawMemberWindow(0x18 - g_Commu02Tick * 40, (((u8)drawn >> 1) * 0x38) + 0x30, (u8)i, 0);
            } else {
                Fairy_DrawMemberWindow(g_Commu02Tick * 40 + 0xA8, (((u8)drawn >> 1) * 0x38) + 0x30, (u8)i, 0);
            }
            drawn++;
        }
    }
    if (g_Commu02Tick == 4) {
        MESSAGE_START_WAIT(MSG_AREA175_BYE_SEE_YOU);
        g_CommuStep    = 4;
        g_CommuSubStep = 0;
    }
}

/* func_801D7DD4 */
MATCH void Fairy_StartEndMessage(void) {
    u8* state = &g_GameRequest;

    if (*state != GAME_REQUEST_MESSAGE && g_CommuSubStep == 0) {
        UI_MessageStartArea(MSG_AREA175_ASK_KEEP_NICKNAMING);
        *state = GAME_REQUEST_MESSAGE;
    }
}

/* func_801D7E30 */
MATCH void Fairy_EndNicknameScene(void) {
    COMMU_ADVANCE_STEP();
}

/* Shared code, placed here for link order. */
#include "overlays/commu/shared/Fairy_CountFairies.inc.c"

/* func_801D7EA0 */
MATCH u8 Fairy_FindActiveJob(u8 arg) {
    s32 active_count;
    s32 i;

    active_count = 0;
    for (i = 0; i < FAIRY_JOB_COUNT; i++) {
        if (g_SaveData.fairy_jobs[i].active != 0) {
            if ((active_count & BYTE_MASK) == arg) {
                return (u8)i;
            }
            active_count++;
        }
    }
    return 0xFF;
}

/* Shared code, placed here for link order. */
#include "overlays/commu/shared/Commu_CellGrid.inc.c"

/* func_801D7EF0 */
MATCH static void Fairy_DrawFairySlotRow(s16 x, s16 y) {
    s32 i;
    s32 offset;

    COMMU_DRAW_CELL_GRID(Fairy_DrawCellSprite, 0x16, 20, 2, 6);
}

/* func_801D8058 */
MATCH static void Fairy_DrawFairyCountBar(s32 left, s32 top) {
    s32 i;
    s32 count;
    s32 x;
    s32 y;
    s16 base_x;
    s32 grid_x;
    s32 y_fixed;
    s32 n;
    FAKE_STACK_PADS(u8, 8); /* FAKE: retail reserves 8 unused stack bytes; without them 14 rows (frame 0x30). */

    x      = left;
    y      = top;
    base_x = x;
    UI_WindowDraw(base_x, y, 172, 26, UI_WINDOW_OPEN_TOP_LEFT, g_SaveData.window_style);
    i      = 0;
    grid_x = TO_COORD(x);
    Fairy_DrawFairySlotRow(FIX_INT(grid_x), y);
    count = Fairy_CountFairies() & BYTE_MASK;
    if (count > 0) {
        y_fixed = TO_COORD(y + 9);
        n       = count;
        grid_x  = 7;
        do {
            Fairy_DrawCellSprite((s16)(base_x + grid_x), FIX_INT(y_fixed), 1);
            i++;
            grid_x += 8;
        } while (i < n);
    }
}

/* func_801D812C */
MATCH static void Fairy_DrawHeaderMessage(void) {
    u16 index;

    Menu_DrawHeaderBar(MENU_HEADER_X, 0x10, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
    index = g_Commu02HeaderMessage;
    if (index != 0xFFFF) {
        UI_TextDraw(27, 19, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, index));
    }
}

/* func_801D81A4 */
MATCH static void Fairy_DrawStatSlots(s16 x, s16 y) {
    s32 i;
    s32 offset;

    COMMU_DRAW_CELL_GRID(Fairy_DrawCellSprite, 0x22, 7, 4, 6);
}

/* Draws the box of one fairy: its name, or a fixed label in the other mode, and four channel bars. */
/* func_801D830C */
MATCH static void Fairy_DrawFairyBox(s32 x, s32 y, u8 fairy_id, u8 mode) {
    TILE* tile;
    s16   tile_x;
    s16   tile_y;
    s32   row;
    u8*   style;
    u16   left;
    u16   top;
    u32   offset;
    u8*   names;

    left  = x;
    top   = y;
    style = &g_SaveData.window_style;
    UI_WindowDraw(left, top, 72, 38, UI_WINDOW_OPEN_TOP_LEFT, style[0]);
    Fairy_DrawStatSlots(x, y);
    if (mode == 0) {
        offset = fairy_id * 5;
        names  = style + 0xE96;
        UI_TextDraw(x + 6, y + 4, UI_TEXT_NORMAL, 5, &names[offset]);
    } else {
        UI_TextDraw(x + 6, y + 4, UI_TEXT_NORMAL, 5, g_Commu02Scratch.bytes);
    }
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    tile_x = left + 6;
    tile_y = top + 0x12;
    setXY0(tile, tile_x, tile_y);
    setWH(tile, 0x3C, 0x10);
    setRGB0(tile, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
    row = fairy_id & BYTE_MASK;
    Fairy_DrawStatBar(tile_x, tile_y, g_Fairies[row][5] * 12, 0);
    Fairy_DrawStatBar(tile_x, top + 0x16, g_Fairies[row][6] * 12, 1);
    Fairy_DrawStatBar(tile_x, top + 0x1A, g_Fairies[row][7] * 12, 2);
    Fairy_DrawStatBar(tile_x, top + 0x1E, g_Fairies[row][8] * 12, 3);
}

/* Draws one channel bar of a fairy box: two shaded bands in the channel colour. */
/* func_801D851C */
MATCH static void Fairy_DrawStatBar(s16 x, s16 y, s32 width, u8 index) {
    u8       colors[FAIRY_STAT_COUNT][VEC3_AXIS_COUNT];
    POLY_G4* prim;
    u8*      color;
    s16      middle;

    memcpy(colors, g_FairyStatBarColors, sizeof(colors));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    prim->x0 = x;
    prim->x1 = x + width;
    prim->y0 = y;
    prim->y2 = y + 2;
    prim->y1 = y;
    prim->x2 = prim->x0;
    middle   = y + 2;
    prim->y3 = middle;
    prim->x3 = prim->x1;
    color    = colors[index];
    setRGB2(prim, color[0] << 7, color[1] << 7, color[2] << 7);
    setRGB0(prim, prim->r2 >> 2, prim->g2 >> 2, prim->b2 >> 2);
    setRGB3(prim, prim->r2, prim->g2, prim->b2);
    setRGB1(prim, prim->r0, prim->g0, prim->b0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    setXY0(prim, x, middle);
    prim->x1 = x + width;
    prim->y1 = middle;
    prim->x2 = prim->x0;
    prim->y2 = y + 4;
    prim->x3 = prim->x1;
    prim->y3 = y + 4;
    setRGB0(prim, color[0] << 7, color[1] << 7, color[2] << 7);
    setRGB2(prim, prim->r0 >> 2, prim->g0 >> 2, prim->b0 >> 2);
    setRGB1(prim, prim->r0, prim->g0, prim->b0);
    setRGB3(prim, prim->r2, prim->g2, prim->b2);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
}

/* func_801D875C */
MATCH static void Fairy_DrawCellSprite(s32 x_in, s32 y_in, s32 index) {
    s16   x = x_in;
    s16   y = y_in;
    s32   tpage;
    SPRT* sprt;
    u8    slot;

    slot  = index;
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256);
    GFX_ADD_DRAW_MODE(tpage);
    sprt = GFX_CURSOR(SPRT);
    SetSprt(sprt);
    setXY0(sprt, x, y);
    setUV0(sprt, g_FairyCellSprites[slot][0], g_FairyCellSprites[slot][1]);
    setWH(sprt, g_FairyCellSprites[slot][2], g_FairyCellSprites[slot][3]);
    sprt->clut = getClut(g_FairyCellSprites[slot][4], g_FairyCellSprites[slot][5] + 0x1E0);
    PSX_SET_NEUTRAL_RGB(sprt);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D88A4 */
MATCH static void Fairy_DrawCursorTriangle(s32 x, s32 y, s32 bright) {
    POLY_F3* poly;
    u8       color;

    COMMU_DRAW_CURSOR_TRIANGLE(x, y, bright);
}

/* Fills g_Commu02Scratch with a name built from one random half of each of the two name tables in the loaded text bank. */
/* func_801D8968 */
MATCH static void Fairy_GenerateName(void) {
    u8  count;
    s32 i;
    u8* src;
    u8* dest;

    count = 0;
    i     = 5;
    dest  = &g_Commu02Scratch.bytes[i];
    do {
        *dest = 0;
        i -= 1;
        dest -= 1;
    } while (i >= 0);

    src = MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FAIRY_NAME_FIRST_HALF_INDEX + RANDOM_MASK(0x3F));
    for (;;) {
        u8 ch;

        ch = *src;
        if (ch == 0) {
            break;
        }
        g_Commu02Scratch.bytes[count] = ch;
        count++;
        src++;
    }

    src = MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, FAIRY_NAME_SECOND_HALF_INDEX + RANDOM_MASK(0x3F));
    for (;;) {
        u8 ch;

        ch = *src;
        if (ch == 0) {
            break;
        }
        g_Commu02Scratch.bytes[count] = ch;
        count++;
        src++;
    }
}

#include "shared/Menu_DrawHeaderBar.inc.c"
