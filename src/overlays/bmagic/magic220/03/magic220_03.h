#ifndef OVERLAY_BMAGIC_MAGIC220_03_H
#define OVERLAY_BMAGIC_MAGIC220_03_H

/* The bmagic/magic220/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_GEO_BREATH_EFFECT_COUNT 64

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicGeoBreathEffects[BMAGIC_GEO_BREATH_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS     g_BMagicGeoBreathEffects
#define BMAGIC_EFFECT_COUNT     64
#define BMAGIC_EFFECT_SLOT_STEP BMagic_GeoBreathRecordTask

/* Alternates the effect between both sides of the battler by unk_0C. */
#define MAGIC220_SWAY_AND_SPAWN()                                                                         \
    if (g_FrameCount & 0x1) {                                                                             \
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0]; \
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->vars[0]; \
    } else {                                                                                              \
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->vars[0]; \
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[0]; \
    }                                                                                                     \
    if ((g_FrameCount & 0x7) == 0) {                                                                      \
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));                                              \
        for (i = 0; i < 16; i++) {                                                                        \
            slot = BMagic_AllocEffect();                                                                  \
            if (slot != GAME_NONE) {                                                                      \
                battler                                = g_BattleEffectBattler;                           \
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;                                               \
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;                                               \
                BMAGIC_EFFECT_SLOTS[slot].target.party = battler;                                         \
                g_BattleEffectBattler->param.timer++;                                                     \
            }                                                                                             \
        }                                                                                                 \
    }
/* D_801EEC04 */
extern MagicModuleStepHandlers g_BMagicOverlayModeHandlers;

void Effect_StepWhileTickUnderThree(void);

void BMagic_GeoBreathStart(void);
void Effect_RequestTargetOnTimerZero(void);

void BMagic_GeoBreathRecordTask(void);

#endif
