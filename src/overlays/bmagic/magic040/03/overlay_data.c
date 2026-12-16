#include "magic040_03.h"

/* D_801EFC74 */
Pos2 g_BMagicEnlightenCharacterOffsets[BMAGIC_ENLIGHTEN_CHARACTER_OFFSET_COUNT][VEC2_AXIS_COUNT] ALIGNED(4) = {
    {{0, -20},  {1, -23} },
    {{-7, -28}, {2, -26} },
    {{9, -43},  {-7, -40}},
    {{2, -22},  {1, -20} },
    {{4, -41},  {2, -38} },
    {{-5, -34}, {-9, -32}},
    {{0, -7},   {0, -6}  },
    {{-3, -26}, {9, -20} },
    {{7, -32},  {-1, -33}},
    {{0, 0},    {0, 0}   },
    {{0, 0},    {0, 0}   }
};
/* D_801EFCCC */
Pos2 g_BMagicEnlightenFormOffsets[BMAGIC_ENLIGHTEN_FORM_OFFSET_COUNT][VEC2_AXIS_COUNT] ALIGNED(4) = {
    {{22, -6},  {12, -12} },
    {{51, -15}, {54, -26} },
    {{-8, -52}, {-12, -55}},
    {{7, -5},   {53, -26} },
    {{25, -13}, {29, -27} },
    {{33, 6},   {29, -20} },
    {{7, -5},   {16, -10} },
    {{24, -36}, {20, -44} },
    {{14, -29}, {49, -55} },
    {{14, -37}, {11, -36} },
    {{-3, -26}, {9, -20}  }
};
/* D_801EFD24 */
u8 g_BMagicEnlightenFormTypes[BMAGIC_ENLIGHTEN_FORM_TYPE_COUNT] ALIGNED(4) = {
    0x00, 0x01, 0x02, 0x03, 0x0A, 0x01, 0x00, 0x0A, 0x0A, 0x00, 0x00, 0x08,
    0x02, 0x03, 0x04, 0x09, 0x09, 0x06, 0x06, 0x00, 0x00, 0x05, 0x05, 0x07};
