#ifndef OVERLAY_WORLD01_AREA057_13_H
#define OVERLAY_WORLD01_AREA057_13_H

/* The world01/area057/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA057_RHAPALA_ENTRANCE_ACTOR_SLOT_0_SELECTIONS_BYTES     8
#define AREA057_RHAPALA_ENTRANCE_ACTOR_SLOT_0_ALT_SELECTIONS_BYTES 7

extern u8 g_AreaRhapalaEntranceActorSlot0Selections[AREA057_RHAPALA_ENTRANCE_ACTOR_SLOT_0_SELECTIONS_BYTES];
extern u8 g_AreaRhapalaEntranceActorSlot0AltSelections[AREA057_RHAPALA_ENTRANCE_ACTOR_SLOT_0_ALT_SELECTIONS_BYTES];

void Area_ClaimPartySlot0Type2(void);
void Area_ClaimPartySlot0Type4(void);
void Area_PauseBGM(void);
void Area_ResumeBGM(void);
void UI_MessageAnswerSetFromAnswerMessages(void);

#define AREA057_ANSWER_MESSAGE_COUNT 6
extern u16 g_AreaAnswerMessages[AREA057_ANSWER_MESSAGE_COUNT];

#endif
