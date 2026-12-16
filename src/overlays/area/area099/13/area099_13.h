#ifndef OVERLAY_WORLD02_AREA099_13_H
#define OVERLAY_WORLD02_AREA099_13_H

/* The world02/area099/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* D_801F4988 */
extern Callback g_AreaRiseHandlers[];

extern s8 g_AreaMountBoumoreRiseOffsets[];

/* D_801F49A0 */
extern Callback g_AreaHopHandlers[];

void Area_RiseStart(void);
void Area_RiseStep(void);
void Area_HopStart(void);
void Area_HopStep(void);

extern u8 g_AreaMountBoumoreHeaderEntryBytes[4];
void      Area_ResetCameraOffsetZ(void);
void      Area_StartTurnScript(void);
void      Area_RiseUpdate(void);
void      Area_HopUpdate(void);
void      Area_BoumoreToggleSceneFlag31(void);
void      Area_SetCellCodeFromFlags(void);

#endif
