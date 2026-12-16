#ifndef OVERLAY_WORLD04_AREA168_13_H
#define OVERLAY_WORLD04_AREA168_13_H

/* The world04/area168/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
#include "platform/platform.h"

#define AREA168_MAIN_HALL_BEAM_MODE_HANDLERS_COUNT            3
#define AREA168_MAIN_HALL_BEAM_SPANS_COUNT                    3
#define AREA168_MYRIA_MAIN_HALL_CELL_LIFT_STEP_HANDLERS_COUNT 5
#define AREA168_MYRIA_MAIN_HALL_PANEL_STEP_HANDLERS_COUNT     5
#define AREA168_MYRIA_MAIN_HALL_PANEL_SLIDE_DIRECTIONS_BYTES  4
#define AREA168_MYRIA_MAIN_HALL_COND_LIFT_STEP_HANDLERS_COUNT 4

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
    AREA_LIFT_COUNT            = 5,
    AREA_COND_LIFT_BYTES       = 804,
    AREA168_BEAM_COLOR_COUNT   = 1,
    AREA168_BLOCKED_CELL_COUNT = 6,
    AREA168_ANSWER_COUNT       = 4,
};

/* D_801F4B2C */
extern RGBU8              g_AreaMainHallBeamColors[AREA168_BEAM_COLOR_COUNT];
/* D_801F4B30 */
extern u8                 g_AreaMainHallBlockedCellsY[AREA168_BLOCKED_CELL_COUNT];
extern Callback           g_AreaMainHallBeamModeHandlers[AREA168_MAIN_HALL_BEAM_MODE_HANDLERS_COUNT];
/* The line endpoint table the mode walks. */
extern LineEndpoints      g_AreaMainHallBeamSpans[AREA168_MAIN_HALL_BEAM_SPANS_COUNT];
extern u16                g_MainHallLiftHeights[AREA_LIFT_COUNT + 1];
extern s32                g_MainHallLiftGravities[AREA_LIFT_COUNT];
extern Cell2              g_MainHallLiftCoords[AREA_LIFT_COUNT + 1];
extern Callback           g_MyriaMainHallCellLiftStepHandlers[AREA168_MYRIA_MAIN_HALL_CELL_LIFT_STEP_HANDLERS_COUNT];
extern Callback           g_MyriaMainHallPanelStepHandlers[AREA168_MYRIA_MAIN_HALL_PANEL_STEP_HANDLERS_COUNT];
/* The shadow spread multiplier this pass indexes by the step code. */
extern volatile u8        g_MyriaMainHallPanelSlideDirections[AREA168_MYRIA_MAIN_HALL_PANEL_SLIDE_DIRECTIONS_BYTES];
extern Callback           g_MyriaMainHallCondLiftStepHandlers[AREA168_MYRIA_MAIN_HALL_COND_LIFT_STEP_HANDLERS_COUNT];
extern u8                 g_MainHallCondLifts[AREA_COND_LIFT_BYTES];
/* D_801F4F94 */
extern ScriptSelectorSpec g_MyriaMainHallAnswerArgs[AREA168_ANSWER_COUNT];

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
