#ifndef OVERLAY_BMAGIC_MAGIC169_03_H
#define OVERLAY_BMAGIC_MAGIC169_03_H

/* The bmagic/magic169/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_BENEDICTION_EFFECT_COUNT      80
#define BMAGIC_BENEDICTION_MEMBER_MODE_COUNT 1

typedef StepHandlers4 BMagicBenedictionStepHandlers;

ASSERT_PSX_SIZE(BMagicBenedictionStepHandlers, 0x10);

typedef StepHandlers6 BMagicBenedictionSequenceStepHandlers;

ASSERT_PSX_SIZE(BMagicBenedictionSequenceStepHandlers, 0x18);

/* D_801EEC04 */
extern BMagicBenedictionStepHandlers         g_BMagicBenedictionStepHandlers;
/* g_BMagicBenedictionRunStepHandlers */
/* D_801EEC14 */
extern BMagicBenedictionSequenceStepHandlers g_BMagicBenedictionRunStepHandlers;
/* g_BMagicBenedictionMemberModeHandlers */
/* D_801F0420 */
extern Callback     g_BMagicBenedictionMemberModeHandlers[BMAGIC_BENEDICTION_MEMBER_MODE_COUNT];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicBenedictionEffects[BMAGIC_BENEDICTION_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicBenedictionEffects
#define BMAGIC_EFFECT_COUNT 80

void BMagic_BenedictionStart(void);
void BMagic_BenedictionSpawn(void);
void BMagic_BenedictionWait(void);
void BMagic_BenedictionChildStart(void);
void BMagic_BenedictionMemberFadeStart(void);
void BMagic_BenedictionMemberFadeUp(void);
void Effect_NextStepUnderTickLimit(void);
void BMagic_BenedictionChildFade(void);
void BMagic_BenedictionMemberEnd(void);
void BMagic_BenedictionMoteLaunch(void);
void Effect_RingSpreadRise(void);
void Effect_RingSpreadFade(void);
void BMagic_BenedictionRunStep(void);
void Effect_DrawRings(void);

#endif
