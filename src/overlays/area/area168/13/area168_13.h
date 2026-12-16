#ifndef OVERLAY_WORLD04_AREA168_13_H
#define OVERLAY_WORLD04_AREA168_13_H

/* The world04/area168/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
#include "platform/platform.h"

/* Message ids of the card-key door: its ID check result. */
enum {
    AREA168_MESSAGE_ID_CHECK_PASSED = 6,
    AREA168_MESSAGE_ID_CHECK_FAILED = 7,
};

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x30
#define ACTOR_SCREEN_X_STEP      0x10
#define ACTOR_SCREEN_X_THRESHOLD 0x80

/* The shadow-quad renderer the step pairs call; func_801F4158 in the retail
 * symbol map. */
/* The cell-code write, taking the three values as full words (this image passes the table words unnarrowed). */

/* The two endpoint y words of each line the mode draws, from the payload's pair table. */
typedef struct LineEndpoints {
    s32 from;
    s32 to;
} LineEndpoints;

ASSERT_SIZE(LineEndpoints, 0x8);

enum {
    AREA_LIFT_COUNT      = 5,
    AREA_COND_LIFT_BYTES = 804
};

/* The payload's data after the last function; the per-state handler tables
 * start at 0xC. */
extern u8            D_801F4B2C[];
/* The green and blue bytes of the line colour entry that starts at D_801F4B2C. */
extern u8            D_801F4B2D[];
extern u8            D_801F4B2E[];
extern u8            D_801F4B30[];
extern Callback      g_AreaMainHallBeamModeHandlers[];
/* The line endpoint table the mode walks. */
extern LineEndpoints g_AreaMainHallBeamSpans[];
extern u16           g_MainHallLiftHeights[AREA_LIFT_COUNT + 1];
extern s32           g_MainHallLiftGravities[AREA_LIFT_COUNT];
extern u8            g_MainHallLiftCoords[AREA_LIFT_COUNT * 2 + 2];
extern Callback      g_MyriaMainHallCellLiftStepHandlers[];
extern Callback      g_MyriaMainHallPanelStepHandlers[];
/* The shadow spread multiplier this pass indexes by the step code. */
extern volatile u8   g_MyriaMainHallPanelSlideDirections[];
extern Callback      g_MyriaMainHallCondLiftStepHandlers[];
extern u8            g_MainHallCondLifts[AREA_COND_LIFT_BYTES];
/* The two step tables this pass indexes by the menu selection. */
extern u8            g_MyriaMainHallAnswerArgs[];
extern u8            D_801F4F95[];

/* The per-sprite-row screen scale of the quad's far edge: a signed byte a row. */
enum {
    AREA_ROW_SCALE_BYTES = 4
};

extern u8 g_MyriaMainHallTerrainScales[AREA_ROW_SCALE_BYTES];

/* Request the card-key door's message for the current menu choice: passed opens the door, failed or
 * none is the message request. A statement macro: the member declares u16 message. */
#define AREA168_TEST_KEY_CARD()                                         \
    if (g_UIMessageChoice == 0) {                                       \
        if (Item_VitalHas(VITAL_ITEM_CARD_KEY_A) != 0) {                \
            g_UIMessageState.request = AREA168_MESSAGE_ID_CHECK_PASSED; \
            g_AreaSceneMode |= 1;                                       \
            return;                                                     \
        }                                                               \
        message = AREA168_MESSAGE_ID_CHECK_FAILED;                      \
    } else {                                                            \
        message = MESSAGE_NONE;                                         \
    }                                                                   \
    g_UIMessageState.request = message

void Area_MainHallBeamBlock(void);
void Area_MainHallBeamDraw(void);
void Area_MainHallBeamUnblock(void);
void Area_MainHallCellLiftPlace(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceWhenPartyAway(void);
void Area_SlideScreenDown16(void);
void Area_MainHallPanelStart(void);
void Area_MainHallPanelWaitParty(void);
void Area_MainHallPanelOpen(void);
void Area_MainHallPanelWaitClear(void);
void Area_MainHallPanelClose(void);
void Area_MainHallCondLiftPlace(void);
void Area_MainHallCondLiftWait(void);
void Area_Update(void);
void Area_AnswerTestKeyCard(void);
/* func_801F4764 */
void Area_MainHallAnswerInnOrPick(void);
void UI_MessageClearRequest(void);
void Area_MainHallTestKeyCardA(void);
void Area_MainHallTestKeyCardB(void);
/* func_801F4920 */
void Area_MainHallAnswerStartEvent3B(void);
void Area_StartEvent3BStepA(void);
void Area_AnswerNavigatorExplain(void);

#endif
