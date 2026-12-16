#include "magic106_03.h"

void (*g_BMagicDeathModeHandlers[1])(void) ALIGNED(4) = {(void (*)(void))BMagic_DeathUpdateStep};
