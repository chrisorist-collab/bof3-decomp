/* exe/logo data at 0x801D78B8 (44 bytes), embedded in .text between the
 * functions and read by DecDCTvlc and func_801D7884.  The
 * tail holds two constants. */

#include "logo.h"

enum {
    VLC_CONSTANT_WORDS = 11
};

u32 D_801D78B8[VLC_CONSTANT_WORDS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0x0c017350, 0x3796da,
};
