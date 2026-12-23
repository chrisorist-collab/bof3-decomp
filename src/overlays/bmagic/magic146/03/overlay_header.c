#include "magic146_03.h"

#define BMAGIC_NOTING_MODE_COUNT 3

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x1A8};

Callback noting_data[BMAGIC_NOTING_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_NotingStart, (Callback)Effect_NextStepOnZeroTick, (Callback)Effect_PlayOnce};
