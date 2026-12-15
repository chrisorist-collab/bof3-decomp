#include "logo/logo.h"

/* Hand-written assembly: an `addi` overflow trap on the size and a branch into the next function, func_801D7568;
 * C89 has neither. */
#if USE_ASM
INCLUDE_ASM(DecDCTvlcSize);
#else
/* In: `$a0` size. Out: the word at D_801D7544 holds twice the size, or 0x00FFFFFF for a size of 1 or less (func_801D7568, which the branch enters); returns the old word. */
/* func_801D7548 */
int DecDCTvlcSize(int size) {
    u32* word;
    u32  old;

    word = (u32*)g_LogoVlcSizeLimit;
    old  = *word;
    if (size > 1) {
        *word = size * 2;
    } else {
        *word = 0x00FFFFFF;
    }
    return old;
}
#endif
