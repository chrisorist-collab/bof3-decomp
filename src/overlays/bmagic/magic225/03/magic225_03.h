#ifndef OVERLAY_BMAGIC_MAGIC225_03_H
#define OVERLAY_BMAGIC_MAGIC225_03_H

/* The bmagic/magic225/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "overlays/battle/battle/15/battle_15.h"

typedef ModeHandlers4 BMagicTemptationModeHandlers;

ASSERT_PSX_SIZE(BMagicTemptationModeHandlers, 0x10);

/* D_801EEC04: the task's handlers by header.mode */
extern BMagicTemptationModeHandlers g_BMagicTemptationModeHandlers;
/* The scratchpad base as words: BMagic_TemptationDrawGlow stages its two radii and its shade there. */
/* D_801F038C */
extern RGBU8                        g_BMagicTemptationGlowColors[];
/* D_801F0398 */
extern Callback                     g_BMagicTemptationFlashStepHandlers[];
/* D_801F03AC */
extern Callback                     g_BMagicTemptationActorStepHandlers[];
/* D_801F03BC: the effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect                 g_BMagicTemptationActors[];
#define BMAGIC_EFFECT_SLOTS g_BMagicTemptationActors
#define BMAGIC_EFFECT_COUNT 32

/* Mark the target and every unblocked battler on the selected side with MARK. */
#define BMAGIC_MARK_SELECTED_SIDE(MARK)                                                                 \
    g_BattleActiveActor->draw_layer = (MARK);                                                           \
    i                               = 0;                                                                \
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {                                          \
        do {                                                                                            \
            if (!(Battle_SlotIsBlocked((i + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK) & BYTE_MASK)) { \
                g_BattleEnemyBattlers[i & BYTE_MASK].draw_layer = (MARK);                               \
            }                                                                                           \
            i++;                                                                                        \
        } while ((u32)(i & BYTE_MASK) < 8);                                                             \
    } else {                                                                                            \
        do {                                                                                            \
            if (!(Battle_SlotIsBlocked(i & BYTE_MASK) & BYTE_MASK)) {                                   \
                g_Game.members[i & BYTE_MASK].draw_layer = (MARK);                                      \
            }                                                                                           \
            i++;                                                                                        \
        } while ((u32)(i & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT);                                 \
    }

void BMagic_TemptationInit(void);
void BMagic_TemptationSpawnActors(void);
void BMagic_TemptationSpawnTargetEffects(void);
void BMagic_TemptationFlashUpdate(void);
void BMagic_TemptationFlashStart(void);
void BMagic_TemptationFlashRise(void);
void Effect_CountUpAndStep(void);
void BMagic_TemptationFlashWait(void);
void BMagic_TemptationFlashEnd(void);
void BMagic_TemptationActorUpdate(void);
void BMagic_TemptationActorPlace(void);
void BMagic_TemptationActorFly(void);
void BMagic_TemptationActorEnd(void);

#endif
