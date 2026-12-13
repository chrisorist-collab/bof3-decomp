#ifndef OVERLAY_WORLD01_AREA075_13_H
#define OVERLAY_WORLD01_AREA075_13_H

/* The world01/area075/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "platform/platform.h"

FAKE_ALIAS_DECL(s32 D_80144ED8);
/* D_801F2C94 */
extern const u8 g_AreaContestDistanceFormat[];
/* D_801F4FD4 */
extern Callback g_AreaModeHandlers[];
extern u8       D_801F57B0[][0x11];
/* D_801F5808 */
extern Callback g_AreaSubStepHandlers[];
extern u8       D_801F5810[];
extern Callback D_801F5818[];
extern Callback D_801F5820[];

/* A pose sequence: step and duration pairs, and how many the sequence holds. */
typedef struct Area075PoseSequence {
    u8* steps; /* 0x0 */
    u8  count; /* 0x4 */
    u8  pad_05[3];
} Area075PoseSequence;

ASSERT_PSX_SIZE(Area075PoseSequence, 0x8);

extern Area075PoseSequence D_801F5858[3];
extern u8                  D_801F5870[16];
extern u8                  D_801F5880[16];
extern u8                  D_801F5890[4][4];
extern u8                  D_801F58A0[][15];
extern u8                  D_801F58C0;
extern u8                  D_801F58C3;
extern u16                 D_801F58C4;
extern u8                  D_801F58C6;
extern u8                  D_801F58C7;
extern u8                  D_801F58C8;
extern u8                  D_801F58C9;
extern u16                 D_801F58CA;
extern u16                 D_801F58CC;
extern u16 g_Area075OpponentGauge[1]; /* D_801F58CC, the gauge Area_ContestPartnerPress lowers on its timing table */
extern u8  D_801F58CE[2];
extern u8  D_801F58D0;
extern u8  D_801F58D1;

extern u8 D_801F58D2;

extern u8 D_801F58D3;

void Area_AnswerForemanStartTest(void);
void Area_AnswerForemanReady(void);
void func_801F317C(void);
void Area_StartEvent30(void);
void Area_MarkActorSlot(void);
void Area_MarkActorSlot_801F321C(void);
void Area_ShowSlotEffects(void);
void func_801F32C8(void);
void Area_SpawnFiveActors(void);
void Area_RunSubStep(void);
void func_801F3530(void);
void Area_RunSubStep_801F35F4(void);
void func_801F36DC(void);
void Area_DoNothing_801F4FCC(void);
void func_801F3414(void);
void func_801F346C(void);
void func_801F3638(void);
void func_801F3680(void);
void Area_DoNothing(void);
void Area_DealPhase(void);
void Area_ContestPhasePlay(void);
void Area_ContestPhaseMissed(void);
void Area_ContestPhaseReached(void);

#endif
