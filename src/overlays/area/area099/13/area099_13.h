#ifndef OVERLAY_WORLD02_AREA099_13_H
#define OVERLAY_WORLD02_AREA099_13_H

/* The world02/area099/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

enum {
    AREA099_EXIT_BYTES           = 96,
    AREA099_TILE_RUN_BYTES       = 24,
    AREA099_SETUP_STREAM_BYTES   = 312,
    AREA099_SCRIPT_STREAM_BYTES  = 556,
    AREA099_RISE_OFFSET_COUNT    = 16,
    AREA099_RISE_HANDLER_COUNT   = 2,
    AREA099_HOP_HANDLER_COUNT    = 2,
    AREA099_HEADER_ENTRY_BYTES   = 4,
    AREA099_DEF_ROW_COUNT        = 1,
    AREA099_SCRIPTS_SIZE         = 14,
    AREA099_SCRIPTS14STREAM_SIZE = 1120,
    AREA099_SCRIPTS14_SIZE       = 18,
    AREA099_CAMERASCRIPT0_SIZE   = 124,
    AREA099_CAMERASCRIPTS_SIZE   = 1,
    AREA099_SETUPCHAIN_SIZE      = 32,
    AREA099_SETUPLISTS_SIZE      = 2,
    AREA099_DEFQUADS_SIZE        = 3640,
    AREA099_ROUTEPOINTS_SIZE     = 60,
    AREA099_AREASCRIPTS_SIZE     = 6,
};

/* D_801F4988 */
extern PORT(const) Callback g_AreaRiseHandlers[AREA099_RISE_HANDLER_COUNT];

extern s8 g_AreaMountBoumoreRiseOffsets[AREA099_RISE_OFFSET_COUNT];

/* D_801F49A0 */
extern PORT(const) Callback g_AreaHopHandlers[AREA099_HOP_HANDLER_COUNT];

void Area_RiseStart(void);
void Area_RiseStep(void);
void Area_HopStart(void);
void Area_HopStep(void);

extern u8 g_AreaMountBoumoreHeaderEntryBytes[AREA099_HEADER_ENTRY_BYTES];
void      Area_ResetCameraOffsetZ(void);
void      Area_StartTurnScript(void);
void      Area_RiseUpdate(void);
void      Area_HopUpdate(void);
void      Area_BoumoreToggleSceneFlag31(void);
void      Area_SetCellCodeFromFlags(void);

#endif
