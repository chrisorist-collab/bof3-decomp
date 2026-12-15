#ifndef OVERLAY_BOSS_BOSS055_16_H
#define OVERLAY_BOSS_BOSS055_16_H

/* The boss/boss055/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"
#include "overlays/battle/battle.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* The ten script ids a phase starts, picked by g_Battle.work. */
typedef union Boss055ScriptIds {
    s8 id[10];
    u8 byte[10];
} Boss055ScriptIds;

ASSERT_SIZE(Boss055ScriptIds, 10);

extern Boss055ScriptIds g_BossLowerLayerScripts;
extern Boss055ScriptIds g_BossUpperLayerScripts;
extern Boss055ScriptIds g_BossCoreLayerScripts;
extern Boss055ScriptIds g_BossCastOverlayScripts;
extern Boss055ScriptIds g_BossStrikeOverlayScripts;
extern Boss055ScriptIds g_BossReactOverlayScripts;

enum {
    BOSS055_EFFECT_OFFSET_COUNT      = 7,
    BOSS055_SOUND_PALETTE_WORD_COUNT = 24,
    BOSS055_PALETTE_ANIM_FRAME_COUNT = 16,
    BOSS055_STRIKE_STEP_COUNT        = 2,
    BOSS055_CAST_STEP_COUNT          = 3,
    BOSS055_MAGIC_STEP_COUNT         = 5,
};

extern Callback         g_BossHolocaustStepHandlers[BOSS_SUB_STEP_COUNT];
extern Boss055ScriptIds g_BossHolocaustOverlayScripts;
extern Pos2             g_BossEffectOffsets[BOSS055_EFFECT_OFFSET_COUNT];
extern u8               g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
extern u16              g_BossSoundAndPaletteWords[BOSS055_SOUND_PALETTE_WORD_COUNT];
extern u8*              g_BossPaletteAnimFrames[BOSS055_PALETTE_ANIM_FRAME_COUNT];
/* D_800C35A4 */
extern Callback         g_BossStrikeSubStepHandlers[];
extern Callback         g_BossStrikeStepHandlers[BOSS055_STRIKE_STEP_COUNT];
extern Callback         g_BossCastStepHandlers[BOSS055_CAST_STEP_COUNT];
extern Callback         g_BossMagicStepHandlers[BOSS055_MAGIC_STEP_COUNT];
/* D_800C35F8 */
extern Callback         g_BossEffectModeHandlers[];
/* D_801EB630 */

u8 Battle_IsEnemyBlocked(void);
u8 Battle_IsEnemyBlockedOnce(void);

void Boss_InitHolocaustOverlay(void);
void Boss_WaitHolocaustOverlay(void);
void Boss_EndHolocaustOverlay(void);

#endif
