#include "commu02_08.h"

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
