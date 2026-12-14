#ifndef OVERLAY_BOSS_BOSS018_16_H
#define OVERLAY_BOSS_BOSS018_16_H

/* The boss/boss018/16 overlay. */

#include "overlays/boss/boss.h"

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss018+16.toml. */

/* D_800C2C38 */
extern u8       g_BossClawScripts[];
/* D_800C2C44 */
extern u8       g_BossCawerScripts[];
/* D_800C2C50 */
extern u8       g_BossPatrioScripts[];
/* D_800C2C5C */
extern u8       g_BossRightDodaiScripts[];
/* D_800C2C68 */
extern u8       g_BossRightDodaiDamagedScripts[];
/* D_800C2C74 */
extern u8       g_BossLeftDodaiScripts[];
/* D_800C2C80 */
extern u8       g_BossLeftDodaiDamagedScripts[];
/* D_800C2C8C */
extern u16      g_BossClawSoundIds[];
/* D_800C2C94 */
extern u16      g_BossCawerSoundIds[];
/* D_800C2C9C */
extern u16      g_BossPatrioSoundIds[];
/* D_800C2CA4 */
extern u16      g_BossDodaiSoundIds[];
/* D_800C2CDC */
extern Callback g_BossClawScriptHandlers[];
/* D_800C2CE8 */
extern Callback g_BossCawerModeHandlers[];
/* D_800C2D18 */
extern Callback g_BossCawerScriptHandlers[];
/* D_800C2D24 */
extern Callback g_BossPatrioModeHandlers[];
/* D_800C2D54 */
extern Callback g_BossPatrioScriptHandlers[];
/* D_800C2D60 */
extern Callback g_BossDodaiModeHandlers[];
/* D_800C2D94 */
extern Callback g_BossDodaiHitStepHandlers[];
/* D_800C2DAC */
extern Callback g_BossDodaiShakeStepHandlers[];
/* D_800C2DB8 */
extern Callback g_BossDodaiScriptHandlers[];

/* The stamped block's corner: one map cell per pattern. */
/* D_800C2DC4 */
extern Cell2 g_BossDodaiTileOrigins[];
/* D_800C2DC8 */
extern u32   g_BossDodaiTilePatterns[];
extern s32   D_801EB664;
extern s32   D_801EB668;
extern s16   D_801EB66E;
extern s32   D_801EBF5C;
extern u16   D_801FD6FC;
extern u16   D_801FD6FE;
/* Frame-state word owned by the main executable; the boss018 step reads bit 0. */
extern u16   D_801FD700;
extern u16   D_801FD702;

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
void Boss_DoNothing_800C19E0(void);
/* func_800C19B4 */
void Boss_RedirectClawTarget(void);
void Boss_DoNothing_800C1B74(void);
void Boss_DoNothing_800C1CC8(void);
void Boss_DoNothing_800C1CD0(void);

void Battle_EnemyRunHPChange(void);

#endif
