#ifndef OVERLAY_WORLD02_AREA094_13_H
#define OVERLAY_WORLD02_AREA094_13_H

/* The world02/area094/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA094_RHAPALA_DOCK_ACTOR_SELECTIONS_BYTES         24
#define AREA094_RHAPALA_DOCK_PICK_MESSAGES_COUNT            6
#define AREA094_RHAPALA_DOCK_PROMPT_MESSAGES_COUNT          2
#define AREA094_RHAPALA_DOCK_FLAG_22_MESSAGES_COUNT         2
#define AREA094_RHAPALA_DOCK_FLAG_32_MESSAGES_COUNT         4
#define AREA094_RHAPALA_DOCK_SLOT_0_TYPE_3_SELECTIONS_BYTES 8
#define AREA094_RHAPALA_DOCK_SLOT_0_TYPE_4_SELECTIONS_BYTES 9

extern u8  g_AreaRhapalaDockActorSelections[AREA094_RHAPALA_DOCK_ACTOR_SELECTIONS_BYTES];
extern u16 g_AreaRhapalaDockPickMessages[AREA094_RHAPALA_DOCK_PICK_MESSAGES_COUNT];
extern u16 g_AreaRhapalaDockPromptMessages[AREA094_RHAPALA_DOCK_PROMPT_MESSAGES_COUNT];
extern u16 g_AreaRhapalaDockFlag22Messages[AREA094_RHAPALA_DOCK_FLAG_22_MESSAGES_COUNT];
/* D_801F535C */
extern u16 g_AreaRhapalaDockFlag32Messages[AREA094_RHAPALA_DOCK_FLAG_32_MESSAGES_COUNT];
/* D_801F5364 */
extern u8  g_AreaRhapalaDockSlot0Type3Selections[AREA094_RHAPALA_DOCK_SLOT_0_TYPE_3_SELECTIONS_BYTES];
extern u8  g_AreaRhapalaDockSlot0Type4Selections[AREA094_RHAPALA_DOCK_SLOT_0_TYPE_4_SELECTIONS_BYTES];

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

#define AREA094_ANSWER_MESSAGE_COUNT 6
extern u16 g_AreaAnswerMessages[AREA094_ANSWER_MESSAGE_COUNT];

#endif
