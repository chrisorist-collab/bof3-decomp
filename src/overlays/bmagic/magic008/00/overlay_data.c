#include "magic008_00.h"

/* D_801F1BEC */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_SkillStrikeGrowRun,        (Callback)BMagic_SkillStrikeGlowRun,
    (Callback)BMagic_SkillStrikeEffectUpdate,   (Callback)BMagic_SkillStrikeDashRun,
    (Callback)BMagic_SkillStrikeTwoBlowsUpdate, (Callback)BMagic_SkillStrikeThreeBlowsRun};
/* D_801F1C04 */
Offset2 g_BMagicSkillStrikeDashOffsets[BMAGIC_SKILL_STRIKE_DASH_OFFSET_COUNT] ALIGNED(4) = {
    {0x2000, 0      },
    {0,      0x2000 },
    {0,      -0x2000},
};
