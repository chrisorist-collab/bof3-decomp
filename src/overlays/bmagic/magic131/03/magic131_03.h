#ifndef OVERLAY_BMAGIC_MAGIC131_03_H
#define OVERLAY_BMAGIC_MAGIC131_03_H

/* The bmagic/magic131/03 overlay (KaiserBreath, ability 0x83). Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 4

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_KAISER_BREATH_BEAM_STEP_COUNT     3
#define BMAGIC_KAISER_BREATH_ORB_PHASE_COUNT     16
#define BMAGIC_KAISER_BREATH_ORB_STEP_COUNT      3
#define BMAGIC_KAISER_BREATH_PARTICLE_MODE_COUNT 2
#define BMAGIC_KAISER_BREATH_SPARK_DEPTH_COUNT   32
#define BMAGIC_KAISER_BREATH_SPARK_PHASE_COUNT   32
#define BMAGIC_KAISER_BREATH_SPARK_STEP_COUNT    3
#define BMAGIC_RING_UV_ROW_COUNT                 16

/* The effects the task spawns: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicKaiserBreathEffectMode {
    BMAGIC_KAISER_BREATH_EFFECT_DRAGON,
    BMAGIC_KAISER_BREATH_EFFECT_FLASH,
    BMAGIC_KAISER_BREATH_EFFECT_RINGS,
    BMAGIC_KAISER_BREATH_EFFECT_BEAM
} BMagicKaiserBreathEffectMode;

/* The particles of the breath: header.mode picks the routine g_BMagicKaiserBreathParticleModeHandlers runs. */
typedef enum BMagicKaiserBreathParticleMode {
    BMAGIC_KAISER_BREATH_PARTICLE_ORB,
    BMAGIC_KAISER_BREATH_PARTICLE_SPARK
} BMagicKaiserBreathParticleMode;

/* The orbs and the sparks the breath spawns. */
#define BMAGIC_KAISER_BREATH_ORB_COUNT        8
#define BMAGIC_KAISER_BREATH_SPARK_COUNT      28

#define BMAGIC_KAISER_BREATH_PARTICLE_COUNT   48
#define BMAGIC_KAISER_BREATH_RINGS_STEP_COUNT 3

/* Pointers to character-indexed archive ids, one row of two per g_Battle.dragon_form. */
extern u16* g_BattleDragonArchives[DRAGON_ARCHIVE_FORM_COUNT][DRAGON_ARCHIVE_FACING_COUNT];

/* D_801F1BF4 */
/* The ring UV rows held in the table's first words, read by the ring draw. */
/* D_801F1C14 */
extern u8            g_BMagicRingUvRows[BMAGIC_RING_UV_ROW_COUNT];
/* D_801F1C24 */
extern Callback      g_BMagicKaiserBreathBeamStepHandlers[BMAGIC_KAISER_BREATH_BEAM_STEP_COUNT];
/* D_801F1C30 */
extern Callback      g_BMagicKaiserBreathParticleModeHandlers[BMAGIC_KAISER_BREATH_PARTICLE_MODE_COUNT];
/* The orbit phase of each orb, by its index; the angle is the phase shifted left by 7. */
/* D_801F1C38 */
extern u8            g_BMagicKaiserBreathOrbPhases[BMAGIC_KAISER_BREATH_ORB_PHASE_COUNT];
/* D_801F1C48 */
extern Callback      g_BMagicKaiserBreathOrbStepHandlers[BMAGIC_KAISER_BREATH_ORB_STEP_COUNT];
/* The orbit phase of each spark, by its index; the angle is the phase shifted left by 6. */
/* D_801F1C54 */
extern u8            g_BMagicKaiserBreathSparkPhases[BMAGIC_KAISER_BREATH_SPARK_PHASE_COUNT];
/* The depth of each spark in the 0x40 units its position adds. */
/* D_801F1C74 */
extern u8            g_BMagicKaiserBreathSparkDepths[BMAGIC_KAISER_BREATH_SPARK_DEPTH_COUNT];
/* D_801F1C94 */
extern Callback      g_BMagicKaiserBreathSparkStepHandlers[BMAGIC_KAISER_BREATH_SPARK_STEP_COUNT];
/* D_801F1CA0 */
extern BMagicEffect  g_BMagicKaiserBreathParticles[BMAGIC_KAISER_BREATH_PARTICLE_COUNT];
/* D_801F24E0 */
extern BMagicEffect* g_BMagicKaiserBreathParticle;

/* Places the orbit point of a KaiserBreath orb or spark. */
#define MAGIC131_ORBIT_PLACE(TABLE, SHIFT)                                                                   \
    phase       = TABLE[g_BMagicKaiserBreathParticle->index];                                                \
    angle_cell  = &g_ScratchPad.cells.halves[3];                                                             \
    *angle_cell = phase << (SHIFT);                                                                          \
    g_BMagicKaiserBreathParticle->pos.x.fixed =                                                              \
        g_AreaScrollTargetX + ((rsin(phase << (SHIFT)) * (s16)g_BMagicKaiserBreathParticle->phase_0C) >> 3); \
    g_BMagicKaiserBreathParticle->pos.y.fixed =                                                              \
        g_AreaScrollTargetY + ((rcos(*angle_cell) * (s16)g_BMagicKaiserBreathParticle->phase_0C) >> 3)

/* The grow step of a KaiserBreath orbit. */
#define MAGIC131_ORBIT_GROW(TABLE, SHIFT)                       \
    g_BMagicKaiserBreathParticle->radius += 2;                  \
    g_BMagicKaiserBreathParticle->phase_0C += 0x20;             \
    MAGIC131_ORBIT_PLACE(TABLE, SHIFT);                         \
    if ((s16)g_BMagicKaiserBreathParticle->phase_0C == 0x200) { \
        g_BMagicKaiserBreathParticle->header.step++;            \
    }

/* The closing step of a KaiserBreath orbit. */
#define MAGIC131_ORBIT_CLOSE(TABLE, SHIFT)                                               \
    g_BMagicKaiserBreathParticle->phase_0C += 0x10;                                      \
    MAGIC131_ORBIT_PLACE(TABLE, SHIFT);                                                  \
    timer                                  = g_BMagicKaiserBreathParticle->timer_05 - 2; \
    g_BMagicKaiserBreathParticle->timer_05 = timer;                                      \
    if (timer == 0) {                                                                    \
        g_BattleEffectBattler->param.timer -= 1;                                         \
        BMagic_KaiserBreathFreeParticle();                                               \
    }

void Effect_ClearTimerNextStep(void);
void Effect_CountDownAndStep(void);
void Effect_CountUpByTwoAndStep(void);
void Effect_TickOnTimerZero(void);
void BMagic_KaiserBreathBeamEnd(void);
void BMagic_KaiserBreathBeamGrow(void);
void BMagic_KaiserBreathBeamStart(void);
void BMagic_KaiserBreathUpdateOrb(void);
void BMagic_KaiserBreathUpdateSpark(void);
void BMagic_KaiserBreathOrbEnd(void);
void BMagic_KaiserBreathOrbGrow(void);
void BMagic_KaiserBreathOrbStart(void);
void BMagic_KaiserBreathSparkEnd(void);
void BMagic_KaiserBreathSparkGrow(void);
void BMagic_KaiserBreathSparkStart(void);

void BMagic_KaiserBreathRingsEnd(void);

#endif
