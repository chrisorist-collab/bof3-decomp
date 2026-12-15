#include "logo/logo.h"

/* Hand-written assembly: the C runtime entry runs with no frame, sets `$gp` and tail-jumps to Logo_Main;
 * C89 cannot set `$gp` or end a function in a frameless jump. */
#if USE_ASM
INCLUDE_ASM(__SN_ENTRY_POINT);
#else
/* Out: the words from jtbl_801EB430 up to D_801ECEC0 are zero (`$gp` is set to jtbl_801EB430, which C has no register for), then it jumps to Logo_Main. */
/* func_801CE724 */
static void __SN_ENTRY_POINT(void) {
    u32* word;

    word = &jtbl_801EB430;
    do {
        *word++ = 0;
    } while (word < &g_LogoBssEnd);
    Logo_Main();
}
#endif
