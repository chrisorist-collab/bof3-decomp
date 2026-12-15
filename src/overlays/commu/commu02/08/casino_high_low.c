#include "commu02_08.h"

/* The commu02 overlay entry: the shared commu step byte selects the handler. */
/* func_801D0C50 */
MATCH static void FairyCasino_UpdateHighLow(void) {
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
    FairyCasino_DrawZennyWindow(0x6E - ((count & BYTE_MASK) * 0x28), 0x48);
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
