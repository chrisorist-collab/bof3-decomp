#ifndef OVERLAY_BMAGIC_MAGIC008_00_H
#define OVERLAY_BMAGIC_MAGIC008_00_H

/* The bmagic/magic008/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* header.mode of the strike effect: g_BMagicEffectModeHandlers runs BMagic_SkillStrikeEffectUpdate. */
#define BMAGIC_SKILL_STRIKE_EFFECT_STRIKE       2

/* The follow-up effect id of the task: the strike of Mind Flay launches one at the target, the others none. */
#define BMAGIC_SKILL_STRIKE_FOLLOW_UP_NONE      0xFF
#define BMAGIC_SKILL_STRIKE_FOLLOW_UP_MIND_FLAY 7

/* D_800B6BF0 */
extern u8 g_BattleStatChangeStats[];

typedef struct BMagicSkillStrikeStepHandlers {
    Callback steps[4];
} BMagicSkillStrikeStepHandlers;

ASSERT_PSX_SIZE(BMagicSkillStrikeStepHandlers, 0x10);

typedef struct BMagicSkillStrikeModeHandlers {
    Callback steps[3];
} BMagicSkillStrikeModeHandlers;

ASSERT_PSX_SIZE(BMagicSkillStrikeModeHandlers, 0x0C);

typedef struct BMagicSkillStrikeGlowStepHandlers {
    Callback steps[5];
} BMagicSkillStrikeGlowStepHandlers;

ASSERT_PSX_SIZE(BMagicSkillStrikeGlowStepHandlers, 0x14);

typedef struct BMagicSkillStrikeSequenceStepHandlers {
    Callback steps[6];
} BMagicSkillStrikeSequenceStepHandlers;

ASSERT_PSX_SIZE(BMagicSkillStrikeSequenceStepHandlers, 0x18);

typedef struct BMagicSkillStrikeTwoBlowsStepHandlers {
    Callback steps[7];
} BMagicSkillStrikeTwoBlowsStepHandlers;

ASSERT_PSX_SIZE(BMagicSkillStrikeTwoBlowsStepHandlers, 0x1C);

typedef struct BMagicSkillStrikeThreeBlowsStepHandlers {
    Callback steps[10];
} BMagicSkillStrikeThreeBlowsStepHandlers;

ASSERT_PSX_SIZE(BMagicSkillStrikeThreeBlowsStepHandlers, 0x28);

/* D_801EEC04 */
extern BMagicSkillStrikeStepHandlers g_BMagicSkillStrikeGrowModeHandlers;

/* D_801EEC14 */
extern BMagicSkillStrikeModeHandlers         g_BMagicSkillStrikeGlowModeHandlers;
/* D_801EEC20 */
extern BMagicSkillStrikeStepHandlers         g_BMagicSkillStrikeDashModeHandlers;
/* D_801EEC30 */
extern BMagicSkillStrikeStepHandlers         g_BMagicSkillStrikeSurgeModeHandlers;
/* D_801EEC40 */
extern BMagicSkillStrikeModeHandlers         g_BMagicSkillStrikeThreeBlowsStepHandlers;
/* D_801EEC4C */
extern BMagicSkillStrikeModeHandlers         g_BMagicSkillStrikeModeHandlers;
/* D_801EEC58 */
extern BMagicSkillStrikeSequenceStepHandlers g_BMagicSkillStrikeGrowStepHandlers;
/* D_801EEC70 */
extern BMagicSkillStrikeGlowStepHandlers     g_BMagicSkillStrikeGlowStepHandlers;
/* D_801EEC84 */
extern BMagicSkillStrikeStepHandlers         g_BMagicSkillStrikeStepHandlers;

/* D_801EEC94 */
extern BMagicSkillStrikeSequenceStepHandlers   g_BMagicSkillStrikeDashStepHandlers;
/* D_801EECAC */
extern BMagicSkillStrikeTwoBlowsStepHandlers   g_BMagicSkillStrikeTwoBlowsStepHandlers;
/* D_801EECC8 */
extern BMagicSkillStrikeThreeBlowsStepHandlers g_BMagicSkillStrikeComboStepHandlers;
/* D_801F1C04 */
extern Offset2                                 g_BMagicSkillStrikeDashOffsets[3];
/* func_800AED5C */
u8                                             Battle_TryStatChange(s32 stat_index, u32 battler_index);
/* The battle/battle/15 sprite-cell routines, called with a battler or the effect work record. */
/* func_800AFB48 */
u32                                            Battle_CopyCellPalette(PartyMember* record);
/* func_800AFAB8 */
void                                           Battle_ClearCellPaletteEntry(PartyMember* record);

/* Unless the target check fails, a target still standing makes the caster play its hit script (a party caster also drops its last queued sprite upload) and the effect advances; a failed check marks the battler and jumps to ABORT_STEP. A statement macro. */
/* BMagic_SkillStrikeTwoBlowsHit, BMagic_SkillStrikeThreeBlowsHit */
#define MAGIC008_HIT_OR_ABORT(ABORT_STEP)                                                                           \
    if (!(Battle_SlotIsBlocked(g_Battle.target_selector) & BYTE_MASK)) {                                            \
        if (g_Battle.target_selector < BATTLE_PARTY_CHARACTERS_COUNT) {                                             \
            if (g_Game.members[g_Battle.target_selector].header.mode != 6) {                                        \
                if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {                                      \
                    Script_Select(SELF(PartyMember)->facing + 12);                                                  \
                    count                = --g_GfxTransferCount;                                                    \
                    D_80145A04[count]    = 0;                                                                       \
                    D_80145A54[count]    = 0;                                                                       \
                    (&D_80145A7C)[count] = 0;                                                                       \
                } else {                                                                                            \
                    SELF(PartyMember)->script_record = 0xFF;                                                        \
                    Battle_RequestScriptForEnemy(g_Battle.active_battler, 2);                                       \
                }                                                                                                   \
                SELF(PartyMember)->arg.count = func_800AFF98();                                                     \
                SELF(PartyMember)->header.step++;                                                                   \
            }                                                                                                       \
        } else {                                                                                                    \
            if (g_BattleEnemyBattlers[g_Battle.target_selector - BATTLE_PARTY_CHARACTERS_COUNT].header.mode != 6) { \
                if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {                                      \
                    Script_Select(SELF(PartyMember)->facing + 12);                                                  \
                    count                = --g_GfxTransferCount;                                                    \
                    D_80145A04[count]    = 0;                                                                       \
                    D_80145A54[count]    = 0;                                                                       \
                    (&D_80145A7C)[count] = 0;                                                                       \
                } else {                                                                                            \
                    SELF(PartyMember)->script_record = 0xFF;                                                        \
                    Battle_RequestScriptForEnemy(g_Battle.active_battler, 2);                                       \
                }                                                                                                   \
                SELF(PartyMember)->arg.count = func_800AFF98();                                                     \
                SELF(PartyMember)->header.step++;                                                                   \
            }                                                                                                       \
        }                                                                                                           \
    } else {                                                                                                        \
        g_BattleEffectBattler->param.timer = 0xFF;                                                                  \
        SELF(PartyMember)->header.step     = (ABORT_STEP);                                                          \
    }

/* The columns of g_BattleEffects: the retail code forms one slot base per store. */
extern BattleEffectTargetColumn D_801EC3A4[];
/* Defined later in this image; the result lands in the effect work +0x04. */

/* Advance the effect animation, count the timer down and at zero play the given hit SE, mark the target damaged and step. */
#define MAGIC008_COUNT_DOWN_MARK_DAMAGED(se_id)                      \
    Script_AnimStepOnce();                                           \
    timer                        = SELF(PartyMember)->arg.count - 1; \
    SELF(PartyMember)->arg.count = timer;                            \
    if (!(timer & BYTE_MASK)) {                                      \
        Battle_PlayActiveBattlerSE((se_id), 0);                      \
        Battle_MarkDamaged(g_Battle.target_selector);                \
        SELF(PartyMember)->header.step += 1;                         \
    }

/* Release the active battler and advance the effect mode once the effect target's byte 0x0B is 0xFF. */
#define MAGIC008_RELEASE_ACTIVE_AT_END()                                        \
    if (SELF(PartyMember)->param.timer == 0xFF) {                               \
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY; \
        Battle_SelectActiveBattlerScript(4, 0);                                 \
        SELF(PartyMember)->header.mode += 1;                                    \
    }

void BMagic_SkillStrikeGrowInit(void);
void BMagic_SkillStrikeRecover(void);
void Effect_PlayOnce(void);
void BMagic_SkillStrikeGlowInit(void);
void BMagic_SkillStrikeGlowEnd(void);
void BMagic_SkillStrikeDashInit(void);
void BMagic_SkillStrikeDashEnd(void);
void Effect_StartPlaying_801EF728(void);
void BMagic_SkillStrikeTwoBlowsInit(void);
void BMagic_SkillStrikeTwoBlowsEnd(void);
void Effect_StartPlaying_801EFA40(void);
void BMagic_SkillStrikeThreeBlowsInit(void);
void BMagic_SkillStrikeThreeBlowsEnd(void);
void Effect_StartPlaying_801EFCFC(void);
void BMagic_SkillStrikeInit(void);
void BMagic_SkillStrikeSpawnFollowUp(void);
void BMagic_SkillStrikeGrowStart(void);
void BMagic_SkillStrikeGrowScaleUp(void);
void BMagic_SkillStrikeGrowStrike(void);
void BMagic_SkillStrikeGrowWait(void);
void BMagic_SkillStrikeGrowScaleDown(void);
void Effect_End(void);
void BMagic_SkillStrikeGlowStart(void);
void BMagic_SkillStrikeGlowBrighten(void);
void BMagic_SkillStrikeGlowStrike(void);
void BMagic_SkillStrikeGlowWait(void);
void BMagic_SkillStrikeGlowDim(void);
void BMagic_SkillStrikeEffectStart(void);
void BMagic_SkillStrikeEffectSwing(void);
void BMagic_SkillStrikeEffectHit(void);
void BMagic_SkillStrikeEffectEnd(void);
void BMagic_SkillStrikeDashStart(void);
void BMagic_SkillStrikeDashFlicker(void);
void BMagic_SkillStrikeDashStrike(void);
void BMagic_SkillStrikeDashWait(void);
void BMagic_SkillStrikeDashFade(void);
void Effect_End_801F1274(void);
void Effect_SetDuration(void);
void BMagic_SkillStrikeTwoBlowsStrike(void);
void BMagic_SkillStrikeTwoBlowsWait(void);
void BMagic_SkillStrikeTwoBlowsHit(void);
void Effect_End_801F16E8(void);
void Effect_SetDuration_801F17BC(void);
void BMagic_SkillStrikeThreeBlowsStrike(void);
void BMagic_SkillStrikeThreeBlowsWait(void);
void BMagic_SkillStrikeThreeBlowsHit(void);
void Effect_End_801F1BCC(void);
void BMagic_SkillStrikeGrowRun(void);
void BMagic_SkillStrikeGlowRun(void);
void BMagic_SkillStrikeEffectUpdate(void);
void BMagic_SkillStrikeDashRun(void);
void BMagic_SkillStrikeTwoBlowsUpdate(void);
void BMagic_SkillStrikeThreeBlowsRun(void);

#endif
