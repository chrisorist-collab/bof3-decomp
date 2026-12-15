#ifndef OVERLAY_WORLD04_AREA176_13_H
#define OVERLAY_WORLD04_AREA176_13_H

/* The world04/area176/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* Game-overlay state bytes the area request handlers reset. */
/* The scenario state byte the request writes. */
/* The scenario progress byte. */

/* The work pointer the drawing pass reads its position from. */

/* The actor-record byte the request handler tests. */
/* The game-overlay mode byte the handlers set. */
/* The frame counter and the game-overlay record pointer. */
/* The play clock the projection reads. */
/* The menu audio call and the shared request helper. */
/* The four hand-off bytes the request table selects. */

void Fairy_AnswerWaitForNightfall(void);
void Fairy_AnswerReplayScene(void);
void FairyMusician_AnswerPlaySongs(void);
void FairyCopyShop_AnswerGiveItem(void);
void FairyCopyShop_AnswerConfirmItem(void);
void FairyCopyShop_AnswerChooseOther(void);
void FairyCasino_AnswerPlayGames(void);
void FairyCasino_AnswerHighLowRulesKnown(void);
void FairyCasino_AnswerHighLowRulesUnderstood(void);
void FairyCasino_AnswerHighLowKeepPlaying(void);
void FairyCasino_AnswerGameChoice(void);
void FairyCasino_AnswerNumbersRulesNeeded(void);
void FairyCasino_AnswerNumbersRulesUnderstood(void);
void FairyCasino_AnswerNumbersGiveUp(void);
void FairyCasino_AnswerNumbersPlayAgain(void);
void FairyCasino_AnswerPickNumbersInvite(void);
void FairyCasino_AnswerPickNumbersRulesRemembered(void);
void FairyCasino_AnswerPickNumbersRulesUnderstood(void);
void FairyCasino_AnswerPickNumbersTryAgain(void);
void FairyFortuneTeller_AnswerPreviousLifeName(void);
void FairyCasino_AnswerHighLowPlayAgain(void);
void FairyNickname_AnswerHelpNicknames(void);
void FairyNickname_AnswerWhoGivesNicknames(void);
void FairyNickname_AnswerThinkNewNickname(void);
void FairyNickname_AnswerLikeNickname(void);
void FairyNickname_AnswerKeepMakingNicknames(void);
void Fairy_AnswerKnowsWhatToDo(void);
void UI_MessageAnswerSet(void);
void FairySinger_AnswerHearSong(void);
void Area_QueueSelectEffect(void);
void Area_PinActorToScrollX(void);
/* func_801F32D8 */
void Area_FairyVillageResetReturn(void);

/* func_801F3378 */
s32 Area_FairyVillageCheckEventCell(u16 handler_x, u16 handler_y);

#endif
