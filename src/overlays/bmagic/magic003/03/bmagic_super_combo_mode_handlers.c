#include "magic003_03.h"

/* D_801F0AD8 */
PORT(const)
Callback g_BMagicSuperComboModeHandlers[BMAGIC_SUPER_COMBO_MODE_COUNT] = {
    BMagic_SuperComboInit,         BMagic_SuperComboShowReady,   BMagic_SuperComboShowGo,
    BMagic_SuperComboPickButton,   BMagic_SuperComboReadButton,  BMagic_SuperComboWaitResult,
    BMagic_SuperComboShowHitCount, BMagic_SuperComboStartAttack, BMagic_SuperComboEndAttack,
    BMagic_SuperComboEnd};
