#ifndef OVERLAY_WORLD02_AREA100_13_H
#define OVERLAY_WORLD02_AREA100_13_H

/* The world02/area100/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern Callback g_AreaWyndiaPortalBeamModeHandlers[];
/* D_801F4084 */
extern Callback g_AreaModeHandlers[];
extern u16      g_AreaWyndiaPortalChoiceMessages[];
extern Callback g_AreaWyndiaPortalPillarModeHandlers[];

void Area_ActorSnapToGround(void);
void Area_DrawActorLightPillar(void);

extern u8  g_AreaWyndiaPortalSetupStream[];
extern u8* g_AreaWyndiaPortalScripts[];
extern u8  g_AreaWyndiaPortalScripts14Stream[];
extern u8* g_AreaWyndiaPortalScripts14[];
extern u8  g_AreaWyndiaPortalCameraScriptStream[];
extern u8* g_AreaWyndiaPortalSetupLists[];
extern u8  g_AreaWyndiaPortalDefQuads[];
s32        Area_WyndiaBasementStepTrigger(s32 x, s32 y);

void Area_WyndiaBasementInitCells(void);

#endif
