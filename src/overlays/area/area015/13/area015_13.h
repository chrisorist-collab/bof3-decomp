#ifndef OVERLAY_WORLD00_AREA015_13_H
#define OVERLAY_WORLD00_AREA015_13_H

/* The world00/area015/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world00.h"

#define AREA015_SUB_STEP_HANDLERS_COUNT    2
#define AREA015_GUARD_LOOK_ANIMS_BYTES     4
#define AREA015_PATROL_STEP_HANDLERS_COUNT 2

FAKE_ALIAS_DECL(u8 g_ScenarioFlags);
extern EncounterZone* const g_EncounterZones[AREA_COUNT];
/* Step tables the step bytes select. */
/* D_801F40F0 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA015_SUB_STEP_HANDLERS_COUNT];

/* D_801F40F8 */
extern u8 g_AreaGuardLookAnims[AREA015_GUARD_LOOK_ANIMS_BYTES];
/* D_801F40F9 */
#define AREA015_GUARD_LOOK_MIRROR_BYTES (AREA015_GUARD_LOOK_ANIMS_BYTES - 1)
extern u8 g_AreaGuardLookMirrors[AREA015_GUARD_LOOK_MIRROR_BYTES];

/* D_801F40FC */
extern PORT(const) Callback g_AreaPatrolStepHandlers[AREA015_PATROL_STEP_HANDLERS_COUNT];

enum {
    AREA_PATROL_LOOK_BYTES = 4
};

extern u8 g_AreaPatrolLookAnims[AREA_PATROL_LOOK_BYTES];

#endif
