#ifndef OVERLAY_ETC_COMMU04_06_H
#define OVERLAY_ETC_COMMU04_06_H

/* The etc/commu04/06 overlay's local declarations. Only this image
 * includes the file. */

#include "shared/etc.h"

/* g_EmiOverlayHeader */
/* Entries of the handler tables. */
#define COMMU04_STEP_COUNT  2
#define COMMU04_STEP0_COUNT 7

/* D_801D1750 */
extern PORT(const) Callback g_Commu04StepHandlers[COMMU04_STEP_COUNT];
/* D_801D1758 */
extern PORT(const) Callback g_Commu04Step0StepHandlers[COMMU04_STEP0_COUNT];
/* D_801D1774 */
extern u8 g_FairyCopyHeaderSlide;
/* g_Commu04ItemPanel declared in menu/panel.h. */

/* The overlay's state byte the guarded step advances. */

#endif
