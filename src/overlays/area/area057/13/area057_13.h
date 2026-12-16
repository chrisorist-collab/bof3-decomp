#ifndef OVERLAY_WORLD01_AREA057_13_H
#define OVERLAY_WORLD01_AREA057_13_H

/* The world01/area057/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

extern u8 g_AreaRhapalaEntranceActorSlot0Selections[];
extern u8 g_AreaRhapalaEntranceActorSlot0AltSelections[];

void Area_ClaimPartySlot0Type2(void);
void Area_ClaimPartySlot0Type4(void);
void Area_PauseBGM(void);
void Area_ResumeBGM(void);
void UI_MessageAnswerSetFromAnswerMessages(void);

#define AREA057_ANSWER_MESSAGE_COUNT 6
extern u16 g_AreaAnswerMessages[AREA057_ANSWER_MESSAGE_COUNT];

#endif
