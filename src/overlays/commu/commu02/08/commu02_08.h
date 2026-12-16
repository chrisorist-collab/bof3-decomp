#ifndef OVERLAY_ETC_COMMU02_08_H
#define OVERLAY_ETC_COMMU02_08_H

/* The etc/commu02/08 overlay's local declarations. Only this image
 * includes the file. */

#include "shared/etc.h"
#include "audio/bgm.h"
#include "platform/platform.h"

#define FAIRY_WORD_TITLE_MESSAGE_BASE  227
#define FAIRY_WORD_PHRASE_MESSAGE_BASE 256
#define FAIRY_WORD_PHRASE_TEXT(idx)                                                                     \
    ((u8*)AREA_MESSAGE_TABLE + MEM(u16, PSX_ARENA_TEXT + (FAIRY_WORD_PHRASE_MESSAGE_BASE + (idx)) * 2))

/* g_EmiOverlayHeader */
/* D_801DAAA8 */
extern u8 g_NameEntryPage;
/* Entries of the handler tables. */
#define COMMU02_EVENT0_STEP_COUNT       3
#define COMMU02_EVENT0_STEP0_COUNT      2
#define COMMU02_EVENT0_STEP1_COUNT      13
#define COMMU02_EVENT0_STEP1_SUB2_COUNT 3
#define COMMU02_EVENT0_STEP1_SUB3_COUNT 5
#define COMMU02_EVENT1_STEP_COUNT       3
#define COMMU02_EVENT1_STEP0_COUNT      4
#define COMMU02_EVENT1_STEP1_COUNT      9
#define COMMU02_EVENT1_STEP1_SUB0_COUNT 2
#define COMMU02_EVENT2_STEP_COUNT       3
#define COMMU02_EVENT2_STEP0_COUNT      2
#define COMMU02_EVENT2_STEP1_COUNT      5
#define COMMU02_EVENT3_STEP_COUNT       5
#define COMMU02_EVENT3_STEP1_COUNT      9
#define COMMU02_EVENT3_STEP1_SUB6_COUNT 3
#define COMMU02_EVENT3_STEP1_SUB7_COUNT 5
#define COMMU02_EVENT3_STEP2_COUNT      9
#define COMMU02_EVENT3_STEP2_SUB6_COUNT 3
#define COMMU02_EVENT3_STEP2_SUB7_COUNT 5
#define CASINO_FMT_SHORT_LENGTH         4
#define CASINO_FMT_LONG_LENGTH          8
#define CASINO_STAT_COLOR_BYTES         12
#define NAME_ENTRY_TAG_BYTES            20
#define NAME_ENTRY_PAGE_COUNT           3
#define NAME_ENTRY_ROW_COUNT            8
#define NAME_ENTRY_COL_COUNT            12
#define CASINO_PAYOUT_SET_COUNT         2
#define CASINO_STREAK_COUNT             8
#define CASINO_COLUMN_COUNT             3
#define CASINO_COLUMN_LABEL_LENGTH      4
#define CASINO_FRAME_PIECE_BYTES        72
#define CASINO_LABEL_LENGTH             4
#define CASINO_PRIZE_ENTRY_COUNT        48
#define CASINO_PRIZE_FIELD_COUNT        2
#define WORD_PHRASE_LAYOUT_COUNT        8
#define WORD_PHRASE_SLOT_COUNT          9
#define WORD_PHRASE_CAT_COUNT           4
#define WORD_PHRASE_RANGE_FIELDS        2
#define WORD_PHRASE_PATTERN_COUNT       4
#define WORD_PHRASE_PATTERN_FIELDS      3
#define FAIRY_CELL_SPRITE_COUNT         14
#define FAIRY_CELL_SPRITE_BYTES         6
#define NAME_ENTRY_LEGEND_COUNT         8
#define NAME_ENTRY_LEGEND_SHORT_LENGTH  4
#define NAME_ENTRY_LEGEND_LONG_LENGTH   8
#define PARTY_DEFAULT_MEMBER_COUNT      7
#define HIGH_LOW_GUESS_COUNT            10
#define COMMU02_PORTRAIT_ATLAS_BYTES    308
#define COMMU02_SCRATCH_BYTES           0x2C
#define WORD_PHRASE_PICKED_COUNT        10
#define COMMU02_SCRATCH_GAP_BYTES       4

/* D_801DABCC */
extern Callback g_Commu02Event0StepHandlers[COMMU02_EVENT0_STEP_COUNT];
/* D_801DABD8 */
extern Callback g_Commu02Event0Step0StepHandlers[COMMU02_EVENT0_STEP0_COUNT];
/* D_801DABE0 */
extern Callback g_Commu02Event0Step1StepHandlers[COMMU02_EVENT0_STEP1_COUNT];
/* D_801DAC14 */
extern Callback g_Commu02Event0Step1Sub2StepHandlers[COMMU02_EVENT0_STEP1_SUB2_COUNT];
/* D_801DAC20 */
extern Callback g_Commu02Event0Step1Sub3StepHandlers[COMMU02_EVENT0_STEP1_SUB3_COUNT];
/* D_801DACB8 */
extern Callback g_Commu02Event1StepHandlers[COMMU02_EVENT1_STEP_COUNT];
/* D_801DACC4 */
extern Callback g_Commu02Event1Step0StepHandlers[COMMU02_EVENT1_STEP0_COUNT];
/* D_801DACD4 */
extern Callback g_Commu02Event1Step1StepHandlers[COMMU02_EVENT1_STEP1_COUNT];
/* D_801DACF8 */
extern Callback g_Commu02Event1Step1Sub0StepHandlers[COMMU02_EVENT1_STEP1_SUB0_COUNT];
/* D_801DAD68 */
extern PORT(const) Callback g_Commu02Event2StepHandlers[COMMU02_EVENT2_STEP_COUNT];
/* D_801DAD74 */
extern PORT(const) Callback g_Commu02Event2Step0StepHandlers[COMMU02_EVENT2_STEP0_COUNT];
/* D_801DAD7C */
extern PORT(const) Callback g_Commu02Event2Step1StepHandlers[COMMU02_EVENT2_STEP1_COUNT];
/* D_801DADEC */
extern PORT(const) Callback g_Commu02Event3StepHandlers[COMMU02_EVENT3_STEP_COUNT];
/* D_801DAE00 */
extern PORT(const) Callback g_Commu02Event3Step1StepHandlers[COMMU02_EVENT3_STEP1_COUNT];
/* D_801DAE24 */
extern Callback g_Commu02Event3Step1Sub6StepHandlers[COMMU02_EVENT3_STEP1_SUB6_COUNT];
/* D_801DAE30 */
extern Callback g_Commu02Event3Step1Sub7StepHandlers[COMMU02_EVENT3_STEP1_SUB7_COUNT];
/* D_801DAE44 */
extern Callback g_Commu02Event3Step2StepHandlers[COMMU02_EVENT3_STEP2_COUNT];
/* D_801DAE68 */
extern Callback g_Commu02Event3Step2Sub6StepHandlers[COMMU02_EVENT3_STEP2_SUB6_COUNT];
extern u8       g_MenuPortraitAtlas[COMMU02_PORTRAIT_ATLAS_BYTES];
/* D_801D0C04 */
extern char     g_CasinoFormat7d[CASINO_FMT_SHORT_LENGTH];
/* D_801D0C08 */
extern char     g_CasinoFormat02d[CASINO_FMT_LONG_LENGTH];
/* D_801D0C10 */
extern char     g_CasinoFormat03d[CASINO_FMT_LONG_LENGTH];
/* D_801D0C18 */
extern char     g_CasinoFormat04d[CASINO_FMT_LONG_LENGTH];
/* D_801D0C20 */
extern char     g_CasinoFormatInt[CASINO_FMT_SHORT_LENGTH];
/* D_801D0C24 */
extern char     g_CasinoFormat3d[CASINO_FMT_LONG_LENGTH];
/* D_801D0C2C */
extern char     g_CasinoDashGlyph[CASINO_FMT_SHORT_LENGTH];
/* D_801D0C30 */
extern u8       g_FairyStatBarColors[CASINO_STAT_COLOR_BYTES];
/* D_801D0C3C */
extern u8       g_NameEntryTagLabels[NAME_ENTRY_TAG_BYTES];
/* D_801DAAAC */
extern u8       g_NameEntryGrid[NAME_ENTRY_PAGE_COUNT][NAME_ENTRY_ROW_COUNT]
                               [NAME_ENTRY_COL_COUNT]; /* name entry grid: pages of 8 rows by 12 cells */
/* D_801DAC34 */
extern u16      g_CasinoHighLowMultipliers[CASINO_PAYOUT_SET_COUNT][CASINO_STREAK_COUNT];
/* The three 4-byte column labels drawn by FairyCasino_DrawColumnPanel. */
/* D_801DAC54 */
extern u8       g_CasinoColumnLabels[CASINO_COLUMN_COUNT][CASINO_COLUMN_LABEL_LENGTH];
/* D_801DAC60 */
extern u8       g_CasinoFramePieces[CASINO_FRAME_PIECE_BYTES];
/* D_801DACA8 */
extern u8       g_CasinoCashLabel[CASINO_LABEL_LENGTH];
/* D_801DACAC */
extern u8       g_CasinoZennyGlyph[CASINO_LABEL_LENGTH];
/* D_801DACB0 */
extern u8       g_CasinoPotLabel[CASINO_LABEL_LENGTH];
/* D_801DACB4 */
extern u8       g_CasinoPotZennyGlyph[CASINO_LABEL_LENGTH];
/* D_801DAD00 */
extern u8       g_CasinoNumbersPrizes[CASINO_PRIZE_ENTRY_COUNT][CASINO_PRIZE_FIELD_COUNT];
/* D_801DAD60 */
extern u8       g_CasinoBlankGuess[CASINO_LABEL_LENGTH];
/* D_801DAD64 */
extern u8       g_CasinoBlankScore[CASINO_LABEL_LENGTH];
/* The eight board layouts: up to nine digit rows each, a 9 ends the layout. */
/* D_801DAD90 */
extern u8       g_WordPhraseLayouts[WORD_PHRASE_LAYOUT_COUNT][WORD_PHRASE_SLOT_COUNT];
/* The word-phrase categories: a message-run base byte then the limit the round picks under. */
/* D_801DADD8 */
extern u8       g_WordPhraseRanges[WORD_PHRASE_CAT_COUNT][WORD_PHRASE_RANGE_FIELDS];
/* The four word-phrase patterns: weight, then the two category indices (0xFF means one word). */
/* D_801DADE0 */
extern u8       g_WordPhrasePatterns[WORD_PHRASE_PATTERN_COUNT][WORD_PHRASE_PATTERN_FIELDS];

/* D_801DAE74 */
extern Callback  g_Commu02Event3Step2Sub7StepHandlers[COMMU02_EVENT3_STEP2_SUB7_COUNT];
/* D_801DAE88 */
extern u8        g_FairyCellSprites[FAIRY_CELL_SPRITE_COUNT][FAIRY_CELL_SPRITE_BYTES];
/* D_801DB038 */
extern const u8* g_NameEntryLegendLabels[NAME_ENTRY_LEGEND_COUNT];
/* D_801DB054 */
extern const u8* volatile g_NameEntryDotLeader;
/* D_801DB058 */
extern u8  g_DefaultMemberNames[PARTY_DEFAULT_MEMBER_COUNT][FAIRY_NAME_LENGTH];
/* g_CasinoStake */
/* D_801DB07C */
extern s32 g_CasinoStake;

/* The overlay's scratch bytes: the Numbers row, the fairy name, and the words each category already gave. */
typedef union Commu02Scratch {
    u8 bytes[COMMU02_SCRATCH_BYTES];

    struct {
        u8 picked[WORD_PHRASE_CAT_COUNT * WORD_PHRASE_PICKED_COUNT]; /* ten words per category, in the order given */
        u8 count[WORD_PHRASE_CAT_COUNT];
    } words;
} Commu02Scratch;

ASSERT_SIZE(Commu02Scratch, 0x2c);

/* g_Commu02Scratch */
/* D_801DB080 */
extern Commu02Scratch g_Commu02Scratch;
/* D_801DB089 */
extern u8             g_HighLowGuesses[HIGH_LOW_GUESS_COUNT];
/* End of the high-low guess bytes cleared by FairyCasino_HighLowShuffleCards. */
/* D_801DB093 */
extern s8             g_HighLowCardsEnd;
/* g_WordPhraseFirst */
/* D_801DB0AD */
extern u8             g_WordPhraseFirst;
/* g_WordPhraseSecond */
/* D_801DB0AE */
extern u8             g_WordPhraseSecond;
/* g_Commu02Selection */
/* D_801DB0B4 */
extern u8             g_Commu02Selection;
/* g_Commu02ChoiceCursor */
/* D_801DB0B8 */
extern s8             g_Commu02ChoiceCursor;
/* g_HighLowCardIndex */
/* D_801DB0BC */
extern s8             g_HighLowCardIndex;
/* g_HighLowLost */
/* D_801DB0C0 */
extern s8             g_HighLowLost;
/* g_Commu02Tick */
/* D_801DB0C4 */
extern u8             g_Commu02Tick;
/* g_Commu02HeaderMessage */
/* D_801DB0C8 */
extern u16            g_Commu02HeaderMessage;
/* g_Commu02SavedBGM */
/* D_801DB0CC */
extern u8             g_Commu02SavedBGM;
/* g_NameEntryPosition */
/* D_801DB0D0 */
extern u8             g_NameEntryPosition;
/* g_NameEntryColumn */
/* D_801DB0D4 */
extern u8             g_NameEntryColumn;
/* g_NameEntryRow */
/* D_801DB0D8 */
extern u8             g_NameEntryRow;
/* g_NameEntryDone */
/* D_801DB0DC */
extern u8             g_NameEntryDone;
/* D_801F2944 */
extern u8             g_CommuChoicePrimary;
/* D_801F2945 */
extern u8             g_CommuChoiceSecondary;
/* D_801F294F */
extern u8             g_CommuExitFlag;

u8 Party_FindJoinedCharacter(u8 arg);

void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
/* func_801D2E60 */
void FairyCasino_DrawCellUnderline(s16 x, s16 y);
/* func_801D3184 */
void FairyCasino_DrawZennyWindow(s32 x, s32 y);

/* func_801D32A0 */
void FairyCasino_DrawValueWindow(s32 x, s32 y, u8 mode);
/* Fairy_RollWordIndex */
/* func_801D7EA0 */
u8   Fairy_FindActiveJob(u8 arg);
/* func_801DA114 */
s8   Fairy_UpdateNameEntry(void);
/* func_801DA8E8 */
void Fairy_ApplyFairyName(void);
/* The area text bank indexes of the tables the fairy name halves come from. */
#define FAIRY_NAME_FIRST_HALF_INDEX  496
#define FAIRY_NAME_SECOND_HALF_INDEX 560
/* func_801D90D8 */
void Fairy_DrawMemberWindow(s32 x, s32 y, s32 character, s32 frame_mode);
/* func_801D9348 */
void Fairy_DrawCursorFrame(u16 x, u16 y, s32 color, s32 frame_mode);
/* func_801D94D0 */
void Fairy_DrawNameGrid(s32 raw_page, s32 raw_left, s32 raw_top, s32 raw_cursor_col, s32 raw_cursor_row);
/* func_801D97C8 */
void Fairy_DrawStatLegend(s32 unused, s32 x, s32 y);
/* func_801D9B80 */
void Fairy_DrawWindowFrame(s32 x, s32 y, s32 width, s32 height);
/* func_801DA7A4 */
void Fairy_ApplyMemberName(void);

s32  Fairy_CountJoinedMembers(void);
void Fairy_DrawMemberGrid(void);
/* Stop the current selection BGM and request the scene cue once the scene is free, then play it when
 * the overlay is ready and step the scene event. A statement macro: the member declares s32 bgm_offset
 * and u8* step. */
#define COMMU02_START_SCENE_BGM()                                                                                  \
    if (g_CommuSubStep == 0) {                                                                                     \
        if (g_GameRequest != GAME_REQUEST_MESSAGE) {                                                               \
            SND_SeqStop(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot, g_BGMTracks[g_SaveData.snd_bgm_id].sequence); \
            SND_BGMRequest(g_Commu02SavedBGM);                                                                     \
            g_CommuSubStep += 1;                                                                                   \
        }                                                                                                          \
    } else if (EMI_IsReady() != 0) {                                                                               \
        SND_BGMPlay(g_Commu02SavedBGM, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);                              \
        step  = &g_SaveData.scene_event.step;                                                                      \
        *step = *step + 1;                                                                                         \
    }

void FairyCasino_HighLowUpdateStart(void);
void FairyCasino_HighLowUpdateRound(void);
void FairyCasino_RestoreBGM(void);
void FairyCasino_StartBGM(void);
void FairyCasino_PlayBGM(void);
void FairyCasino_HighLowOpenBetWindows(void);
void FairyCasino_HighLowWaitBetMessage(void);
void FairyCasino_HighLowUpdateBet(void);
void FairyCasino_HighLowUpdateCards(void);
void FairyCasino_HighLowEditGuesses(void);
void FairyCasino_HighLowSlideCardRow(void);
void FairyCasino_HighLowRevealCard(void);
void FairyCasino_HighLowWaitReveal(void);
void FairyCasino_HighLowShowResult(void);
void FairyCasino_HighLowStartRound(void);
void FairyCasino_HighLowPay(void);
void FairyCasino_HighLowRestartBet(void);
void FairyCasino_HighLowSlideOutWindows(void);
void FairyCasino_HighLowEditBet(void);
void FairyCasino_HighLowSlideInWindows(void);
void FairyCasino_HighLowSlideOutBetWindows(void);
void FairyCasino_HighLowShuffleCards(void);
void FairyCasino_HighLowDealCards(void);
void FairyCasino_HighLowShowBonusCards(void);
void FairyCasino_HighLowWaitGuessMessage(void);
void FairyCasino_HighLowSlideInPanels(void);
void FairyCasino_NumbersUpdateStart(void);
void FairyCasino_NumbersUpdateRound(void);
void FairyCasino_NumbersRestoreBGM(void);
void FairyCasino_NumbersStartBGM(void);
void FairyCasino_NumbersPlayBGM(void);
void FairyCasino_NumbersWaitStartMessage(void);
void FairyCasino_NumbersSlideInPanels(void);
void FairyCasino_NumbersUpdateDeal(void);
void FairyCasino_NumbersAskGuess(void);
void FairyCasino_NumbersWaitGuessMessage(void);
void FairyCasino_NumbersEditGuess(void);
void FairyCasino_NumbersScoreGuess(void);
void FairyCasino_NumbersNextGuess(void);
void FairyCasino_NumbersAskPlayAgain(void);
void FairyCasino_NumbersGivePrize(void);
void FairyCasino_DrawNumbers(void);
void FairyCasino_NumbersPickAnswer(void);
void FairyCasino_NumbersDealTiles(void);
void Fairy_UpdateWordPhraseStart(void);
void Fairy_UpdateWordPhraseShow(void);
void Fairy_EndCommuScene(void);
void Fairy_FadeOutForWordPhrase(void);
void Fairy_StartWordPhraseBGM(void);
void Fairy_RollWordPhrase(void);
void Fairy_RevealWordPhrase(void);
void Fairy_WaitWordPhraseKey(void);
void Fairy_RestoreWordPhraseBGM(void);
void Fairy_EndWordPhraseMessage(void);
void Fairy_StartEventMessage(void);
void Fairy_UpdateNameFairy(void);
void Fairy_UpdateNameMember(void);
void Fairy_StartEndMessage(void);
void Fairy_EndNicknameScene(void);
void Fairy_Confirm(void);
void Fairy_NameFairySlideIn(void);
void Fairy_NameFairyPick(void);
void Fairy_NameFairyAsk(void);
void Fairy_NameFairySlideOut(void);
void Fairy_NameFairyWaitPickAnswer(void);
void Fairy_UpdateNameFairyConfirm(void);
void Fairy_UpdateNameFairyEntry(void);
void Fairy_NameFairyQuit(void);
void Fairy_NameFairyStartConfirm(void);
void Fairy_NameFairyWaitConfirm(void);
void Fairy_NameFairyApplyGenerated(void);
void Fairy_NameFairyEntrySlideIn(void);
void Fairy_NameFairyEntryEdit(void);
void Fairy_NameFairyEntrySlideOut(void);
void Fairy_NameFairyWaitLike(void);
void Fairy_NameFairyApplyEntered(void);
void Fairy_NameMemberSlideIn(void);
void Fairy_SelectMember(void);
void Fairy_NameMemberAsk(void);
void Fairy_NameMemberSlideApart(void);
void Fairy_NameMemberWaitPickAnswer(void);
void Fairy_UpdateNameMemberConfirm(void);
void Fairy_UpdateNameMemberEntry(void);
void Fairy_NameMemberSlideOutBye(void);
void Fairy_NameMemberStartConfirm(void);
void Fairy_NameMemberWaitConfirm(void);
void Fairy_NameMemberApplyGenerated(void);
void Fairy_NameMemberEntrySlideIn(void);
void Fairy_NameMemberEntryEdit(void);
void Fairy_NameMemberEntrySlideOut(void);
void Fairy_NameMemberWaitLike(void);
void Fairy_NameMemberApplyEntered(void);

s32 Fairy_CountFairies(void);

#endif
