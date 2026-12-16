#ifndef OVERLAY_WORLD02_AREA100_13_H
#define OVERLAY_WORLD02_AREA100_13_H

/* The world02/area100/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA100_WYNDIA_PORTAL_BEAM_MODE_HANDLERS_COUNT   2
#define AREA100_MODE_HANDLERS_COUNT                      3
#define AREA100_WYNDIA_PORTAL_CHOICE_MESSAGES_COUNT      6
#define AREA100_WYNDIA_PORTAL_PILLAR_MODE_HANDLERS_COUNT 2
#define AREA100_WYNDIA_PORTAL_SETUP_STREAM_BYTES         720
#define AREA100_WYNDIA_PORTAL_SCRIPTS_COUNT              13
#define AREA100_WYNDIA_PORTAL_SCRIPTS_14_STREAM_BYTES    1020
#define AREA100_WYNDIA_PORTAL_SCRIPTS_14_COUNT           20
#define AREA100_WYNDIA_PORTAL_CAMERA_SCRIPT_STREAM_BYTES 36
#define AREA100_WYNDIA_PORTAL_SETUP_LISTS_COUNT          3
#define AREA100_WYNDIA_PORTAL_DEF_QUADS_BYTES            1680

extern PORT(const) Callback g_AreaWyndiaPortalBeamModeHandlers[AREA100_WYNDIA_PORTAL_BEAM_MODE_HANDLERS_COUNT];
/* D_801F4084 */
extern PORT(const) Callback g_AreaModeHandlers[AREA100_MODE_HANDLERS_COUNT];
extern u16 g_AreaWyndiaPortalChoiceMessages[AREA100_WYNDIA_PORTAL_CHOICE_MESSAGES_COUNT];
extern PORT(const) Callback g_AreaWyndiaPortalPillarModeHandlers[AREA100_WYNDIA_PORTAL_PILLAR_MODE_HANDLERS_COUNT];

void Area_ActorSnapToGround(void);
void Area_DrawActorLightPillar(void);

extern u8  g_AreaWyndiaPortalSetupStream[AREA100_WYNDIA_PORTAL_SETUP_STREAM_BYTES];
extern u8* g_AreaWyndiaPortalScripts[AREA100_WYNDIA_PORTAL_SCRIPTS_COUNT];
extern u8  g_AreaWyndiaPortalScripts14Stream[AREA100_WYNDIA_PORTAL_SCRIPTS_14_STREAM_BYTES];
extern u8* g_AreaWyndiaPortalScripts14[AREA100_WYNDIA_PORTAL_SCRIPTS_14_COUNT];
extern u8  g_AreaWyndiaPortalCameraScriptStream[AREA100_WYNDIA_PORTAL_CAMERA_SCRIPT_STREAM_BYTES];
extern u8* g_AreaWyndiaPortalSetupLists[AREA100_WYNDIA_PORTAL_SETUP_LISTS_COUNT];
extern u8  g_AreaWyndiaPortalDefQuads[AREA100_WYNDIA_PORTAL_DEF_QUADS_BYTES];
s32        Area_WyndiaBasementStepTrigger(s32 x, s32 y);

void Area_WyndiaBasementInitCells(void);

#endif
