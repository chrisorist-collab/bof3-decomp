#ifndef OVERLAY_BMAGIC_MAGIC015_00_H
#define OVERLAY_BMAGIC_MAGIC015_00_H

/* The bmagic/magic015/00 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 4

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_CHARGE_IMAGE_STEP_COUNT      7
#define BMAGIC_CHARGE_IMAGE_TINT_STEP_COUNT 2
#define BMAGIC_FLYING_KICK_IMAGE_STEP_COUNT 7

/* The effects Charge starts: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicChargeEffectMode {
    BMAGIC_CHARGE_EFFECT_LEAD,
    BMAGIC_CHARGE_EFFECT_TRAIL
} BMagicChargeEffectMode;

/* The effect Flying Kick starts; modes 1 and 2 belong to the other entries. */
#define BMAGIC_FLYING_KICK_EFFECT_IMAGE 3

typedef StepHandlers4 BMagicFlyingKickModeHandlers;

ASSERT_PSX_SIZE(BMagicFlyingKickModeHandlers, 0x10);

typedef StepHandlers8 BMagicChargeLeadStepHandlers;

ASSERT_PSX_SIZE(BMagicChargeLeadStepHandlers, 0x20);

typedef StepHandlers5 BMagicChargeTrailStepHandlers;

ASSERT_PSX_SIZE(BMagicChargeTrailStepHandlers, 0x14);

/* D_801EEC04 */
extern BMagicFlyingKickModeHandlers  g_BMagicChargeTaskModeHandlers;
/* D_801EEC14 */
extern BMagicFlyingKickModeHandlers  g_BMagicAirRaidModeHandlers;
/* D_801EEC24 */
extern BMagicFlyingKickModeHandlers  g_BMagicFlyingKickTaskModeHandlers;
/* D_801EEC34 */
extern BMagicChargeLeadStepHandlers  g_BMagicChargeLeadStepHandlers;
/* D_801EEC54 */
extern BMagicChargeTrailStepHandlers g_BMagicChargeTrailStepHandlers;
/* D_801EEC68 */
extern Callback                      g_BMagicChargeImageStepHandlers[BMAGIC_CHARGE_IMAGE_STEP_COUNT];

/* Per-strength tint steps of the magic015 landing effect: the red step, then the green and blue step. */
typedef struct FlyingKickTintStep {
    u8 r;
    u8 gb;
} FlyingKickTintStep;

ASSERT_OFFSET(FlyingKickTintStep, gb, 0x01);
ASSERT_SIZE(FlyingKickTintStep, 0x02);

extern FlyingKickTintStep g_BMagicChargeImageTintSteps[BMAGIC_CHARGE_IMAGE_TINT_STEP_COUNT];
/* The battle/battle/15 sprite-cell routines, called with a battler or the effect work record. */
/* func_800AFB48 */
u32                       Battle_CopyCellPalette(PartyMember* record);
/* func_800AFAB8 */
void                      Battle_ClearCellPaletteEntry(PartyMember* record);
/* D_801EEC84 */
extern Callback           g_BMagicFlyingKickImageStepHandlers[BMAGIC_FLYING_KICK_IMAGE_STEP_COUNT];

/* Fades the tint down to -0x80, then once the effect battler's param is 1 and the fade is done, moves the effect onto that battler and advances. Needs a local `s8 tint`. */
#define EFFECT_APPEAR_AT_BATTLER()                                                                   \
    tint = (s8)SELF(PartyMember)->tint.rgb.r;                                                        \
    if (tint != -0x80) {                                                                             \
        SELF(PartyMember)->tint.rgb.r = tint - 0x10;                                                 \
        SELF(PartyMember)->tint.rgb.g -= 0x10;                                                       \
        SELF(PartyMember)->tint.rgb.b -= 0x10;                                                       \
    }                                                                                                \
    if ((g_BattleEffectBattler->param.timer == 1) && ((s8)SELF(PartyMember)->tint.rgb.r == -0x80) && \
        (Script_AnimStepOnce() & BYTE_MASK)) {                                                       \
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;                         \
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;                         \
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;                         \
        SELF(PartyMember)->header.step++;                                                            \
    }

void BMagic_ChargeInit(void);
void BMagic_ChargeEnd(void);
void Effect_PlayOnce(void);
void BMagic_ChargeCopyBattler(void);
void BMagic_AirRaidEnd(void);
void BMagic_AirRaidStartPlay(void);
void BMagic_FlyingKickInit(void);
void BMagic_FlyingKickEnd(void);
void BMagic_FlyingKickStartPlay(void);
void BMagic_ChargeLeadStart(void);
void BMagic_ChargeLeadWaitAnim(void);
void BMagic_ChargeLeadStrike(void);
void BMagic_ChargeLeadReturn(void);
void BMagic_ChargeLeadWaitTrail(void);
void BMagic_ChargeLeadStretch(void);
void BMagic_ChargeLeadRestore(void);
void Effect_End(void);
void BMagic_ChargeTrailStart(void);
void BMagic_ChargeTrailWaitAnim(void);
void BMagic_ChargeTrailApproach(void);
void BMagic_ChargeTrailReturn(void);
void Effect_TickDownAndClear(void);
void BMagic_ChargeImageStart(void);
void BMagic_ChargeImageRise(void);
void BMagic_ChargeImageStrike(void);
void BMagic_ChargeImageFall(void);
void BMagic_ChargeImageRejoin(void);
void BMagic_ChargeImageReturn(void);
void BMagic_ChargeImageFade(void);
void BMagic_FlyingKickImageStart(void);
void BMagic_FlyingKickImageRise(void);
void BMagic_FlyingKickImageStrike(void);
void BMagic_FlyingKickImageFall(void);
void BMagic_FlyingKickImageRejoin(void);
void BMagic_FlyingKickImageFade(void);
void BMagic_FlyingKickImageEnd(void);
void BMagic_ChargeLeadUpdate(void);
void BMagic_ChargeTrailUpdate(void);
void BMagic_ChargeImageUpdate(void);
void BMagic_FlyingKickImageUpdate(void);

#endif
