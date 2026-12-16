#include "battle_15.h"

/* The enemy record the enemy id is read from. */
#define BATTLE_ENEMY_RECORD_SIZE 0x88

/* Arms one enemy battler slot: installs the work pointer in the scratchpad, resets the slot record, copies the
 * enemy id, then queues the enemy's script and bit flag. */
/* func_800ABCE0 */
MATCH void Battle_InitEnemy(u8 enemy_slot, u16 enemy_index, s32 x, s32 y) {
    EnemyBattler* enemy;
    EnemyBattler* first;
    EnemyBattler* motion;
    EnemyBattler* spawn;
    u16           record_id;
    s32           record_offset;

    first = &g_BattleEnemyBattlers[enemy_slot];
    SELF_SET(first);
    first->header.flags = ACTOR_FLAG_IN_USE;
    record_id           = ENCOUNTER_ENEMIES[enemy_index & HALF_MASK].scene_id;
    if (record_id == 717 || record_id == 737) {
        SELF(EnemyBattler)->header.flags = 0x21;
    }
    SELF(EnemyBattler)->header.mode      = 0;
    enemy                                = SELF(EnemyBattler);
    enemy->pick                          = 0;
    enemy->sub_step                      = 0;
    enemy->header.step                   = 0;
    SELF(EnemyBattler)->draw_layer       = 4;
    SELF(EnemyBattler)->slot             = enemy_slot + 3;
    SELF(EnemyBattler)->active_flags     = 0;
    motion                               = SELF(EnemyBattler);
    motion->tint.rgb.b                   = 0;
    motion->tint.rgb.g                   = 0;
    motion->tint.rgb.r                   = 0;
    motion->vz                           = 0;
    motion->vy                           = 0;
    motion->vx                           = 0;
    motion->gravity                      = 0;
    motion->args[1]                      = 0;
    motion->args[0]                      = 0;
    motion->depth                        = 0;
    motion->screen_y                     = 0;
    motion->screen_x                     = 0;
    SELF(EnemyBattler)->tint.rgb.flags   = 0;
    SELF(EnemyBattler)->unk_06           = 0;
    SELF(EnemyBattler)->fade_slot        = 0;
    SELF(EnemyBattler)->facing           = g_Battle.scroll_dir ^ 2;
    SELF(EnemyBattler)->scale_flag       = 0;
    SELF(EnemyBattler)->script_record    = 0xFF;
    spawn                                = SELF(EnemyBattler);
    spawn->pos.x.fixed                   = x;
    spawn->pos.y.fixed                   = y;
    COORD_INT(SELF(EnemyBattler)->pos.z) = Area_HeightSample(spawn->pos.x.fixed, y);
    SELF(EnemyBattler)->rotation         = 0;
    record_offset                        = (enemy_index & HALF_MASK) * BATTLE_ENEMY_RECORD_SIZE;
    Area_SceneSelectRecord(ENCOUNTER_ENEMY_AT(record_offset)->scene_id);
    g_BattleEnemyBattlers[enemy_slot].scene_id = ENCOUNTER_ENEMY_AT(record_offset)->scene_id;
    Battle_LoadEnemyBattler(enemy_slot, enemy_index);
    Battle_SetEnemyPanelOffset(enemy_slot, enemy_index & HALF_MASK);
    g_BattleEnemyBattlers[enemy_slot].identified =
        Battle_IsEnemyDefeated(ENCOUNTER_ENEMY_AT(record_offset)->enemy_id.byte.type);
    g_Battle.enemy_count += 1;
}
