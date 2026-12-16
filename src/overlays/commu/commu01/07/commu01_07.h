#ifndef OVERLAY_ETC_COMMU01_07_H
#define OVERLAY_ETC_COMMU01_07_H

/* The etc/commu01/07 overlay's local declarations. Only this image
 * includes the file. */

#include "shared/etc.h"
#include "platform/platform.h"

/* Entries of the handler tables. */
#define COMMU01_STEP_COUNT         3
#define COMMU01_STEP2_COUNT        3
#define COMMU01_MOVE_STEP_COUNT    2
#define COMMU01_STEP2_SUB1_COUNT   6
#define FAIRY_CHANNEL_COLOR_COUNT  12
#define FAIRY_BLINK_CHANNEL_COUNT  16
#define FAIRY_PIECE_COUNT          14
#define FAIRY_MENU_TEXT_COUNT      20
#define FAIRY_MENU_TEXT_LENGTH     8
#define FAIRY_JOB_SLOT_COUNT       4
#define FAIRY_JOB_MESSAGE_COUNT    4
#define FAIRY_ROOM_TYPE_TEXT_COUNT 9
#define FAIRY_FORMAT_LENGTH        4
#define FAIRY_ROOM_TYPE_MSG_COUNT  10
#define FAIRY_CULTURE_LABEL_LENGTH 8
#define FAIRY_ROOM_ICON_COUNT      12

/* Where the cell cursor stands: on the idle fairies, in the room grid or on the job types. */
enum {
    FAIRY_CURSOR_IDLE,
    FAIRY_CURSOR_ROOMS,
    FAIRY_CURSOR_JOBS,
};

/* The cell frames the cell outline draws. */
#define COMMU_CELL_FRAME_COUNT       9
#define COMMU_CELL_FRAME_TOTAL       12
#define COMMU_CELL_FRAME_POINT_COUNT 3
#define FAIRY_OPTION_MENU_COUNT      4

/* A cell frame's three screen points, each x then y. */
typedef struct CommuCellFrame {
    ScreenOrigin points[COMMU_CELL_FRAME_POINT_COUNT];
} CommuCellFrame;

ASSERT_OFFSET(CommuCellFrame, points, 0x00);
ASSERT_SIZE(CommuCellFrame, 0xC);

/* One option list's line count and chained sub-option menu id (0xFF for none). */
typedef struct FairyOptionLine {
    u8 count;
    u8 next_menu;
} FairyOptionLine;

ASSERT_OFFSET(FairyOptionLine, next_menu, 0x01);
ASSERT_SIZE(FairyOptionLine, 0x02);

/* A piece of the fairy screens: the texture position and size, then the palette column and row. */
typedef struct FairyPiece {
    UvRect uv;
    u8     clut_x;
    u8     clut_y;
} FairyPiece;

ASSERT_OFFSET(FairyPiece, clut_x, 0x4);
ASSERT_SIZE(FairyPiece, 0x6);

/* The caption rows of g_FairyMenuText the room type list takes before the option lists. */
#define FAIRY_TYPE_LIST_ROWS 10

/* A commu type's entry rows: the name run its first row reads and how many rows it has. */
typedef struct CommuTypeRows {
    u8 first;
    u8 count;
} CommuTypeRows;

ASSERT_OFFSET(CommuTypeRows, first, 0x0);
ASSERT_OFFSET(CommuTypeRows, count, 0x1);
ASSERT_SIZE(CommuTypeRows, 0x2);

/* D_801D0C04 */
extern u8              g_FairyChannelColors[FAIRY_CHANNEL_COLOR_COUNT];
/* D_801D0C10 */
extern char            g_FairyFoodCountFormat[FAIRY_FORMAT_LENGTH];
/* D_801D0C14 */
extern char            g_FairyCultureFormat[FAIRY_FORMAT_LENGTH];
/* D_801D0C18 */
extern u16             g_FairyRoomTypeMessages[FAIRY_ROOM_TYPE_MSG_COUNT];
/* D_801D4BB8 */
extern u16             g_FairyListMessages[FAIRY_ROOM_TYPE_MSG_COUNT];
/* D_801D4BCC */
extern Callback        g_Commu01StepHandlers[COMMU01_STEP_COUNT];
/* D_801D4BD8 */
extern Callback        g_Commu01Step2StepHandlers[COMMU01_STEP2_COUNT];
/* D_801D4BE4 */
extern Callback        g_Commu01MoveStepHandlers[COMMU01_MOVE_STEP_COUNT];
/* D_801D4BEC */
extern Callback        g_Commu01Step2Sub1StepHandlers[COMMU01_STEP2_SUB1_COUNT];
/* D_801D4C04 */
extern u8              g_FairyListOptionTypes[FAIRY_ROOM_ICON_COUNT];
/* D_801D4C10 */
extern u16             g_FairyOptionMessages[FAIRY_OPTION_MENU_COUNT];
/* D_801D4C18 */
extern FairyOptionLine g_FairyOptionLines[FAIRY_OPTION_MENU_COUNT];
/* D_801D4C20 */
extern u8              g_FairyBlinkChannels[FAIRY_BLINK_CHANNEL_COUNT];
/* D_801D4C30 */
extern u8              g_FairyCultureLabel[FAIRY_CULTURE_LABEL_LENGTH];
/* D_801D4C38 */
extern u8              g_FairyRoomIconIds[FAIRY_ROOM_ICON_COUNT];
/* D_801D4C44 */
extern CommuCellFrame  g_FairyCellFrames[COMMU_CELL_FRAME_TOTAL];
/* D_801D4CD4 */
extern u8              g_FairyIconCluts[FAIRY_ROOM_ICON_COUNT];
/* D_801D4CE0 */
extern FairyPiece      g_FairyPieces[FAIRY_PIECE_COUNT];
/* D_801D4D34 */
extern u8              g_FairyMenuText[FAIRY_MENU_TEXT_COUNT][FAIRY_MENU_TEXT_LENGTH];
/* D_801D4DD4 */
extern CommuTypeRows   g_FairyOptionRows[FAIRY_OPTION_MENU_COUNT];
/* D_801D4DDC */
extern Vec2U16         g_FairyJobSlots[FAIRY_JOB_SLOT_COUNT];
/* D_801D4DEC */
extern u16             g_FairyJobMessageIds[FAIRY_JOB_MESSAGE_COUNT];
/* D_801D4DF4 */
extern u8              g_FairyCursorColumn;
/* D_801D4DF8 */
extern u8              g_FairyCursorGridRow;
/* D_801D4DFC */
extern u8              g_FairyCursorZone;
/* D_801D4E00 */
extern u8              g_FairySavedCursorColumn;
/* D_801D4E04 */
extern u8              g_FairySavedCursorGridRow;
/* D_801D4E08 */
extern u8              g_FairySavedCursorZone;
/* D_801D4E0C */
extern u16             g_FairyMessage;
/* D_801D4E10 */
extern u8              g_FairyReturnStep;
/* D_801D4E14 */
extern u16             g_FairyReturnMessage;
/* D_801D4E18 */
extern u8              g_FairyConfirmChoice;
/* D_801D4E1C */
extern u8              g_FairyOptionMenu;
/* D_801D4E20 */
extern u8              g_FairySubOptionMenu;
/* D_801D4E24 */
extern u8              g_FairyJobOrdinal;
/* D_801D4E28 */
extern u8              g_FairySelectedIndex;
/* D_801D4E2C */
extern u8              g_FairySelectedSubtype;
/* D_801D4E30 */
extern u8              g_FairySelectedStyle;

/* The battle counter that follows the scene event's selection byte; retail loads
 * it off the selection pointer the commu request walks. */
#define COMMU_REQUEST_ANCHOR(rec) (*(u32*)((rec) + 0x73F))

#endif
