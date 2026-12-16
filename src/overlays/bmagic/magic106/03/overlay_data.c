#include "magic106_03.h"

void (*g_BMagicDeathModeHandlers[BMAGIC_DEATH_MODE_COUNT])(void) ALIGNED(4) = {(void (*)(void))BMagic_DeathUpdateStep};
