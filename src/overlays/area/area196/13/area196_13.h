#ifndef OVERLAY_WORLD04_AREA196_13_H
#define OVERLAY_WORLD04_AREA196_13_H

/* The world04/area196/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The scratchpad work row the step paths read. */
/* The scroll counter the step paths test. */

enum {
    AREA196_RING_SHADE_COUNT       = 12,
    AREA196_STEP_HANDLER_COUNT     = 6,
    AREA196_RING_RADII_COUNT       = 12,
    AREA196_RING_HEIGHT_COUNT      = 12,
    AREA196_COPY_DEPTH_COUNT       = 16,
    AREA196_EXIT_BYTES             = 12,
    AREA196_SETUP_STREAM_BYTES     = 52,
    AREA196_SCRIPT_STREAM_BYTES    = 12,
    AREA196_SCRIPT_COUNT           = 2,
    AREA196_SCRIPTS14_STREAM_BYTES = 188,
    AREA196_SCRIPTS14_COUNT        = 7,
    AREA196_AREA_SCRIPT_COUNT      = 3,
    AREA196_PARTY_MSG_COUNT        = 2,
};

/* D_801F412C */
extern u8                  g_AreaDesertManmoRingShades[AREA196_RING_SHADE_COUNT];
/* The cone's ring radii, ring heights and the per-copy depth rows. */
/* D_801F4150 */
extern u8                  g_AreaDesertManmoRingRadii[AREA196_RING_RADII_COUNT];
/* D_801F415C */
extern u8                  g_AreaDesertManmoRingHeights[AREA196_RING_HEIGHT_COUNT];
/* D_801F4168 */
extern u8                  g_AreaDesertManmoCopyDepths[AREA196_COPY_DEPTH_COUNT];
/* D_801F42F4 */
extern PartyMemberMessages g_PartyMemberMessages[AREA196_PARTY_MSG_COUNT];

/* The image's step passes. */

void UI_MessageShowParty(void);
void Area_ShowPartyMessage1(void);
void Area_SetSceneMode1(void);

extern PORT(const) Callback g_AreaStepHandlers[AREA196_STEP_HANDLER_COUNT];

#endif
