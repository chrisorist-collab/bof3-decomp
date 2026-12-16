#ifndef OVERLAY_WORLD01_AREA067_14_H
#define OVERLAY_WORLD01_AREA067_14_H

/* The world01/area067/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA067_MODE_HANDLERS_COUNT                      8
#define AREA067_MAEKYSS_GORGE_TYPE_3_MEMBER_SPAWNS_BYTES 8
#define AREA067_MAEKYSS_GORGE_TYPE_1_MEMBER_CLAIMS_BYTES 8
#define AREA067_MAEKYSS_GORGE_TYPE_4_MEMBER_CLAIMS_BYTES 12
#define AREA067_MAEKYSS_GORGE_PICK_MESSAGES_COUNT        6
#define AREA067_MAEKYSS_GORGE_ANSWER_MESSAGES_COUNT      6
#define AREA067_MAEKYSS_GORGE_PROMPT_MESSAGES_COUNT      2

/* D_80146954 declared in sys/actor.h. */
extern Callback g_AreaModeHandlers[AREA067_MODE_HANDLERS_COUNT];
extern u8       g_AreaMaekyssGorgeType3MemberSpawns[AREA067_MAEKYSS_GORGE_TYPE_3_MEMBER_SPAWNS_BYTES];
extern u8       g_AreaMaekyssGorgeType1MemberClaims[AREA067_MAEKYSS_GORGE_TYPE_1_MEMBER_CLAIMS_BYTES];
extern u8       g_AreaMaekyssGorgeType4MemberClaims[AREA067_MAEKYSS_GORGE_TYPE_4_MEMBER_CLAIMS_BYTES];
extern u16      g_AreaMaekyssGorgePickMessages[AREA067_MAEKYSS_GORGE_PICK_MESSAGES_COUNT];
extern u16      g_AreaMaekyssGorgeAnswerMessages[AREA067_MAEKYSS_GORGE_ANSWER_MESSAGES_COUNT];
extern u16      g_AreaMaekyssGorgePromptMessages[AREA067_MAEKYSS_GORGE_PROMPT_MESSAGES_COUNT];
extern s32      g_AreaMaekyssGorgeRippleCellX;
extern s32      g_AreaMaekyssGorgeRippleCellY;

/* The ring a mode draws: the screen origin, the radius and vertical span of its
 * quads, and the angle its points step by. It overlays the task's velocity
 * words. */
typedef struct AreaRippleQuad {
    u16 x;      /* 0x00 */
    u16 y;      /* 0x02 */
    s16 radius; /* 0x04 */
    u16 height; /* 0x06 */
    u16 angle;  /* 0x08 */
} AreaRippleQuad;

ASSERT_OFFSET(AreaRippleQuad, x, 0x00);
ASSERT_OFFSET(AreaRippleQuad, y, 0x02);
ASSERT_OFFSET(AreaRippleQuad, radius, 0x04);
ASSERT_OFFSET(AreaRippleQuad, height, 0x06);
ASSERT_OFFSET(AreaRippleQuad, angle, 0x08);
ASSERT_SIZE(AreaRippleQuad, 0x0A);

/* func_801F3A9C */
s16* Area_FindFreeEffectRow(void);

void Area_Actor0StepLeft(void);
void Area_Actor0StepRight(void);
void Area_Actor1StepLeft(void);
void Area_Actor1StepRight(void);
void Area_AnswerPickMessageScript(void);
void Area_AnswerGorgeScript5(void);
void Area_ClaimPartySlot0Type1(void);
void Area_ClaimPartySlot0Type3(void);
void Area_ClaimPartySlot0Type4(void);
void Area_ClaimPartySlot1Type1(void);
void Area_ClaimPartySlot1Type3(void);
void Area_ClaimPartySlot2Type1(void);
void Area_ClaimPartySlot2Type3(void);
void Area_SpawnType2DAtFocus(void);
void Area_StopSequence(void);
void UI_MessageAnswerSet(void);
/* func_801F3EC4 */
void Area_PinActorDrawLayer(void);
/* func_801F3F80 */
void Area_SpawnPartySlot0Actor(void);
/* func_801F400C */
void Area_SpawnPartySlot1Actor(void);
/* func_801F4098 */
void Area_SpawnPartySlot2Actor(void);
/* func_801F451C */
void Area_GorgeInteractPeco(void);
/* func_801F45BC */
void Area_GorgeClearCellCode(void);

#endif
