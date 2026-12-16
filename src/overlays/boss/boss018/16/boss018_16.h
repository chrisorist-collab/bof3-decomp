#ifndef OVERLAY_BOSS_BOSS018_16_H
#define OVERLAY_BOSS_BOSS018_16_H

/* The boss/boss018/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS018_DODAI_MODE_COUNT         13
#define BOSS018_DODAI_TILE_ORIGIN_COUNT  2
#define BOSS018_DODAI_TILE_PATTERN_COUNT 3

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss018+16.toml. */

/* D_800C2C38 */
extern u8  g_BossClawScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2C44 */
extern u8  g_BossCawerScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2C50 */
extern u8  g_BossPatrioScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2C5C */
extern u8  g_BossRightDodaiScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2C68 */
extern u8  g_BossRightDodaiDamagedScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2C74 */
extern u8  g_BossLeftDodaiScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2C80 */
extern u8  g_BossLeftDodaiDamagedScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2C8C */
extern u16 g_BossClawSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2C94 */
extern u16 g_BossCawerSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2C9C */
extern u16 g_BossPatrioSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2CA4 */
extern u16 g_BossDodaiSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2CDC */
extern PORT(const) Callback g_BossClawScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C2CE8 */
extern PORT(const) Callback g_BossCawerModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C2D18 */
extern PORT(const) Callback g_BossCawerScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C2D24 */
extern PORT(const) Callback g_BossPatrioModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C2D54 */
extern PORT(const) Callback g_BossPatrioScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C2D60 */
extern PORT(const) Callback g_BossDodaiModeHandlers[BOSS018_DODAI_MODE_COUNT];
/* D_800C2D94 */
extern PORT(const) Callback g_BossDodaiHitStepHandlers[BOSS_HIT_STEP_COUNT];
/* D_800C2DAC */
extern PORT(const) Callback g_BossDodaiShakeStepHandlers[BOSS_SUB_STEP_COUNT];
/* D_800C2DB8 */
extern PORT(const) Callback g_BossDodaiScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

/* The stamped block's corner: one map cell per pattern. */
/* D_800C2DC4 */
extern Cell2 g_BossDodaiTileOrigins[BOSS018_DODAI_TILE_ORIGIN_COUNT];
/* D_800C2DC8 */
extern u32   g_BossDodaiTilePatterns[BOSS018_DODAI_TILE_PATTERN_COUNT];
extern s32   D_801EBF5C;

/* Kept as a statement macro: the inline form picks a different address form for the first result store. */
#define BOSS_RUN_BATTLE_EVENT_BODY(mode)                          \
    switch ((mode) & BYTE_MASK) {                                 \
        case BOSS_EVENT_RESTART_BEGIN:                            \
            if (g_BattleEnemyBattlers[0].status & STATUS_KO) {    \
                g_Battle.outcome.result |= BATTLE_RESULT_VICTORY; \
            }                                                     \
            if (g_BattleEnemyBattlers[1].status & STATUS_KO) {    \
                g_Battle.boss_flags |= 2;                         \
                g_Battle.outcome.result |= BATTLE_RESULT_VICTORY; \
            }                                                     \
            if (g_BattleEnemyBattlers[2].status & STATUS_KO) {    \
                g_Battle.boss_flags |= 1;                         \
                g_Battle.outcome.result |= BATTLE_RESULT_DEFEAT;  \
            }                                                     \
            if (g_Battle.outcome.result != 0) {                   \
                Boss_SyncDodaiTiles();                            \
            }                                                     \
            break;                                                \
        case BOSS_EVENT_ACTION_START:                             \
            break;                                                \
        case BOSS_EVENT_TURN_END:                                 \
            break;                                                \
        case BOSS_EVENT_TICK:                                     \
            break;                                                \
        case BOSS_EVENT_EFFECTS_LOADED:                           \
            break;                                                \
        case BOSS_EVENT_RESTART_END:                              \
            Boss_SyncDodaiTiles();                                \
            break;                                                \
    }                                                             \
    return 0

void Boss_DoNothing(void);
void Boss_ClawScriptIdle2(void);
/* func_800C19B4 */
void Boss_RedirectClawTarget(void);
void Boss_CawerScriptIdle1(void);
void Boss_PatrioScriptIdle1(void);
void Boss_PatrioScriptIdle2(void);

void Battle_EnemyRunHPChange(void);

#endif
