#include "magic008_00.h"

static EMIModuleId                                                s_BMagicModuleId = 0x14F;
/* D_801EEC04 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeGrowModeHandlers ALIGNED(4)       = {
    {(Callback)BMagic_SkillStrikeGrowInit, (Callback)BMagic_SkillStrikeRecover, (Callback)Effect_StartPlaying,
     (Callback)Effect_PlayOnce}
};
/* D_801EEC14 */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeGlowModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeGlowInit, (Callback)BMagic_SkillStrikeGlowEnd, (Callback)Effect_PlayOnce}
};
/* D_801EEC20 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeDashModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeDashInit, (Callback)BMagic_SkillStrikeDashEnd,
     (Callback)BMagic_SkillStrikeDashStartPlay, (Callback)Effect_PlayOnce}
};
/* D_801EEC30 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeSurgeModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeTwoBlowsInit, (Callback)BMagic_SkillStrikeTwoBlowsEnd,
     (Callback)BMagic_SkillStrikeTwoBlowsStartPlay, (Callback)Effect_PlayOnce}
};
/* D_801EEC40 */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeThreeBlowsStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeThreeBlowsInit, (Callback)BMagic_SkillStrikeThreeBlowsEnd,
     (Callback)BMagic_SkillStrikeThreeBlowsStartPlay}
};
/* D_801EEC4C */
BMagicSkillStrikeModeHandlers g_BMagicSkillStrikeModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeInit, (Callback)BMagic_SkillStrikeSpawnFollowUp, (Callback)Effect_StartOnZeroTick}
};
/* D_801EEC58 */
BMagicSkillStrikeSequenceStepHandlers g_BMagicSkillStrikeGrowStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeGrowStart, (Callback)BMagic_SkillStrikeGrowScaleUp,
     (Callback)BMagic_SkillStrikeGrowStrike, (Callback)BMagic_SkillStrikeGrowWait,
     (Callback)BMagic_SkillStrikeGrowScaleDown, (Callback)Effect_End}
};
/* D_801EEC70 */
BMagicSkillStrikeGlowStepHandlers g_BMagicSkillStrikeGlowStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeGlowStart, (Callback)BMagic_SkillStrikeGlowBrighten,
     (Callback)BMagic_SkillStrikeGlowStrike, (Callback)BMagic_SkillStrikeGlowWait,
     (Callback)BMagic_SkillStrikeGlowDim}
};
/* D_801EEC84 */
BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeEffectStart, (Callback)BMagic_SkillStrikeEffectSwing,
     (Callback)BMagic_SkillStrikeEffectHit, (Callback)BMagic_SkillStrikeEffectEnd}
};
/* D_801EEC94 */
BMagicSkillStrikeSequenceStepHandlers g_BMagicSkillStrikeDashStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeDashStart, (Callback)BMagic_SkillStrikeDashFlicker,
     (Callback)BMagic_SkillStrikeDashStrike, (Callback)BMagic_SkillStrikeDashWait, (Callback)BMagic_SkillStrikeDashFade,
     (Callback)BMagic_SkillStrikeDashClear}
};
/* D_801EECAC */
BMagicSkillStrikeTwoBlowsStepHandlers g_BMagicSkillStrikeTwoBlowsStepHandlers ALIGNED(4) = {
    {(Callback)Effect_SetDuration, (Callback)BMagic_SkillStrikeTwoBlowsStrike, (Callback)BMagic_SkillStrikeTwoBlowsWait,
     (Callback)BMagic_SkillStrikeTwoBlowsHit, (Callback)BMagic_SkillStrikeTwoBlowsStrike,
     (Callback)BMagic_SkillStrikeTwoBlowsWait, (Callback)BMagic_SkillStrikeTwoBlowsClear}
};
/* D_801EECC8 */
BMagicSkillStrikeThreeBlowsStepHandlers g_BMagicSkillStrikeComboStepHandlers ALIGNED(4) = {
    {(Callback)BMagic_SkillStrikeThreeBlowsStart, (Callback)BMagic_SkillStrikeThreeBlowsStrike,
     (Callback)BMagic_SkillStrikeThreeBlowsWait, (Callback)BMagic_SkillStrikeThreeBlowsHit,
     (Callback)BMagic_SkillStrikeThreeBlowsStrike, (Callback)BMagic_SkillStrikeThreeBlowsWait,
     (Callback)BMagic_SkillStrikeThreeBlowsHit, (Callback)BMagic_SkillStrikeThreeBlowsStrike,
     (Callback)BMagic_SkillStrikeThreeBlowsWait, (Callback)BMagic_SkillStrikeThreeBlowsClear}
};
