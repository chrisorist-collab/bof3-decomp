#include "engine/game/00/game_00.h"

#define STEP_HEIGHT_PAD_WORDS 4

/* func_801BB86C */
MATCH s32 Area_IsStepTooHigh(s16 from_x0, s16 from_x1, s16 from_y0, s16 from_y1, u8 probe_mode) {
    /* 16-byte frame slot the body never reads; a smaller one changes the bytes. */
    s32 work[STEP_HEIGHT_PAD_WORDS];
    s32 step_height;

    (void)work;
    step_height = Area_HeightReadStep(((from_x0 + from_x1) << 16) >> 1, ((from_y0 + from_y1) << 16) >> 1, probe_mode);
    if (g_ScratchPad.cells.bytes[0] != 0 && (step_height << 16) > 0x400000) {
        return 1;
    }
    return 0;
}
