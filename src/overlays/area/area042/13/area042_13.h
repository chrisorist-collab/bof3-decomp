#ifndef OVERLAY_WORLD01_AREA042_13_H
#define OVERLAY_WORLD01_AREA042_13_H

/* The world01/area042/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "platform/platform.h"

extern u8       g_AreaMomoTowerOutsideTimerFormat[];
/* One-byte views of the colour triplets in the payload table: the retail code names the second and
 * third channel by its own address. */
extern u8       D_801F52C5[];
extern u8       D_801F52C6[];
/* D_801F52D0 */
extern Callback g_AreaModeHandlers[];
extern u8       g_AreaMomoTowerOutsideBarrierXs[];

/* The cell each of the payload's eighteen quads is drawn at. */
extern AreaQuadCell g_AreaMomoTowerOutsideQuadCells[];

/* The payload's eighteen quad cells, three bytes each. */
#define AREA_PAYLOAD_QUAD_COUNT 18

/* The packed part word the payload quads are queued with: the tag in the high half, the first
 * tile of the bundle's tile table in the low half. The row colour is ORed in. */
#define AREA_QUAD_PART_TAG      (0xB600u << 16)
#define AREA_QUAD_PART_TILE     0xB100u
#define AREA_QUAD_PART_WORD     (AREA_QUAD_PART_TAG | AREA_QUAD_PART_TILE)
extern u8 g_AreaMomoTowerOutsideColumnFlags[];

/* func_801F3D18 */
void Area_LightColumnCopyFrame(s32 column);

/* One bit per spawn-gate flag byte. */
FAKE_ALIAS_DECL(u8 D_80144FC4[]);
extern Callback g_AreaMomoTowerOutsideColumnStepHandlers[];
/* D_801F534C */
extern u8       g_AreaMomoTowerOutsideLightUpFrames[4];
/* D_801F5350 */
extern u8       g_AreaMomoTowerOutsideDimOutFrames[4];
/* D_801F5354 */
extern u8       g_AreaMomoTowerOutsideFlickerFrames[4];
/* D_801F5358 */
extern u8       g_AreaMomoTowerOutsideColumnCopyOffsets[8];

/* The spawn records the event queues, 13 bytes each, one per phase. */
enum {
    SEARCH_SPOT_PHASES      = 3,
    SEARCH_SPOT_RECORD_SIZE = 13
};

extern u8 g_SearchSpotRecords[SEARCH_SPOT_PHASES * SEARCH_SPOT_RECORD_SIZE];

/* The event phase the countdown picks, added to 0x5C to index the spawn-gate flags. */
extern u8 g_SearchSpotPhase;

/* func_801F30C0 */
void      Area_BeamBarrierDrawEnd(s32 x, s32 y, s16 radius, u16 angle);
extern u8 D_801F52C4[];

#endif
