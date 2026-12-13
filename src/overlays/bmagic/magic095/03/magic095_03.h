#ifndef OVERLAY_BMAGIC_MAGIC095_03_H
#define OVERLAY_BMAGIC_MAGIC095_03_H

/* The bmagic/magic095/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern Callback g_BMagicIceblastModeHandlers[5];
extern s8       g_BMagicIceblastVertexJitter[];

/* func_801F0018 */
void BMagic_IceblastShardUpdate(void);

void BMagic_IceblastStart(void);
void BMagic_IceblastChill(void);
void BMagic_IceblastRise(void);
void BMagic_IceblastSink(void);
void BMagic_IceblastEnd(void);

#endif
