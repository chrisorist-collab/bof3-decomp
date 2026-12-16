#include "magic064_03.h"

/* D_801F1394 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {Effect_ClearTimerNextStep, BMagic_WeretigerDimDown,
                                                                 BMagic_WeretigerDimWaitOwner, BMagic_WeretigerDimUp};

/* D_801F13A4 */
Vec2U16 g_BMagicWeretigerSpriteUVs[BMAGIC_WERETIGER_SPRITE_U_V_COUNT] = {
    {0x0000, 0x0000},
    {0x0000, 0x0050},
    {0x0058, 0x0000},
    {0x0058, 0x0050}
};

/* D_801F13B4 */
Magic064Ring g_BMagicWeretigerRings[BMAGIC_WERETIGER_RING_COUNT] = {0};

/* D_801F28B4 */
Magic064Ring* g_BMagicWeretigerActiveRing = 0;
