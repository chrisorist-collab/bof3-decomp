#ifndef OVERLAY_BMAGIC_MAGIC095_03_H
#define OVERLAY_BMAGIC_MAGIC095_03_H

/* The bmagic/magic095/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_ICEBLAST_MODE_COUNT          5
#define BMAGIC_ICEBLAST_VERTEX_JITTER_COUNT 60

/* D_801EEC04 */
extern Callback g_BMagicIceblastModeHandlers[BMAGIC_ICEBLAST_MODE_COUNT];
extern s8       g_BMagicIceblastVertexJitter[BMAGIC_ICEBLAST_VERTEX_JITTER_COUNT];

/* func_801F0018 */
void BMagic_IceblastShardUpdate(void);

void BMagic_IceblastStart(void);
void BMagic_IceblastChill(void);
void BMagic_IceblastRise(void);
void BMagic_IceblastSink(void);
void BMagic_IceblastEnd(void);

#endif
