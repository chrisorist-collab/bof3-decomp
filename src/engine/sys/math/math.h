#ifndef OVERLAY_SYS_MATH_H
#define OVERLAY_SYS_MATH_H

#include "types.h"
#include "platform/platform.h"
#include "common/geometry.h"

/* func_8014C47C */
struct PanelSortItem;
void MATH_SwapVectors(struct PanelSortItem* a, struct PanelSortItem* b);
/* func_801AFF64 */
void MATH_SetIdentity(MATRIX* matrix);

#endif
