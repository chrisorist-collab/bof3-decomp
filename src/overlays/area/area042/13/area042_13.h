#ifndef OVERLAY_WORLD01_AREA042_13_H
#define OVERLAY_WORLD01_AREA042_13_H

/* The world01/area042/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "platform/platform.h"

enum {
    AREA042_CAMERA_SCRIPTS_COUNT       = 1,
    AREA042_SETUP_LISTS_COUNT          = 1,
    AREA042_STEPS_COUNT                = 1,
    AREA042_SCRIPTS14_COUNT            = 3,
    AREA042_STEP_HANDLERS_COUNT        = 3,
    AREA042_LIGHT_FRAME_COUNT          = 4,
    AREA042_MODE_HANDLERS_COUNT        = 4,
    AREA042_SCRIPT0_BYTES              = 4,
    AREA042_ANSWER_MESSAGES_COUNT      = 6,
    AREA042_AREA_SCRIPTS_COUNT         = 6,
    AREA042_COLUMN_STEP_HANDLERS_COUNT = 6,
    AREA042_SCRIPTS_COUNT              = 6,
    AREA042_BARRIER_XS_COUNT           = 8,
    AREA042_COLUMN_COPY_OFFSETS_COUNT  = 8,
    AREA042_COLUMN_FLAGS_COUNT         = 8,
    AREA042_SCRIPT14_0_BYTES           = 8,
    AREA042_CAMERA_SCRIPT0_BYTES       = 12,
    AREA042_SCRIPT2_BYTES              = 12,
    AREA042_SCRIPT3_BYTES              = 12,
    AREA042_SCRIPT4_BYTES              = 12,
    AREA042_SCRIPT5_BYTES              = 12,
    AREA042_SPAWN_GATE_FLAG_BYTES      = 16,
    AREA042_TILE_RUNS_BYTES            = 16,
    AREA042_TIMER_FORMAT_BYTES         = 16,
    AREA042_SCRIPT1_BYTES              = 20,
    AREA042_SETUP_CHAIN0_COUNT         = 20,
    AREA042_SCRIPT14_2_BYTES           = 24,
    AREA042_SCRIPT14_1_BYTES           = 36,
    AREA042_EXITS_BYTES                = 168,
    AREA042_SETUP_STREAM_BYTES         = 372,
};

extern u8 g_AreaMomoTowerOutsideTimerFormat[AREA042_TIMER_FORMAT_BYTES];
/* RGB colour triples for Momo's Tower outside beam barrier (3 bytes per beam color index). */
#define AREA042_BEAM_COLOR_COUNT 4
extern RGBU8 g_AreaMomoTowerOutsideBeamColors[AREA042_BEAM_COLOR_COUNT];
/* D_801F52D0 */
extern PORT(const) Callback g_AreaModeHandlers[AREA042_MODE_HANDLERS_COUNT];
extern u8 g_AreaMomoTowerOutsideBarrierXs[AREA042_BARRIER_XS_COUNT];

/* The payload's eighteen quad cells, three bytes each. */
#define AREA_PAYLOAD_QUAD_COUNT 18

/* The cell each of the payload's eighteen quads is drawn at. */
extern AreaQuadCell g_AreaMomoTowerOutsideQuadCells[AREA_PAYLOAD_QUAD_COUNT];

/* The packed part word the payload quads are queued with: the tag in the high half, the first
 * tile of the bundle's tile table in the low half. The row colour is ORed in. */
#define AREA_QUAD_PART_TAG  (0xB600u << 16)
#define AREA_QUAD_PART_TILE 0xB100u
#define AREA_QUAD_PART_WORD (AREA_QUAD_PART_TAG | AREA_QUAD_PART_TILE)
extern u8 g_AreaMomoTowerOutsideColumnFlags[AREA042_COLUMN_FLAGS_COUNT];

/* func_801F3D18 */
void Area_LightColumnCopyFrame(s32 column);

/* One bit per spawn-gate flag byte. */
FAKE_ALIAS_DECL(u8 g_SearchSpotFlags[AREA042_SPAWN_GATE_FLAG_BYTES]);
extern PORT(const) Callback g_AreaMomoTowerOutsideColumnStepHandlers[AREA042_COLUMN_STEP_HANDLERS_COUNT];
/* D_801F534C */
extern u8 g_AreaMomoTowerOutsideLightUpFrames[AREA042_LIGHT_FRAME_COUNT];
/* D_801F5350 */
extern u8 g_AreaMomoTowerOutsideDimOutFrames[AREA042_LIGHT_FRAME_COUNT];
/* D_801F5354 */
extern u8 g_AreaMomoTowerOutsideFlickerFrames[AREA042_LIGHT_FRAME_COUNT];
/* D_801F5358 */
extern u8 g_AreaMomoTowerOutsideColumnCopyOffsets[AREA042_COLUMN_COPY_OFFSETS_COUNT];

/* The spawn records the event queues, 13 bytes each, one per phase. */
enum {
    SEARCH_SPOT_PHASES      = 3,
    SEARCH_SPOT_RECORD_SIZE = 13
};

extern u8 g_SearchSpotRecords[SEARCH_SPOT_PHASES * SEARCH_SPOT_RECORD_SIZE];

/* The event phase the countdown picks, added to 0x5C to index the spawn-gate flags. */
extern u8 g_SearchSpotPhase;

/* func_801F30C0 */
void Area_BeamBarrierDrawEnd(s32 x, s32 y, s16 radius, u16 angle);

extern PORT(const) Callback g_AreaStepHandlers[AREA042_STEP_HANDLERS_COUNT];

extern u16 g_AreaAnswerMessages[AREA042_ANSWER_MESSAGES_COUNT];

#endif
