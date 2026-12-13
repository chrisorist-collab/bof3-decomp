#include "magic004_03.h"

/* D_801EFE10 */
RGBU8 g_BMagicElementalStrikeTints[ELEMENTAL_STRIKE_TINT_COUNT] ALIGNED(4) = {
    {16, 16, 0 },
    {16, 4,  4 },
    {16, 16, 16},
    {4,  16, 4 },
    {8,  8,  16},
    {16, 4,  4 },
    {8,  8,  8 },
    {8,  0,  8 },
    {16, 4,  4 },
    {8,  8,  16},
    {16, 16, 0 },
    {8,  8,  8 }
};
/* D_801EFE34 */
u8       g_BMagicElementalStrikePlaceStepHandlers[12] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x0F, 0x00,
                                                                    0x00, 0x1E, 0x00, 0x00, 0x00, 0x00};
/* D_801EFE40 */
u16      g_BMagicElementalStrikeHitCues[12] ALIGNED(4)           = {0x0101, 0x0101, 0x0000, 0x0101, 0x0102, 0x0101,
                                                                    0x0101, 0x0102, 0x0000, 0x0000, 0x0000, 0x0000};
/* D_801EFE58 */
Callback g_BMagicEffectModeHandlers[2] ALIGNED(4)                = {(Callback)BMagic_ElementalStrikeCopyUpdate,
                                                                    (Callback)BMagic_UpdateStep};
/* D_801EFE60 */
Callback BMagic_StepHandlers[3] ALIGNED(4)                       = {(Callback)Effect_StepWhileTickUnderTwo,
                                                                    (Callback)BMagic_ElementalStrikePlaceAtActor,
                                                                    (Callback)BMagic_ElementalStrikeBurst};
