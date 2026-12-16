#ifndef OVERLAY_WORLD03_AREA150_13_H
#define OVERLAY_WORLD03_AREA150_13_H

/* The world03/area150/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA150_WATER_JUG_MESSAGES_COUNT 2

/* The request value tables indexed by the selection byte. */
extern u16 g_WaterJugMessages[AREA150_WATER_JUG_MESSAGES_COUNT];

void Area_AnswerPickStep(void);
void UI_MessageAnswerSetFromAnswerMessages(void);
/* func_801F2C38 */
void Area_RefillWaterJugs(void);

#define AREA150_ANSWER_MESSAGE_COUNT 3
extern u16 g_AreaAnswerMessages[AREA150_ANSWER_MESSAGE_COUNT];

#endif
