#ifndef OVERLAY_WORLD02_AREA094_13_H
#define OVERLAY_WORLD02_AREA094_13_H

/* The world02/area094/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern u8  D_801F3504[];
extern u16 D_801F5348[];
extern u16 D_801F5354[];
extern u16 D_801F5358[];
extern u16 D_801F535C[];
extern u8  D_801F5364[];
extern u8  D_801F536C[];

void Area_AnswerPickMessage(void);
void Area_AnswerRhapalaPickMessage(void);
void Area_AnswerRunByFlag32(void);
void Area_AnswerRunByFlags22And26(void);
void Area_AnswerSetFlag21(void);
void Area_ClaimPartySlot0Type2(void);
void Area_ClaimPartySlot0Type3(void);
void Area_ClaimPartySlot0Type4(void);
void Area_ClaimPartySlot1Type3(void);
void Area_ClaimPartySlot2Type3(void);
void Area_ClaimSlotType1AtMember1(void);
void Area_ClaimSlotType1AtMember2(void);
void Area_ClaimSlotType4AtMember1(void);
void Area_ClaimSlotType4AtMember2(void);
void Area_InitFromLastArea(void);
void Area_RhapalaClearCells(void);
void Area_RhapalaGiveGuildBadge(void);
void Area_SaveLeaderFacing(void);
/* func_801F3050 */
void Area_DockSpawnLeaderEffect(void);

#endif
