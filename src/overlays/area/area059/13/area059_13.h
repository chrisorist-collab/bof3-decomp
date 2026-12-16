#ifndef OVERLAY_WORLD01_AREA059_13_H
#define OVERLAY_WORLD01_AREA059_13_H

/* The world01/area059/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA059_MODE_HANDLERS_COUNT 2

/* The script copy points at an Actor row of g_Actors; the shared declaration
 * is a byte cursor, so this image views it as the record it addresses. */
#define g_ScriptActor               ((Actor*)g_ScriptActor)

/* D_801F3824 */
extern PORT(const) Callback g_AreaModeHandlers[AREA059_MODE_HANDLERS_COUNT];

/* The first row of the trigger band in the shared Area_TestStepTrigger body. */

#endif
