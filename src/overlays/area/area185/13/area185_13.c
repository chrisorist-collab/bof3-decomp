/* area185: one source file; the bytes show no boundary inside this image. */
#include "area185_13.h"

#define AREA185_EXITS_BYTES          84
#define AREA185_SETUP_STREAM_BYTES   376
#define AREA185_SCRIPT_0_BYTES       12
#define AREA185_SCRIPTS_COUNT        1
#define AREA185_SETUP_CHAIN_0_BYTES  36
#define AREA185_SETUP_CHAIN_1_BYTES  12
#define AREA185_SETUP_CHAIN_2_BYTES  12
#define AREA185_SETUP_CHAIN_3_BYTES  12
#define AREA185_SETUP_CHAIN_4_BYTES  12
#define AREA185_SETUP_CHAIN_5_BYTES  12
#define AREA185_SETUP_CHAIN_6_BYTES  12
#define AREA185_SETUP_CHAIN_7_BYTES  12
#define AREA185_SETUP_CHAIN_8_BYTES  12
#define AREA185_SETUP_CHAIN_9_BYTES  12
#define AREA185_SETUP_CHAIN_10_BYTES 12
#define AREA185_SETUP_CHAIN_11_BYTES 12
#define AREA185_SETUP_LISTS_COUNT    12
#define AREA185_STEPS_COUNT          31

#include "overlays/area/shared/Fairy_Answers.inc.c"

#include "overlays/area/shared/Area_FairyVillageDisarmReturn.inc.c"

/* func_801F3328 */
#include "overlays/area/shared/Area_QueueSelectEffect.inc.c"

#include "overlays/area/shared/Area_FairyVillageCells.inc.c"

/* func_801F3474 */
MATCH void Area_FairyVillageDrawFountain(void) {
    TILE_1* tile;
    s32     i;
    s32     j;
    s32     mode;
    s32     value;
    s32     angle;
    s32     p;
    s32     flag;

    g_ScratchPad.screen[0] = -0x3100;
    g_ScratchPad.screen[1] = -0x3A00;

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, mode, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));

    for (i = 0; i < 32; i++) {
        for (j = 0; j < 8; j++) {
            tile = GFX_CURSOR(TILE_1);
            SetTile1(tile);
            PSX_SET_SEMI_TRANSPARENT(tile);
            value = (0x17F - ((i << 3) + (g_FrameCount & 0x7))) >> 1;
            setRGB0(tile, value / 4, value / 4, value);

            angle = 256 + j * ANGLE_45;
            g_ScratchPadVectors[0].vx =
                g_ScratchPad.screen[0] + (((rsin(angle) * ((i << 4) + (g_FrameCount & 0xF)) * 5)) >> 16);
            g_ScratchPadVectors[0].vy =
                g_ScratchPad.screen[1] + (((rcos(angle) * ((i << 4) + (g_FrameCount & 0xF)) * 5)) >> 16);
            g_ScratchPadVectors[0].vz = -0x340 - (rsin(((i << 4) + (g_FrameCount & 0xF)) * 5) >> 5);
            RotTransPers(g_ScratchPadVectors, (s32*)&tile->x0, (s32*)&p, (s32*)&flag);

            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(TILE_1));
        }
    }

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_SET_DRAW_MODE(mode);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

u8 g_AreaExits[AREA185_EXITS_BYTES] = {
    52, 10, 185, 0,  128, 45, 0, 96, 0,  2,   1, 0, 45, 97,  185, 0,  128, 52, 0, 11, 0,  2,   5, 0, 41, 11, 185, 0, 0,
    22, 0,  82,  1,  2,   7,  0, 23, 81, 185, 0, 0, 42, 128, 11,  1,  3,   3,  0, 8,  81, 185, 0, 0, 70, 0,  77,  1, 3,
    7,  0,  71,  76, 185, 0,  0, 9,  0,  82,  1, 3, 3,  0,   63,  25, 87,  0,  0, 38, 0,  38,  0, 2, 4,  0};

u8 g_AreaSetupStream[AREA185_SETUP_STREAM_BYTES] = {
    241, 14,  7,  19,  1,   135, 0,  3,   3,  0,   49,  0,   12,  6,   0, 0, 0, 0,  0,  19, 1,  136, 0, 3,
    3,   0,   49, 0,   12,  6,   0,  0,   0,  0,   0,   19,  1,   135, 0, 3, 3, 0,  49, 0,  12, 6,   0, 0,
    0,   0,   0,  19,  1,   136, 0,  3,   3,  0,   49,  0,   12,  6,   0, 0, 0, 0,  0,  19, 1,  135, 0, 3,
    3,   0,   49, 0,   12,  6,   0,  0,   0,  0,   0,   19,  1,   136, 0, 3, 3, 0,  49, 0,  12, 6,   0, 0,
    0,   0,   0,  19,  1,   135, 0,  3,   3,  0,   49,  0,   12,  6,   0, 0, 0, 0,  0,  19, 1,  136, 0, 3,
    3,   0,   49, 0,   12,  6,   0,  0,   0,  0,   0,   19,  1,   135, 0, 3, 3, 0,  49, 0,  12, 6,   0, 0,
    0,   0,   0,  19,  1,   136, 0,  3,   3,  0,   49,  0,   12,  6,   0, 0, 0, 0,  0,  19, 1,  135, 0, 3,
    3,   0,   49, 0,   12,  6,   0,  0,   0,  0,   0,   19,  1,   136, 0, 3, 3, 0,  49, 0,  12, 6,   0, 0,
    0,   0,   0,  19,  1,   135, 0,  3,   3,  0,   49,  0,   12,  6,   0, 0, 0, 0,  0,  19, 1,  136, 0, 3,
    3,   0,   49, 0,   12,  6,   0,  0,   0,  0,   0,   19,  1,   135, 0, 3, 3, 0,  49, 0,  12, 6,   0, 0,
    0,   0,   0,  19,  1,   136, 0,  3,   3,  0,   49,  0,   12,  6,   0, 0, 0, 0,  0,  19, 1,  135, 0, 3,
    3,   0,   49, 0,   12,  6,   0,  0,   0,  0,   0,   19,  1,   136, 0, 3, 3, 0,  49, 0,  12, 6,   0, 0,
    0,   0,   0,  19,  1,   135, 0,  3,   3,  0,   49,  0,   12,  6,   0, 0, 0, 0,  0,  19, 1,  136, 0, 3,
    3,   0,   49, 0,   12,  6,   0,  0,   0,  0,   0,   21,  1,   134, 0, 3, 3, 0,  49, 0,  12, 6,   0, 0,
    0,   192, 0,  254, 241, 9,   1,  240, 8,  0,   3,   1,   134, 0,   3, 3, 0, 39, 0,  38, 4,  2,   0, 129,
    0,   0,   0,  224, 24,  0,   30, 0,   12, 103, 254, 254, 255, 0,   0, 0};

u8 g_AreaScript0[AREA185_SCRIPT_0_BYTES] = {222, 0, 10, 0, 222, 1, 1, 64, 0, 0, 0, 0};

u8* g_AreaScripts[AREA185_SCRIPTS_COUNT] = {g_AreaScript0};

u8 g_AreaSetupChain0[AREA185_SETUP_CHAIN_0_BYTES] = {240, 1,   175, 240, 12,  149, 208, 0,   0, 207, 208, 8,
                                                     128, 2,   253, 208, 0,   255, 255, 208, 8, 128, 64,  254,
                                                     253, 208, 0,   0,   207, 208, 8,   128, 2, 254, 255, 0};

u8 g_AreaSetupChain1[AREA185_SETUP_CHAIN_1_BYTES] = {208, 0, 255, 255, 208, 8, 128, 3, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA185_SETUP_CHAIN_2_BYTES] = {208, 0, 255, 255, 208, 8, 128, 4, 255, 0, 0, 0};

u8 g_AreaSetupChain3[AREA185_SETUP_CHAIN_3_BYTES] = {208, 0, 255, 255, 208, 8, 128, 5, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA185_SETUP_CHAIN_4_BYTES] = {208, 0, 255, 255, 208, 8, 128, 6, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA185_SETUP_CHAIN_5_BYTES] = {208, 0, 0, 109, 208, 8, 128, 7, 255, 0, 0, 0};

u8 g_AreaSetupChain6[AREA185_SETUP_CHAIN_6_BYTES] = {208, 0, 0, 109, 208, 8, 128, 8, 255, 0, 0, 0};

u8 g_AreaSetupChain7[AREA185_SETUP_CHAIN_7_BYTES] = {208, 0, 0, 237, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain8[AREA185_SETUP_CHAIN_8_BYTES] = {208, 0, 0, 199, 208, 8, 128, 10, 255, 0, 0, 0};

u8 g_AreaSetupChain9[AREA185_SETUP_CHAIN_9_BYTES] = {208, 0, 0, 89, 208, 8, 128, 11, 255, 0, 0, 0};

u8 g_AreaSetupChain10[AREA185_SETUP_CHAIN_10_BYTES] = {208, 0, 255, 255, 208, 8, 128, 12, 255, 0, 0, 0};

u8 g_AreaSetupChain11[AREA185_SETUP_CHAIN_11_BYTES] = {208, 0, 2, 160, 208, 8, 128, 62, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA185_SETUP_LISTS_COUNT] = {
    g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2, g_AreaSetupChain3, g_AreaSetupChain4,  g_AreaSetupChain5,
    g_AreaSetupChain6, g_AreaSetupChain7, g_AreaSetupChain8, g_AreaSetupChain9, g_AreaSetupChain10, g_AreaSetupChain11};

PORT(const)
Callback g_AreaSteps[AREA185_STEPS_COUNT] = {Fairy_AnswerWaitForNightfall,
                                             Fairy_AnswerReplayScene,
                                             FairyMusician_AnswerPlaySongs,
                                             FairyCopyShop_AnswerGiveItem,
                                             FairyCopyShop_AnswerConfirmItem,
                                             FairyCopyShop_AnswerChooseOther,
                                             FairyCasino_AnswerPlayGames,
                                             FairyCasino_AnswerHighLowRulesKnown,
                                             FairyCasino_AnswerHighLowRulesUnderstood,
                                             FairyCasino_AnswerHighLowKeepPlaying,
                                             FairyCasino_AnswerGameChoice,
                                             FairyCasino_AnswerNumbersRulesNeeded,
                                             FairyCasino_AnswerNumbersRulesUnderstood,
                                             FairyCasino_AnswerNumbersGiveUp,
                                             FairyCasino_AnswerNumbersPlayAgain,
                                             FairyCasino_AnswerPickNumbersInvite,
                                             FairyCasino_AnswerPickNumbersRulesRemembered,
                                             FairyCasino_AnswerPickNumbersRulesUnderstood,
                                             FairyCasino_AnswerPickNumbersTryAgain,
                                             FairyFortuneTeller_AnswerPreviousLifeName,
                                             FairyCasino_AnswerHighLowPlayAgain,
                                             FairyNickname_AnswerHelpNicknames,
                                             FairyNickname_AnswerWhoGivesNicknames,
                                             FairyNickname_AnswerThinkNewNickname,
                                             FairyNickname_AnswerLikeNickname,
                                             FairyNickname_AnswerKeepMakingNicknames,
                                             Fairy_AnswerKnowsWhatToDo,
                                             UI_MessageAnswerSet,
                                             FairySinger_AnswerHearSong,
                                             Area_QueueSelectEffect,
                                             Area_PinActorToScrollX};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSetupChain0,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       6,
                       0,
                       16,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[29],
                       Area_FairyVillageResetReturn};
