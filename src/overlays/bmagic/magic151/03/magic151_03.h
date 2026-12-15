#ifndef OVERLAY_BMAGIC_MAGIC151_03_H
#define OVERLAY_BMAGIC_MAGIC151_03_H

/* The bmagic/magic151/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8          g_DragonFormMessageIds[];
extern PartyMember s_BattleBattlerTemplates[BATTLE_PARTY_CHARACTERS_COUNT];

/* The effects the sequence spawns: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicAccessionEffectMode {
    BMAGIC_ACCESSION_EFFECT_DOME,
    BMAGIC_ACCESSION_EFFECT_RAY,
    BMAGIC_ACCESSION_EFFECT_BAND,
    BMAGIC_ACCESSION_EFFECT_GLOW,
    BMAGIC_ACCESSION_EFFECT_SEQUENCE
} BMagicAccessionEffectMode;

#define BMAGIC_ACCESSION_RAY_COUNT 16

/* Azimuth and polar angle pair of one Ascension ray, indexed by ray variant. */
typedef struct AccessionRayAngles {
    u8 azimuth;
    u8 polar;
} AccessionRayAngles;

ASSERT_OFFSET(AccessionRayAngles, polar, 0x01);
ASSERT_SIZE(AccessionRayAngles, 0x02);

/* The steps of a stage of the transformation. */

/* The palette row the battle load copies. */
/* D_80148332 declared in battle/records.h. */
/* The panel x offsets by scroll direction. */
extern s8  D_801EAEA4[];
/* The panel x and y offsets of each battler facing, two bytes a facing. */
extern s8  D_801EB0B0[];
extern s8  D_801EB0B1[];
/* The staged encounter origin and ground height. */
extern s32 D_801EC364;
extern s32 D_801EC368;
extern s32 D_801EC36C;

/* func_800A68A4 */
void Battle_EnterDragonForm(void);

/* func_801DE190 */
void func_801DE190(u8 slot);

/* func_801DE1B0 */
void func_801DE1B0(u8 slot);
/* func_801F14D0 */
void BMagic_AccessionDrawBand(s16 band_height, s16 radius, u16 jitter_mask);

/* D_801F24B8 */
extern Callback           g_BMagicAccessionDomeStepHandlers[];
/* The azimuth and polar angle of each ray by ray index. */
/* D_801F24D0 */
extern AccessionRayAngles g_BMagicAccessionRayAngles[BMAGIC_ACCESSION_RAY_COUNT];
/* D_801F24F0 */
extern Callback           g_BMagicAccessionRayStepHandlers[];
/* D_801F24FC */
extern Callback           g_BMagicAccessionBandStepHandlers[];
/* D_801F250C */
extern Callback           g_BMagicAccessionGlowStepHandlers[];

void BMagic_AccessionDomeDim(void);
void BMagic_AccessionDomeEnd(void);
void BMagic_AccessionDomeGrow(void);
void BMagic_AccessionDomeSpawnRays(void);
void BMagic_AccessionDomeStart(void);
void Effect_StepOnZeroTick(void);
void BMagic_AccessionRayFade(void);
void BMagic_AccessionRayGrow(void);
void BMagic_AccessionRayStart(void);
void BMagic_AccessionBandGrow(void);
void BMagic_AccessionBandStart(void);
void Effect_CountDownByTwoAndEnd(void);
void Effect_Wait(void);
void BMagic_AccessionGlowGrow(void);
void BMagic_AccessionGlowStart(void);
void Effect_RiseUntilTimerZero(void);

void BMagic_AccessionBandUpdate(void);
void BMagic_AccessionDomeUpdate(void);
void BMagic_AccessionRayUpdate(void);
void BMagic_AccessionSequenceUpdate(void);

void BMagic_AccessionInit(void);
void BMagic_AccessionTransformUpdate(void);
void BMagic_AccessionEnd(void);

#endif
