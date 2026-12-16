#include "engine/slus/slus.h"

/* 2 MiB PS1 RAM size entries read by stup1 to initialize the stack pointer and heap size. */
/* D_8014AAB8 */
const u32 g_SysRamSizes[SLUS_RAM_SIZE_COUNT] = {
    0x00200000u,
    0x00200000u,
    0x00200000u,
    0x00200000u,
};
