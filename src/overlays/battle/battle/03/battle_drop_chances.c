#include "battle_03.h"

/* Overlay head .data, 0x801D0CB8..0x801D0F0C: the drop chances and the
 * queued-slot dispatch tables (mode, type and sub-type handlers). */

/* In-overlay dispatch targets (split assembly units). */

/* D_801D0CB8 */
DropChances g_BattleDropChances = {
    0x00, 0x00, 0x01, 0x03, 0x07, 0x1F, 0x7F, 0xFF,
};

/* 0x801D0CC0: the queued slot's mode (+0x06, stored by Battle_AllocEffect)
 * selects one of these four effect handlers; Battle_UpdateEffects copies the
 * table and dispatches for every active slot. */
/* D_801D0CC0 */
ModeHandlers4 g_BattleEffectModeHandlers = {
    Battle_RunBattlerEffect,
    Battle_RunMagicEffect,
    Battle_RunActionEffect,
    Battle_RunBossEffect,
};

/* 0x801D0CD0: mode 0 handler (Battle_RunBattlerEffect) dispatches the queued
 * slot's effect_type (+0x05) here; 19 handlers, indices 0..0x12. */
/* D_801D0CD0 */
BattleBattlerEffectStepHandlers g_BattleBattlerEffectStepHandlers = {
    Battle_EffectIdle,         Battle_UpdateDamageNumber, Battle_UpdateScreenFlash,
    Battle_UpdatePoseActor,    Battle_UpdateScreenFade,   Battle_DispatchScreenEffectMode,
    Battle_UpdateAilmentActor, Battle_UpdateBattlerGhost, func_800C2FF4,
    Battle_RunGeneIcon,        Battle_RunAccessionIcon,   Battle_DispatchAilmentMode,
    Battle_UpdateFormChange,   Battle_RunGeneListIcon,    Battle_RunCommandGridIcon,
    Battle_UpdateJumpAttack,   Battle_UpdateOverlayActor, Battle_UpdateFormRestore,
    Battle_UpdateAfterimage,
};

/* 0x801D0D1C: mode 1 handler (Battle_RunMagicEffect) dispatches the queued
 * slot's effect_type (+0x05) here; 110 handlers; BMagicEffectType names the used indices. */
/* D_801D0D1C */
BattleMagicEffectStepHandlers g_BattleMagicEffectStepHandlers = {
    Battle_EffectIdle,      func_801EF2CC,           Battle_UpdateSlotStatPopup,
    func_801EF75C,          func_801EEF08,           func_801EF56C,
    func_801EEE00,          func_801EF774,           func_801EF210,
    func_801EEFDC,          func_801EEE58,           func_801EF09C,
    func_801EF16C,          func_801EEEE4,           func_801EEF84,
    func_801EF010,          func_801EF3F8,           func_801EEEBC,
    func_801EFF44,          func_801EF2D0,           func_801EEF84,
    func_801EEE4C,          func_801EEF74,           func_801F0018,
    func_801EEDF0,          func_801EEDA0,           func_801EED7C,
    func_801EF310,          func_801EF73C,           func_801EF278,
    func_801EEE70,          func_801F0250,           func_801EF4E0,
    func_801EF014,          func_801EF108,           func_801EF9E4,
    func_801EEF9C,          func_801EEFF4,           func_801EEFB0,
    func_801EF0A8,          func_801EF000,           func_801EEFD0,
    func_801EF0DC,          func_801EED98,           func_801EF158,
    func_801EEEC8,          func_801EF398,           func_801EEF6C,
    func_801EF054,          func_801EEEA4,           func_801EEF70,
    func_801EEF78,          func_801EEF74,           func_801EED70,
    func_801EEE9C,          func_801EEFF8,           func_801EEE5C,
    func_801EEE90,          func_801EF78C,           func_801EEF64,
    func_801EEF48,          func_801EF190,           func_801EEDA4,
    func_801EEF30,          func_801EF1E0,           func_801EF02C,
    func_801EF014,          Battle_UpdateEffectMode, func_801EF9F0,
    func_801EF20C,          func_801EF8CC,           func_801EF2D8,
    Battle_UpdateStatPopup, func_801EEFD8,           func_801EF4C4,
    func_801EEFD4,          func_801EEEA0,           func_801EF080,
    func_801EEED0,          func_801EFAB8,           func_801EEE94,
    func_801EEE38,          func_801EF0C0,           func_801EEE04,
    func_801EEF3C,          func_801EF1B0,           func_801EEF60,
    func_801EEFF8,          func_801EEDE4,           func_801EF0D0,
    func_801EEE68,          func_801EF268,           func_801EEEC0,
    func_800C1D30,          func_801EF064,           func_801EF004,
    func_801EEEE0,          func_801EEF78,           func_801EF330,
    func_801EF00C,          func_801EF114,           func_801EF2D8,
    func_801EEED4,          func_801EEE18,           func_801EEF30,
    func_801EF668,          func_801EEF80,           func_801EEFC0,
    func_801EEE2C,          func_801EF04C,
};

/* 0x801D0ED4: mode 3 handler (Battle_RunBossEffect) dispatches the queued
 * slot's effect_type (+0x05) here; eight handlers. */
/* D_801D0ED4 */
StepHandlers8 g_BattleBossEffectStepHandlers = {
    Battle_EffectIdle, func_801EEE64, func_800C1BEC, func_800C1EA0,
    func_800C1D54,     func_800C26D4, func_800C1E2C, func_800C1AA8,
};

/* 0x801D0EF4 */
/* D_801D0EF4 */
StepHandlers5 g_BattleDamageNumberStepHandlers = {
    Battle_StartDamageNumber,  Battle_HoldDamageNumber, Battle_RiseDamageNumber,
    Battle_BounceDamageNumber, Battle_EndDamageNumber,
};

#define BATTLE_DROP_CHANCES_GAP_BYTES 4

static u8 s_gap_801D0F08[BATTLE_DROP_CHANCES_GAP_BYTES] = {
    0x00,
    0x00,
    0x00,
    0x00,
};
