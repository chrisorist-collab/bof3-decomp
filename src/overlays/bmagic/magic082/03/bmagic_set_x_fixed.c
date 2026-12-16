/* magic082: code that recurs in other battle magic overlays. */
#include "magic082_03.h"

/* func_801F0A84 */
#include "overlays/bmagic/shared/BMagic_BuffSpikeGlowBody.inc.c"

/* func_801F0A84 */
MATCH void BMagic_BuffSpikeDrawGlow(s32 radius) {
    BMAGIC_BUFF_SPIKE_GLOW_BODY(radius);
}

/* D_801F0C9C */
u8 g_BMagicSteroidsOuterColors[BMAGIC_STEROIDS_OUTER_COLOR_SET_COUNT][BMAGIC_STEROIDS_OUTER_COLOR_STOP_COUNT]
                              [BMAGIC_RGB_CHANNELS] = {
                                  {{96, 192, 96},  {80, 160, 80},  {96, 192, 96},  {80, 160, 80} },
                                  {{96, 96, 192},  {80, 80, 160},  {96, 96, 192},  {80, 80, 160} },
                                  {{192, 64, 64},  {160, 48, 48},  {192, 64, 64},  {160, 48, 48} },
                                  {{192, 192, 96}, {160, 160, 80}, {192, 192, 96}, {160, 160, 80}}
};

/* D_801F0CCC */
u8 g_BMagicSteroidsInnerColors[BMAGIC_STEROIDS_INNER_COLOR_SET_COUNT][BMAGIC_STEROIDS_INNER_COLOR_STOP_COUNT]
                              [BMAGIC_RGB_CHANNELS] = {
                                  {{80, 160, 80},  {64, 128, 64},  {80, 160, 80},  {64, 128, 64} },
                                  {{80, 80, 160},  {64, 64, 128},  {80, 80, 160},  {64, 64, 128} },
                                  {{160, 48, 48},  {128, 32, 32},  {160, 48, 48},  {128, 32, 32} },
                                  {{160, 160, 80}, {128, 128, 64}, {160, 160, 80}, {128, 128, 64}}
};

/* D_801F0CFC */
u8 g_BMagicSteroidsRingColors[BMAGIC_STEROIDS_RING_COLOR_COUNT][BMAGIC_RGB_CHANNELS] = {
    {3, 5, 2},
    {2, 3, 5},
    {5, 3, 2},
    {5, 5, 2}
};

/* D_801F0D08 */
u8 g_BMagicSteroidsGlowColors[BMAGIC_STEROIDS_GLOW_COLOR_COUNT][BMAGIC_RGB_CHANNELS] = {
    {1, 5, 1},
    {1, 1, 5},
    {5, 1, 1},
    {5, 5, 1}
};
