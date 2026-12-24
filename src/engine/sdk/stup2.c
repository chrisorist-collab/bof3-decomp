#include "engine/slus/slus.h"

/* Hand-written assembly: PsyQ startup code that ends by falling through into stup1 with no epilogue; C89 cannot emit a function with no return path. */
#if USE_ASM
INCLUDE_ASM(stup2);
#else
/* Out: the words from g_SysStartupReturn up to D_80190C60 are zero; the original then falls into stup1, which has no C model. */
/* func_8014AA0C */
static void stup2(void) {
    u32* word;

    word = &g_SysStartupReturn;
    do {
        *word++ = 0;
    } while (word < &D_80190C60);
}
#endif

/* 2 MiB PS1 RAM size entries read by stup1 to initialize the stack pointer and heap size. */
/* D_8014AAB8 */
const u32 g_SysRamSizes[SLUS_RAM_SIZE_COUNT] = {
    0x00200000u,
    0x00200000u,
    0x00200000u,
    0x00200000u,
};
