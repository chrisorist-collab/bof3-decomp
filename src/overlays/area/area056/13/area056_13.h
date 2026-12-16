#ifndef OVERLAY_WORLD01_AREA056_13_H
#define OVERLAY_WORLD01_AREA056_13_H

/* The world01/area056/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA056_SUB_STEP_HANDLERS_COUNT 3

FAKE_ALIAS_DECL(u8 g_Scenario3FlagByte1);
/* D_801F3898 */
extern PORT(const) Callback g_AreaSubStepHandlers[AREA056_SUB_STEP_HANDLERS_COUNT];

void Area_AnswerSetCellPalette(void);
void Area_CatacombsDropLand(void);

#endif
