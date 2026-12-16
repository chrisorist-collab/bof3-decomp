#ifndef OVERLAY_WORLD02_AREA079_13_H
#define OVERLAY_WORLD02_AREA079_13_H

/* The world02/area079/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA079_CONTEST_ROW_PICK_MESSAGES_COUNT 6
#define AREA079_SUB_STEP_HANDLERS_COUNT         2
#define AREA079_CONTEST_SHAKE_OFFSETS_BYTES     16

extern u16 g_AreaContestRowPickMessages[AREA079_CONTEST_ROW_PICK_MESSAGES_COUNT];
/* D_801F4C7C */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA079_SUB_STEP_HANDLERS_COUNT];
extern s8 g_AreaContestShakeOffsets[AREA079_CONTEST_SHAKE_OFFSETS_BYTES];

#endif
