#ifndef OVERLAY_BMAGIC_MAGIC069_03_H
#define OVERLAY_BMAGIC_MAGIC069_03_H

/* The bmagic/magic069/03 overlay (Influence, ability 0x45). Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_INFLUENCE_FAN_PHASE_COUNT   4

#define BMAGIC_BATTLE_PANEL_Y_OFFSET_COUNT 20

/* The battle panel row offsets of battle/battle/03, two bytes per character, picked by the battler facing. */
extern u8 s_BattlePanelYOffsets[BMAGIC_BATTLE_PANEL_Y_OFFSET_COUNT];
extern u8 D_801EB109[BMAGIC_BATTLE_PANEL_Y_OFFSET_COUNT - 1];

/* The effects the task spawns: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicInfluenceEffectMode {
    BMAGIC_INFLUENCE_EFFECT_RIGHT_RING,
    BMAGIC_INFLUENCE_EFFECT_LEFT_RING,
    BMAGIC_INFLUENCE_EFFECT_MARK
} BMagicInfluenceEffectMode;

/* The rings the task spawns on each side. */
#define BMAGIC_INFLUENCE_RING_COUNT 3

/* D_801F0518 */
/* The mark steps follow the left ring's two steps. */

/* The edge phases of the three triangles of each fan, in 64ths of a turn. */
/* D_801F0534 */
extern u8 g_BMagicInfluenceFanPhases[BMAGIC_INFLUENCE_FAN_PHASE_COUNT];

#endif
