#ifndef OVERLAY_WORLD00_AREA021_13_H
#define OVERLAY_WORLD00_AREA021_13_H

/* The world00/area021/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world00.h"
#include "platform/platform.h"

#define AREA021_PRICE_FORMAT_BYTES 4

/* D_801F2C04 */
extern char g_AreaPriceFormat[AREA021_PRICE_FORMAT_BYTES];

/* func_801F2C08 */
void Area_DoNothing(void);
/* func_801F2C10 */
void Area_AnswerPayZenny(void);
/* func_801F2C6C */
void UI_MessageAnswerSetFromAnswerMessages(void);
/* func_801F2C98 */
void Area_AnswerSellHerb(void);

#define AREA021_ANSWER_MESSAGE_COUNT 5
extern u16 g_AreaAnswerMessages[AREA021_ANSWER_MESSAGE_COUNT];

#endif
