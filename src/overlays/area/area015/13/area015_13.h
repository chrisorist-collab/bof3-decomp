#ifndef OVERLAY_WORLD00_AREA015_13_H
#define OVERLAY_WORLD00_AREA015_13_H

/* The world00/area015/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world00.h"

FAKE_ALIAS_DECL(u8 D_80146871);
extern EncounterZone* const g_EncounterZones[];
/* Step tables the step bytes select. */
/* D_801F40F0 */
extern Callback             g_AreaSubStepHandlers[];

/* D_801F40F8 */
extern u8 g_AreaGuardLookAnims[];
/* D_801F40F9 */
extern u8 g_AreaGuardLookMirrors[];

/* D_801F40FC */
extern Callback g_AreaPatrolStepHandlers[];

enum {
    AREA_PATROL_LOOK_BYTES = 4
};

extern u8 g_AreaPatrolLookAnims[AREA_PATROL_LOOK_BYTES];

#endif
