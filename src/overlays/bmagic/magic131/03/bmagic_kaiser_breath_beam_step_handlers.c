#include "magic131_03.h"

/* D_801F1C24 */
PORT(const)
Callback g_BMagicKaiserBreathBeamStepHandlers[BMAGIC_KAISER_BREATH_BEAM_STEP_COUNT] = {
    BMagic_KaiserBreathBeamStart, BMagic_KaiserBreathBeamGrow, BMagic_KaiserBreathBeamEnd};

/* D_801F1C30 */
PORT(const)
Callback g_BMagicKaiserBreathParticleModeHandlers[BMAGIC_KAISER_BREATH_PARTICLE_MODE_COUNT] = {
    BMagic_KaiserBreathUpdateOrb, BMagic_KaiserBreathUpdateSpark};

/* D_801F1C38 */
u8 g_BMagicKaiserBreathOrbPhases[BMAGIC_KAISER_BREATH_ORB_PHASE_COUNT] = {
    0x1E, 0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0C, 0x07, 0x08, 0x09, 0x0A, 0x00, 0x00, 0x00, 0x00};

/* D_801F1C48 */
PORT(const)
Callback g_BMagicKaiserBreathOrbStepHandlers[BMAGIC_KAISER_BREATH_ORB_STEP_COUNT] = {
    BMagic_KaiserBreathOrbStart, BMagic_KaiserBreathOrbGrow, BMagic_KaiserBreathOrbEnd};

/* D_801F1C54 */
u8 g_BMagicKaiserBreathSparkPhases[BMAGIC_KAISER_BREATH_SPARK_PHASE_COUNT] = {
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x3A, 0x3C, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D};

/* D_801F1C74 */
u8 g_BMagicKaiserBreathSparkDepths[BMAGIC_KAISER_BREATH_SPARK_DEPTH_COUNT] = {
    0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15,
    0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C};

/* D_801F1C94 */
PORT(const)
Callback g_BMagicKaiserBreathSparkStepHandlers[BMAGIC_KAISER_BREATH_SPARK_STEP_COUNT] = {
    BMagic_KaiserBreathSparkStart, BMagic_KaiserBreathSparkGrow, BMagic_KaiserBreathSparkEnd};
