#ifndef OVERLAY_BMAGIC_MAGIC003_03_H
#define OVERLAY_BMAGIC_MAGIC003_03_H

/* The bmagic/magic003/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_SUPER_COMBO_AFTERIMAGE_TINT_COUNT 4
#define BMAGIC_SUPER_COMBO_BOXE_COUNT            5
#define BMAGIC_SUPER_COMBO_BUTTON_CLUT_COUNT     4
#define BMAGIC_SUPER_COMBO_BUTTON_MASK_COUNT     4
#define BMAGIC_SUPER_COMBO_EFFECT_COUNT          32
#define BMAGIC_SUPER_COMBO_HIT_CLUT_COUNT        12
#define BMAGIC_SUPER_COMBO_LABEL_LENGTH_COUNT    4
#define BMAGIC_SUPER_COMBO_LABEL_ROW_COUNT       4
#define BMAGIC_SUPER_COMBO_LABEL_COL_COUNT       13
#define BMAGIC_SUPER_COMBO_MODE_COUNT            10
#define BMAGIC_SUPER_COMBO_PRESS_TIME_COUNT      20

/* The modes of the combo task: the READY and GO labels, the button prompts, the hit count, then the attack. */
typedef enum BMagicSuperComboMode {
    BMAGIC_SUPER_COMBO_MODE_INIT,
    BMAGIC_SUPER_COMBO_MODE_SHOW_READY,
    BMAGIC_SUPER_COMBO_MODE_SHOW_GO,
    BMAGIC_SUPER_COMBO_MODE_PICK_BUTTON,
    BMAGIC_SUPER_COMBO_MODE_READ_BUTTON,
    BMAGIC_SUPER_COMBO_MODE_WAIT_RESULT,
    BMAGIC_SUPER_COMBO_MODE_SHOW_HIT_COUNT,
    BMAGIC_SUPER_COMBO_MODE_START_ATTACK,
    BMAGIC_SUPER_COMBO_MODE_END_ATTACK,
    BMAGIC_SUPER_COMBO_MODE_END
} BMagicSuperComboMode;

/* The most prompts the combo gives. */
#define BMAGIC_SUPER_COMBO_HIT_MAX 32

/* A palette fade colour per row: the signed red, green and blue steps. */
/* D_801F0A78 */
extern RGBS8    g_BMagicSuperComboAfterimageTints[BMAGIC_SUPER_COMBO_AFTERIMAGE_TINT_COUNT];
/* D_801F0A84 */
extern u8       g_BMagicSuperComboPressTimes[BMAGIC_SUPER_COMBO_PRESS_TIME_COUNT];
/* D_801F0A98 */
extern u8       g_BMagicSuperComboButtonMasks[BMAGIC_SUPER_COMBO_BUTTON_MASK_COUNT];
/* The letter count of each label, which centres it, and its glyph codes, 0 at the end and 0xFF for a space. */
/* D_801F0A9C */
extern u8       g_BMagicSuperComboLabelLengths[BMAGIC_SUPER_COMBO_LABEL_LENGTH_COUNT];
/* D_801F0AA0 */
extern u8       g_BMagicSuperComboLabels[BMAGIC_SUPER_COMBO_LABEL_ROW_COUNT][BMAGIC_SUPER_COMBO_LABEL_COL_COUNT];
/* D_801F0AD4 */
extern u8       g_BMagicSuperComboButtonCluts[BMAGIC_SUPER_COMBO_BUTTON_CLUT_COUNT];
/* D_801F0AD8 */
extern Callback g_BMagicSuperComboModeHandlers[BMAGIC_SUPER_COMBO_MODE_COUNT];
extern u8       g_BMagicSuperComboHitCluts[BMAGIC_SUPER_COMBO_HIT_CLUT_COUNT];

/* The boxes by index: the four label backdrops, then the button glyph's; each the corner and the size. */
/* D_801F0B10 */
extern RectU16 g_BMagicSuperComboBoxes[BMAGIC_SUPER_COMBO_BOXE_COUNT];

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
/* D_801F0B38 */
extern BattleEffect g_BMagicSuperComboEffects[BMAGIC_SUPER_COMBO_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicSuperComboEffects
#define BMAGIC_EFFECT_COUNT 32

void BMagic_SuperComboEnd(void);
void BMagic_SuperComboEndAttack(void);
void BMagic_SuperComboInit(void);
void BMagic_SuperComboPickButton(void);
void BMagic_SuperComboReadButton(void);
void BMagic_SuperComboShowGo(void);
void BMagic_SuperComboShowHitCount(void);
void BMagic_SuperComboShowReady(void);
void BMagic_SuperComboStartAttack(void);
void BMagic_SuperComboWaitResult(void);

void BMagic_SuperComboHitImageUpdate(void);

#endif
