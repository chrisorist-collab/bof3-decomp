#ifndef OVERLAY_WORLD03_AREA142_13_H
#define OVERLAY_WORLD03_AREA142_13_H

/* The world03/area142/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The state handler table the dispatcher indexes. */
extern Callback g_AreaDreamSpiralStepHandlers[];
/* The tile ring's two phase signs, read by their own address after the payload's first records. */
extern s8       g_AreaTileRingSigns[];
/* The state handler tables the dispatchers index. */
/* D_801F3B7C */
extern Callback g_AreaSubStepHandlers[];

/* func_801F2C04 */
void Area_DreamSpiralUpdate(void);
void Effect_ClearTimerNextStep(void);
/* func_801F2C90 */
void Area_DreamSpiralAdvance(void);
/* func_801F3118 */
void Area_DreamDrawTileRing(void);

#endif
