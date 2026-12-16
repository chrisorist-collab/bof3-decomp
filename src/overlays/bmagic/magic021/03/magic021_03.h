#ifndef OVERLAY_BMAGIC_MAGIC021_03_H
#define OVERLAY_BMAGIC_MAGIC021_03_H

/* The bmagic/magic021/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_BONEBREAK_EFFECT_COUNT 64
#define BMAGIC_BONEBREAK_MOTE_COUNT   3

/* D_801EFE08 */
extern Callback     g_BMagicBonebreakMoteHandlers[BMAGIC_BONEBREAK_MOTE_COUNT];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicBonebreakEffects[BMAGIC_BONEBREAK_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicBonebreakEffects
#define BMAGIC_EFFECT_COUNT 64

typedef StepHandlers3 BMagicBonebreakStepHandlers;

ASSERT_PSX_SIZE(BMagicBonebreakStepHandlers, 0x0C);

typedef StepHandlers6 BMagicBonebreakSequenceStepHandlers;

ASSERT_PSX_SIZE(BMagicBonebreakSequenceStepHandlers, 0x18);

/* D_801EEC04 */
extern BMagicBonebreakStepHandlers g_BMagicBonebreakStepHandlers;

/* D_801EEC10 */
extern BMagicBonebreakSequenceStepHandlers g_BMagicBonebreakHitStepHandlers;

void BMagic_BonebreakStart(void);
void Effect_ReleaseActiveBattlerOnTickerZero(void);
void Effect_SetDuration(void);
void BMagic_BonebreakSpawn(void);
void BMagic_BonebreakWaitScript(void);
void BMagic_BonebreakFade(void);
void BMagic_BonebreakWaitTick(void);
void Effect_End(void);
void BMagic_BonebreakUpdateStep(void);
void BMagic_BonebreakMoteUpdate(void);
void BMagic_BonebreakMoteLaunch(void);
void Effect_CountUpByTwoAndStep(void);
void BMagic_BonebreakEffectEnd(void);

#endif
