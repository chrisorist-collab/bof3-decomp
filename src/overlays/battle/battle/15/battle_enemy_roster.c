/* The enemy roster: adding, finding and clearing enemies, actor entries and panels. */
#include "battle_15.h"
#include "platform/seams.h"

static void Battle_AddEnemy(s32 encounter_index, s32 enemy_slot, s32 enemy_id);

/* func_800ABF5C */
MATCH void Battle_LoadEncounterEnemies(void) {
    u8* entries;
    u8  value;
    s32 slot;
    s32 count;

    g_Battle.enemy_count = 0;
    entries              = ENCOUNTER_FORMATIONS[s_BattleEncounters[g_Battle.encounter].enemy_group].enemies;
    slot                 = 0;
    count                = 0;

    do {
        value = entries[slot & BYTE_MASK];
        if (value != 0xFFu) {
            (void)Battle_AddEnemy(slot & BYTE_MASK, count & BYTE_MASK, value);
            count++;
        }
        slot++;
    } while ((slot & BYTE_MASK) < 8u);

    g_Battle.living_enemy_count = g_Battle.enemy_count;
}

/* Copies an encounter entry's work record into an enemy slot, resets the slot's task state and loads the enemy. */
/* func_800AC01C */
MATCH static void Battle_AddEnemy(s32 encounter_index, s32 enemy_slot, s32 enemy_id) {
    volatile u8*  source;
    EnemyBattler* enemy;

    source = (u8*)Battle_FindActorEntry(encounter_index);
    if (source != NULL) {
        enemy            = &g_BattleEnemyBattlers[(u8)enemy_slot];
        *(Battler*)enemy = *(Battler*)source;
        SELF_SET(&g_BattleEnemyBattlers[(u8)enemy_slot]);
        SELF(EnemyBattler)->header.mode = BATTLE_ENEMY_MODE_INIT;
        SELF(EnemyBattler)->header.step = SELF(EnemyBattler)->sub_step = SELF(EnemyBattler)->pick = 0;
        SELF(EnemyBattler)->draw_layer                                                            = 4;
        SELF(EnemyBattler)->slot                                                                  = enemy_slot + 3;
        SELF(EnemyBattler)->args[0] = SELF(EnemyBattler)->args[1] = SELF(EnemyBattler)->gravity =
            SELF(EnemyBattler)->vx = SELF(EnemyBattler)->vy = SELF(EnemyBattler)->vz = SELF(EnemyBattler)->tint.rgb.r =
                SELF(EnemyBattler)->tint.rgb.g = SELF(EnemyBattler)->tint.rgb.b = 0;
        SELF(EnemyBattler)->tint.rgb.flags                                      = 0;
        SELF(EnemyBattler)->unk_06                                              = 0;
        SELF(EnemyBattler)->fade_slot                                           = 0;
        SELF(EnemyBattler)->rotation                                            = 0;
        SELF(EnemyBattler)->facing                                              = g_Battle.scroll_dir ^ 2;
        SELF(EnemyBattler)->scale_flag                                          = 0;
        Battle_LoadEnemyBattler(enemy_slot, enemy_id);
        Battle_SetEnemyPanelOffset((u8)enemy_slot, (u8)enemy_id);
        g_BattleEnemyBattlers[(u8)enemy_slot].identified = 0;
        *source |= 0x40;
        g_Battle.enemy_count++;
    }
}

/* Copies an area enemy record into an enemy battler and clears its turn state. */
/* func_800AC218 */
MATCH void Battle_LoadEnemyBattler(u8 slot, u8 enemy_index) {
    u8 i;

    for (i = 0; i < ENEMY_NAME_LENGTH; i++) {
        g_BattleEnemyBattlers[slot].name[i] = ENCOUNTER_ENEMIES[enemy_index].name[i];
    }

    g_BattleEnemyBattlers[slot].enemy_id.byte.type   = ENCOUNTER_ENEMIES[enemy_index].enemy_id.byte.type;
    g_BattleEnemyBattlers[slot].enemy_id.byte.family = ENCOUNTER_ENEMIES[enemy_index].enemy_id.byte.family;
    g_BattleEnemyBattlers[slot].choice_ai            = ENCOUNTER_ENEMIES[enemy_index].choice_ai;
    g_BattleEnemyBattlers[slot].event_flags          = ENCOUNTER_ENEMIES[enemy_index].event_flags;
    g_BattleEnemyBattlers[slot].zenny                = ENCOUNTER_ENEMIES[enemy_index].zenny;
    g_BattleEnemyBattlers[slot].exp                  = ENCOUNTER_ENEMIES[enemy_index].exp;
    g_BattleEnemyBattlers[slot].level                = ENCOUNTER_ENEMIES[enemy_index].level;

    for (i = 0; i < ENEMY_SKILL_COUNT; i++) {
        g_BattleEnemyBattlers[slot].skills[i] = ENCOUNTER_ENEMIES[enemy_index].initial_skills[i];
    }

    g_BattleEnemyBattlers[slot].status   = ENCOUNTER_ENEMIES[enemy_index].status;
    g_BattleEnemyBattlers[slot].drops[0] = ENCOUNTER_ENEMIES[enemy_index].drops[0];
    g_BattleEnemyBattlers[slot].drops[1] = ENCOUNTER_ENEMIES[enemy_index].drops[1];

    g_BattleEnemyBattlers[slot].hp = g_BattleEnemyBattlers[slot].base.max_hp = ENCOUNTER_ENEMIES[enemy_index].hp;
    g_BattleEnemyBattlers[slot].ap = g_BattleEnemyBattlers[slot].base.max_ap = ENCOUNTER_ENEMIES[enemy_index].ap;
    g_BattleEnemyBattlers[slot].base.power                                   = ENCOUNTER_ENEMIES[enemy_index].power;
    g_BattleEnemyBattlers[slot].base.defense                                 = ENCOUNTER_ENEMIES[enemy_index].defense;
    g_BattleEnemyBattlers[slot].base.agility                                 = ENCOUNTER_ENEMIES[enemy_index].agility;
    g_BattleEnemyBattlers[slot].base.intelligence = ENCOUNTER_ENEMIES[enemy_index].intelligence;
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_FIRE] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_FIRE];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_FROST] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_FROST];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_ELECTRIC] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_ELECTRIC];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_EARTH] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_EARTH];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_WIND] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_WIND];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_HOLY] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_HOLY];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_PSIONIC] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_PSIONIC];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_STATUS] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_STATUS];
    g_BattleEnemyBattlers[slot].base.resistances[RES_INDEX_DEATH] =
        ENCOUNTER_ENEMIES[enemy_index].resistances[RES_INDEX_DEATH];
    g_BattleEnemyBattlers[slot].stats = g_BattleEnemyBattlers[slot].base;

    g_BattleEnemyBattlers[slot].voice_bank_offset       = ENCOUNTER_ENEMIES[enemy_index].script_args[0];
    g_BattleEnemyBattlers[slot].hit_sound_id            = ENCOUNTER_ENEMIES[enemy_index].script_args[1];
    g_BattleEnemyBattlers[slot].type                    = enemy_index;
    g_BattleEnemyBattlers[slot].turn.counter            = 0;
    g_BattleEnemyBattlers[slot].turn.damage_flags.value = g_BattleEnemyBattlers[slot].turn.action_flags.value = 0;
    g_BattleEnemyBattlers[slot].berserk_counter                                                               = 0;
    g_BattleEnemyBattlers[slot].unk_113                                                                       = 0;
    g_BattleEnemyBattlers[slot].focus_counter                                                                 = 0;
    g_BattleEnemyBattlers[slot].meditation_counter                                                            = 0;
    for (i = 0; i < ENEMY_STAT_MULTIPLIER_COUNT; i++) {
        g_BattleEnemyBattlers[slot].stat_multipliers[i] = 0;
    }
}

/* func_800AC704 */
MATCH s32 Battle_FindEnemySlotById(s32 enemy_id) {
    s32 index;
    s32 offset;

    index = 0;
    while ((index & BYTE_MASK) < 8U) {
        offset = (index & BYTE_MASK) * 136;
        if (ENCOUNTER_ENEMY_AT(offset)->enemy_id.byte.type == (enemy_id & BYTE_MASK)) {
            return index & BYTE_MASK;
        }
        index++;
    }
    return 255;
}

/* func_800AC754 */
MATCH Actor* Battle_FindActorEntry(u8 entry_id) {
    s32 index;

    for (index = 0; (u32)(index & BYTE_MASK) < BATTLE_ENTRY_COUNT; index++) {
        if (g_Actors[index & BYTE_MASK].vars[3] == BATTLE_ENTRY_TYPE &&
            g_Actors[index & BYTE_MASK].fish_row == entry_id) {
            return &g_Actors[index & BYTE_MASK];
        }
    }
    return NULL;
}

/* func_800AC7D0 */
MATCH s32 Battle_FindActorByEntry(s32 entry_id) {
    s32 index;

    index = 0;
    while ((u32)(index & BYTE_MASK) < BATTLE_ENTRY_COUNT) {
        if (g_Actors[index & BYTE_MASK].vars[3] == BATTLE_ENTRY_TYPE &&
            g_Actors[index & BYTE_MASK].fish_row == (entry_id & BYTE_MASK)) {
            return index & BYTE_MASK;
        }
        index++;
    }
    return 0xFF;
}

/* func_800AC844 */
MATCH void Battle_ShowActorEntry(u8 entry_id) {
    u8* entry = (u8*)Battle_FindActorEntry(entry_id);
    Seam_GuardNullVoid(entry);
    *entry &= ~ACTOR_FLAG_HIDDEN;
}

/* func_800AC870 */
MATCH void Battle_CopyActorEntry(s32 entry_id, PartyMember* source_record, s32 mode) {
    PartyMember* dest;

    dest = (PartyMember*)Battle_FindActorEntry(entry_id & BYTE_MASK);
    Seam_GuardNullVoid(dest);
    switch (mode & BYTE_MASK) {
        case 0:
            dest->script_record = source_record->script_record;
            dest->script        = source_record->script;
            dest->range_54      = source_record->range_54;
            dest->script_pc     = source_record->script_pc;
            dest->frame_cells   = source_record->frame_cells;
            dest->fade.vars |= 0x20;
            break;
        case 1:
            WorldPos_Copy(&dest->pos, &source_record->pos);
            break;
    }
}

/* func_800AC934 */
MATCH void Battle_ClearActorEntry(u8 entry_id) {
    u8* entry = (u8*)Battle_FindActorEntry(entry_id);
    Seam_GuardNullVoid(entry);
    entry[0] = 0;
    entry[1] = 0;
    entry[2] = 0;
    entry[3] = 0;
    entry[4] = 0;
}

/* One row of the enemy panel list: an enemy id and the live slots still to place. */
typedef struct BattleEnemyGroup {
    s16 id;
    s16 count;
} BattleEnemyGroup;

/* Groups the live enemy slots by enemy id, puts the largest group first, then opens one panel per
 * placed enemy down the column the battle's scroll direction selects. */
/* func_800AC964 */
MATCH void Battle_PlaceEnemyPanels(void) {
    BattleEnemyGroup groups[BATTLE_ENEMY_SLOT_COUNT];
    BattleEnemyGroup swap;
    u8               i;
    u8               j;
    u8               k;
    u8               total;
    u8               found;
    u8               panels;
    s32              panel;
    s32              x;
    s16              y;
    s16              saved_y;

    total = 0;
    for (i = 0; i < ARRAY_COUNT(groups); i++) {
        groups[i].id = -1;
    }
    for (i = 0; i < g_Battle.enemy_count; i++) {
        if (g_BattleEnemyBattlers[i].header.flags & 1) {
            found = 0;
            for (j = 0; j < total; j++) {
                if (groups[j].id == g_BattleEnemyBattlers[i].enemy_id.byte.type) {
                    found           = 1;
                    groups[j].count = groups[j].count + 1;
                    break;
                }
            }
            if (!found) {
                groups[total].id    = g_BattleEnemyBattlers[i].enemy_id.byte.type;
                groups[total].count = 1;
                total               = total + 1;
            }
        }
    }
    if (g_Battle.enemy_count >= 2) {
        for (j = 1; j < total; j++) {
            for (i = j - 1; i < total - 1; i++) {
                if (groups[i].count < groups[i + 1].count) {
                    swap          = groups[i];
                    groups[i]     = groups[i + 1];
                    groups[i + 1] = swap;
                }
            }
        }
    }
    x      = g_BattleEnemyPanelOrigins[g_Battle.scroll_dir].x;
    y      = g_BattleEnemyPanelOrigins[g_Battle.scroll_dir].y;
    panels = 0;
    /* The enemy panels take the slots from 0xC down, one per enemy the side shows. */
    if (g_Battle.scroll_dir >= 2) {
        for (i = 0; groups[i].id != -1; i++) {
            k       = 0;
            j       = groups[i].count;
            y       = y - 0x15;
            y       = y - ((j - 1) << 3);
            saved_y = y;
            for (; k < g_Battle.enemy_count; k++) {
                if (j == 0) {
                    break;
                }
                if (groups[i].id == g_BattleEnemyBattlers[k].enemy_id.byte.type) {
                    groups[i].count = groups[i].count - 1;
                    UI_PanelOpenTask(0xC - panels, 3);
                    j     = j - 1;
                    panel = panels;
                    panels++;
                    panel                                     = 0xC - panel;
                    g_UIPanelTasks[panel].mode                = 4;
                    g_UIPanelTasks[panel].state               = 0;
                    (&g_UIPanelTasks[panel])->u.addr.cells[0] = x;
                    g_UIPanelTasks[panel].pos.vx              = x;
                    (&g_UIPanelTasks[panel])->u.addr.cells[1] = y;
                    g_UIPanelTasks[panel].pos.vy              = y;
                    y                                         = y + 8;
                    g_UIPanelTasks[panel].v.gauge.slot        = k + 3;
                    g_UIPanelTasks[panel].v.gauge.w           = 0;
                    g_UIPanelTasks[panel].v.gauge.h           = 0;
                }
            }
            y = saved_y - 2;
        }
    } else {
        i = 0;
        while (1) {
            y = y + 0x15;
            y = y + (groups[i].count - 1) * 8;
            i++;
            /* The last group ends the list. */
            if (groups[i].id == -1) {
                break;
            }
            y = y + 2;
        }
        for (i = 0; groups[i].id != -1; i++) {
            k       = 0;
            j       = groups[i].count;
            y       = y - 0x15;
            y       = y - ((j - 1) << 3);
            saved_y = y;
            for (; k < g_Battle.enemy_count; k++) {
                if (j == 0) {
                    break;
                }
                if (groups[i].id == g_BattleEnemyBattlers[k].enemy_id.byte.type) {
                    groups[i].count = groups[i].count - 1;
                    UI_PanelOpenTask(0xC - panels, 3);
                    j     = j - 1;
                    panel = panels;
                    panels++;
                    panel                                     = 0xC - panel;
                    g_UIPanelTasks[panel].mode                = 4;
                    g_UIPanelTasks[panel].state               = 0;
                    (&g_UIPanelTasks[panel])->u.addr.cells[0] = x;
                    g_UIPanelTasks[panel].pos.vx              = x;
                    (&g_UIPanelTasks[panel])->u.addr.cells[1] = y;
                    g_UIPanelTasks[panel].pos.vy              = y;
                    y                                         = y + 8;
                    g_UIPanelTasks[panel].v.gauge.slot        = k + 3;
                    g_UIPanelTasks[panel].v.gauge.w           = 0;
                    g_UIPanelTasks[panel].v.gauge.h           = 0;
                }
            }
            y = saved_y - 2;
        }
    }
}

/* func_800ACF80 */
MATCH void Battle_ClearEnemyBattlers(void) {
    u8 i;

    for (i = 0; i < ENCOUNTER_ENEMY_COUNT; i++) {
        g_BattleEnemyBattlers[i].header.flags = 0;
        g_BattleEnemyBattlers[i].header.mode  = BATTLE_ENEMY_MODE_INIT;
        g_BattleEnemyBattlers[i].header.step  = 0;
        g_BattleEnemyBattlers[i].sub_step     = 0;
        g_BattleEnemyBattlers[i].pick         = 0;
    }
}

/* func_800ACFF4 */
MATCH void Battle_ClearActor(void) {
    SELF(PartyMember)->header.flags = 0;
    SELF(PartyMember)->header.mode  = BATTLE_ENEMY_MODE_INIT;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
    SELF(PartyMember)->pick.vars    = 0;
}

/* @tests a specific bit in the bitmask array at D_80144F60.
 * Uses bit_index & 0xFFFF for index calculation.
 */
/* func_800AD044 */
MATCH u32 Battle_IsEnemyDefeated(u32 bit_index) {
    u32 byte_offset;
    u32 bit_mask;
    u32 flags;

    bit_index &= HALF_MASK;
    byte_offset = bit_index >> 5;
    byte_offset <<= 2;
    bit_mask = 1U << (bit_index & 0x1F);
    flags    = *(u32*)(((u8*)g_EncounteredEnemies + byte_offset));
    return (flags & bit_mask) != 0;
}

/* Sets the bit at bit_index in the D_80144F60 bitmask. */
/* func_800AD074 */
MATCH void Battle_SetEnemyDefeated(u32 bit_index) {
    u32  word_index;
    u32* bit_words;

    bit_index &= HALF_MASK;
    word_index = bit_index >> 5;
    bit_words  = (u32*)g_EncounteredEnemies;
    bit_words[word_index] |= (1U << (bit_index & 0x1F));
}

/* func_800AD0A8 */
MATCH void Battle_SetEnemyPanelOffset(s32 enemy_slot, s32 enemy_id) {
    switch (SELF(PartyMember)->facing) {
        case 0:
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_x =
                ENCOUNTER_ENEMIES[enemy_id & HALF_MASK].panel_offset[1];
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_y =
                ENCOUNTER_ENEMIES[enemy_id & HALF_MASK].panel_offset[3];
            break;
        case 1:
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_x =
                -ENCOUNTER_ENEMIES[enemy_id & HALF_MASK].panel_offset[1];
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_y =
                ENCOUNTER_ENEMIES[enemy_id & HALF_MASK].panel_offset[3];
            break;
        case 2:
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_x =
                -ENCOUNTER_ENEMIES[enemy_id & HALF_MASK].panel_offset[0];
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_y =
                ENCOUNTER_ENEMIES[enemy_id & HALF_MASK].panel_offset[2];
            break;
        case 3:
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_x =
                ENCOUNTER_ENEMIES[enemy_id & HALF_MASK].panel_offset[0];
            g_BattleEnemyBattlers[(enemy_slot & BYTE_MASK)].panel_offset_y =
                ENCOUNTER_ENEMIES[enemy_id & HALF_MASK].panel_offset[2];
            break;
    }
}

/* D_800B51E8 */
ScreenOrigin g_BattleEnemyPanelOrigins[BATTLE_SCROLL_DIR_COUNT] = {
    {236, 40 },
    {8,   40 },
    {8,   198},
    {236, 198},
};
/* D_800B51F8 */
u8 g_BattleAIActionSlots[BATTLE_AI_ACTION_SLOT_BYTES] = {
    0x00, 0x55, 0xAA, 0xFF, 0x40, 0x80, 0xC0, 0x15, 0x95, 0xD5, 0x2A, 0x6A, 0xEA, 0x3F, 0x7F, 0xBF, 0x50, 0xA0,
    0xF0, 0xA5, 0xF5, 0xFA, 0x90, 0xD0, 0xE0, 0x45, 0xC5, 0xE5, 0x4A, 0xCA, 0xDA, 0x4F, 0x8F, 0x9F, 0xE4, 0x00,
};
/* D_800B521C */
BattleVoiceLine s_BattleVoiceLines[BATTLE_VOICE_LINE_COUNT] = {
    {0x0000, 0x0000},
    {0x0211, 0x0001},
    {0x00A9, 0x0002},
    {0x0038, 0x0003},
    {0x0070, 0x0004},
    {0x00E1, 0x0005},
    {0x0119, 0x0006},
    {0x026E, 0x0007},
    {0x02CB, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0001, 0x0000},
    {0x0212, 0x0001},
    {0x00AA, 0x0002},
    {0x0039, 0x0003},
    {0x0071, 0x0004},
    {0x00E2, 0x0005},
    {0x011A, 0x0006},
    {0x026F, 0x0007},
    {0x02CC, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0002, 0x0000},
    {0x0213, 0x0001},
    {0x00AB, 0x0002},
    {0x003A, 0x0003},
    {0x0072, 0x0004},
    {0x00E3, 0x0005},
    {0x011B, 0x0006},
    {0x0270, 0x0007},
    {0x02CD, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0003, 0x0000},
    {0x0214, 0x0001},
    {0x00AC, 0x0002},
    {0x003B, 0x0003},
    {0x0073, 0x0004},
    {0x00E4, 0x0005},
    {0x011C, 0x0006},
    {0x0271, 0x0007},
    {0x02CE, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0215, 0x0001},
    {0x0151, 0x0002},
    {0x0152, 0x0003},
    {0x0153, 0x0004},
    {0x0154, 0x0005},
    {0x0155, 0x0006},
    {0x0272, 0x0007},
    {0x02CF, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0004, 0x0000},
    {0x0216, 0x0001},
    {0x00AD, 0x0002},
    {0x003C, 0x0003},
    {0x0074, 0x0004},
    {0x00E5, 0x0005},
    {0x011D, 0x0006},
    {0x0273, 0x0007},
    {0x02D0, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0005, 0x0000},
    {0x0217, 0x0001},
    {0x00AE, 0x0002},
    {0x003D, 0x0003},
    {0x0075, 0x0004},
    {0x00E6, 0x0005},
    {0x011E, 0x0006},
    {0x0274, 0x0007},
    {0x02D1, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0218, 0x0001},
    {0x0156, 0x0002},
    {0x0157, 0x0003},
    {0x0158, 0x0004},
    {0x0159, 0x0005},
    {0x015A, 0x0006},
    {0x0275, 0x0007},
    {0x02D2, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0219, 0x0001},
    {0x015B, 0x0002},
    {0x015C, 0x0003},
    {0x015D, 0x0004},
    {0x015E, 0x0005},
    {0x015F, 0x0006},
    {0x0276, 0x0007},
    {0x02D3, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x021A, 0x0001},
    {0x0160, 0x0002},
    {0x0161, 0x0003},
    {0x0162, 0x0004},
    {0x0163, 0x0005},
    {0x0164, 0x0006},
    {0x0277, 0x0007},
    {0x02D4, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x021B, 0x0001},
    {0x0165, 0x0002},
    {0x0166, 0x0003},
    {0x0167, 0x0004},
    {0x0168, 0x0005},
    {0x0169, 0x0006},
    {0x0278, 0x0007},
    {0x02D5, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x021C, 0x0001},
    {0x016A, 0x0002},
    {0x016B, 0x0003},
    {0x016C, 0x0004},
    {0x016D, 0x0005},
    {0x016E, 0x0006},
    {0x0279, 0x0007},
    {0x02D6, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x021D, 0x0001},
    {0x016F, 0x0002},
    {0x0170, 0x0003},
    {0x0171, 0x0004},
    {0x0172, 0x0005},
    {0x0173, 0x0006},
    {0x027A, 0x0007},
    {0x02D7, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x021E, 0x0001},
    {0x0174, 0x0002},
    {0x0175, 0x0003},
    {0x0176, 0x0004},
    {0x0177, 0x0005},
    {0x0178, 0x0006},
    {0x027B, 0x0007},
    {0x02D8, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x021F, 0x0001},
    {0x0179, 0x0002},
    {0x017A, 0x0003},
    {0x017B, 0x0004},
    {0x017C, 0x0005},
    {0x017D, 0x0006},
    {0x027C, 0x0007},
    {0x02D9, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0220, 0x0001},
    {0x017E, 0x0002},
    {0x017F, 0x0003},
    {0x0180, 0x0004},
    {0x0181, 0x0005},
    {0x0182, 0x0006},
    {0x027D, 0x0007},
    {0x02DA, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0221, 0x0001},
    {0x0183, 0x0002},
    {0x0184, 0x0003},
    {0x0185, 0x0004},
    {0x0186, 0x0005},
    {0x0187, 0x0006},
    {0x027E, 0x0007},
    {0x02DB, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0222, 0x0001},
    {0x0188, 0x0002},
    {0x0189, 0x0003},
    {0x018A, 0x0004},
    {0x018B, 0x0005},
    {0x018C, 0x0006},
    {0x027F, 0x0007},
    {0x02DC, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0223, 0x0001},
    {0x018D, 0x0002},
    {0x018E, 0x0003},
    {0x018F, 0x0004},
    {0x0190, 0x0005},
    {0x0191, 0x0006},
    {0x0280, 0x0007},
    {0x02DD, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0006, 0x0000},
    {0x0224, 0x0001},
    {0x00AF, 0x0002},
    {0x003E, 0x0003},
    {0x0076, 0x0004},
    {0x00E7, 0x0005},
    {0x011F, 0x0006},
    {0x0281, 0x0007},
    {0x02DE, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0225, 0x0001},
    {0x0192, 0x0002},
    {0x0193, 0x0003},
    {0x0194, 0x0004},
    {0x0195, 0x0005},
    {0x0196, 0x0006},
    {0x0282, 0x0007},
    {0x02DF, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0007, 0x0000},
    {0x0226, 0x0001},
    {0x00B0, 0x0002},
    {0x003F, 0x0003},
    {0x0077, 0x0004},
    {0x00E8, 0x0005},
    {0x0120, 0x0006},
    {0x0283, 0x0007},
    {0x02E0, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0227, 0x0001},
    {0x0197, 0x0002},
    {0x0198, 0x0003},
    {0x0199, 0x0004},
    {0x019A, 0x0005},
    {0x019B, 0x0006},
    {0x0284, 0x0007},
    {0x02E1, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0228, 0x0001},
    {0x019C, 0x0002},
    {0x019D, 0x0003},
    {0x019E, 0x0004},
    {0x019F, 0x0005},
    {0x01A0, 0x0006},
    {0x0285, 0x0007},
    {0x02E2, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0229, 0x0001},
    {0x01A1, 0x0002},
    {0x01A2, 0x0003},
    {0x01A3, 0x0004},
    {0x01A4, 0x0005},
    {0x01A5, 0x0006},
    {0x0286, 0x0007},
    {0x02E3, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0008, 0x0000},
    {0x022A, 0x0001},
    {0x00B1, 0x0002},
    {0x0040, 0x0003},
    {0x0078, 0x0004},
    {0x00E9, 0x0005},
    {0x0121, 0x0006},
    {0x0287, 0x0007},
    {0x02E4, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x022B, 0x0001},
    {0x01A6, 0x0002},
    {0x01A7, 0x0003},
    {0x01A8, 0x0004},
    {0x01A9, 0x0005},
    {0x01AA, 0x0006},
    {0x0288, 0x0007},
    {0x02E5, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x022C, 0x0001},
    {0x01AB, 0x0002},
    {0x01AC, 0x0003},
    {0x01AD, 0x0004},
    {0x01AE, 0x0005},
    {0x01AF, 0x0006},
    {0x0289, 0x0007},
    {0x02E6, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x022D, 0x0001},
    {0x01B0, 0x0002},
    {0x01B1, 0x0003},
    {0x01B2, 0x0004},
    {0x01B3, 0x0005},
    {0x01B4, 0x0006},
    {0x028A, 0x0007},
    {0x02E7, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x022E, 0x0001},
    {0x01B5, 0x0002},
    {0x01B6, 0x0003},
    {0x01B7, 0x0004},
    {0x01B8, 0x0005},
    {0x01B9, 0x0006},
    {0x028B, 0x0007},
    {0x02E8, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x022F, 0x0001},
    {0x01BA, 0x0002},
    {0x01BB, 0x0003},
    {0x01BC, 0x0004},
    {0x01BD, 0x0005},
    {0x01BE, 0x0006},
    {0x028C, 0x0007},
    {0x02E9, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0230, 0x0001},
    {0x01BF, 0x0002},
    {0x01C0, 0x0003},
    {0x01C1, 0x0004},
    {0x01C2, 0x0005},
    {0x01C3, 0x0006},
    {0x028D, 0x0007},
    {0x02EA, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0231, 0x0001},
    {0x01C4, 0x0002},
    {0x01C5, 0x0003},
    {0x01C6, 0x0004},
    {0x01C7, 0x0005},
    {0x01C8, 0x0006},
    {0x028E, 0x0007},
    {0x02EB, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0232, 0x0001},
    {0x01C9, 0x0002},
    {0x01CA, 0x0003},
    {0x01CB, 0x0004},
    {0x01CC, 0x0005},
    {0x01CD, 0x0006},
    {0x028F, 0x0007},
    {0x02EC, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0233, 0x0001},
    {0x01CE, 0x0002},
    {0x01CF, 0x0003},
    {0x01D0, 0x0004},
    {0x01D1, 0x0005},
    {0x01D2, 0x0006},
    {0x0290, 0x0007},
    {0x02ED, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x020F, 0x0005},
    {0xFFFF, 0xFFFF},
    {0x0234, 0x0001},
    {0x01D3, 0x0002},
    {0x01D4, 0x0003},
    {0x01D5, 0x0004},
    {0x01D6, 0x0005},
    {0x01D7, 0x0006},
    {0x0291, 0x0007},
    {0x02EE, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0235, 0x0001},
    {0x01D8, 0x0002},
    {0x01D9, 0x0003},
    {0x01DA, 0x0004},
    {0x01DB, 0x0005},
    {0x01DC, 0x0006},
    {0x0292, 0x0007},
    {0x02EF, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0009, 0x0000},
    {0x0236, 0x0001},
    {0x00B2, 0x0002},
    {0x0041, 0x0003},
    {0x0079, 0x0004},
    {0x00EA, 0x0005},
    {0x0122, 0x0006},
    {0x0293, 0x0007},
    {0x02F0, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0210, 0x0004},
    {0xFFFF, 0xFFFF},
    {0x007A, 0x0004},
    {0xFFFF, 0xFFFF},
    {0x0237, 0x0001},
    {0x01E2, 0x0002},
    {0x01E3, 0x0003},
    {0x01E4, 0x0004},
    {0x01E5, 0x0005},
    {0x01E6, 0x0006},
    {0x0294, 0x0007},
    {0x02F1, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0238, 0x0001},
    {0x01E7, 0x0002},
    {0x01E8, 0x0003},
    {0x01E9, 0x0004},
    {0x01EA, 0x0005},
    {0x01EB, 0x0006},
    {0x0295, 0x0007},
    {0x02F2, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x000A, 0x0000},
    {0x0239, 0x0001},
    {0x00B3, 0x0002},
    {0x0042, 0x0003},
    {0x007B, 0x0004},
    {0x00EB, 0x0005},
    {0x0123, 0x0006},
    {0x0296, 0x0007},
    {0x02F3, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x000B, 0x0000},
    {0x023A, 0x0001},
    {0x00B4, 0x0002},
    {0x0043, 0x0003},
    {0x007C, 0x0004},
    {0x00EC, 0x0005},
    {0x0124, 0x0006},
    {0x0297, 0x0007},
    {0x02F4, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x000C, 0x0000},
    {0x023B, 0x0001},
    {0x00B5, 0x0002},
    {0x0044, 0x0003},
    {0x007D, 0x0004},
    {0x00ED, 0x0005},
    {0x0125, 0x0006},
    {0x0298, 0x0007},
    {0x02F5, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x000D, 0x0000},
    {0x023C, 0x0001},
    {0x00B6, 0x0002},
    {0x0045, 0x0003},
    {0x007E, 0x0004},
    {0x00EE, 0x0005},
    {0x0126, 0x0006},
    {0x0299, 0x0007},
    {0x02F6, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x000E, 0x0000},
    {0x023D, 0x0001},
    {0x00B7, 0x0002},
    {0x0046, 0x0003},
    {0x007F, 0x0004},
    {0x00EF, 0x0005},
    {0x0127, 0x0006},
    {0x029A, 0x0007},
    {0x02F7, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x000F, 0x0000},
    {0x023E, 0x0001},
    {0x00B8, 0x0002},
    {0x0047, 0x0003},
    {0x0080, 0x0004},
    {0x00F0, 0x0005},
    {0x0128, 0x0006},
    {0x029B, 0x0007},
    {0x02F8, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0010, 0x0000},
    {0x023F, 0x0001},
    {0x00B9, 0x0002},
    {0x0048, 0x0003},
    {0x0081, 0x0004},
    {0x00F1, 0x0005},
    {0x0129, 0x0006},
    {0x029C, 0x0007},
    {0x02F9, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0011, 0x0000},
    {0x0240, 0x0001},
    {0x00BA, 0x0002},
    {0x0049, 0x0003},
    {0x0082, 0x0004},
    {0x00F2, 0x0005},
    {0x012A, 0x0006},
    {0x029D, 0x0007},
    {0x02FA, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0012, 0x0000},
    {0x0241, 0x0001},
    {0x00BB, 0x0002},
    {0x004A, 0x0003},
    {0x0083, 0x0004},
    {0x00F3, 0x0005},
    {0x012B, 0x0006},
    {0x029E, 0x0007},
    {0x02FB, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0013, 0x0000},
    {0x0242, 0x0001},
    {0x00BC, 0x0002},
    {0x004B, 0x0003},
    {0x0084, 0x0004},
    {0x00F4, 0x0005},
    {0x012C, 0x0006},
    {0x029F, 0x0007},
    {0x02FC, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0014, 0x0000},
    {0x0243, 0x0001},
    {0x00BD, 0x0002},
    {0x004C, 0x0003},
    {0x0085, 0x0004},
    {0x00F5, 0x0005},
    {0x012D, 0x0006},
    {0x02A0, 0x0007},
    {0x02FD, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0015, 0x0000},
    {0x0244, 0x0001},
    {0x00BE, 0x0002},
    {0x004D, 0x0003},
    {0x0086, 0x0004},
    {0x00F6, 0x0005},
    {0x012E, 0x0006},
    {0x02A1, 0x0007},
    {0x02FE, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0016, 0x0000},
    {0x0245, 0x0001},
    {0x00BF, 0x0002},
    {0x004E, 0x0003},
    {0x0087, 0x0004},
    {0x00F7, 0x0005},
    {0x012F, 0x0006},
    {0x02A2, 0x0007},
    {0x02FF, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0017, 0x0000},
    {0x0246, 0x0001},
    {0x00C0, 0x0002},
    {0x004F, 0x0003},
    {0x0088, 0x0004},
    {0x00F8, 0x0005},
    {0x0130, 0x0006},
    {0x02A3, 0x0007},
    {0x0300, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0018, 0x0000},
    {0x0247, 0x0001},
    {0x00C1, 0x0002},
    {0x0050, 0x0003},
    {0x0089, 0x0004},
    {0x00F9, 0x0005},
    {0x0131, 0x0006},
    {0x02A4, 0x0007},
    {0x0301, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0019, 0x0000},
    {0x0248, 0x0001},
    {0x00C2, 0x0002},
    {0x0051, 0x0003},
    {0x008A, 0x0004},
    {0x00FA, 0x0005},
    {0x0132, 0x0006},
    {0x02A5, 0x0007},
    {0x0302, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x001A, 0x0000},
    {0x0249, 0x0001},
    {0x00C3, 0x0002},
    {0x0052, 0x0003},
    {0x008B, 0x0004},
    {0x00FB, 0x0005},
    {0x0133, 0x0006},
    {0x02A6, 0x0007},
    {0x0303, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x001B, 0x0000},
    {0x024A, 0x0001},
    {0x00C4, 0x0002},
    {0x0053, 0x0003},
    {0x008C, 0x0004},
    {0x00FC, 0x0005},
    {0x0134, 0x0006},
    {0x02A7, 0x0007},
    {0x0304, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x001C, 0x0000},
    {0x024B, 0x0001},
    {0x00C5, 0x0002},
    {0x0054, 0x0003},
    {0x008D, 0x0004},
    {0x00FD, 0x0005},
    {0x0135, 0x0006},
    {0x02A8, 0x0007},
    {0x0305, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x001D, 0x0000},
    {0x024C, 0x0001},
    {0x00C6, 0x0002},
    {0x0055, 0x0003},
    {0x008E, 0x0004},
    {0x00FE, 0x0005},
    {0x0136, 0x0006},
    {0x02A9, 0x0007},
    {0x0306, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x001E, 0x0000},
    {0x024D, 0x0001},
    {0x00C7, 0x0002},
    {0x0056, 0x0003},
    {0x008F, 0x0004},
    {0x00FF, 0x0005},
    {0x0137, 0x0006},
    {0x02AA, 0x0007},
    {0x0307, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x001F, 0x0000},
    {0x024E, 0x0001},
    {0x00C8, 0x0002},
    {0x0057, 0x0003},
    {0x0090, 0x0004},
    {0x0100, 0x0005},
    {0x0138, 0x0006},
    {0x02AB, 0x0007},
    {0x0308, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0020, 0x0000},
    {0x024F, 0x0001},
    {0x00C9, 0x0002},
    {0x0058, 0x0003},
    {0x0091, 0x0004},
    {0x0101, 0x0005},
    {0x0139, 0x0006},
    {0x02AC, 0x0007},
    {0x0309, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0021, 0x0000},
    {0x0250, 0x0001},
    {0x00CA, 0x0002},
    {0x0059, 0x0003},
    {0x0092, 0x0004},
    {0x0102, 0x0005},
    {0x013A, 0x0006},
    {0x02AD, 0x0007},
    {0x030A, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0022, 0x0000},
    {0x0251, 0x0001},
    {0x00CB, 0x0002},
    {0x005A, 0x0003},
    {0x0093, 0x0004},
    {0x0103, 0x0005},
    {0x013B, 0x0006},
    {0x02AE, 0x0007},
    {0x030B, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0023, 0x0000},
    {0x0252, 0x0001},
    {0x00CC, 0x0002},
    {0x005B, 0x0003},
    {0x0094, 0x0004},
    {0x0104, 0x0005},
    {0x013C, 0x0006},
    {0x02AF, 0x0007},
    {0x030C, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0024, 0x0000},
    {0x0253, 0x0001},
    {0x00CD, 0x0002},
    {0x005C, 0x0003},
    {0x0095, 0x0004},
    {0x0105, 0x0005},
    {0x013D, 0x0006},
    {0x02B0, 0x0007},
    {0x030D, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0025, 0x0000},
    {0x0254, 0x0001},
    {0x00CE, 0x0002},
    {0x005D, 0x0003},
    {0x0096, 0x0004},
    {0x0106, 0x0005},
    {0x013E, 0x0006},
    {0x02B1, 0x0007},
    {0x030E, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0026, 0x0000},
    {0x0255, 0x0001},
    {0x00CF, 0x0002},
    {0x005E, 0x0003},
    {0x0097, 0x0004},
    {0x0107, 0x0005},
    {0x013F, 0x0006},
    {0x02B2, 0x0007},
    {0x030F, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0027, 0x0000},
    {0x0256, 0x0001},
    {0x00D0, 0x0002},
    {0x005F, 0x0003},
    {0x0098, 0x0004},
    {0x0108, 0x0005},
    {0x0140, 0x0006},
    {0x02B3, 0x0007},
    {0x0310, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0028, 0x0000},
    {0x0257, 0x0001},
    {0x00D1, 0x0002},
    {0x0060, 0x0003},
    {0x0099, 0x0004},
    {0x0109, 0x0005},
    {0x0141, 0x0006},
    {0x02B4, 0x0007},
    {0x0311, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0029, 0x0000},
    {0x0258, 0x0001},
    {0x00D2, 0x0002},
    {0x0061, 0x0003},
    {0x009A, 0x0004},
    {0x010A, 0x0005},
    {0x0142, 0x0006},
    {0x02B5, 0x0007},
    {0x0312, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x002A, 0x0000},
    {0x0259, 0x0001},
    {0x00D3, 0x0002},
    {0x0062, 0x0003},
    {0x009B, 0x0004},
    {0x010B, 0x0005},
    {0x0143, 0x0006},
    {0x02B6, 0x0007},
    {0x0313, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x002B, 0x0000},
    {0x025A, 0x0001},
    {0x00D4, 0x0002},
    {0x0063, 0x0003},
    {0x009C, 0x0004},
    {0x010C, 0x0005},
    {0x0144, 0x0006},
    {0x02B7, 0x0007},
    {0x0314, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x002C, 0x0000},
    {0x025B, 0x0001},
    {0x00D5, 0x0002},
    {0x0064, 0x0003},
    {0x009D, 0x0004},
    {0x010D, 0x0005},
    {0x0145, 0x0006},
    {0x02B8, 0x0007},
    {0x0315, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x002D, 0x0000},
    {0x025C, 0x0001},
    {0x00D6, 0x0002},
    {0x0065, 0x0003},
    {0x009E, 0x0004},
    {0x010E, 0x0005},
    {0x0146, 0x0006},
    {0x02B9, 0x0007},
    {0x0316, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x002E, 0x0000},
    {0x025D, 0x0001},
    {0x00D7, 0x0002},
    {0x0066, 0x0003},
    {0x009F, 0x0004},
    {0x010F, 0x0005},
    {0x0147, 0x0006},
    {0x02BA, 0x0007},
    {0x0317, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x002F, 0x0000},
    {0x025E, 0x0001},
    {0x00D8, 0x0002},
    {0x0067, 0x0003},
    {0x00A0, 0x0004},
    {0x0110, 0x0005},
    {0x0148, 0x0006},
    {0x02BB, 0x0007},
    {0x0318, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0030, 0x0000},
    {0x025F, 0x0001},
    {0x00D9, 0x0002},
    {0x0068, 0x0003},
    {0x00A1, 0x0004},
    {0x0111, 0x0005},
    {0x0149, 0x0006},
    {0x02BC, 0x0007},
    {0x0319, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0031, 0x0000},
    {0x0260, 0x0001},
    {0x00DA, 0x0002},
    {0x0069, 0x0003},
    {0x00A2, 0x0004},
    {0x0112, 0x0005},
    {0x014A, 0x0006},
    {0x02BD, 0x0007},
    {0x031A, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0032, 0x0000},
    {0x0261, 0x0001},
    {0x00DB, 0x0002},
    {0x006A, 0x0003},
    {0x00A3, 0x0004},
    {0x0113, 0x0005},
    {0x014B, 0x0006},
    {0x02BE, 0x0007},
    {0x031B, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0262, 0x0001},
    {0x01EC, 0x0002},
    {0x01ED, 0x0003},
    {0x01EE, 0x0004},
    {0x01EF, 0x0005},
    {0x01F0, 0x0006},
    {0x02BF, 0x0007},
    {0x031C, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0033, 0x0000},
    {0x0263, 0x0001},
    {0x00DC, 0x0002},
    {0x006B, 0x0003},
    {0x00A4, 0x0004},
    {0x0114, 0x0005},
    {0x014C, 0x0006},
    {0x02C0, 0x0007},
    {0x031D, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0034, 0x0000},
    {0x0264, 0x0001},
    {0x00DD, 0x0002},
    {0x006C, 0x0003},
    {0x00A5, 0x0004},
    {0x0115, 0x0005},
    {0x014D, 0x0006},
    {0x02C1, 0x0007},
    {0x031E, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0265, 0x0001},
    {0x01F1, 0x0002},
    {0x01F2, 0x0003},
    {0x01F3, 0x0004},
    {0x01F4, 0x0005},
    {0x01F5, 0x0006},
    {0x02C2, 0x0007},
    {0x031F, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0035, 0x0000},
    {0x0266, 0x0001},
    {0x00DE, 0x0002},
    {0x006D, 0x0003},
    {0x00A6, 0x0004},
    {0x0116, 0x0005},
    {0x014E, 0x0006},
    {0x02C3, 0x0007},
    {0x0320, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0267, 0x0001},
    {0x01F6, 0x0002},
    {0x01F7, 0x0003},
    {0x01F8, 0x0004},
    {0x01F9, 0x0005},
    {0x01FA, 0x0006},
    {0x02C4, 0x0007},
    {0x0321, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0268, 0x0001},
    {0x01FB, 0x0002},
    {0x01FC, 0x0003},
    {0x01FD, 0x0004},
    {0x01FE, 0x0005},
    {0x01FF, 0x0006},
    {0x02C5, 0x0007},
    {0x0322, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0036, 0x0000},
    {0x0269, 0x0001},
    {0x00DF, 0x0002},
    {0x006E, 0x0003},
    {0x00A7, 0x0004},
    {0x0117, 0x0005},
    {0x014F, 0x0006},
    {0x02C6, 0x0007},
    {0x0323, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0037, 0x0000},
    {0x026A, 0x0001},
    {0x00E0, 0x0002},
    {0x006F, 0x0003},
    {0x00A8, 0x0004},
    {0x0118, 0x0005},
    {0x0150, 0x0006},
    {0x02C7, 0x0007},
    {0x0324, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x026B, 0x0001},
    {0x0200, 0x0002},
    {0x0201, 0x0003},
    {0x0202, 0x0004},
    {0x0203, 0x0005},
    {0x0204, 0x0006},
    {0x02C8, 0x0007},
    {0x0325, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x026C, 0x0001},
    {0x0205, 0x0002},
    {0x0206, 0x0003},
    {0x0207, 0x0004},
    {0x0208, 0x0005},
    {0x0209, 0x0006},
    {0x02C9, 0x0007},
    {0x0326, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x026D, 0x0001},
    {0x020A, 0x0002},
    {0x020B, 0x0003},
    {0x020C, 0x0004},
    {0x020D, 0x0005},
    {0x020E, 0x0006},
    {0x02CA, 0x0007},
    {0x0327, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0328, 0x0002},
    {0x0329, 0x0004},
    {0x032A, 0x0005},
    {0x032B, 0x0006},
    {0x032C, 0x0007},
    {0x032D, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x032E, 0x0002},
    {0x032F, 0x0004},
    {0x0330, 0x0005},
    {0x0331, 0x0006},
    {0x0332, 0x0007},
    {0x0333, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0334, 0x0002},
    {0x0335, 0x0004},
    {0x0336, 0x0005},
    {0x0337, 0x0006},
    {0x0338, 0x0007},
    {0x0339, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x033A, 0x0002},
    {0x033B, 0x0004},
    {0x033C, 0x0005},
    {0x033D, 0x0006},
    {0x033E, 0x0007},
    {0x033F, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0340, 0x0002},
    {0x0341, 0x0004},
    {0x0342, 0x0005},
    {0x0343, 0x0006},
    {0x0344, 0x0007},
    {0x0345, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0346, 0x0002},
    {0x0347, 0x0004},
    {0x0348, 0x0005},
    {0x0349, 0x0006},
    {0x034A, 0x0007},
    {0x034B, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x034C, 0x0002},
    {0x034D, 0x0004},
    {0x034E, 0x0005},
    {0x034F, 0x0006},
    {0x0350, 0x0007},
    {0x0351, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0352, 0x0002},
    {0x0353, 0x0004},
    {0x0354, 0x0005},
    {0x0355, 0x0006},
    {0x0356, 0x0007},
    {0x0357, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0358, 0x0002},
    {0x0359, 0x0004},
    {0x035A, 0x0005},
    {0x035B, 0x0006},
    {0x035C, 0x0007},
    {0x035D, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x035E, 0x0002},
    {0x035F, 0x0004},
    {0x0360, 0x0005},
    {0x0361, 0x0006},
    {0x0362, 0x0007},
    {0x0363, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x0364, 0x0002},
    {0x0365, 0x0004},
    {0x0366, 0x0005},
    {0x0367, 0x0006},
    {0x0368, 0x0007},
    {0x0369, 0x0008},
    {0xFFFF, 0xFFFF},
    {0x036A, 0x0002},
    {0x036B, 0x0004},
    {0x036C, 0x0005},
    {0x036D, 0x0006},
    {0x036E, 0x0007},
    {0x036F, 0x0008},
    {0xFFFF, 0xFFFF},
};
/* D_800B6178 */
BattleVoiceLine* g_BattleVoiceLists[BATTLE_VOICE_LIST_COUNT] = {
    0,
    0,
    0,
    0,
    &s_BattleVoiceLines[0],
    &s_BattleVoiceLines[10],
    &s_BattleVoiceLines[20],
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    &s_BattleVoiceLines[30],
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    &s_BattleVoiceLines[49],
    &s_BattleVoiceLines[59],
    &s_BattleVoiceLines[69],
    &s_BattleVoiceLines[78],
    &s_BattleVoiceLines[87],
    &s_BattleVoiceLines[96],
    &s_BattleVoiceLines[105],
    &s_BattleVoiceLines[114],
    &s_BattleVoiceLines[123],
    &s_BattleVoiceLines[132],
    &s_BattleVoiceLines[141],
    &s_BattleVoiceLines[150],
    &s_BattleVoiceLines[159],
    &s_BattleVoiceLines[168],
    &s_BattleVoiceLines[177],
    &s_BattleVoiceLines[187],
    &s_BattleVoiceLines[196],
    &s_BattleVoiceLines[206],
    &s_BattleVoiceLines[215],
    &s_BattleVoiceLines[224],
    &s_BattleVoiceLines[233],
    &s_BattleVoiceLines[243],
    &s_BattleVoiceLines[252],
    &s_BattleVoiceLines[261],
    &s_BattleVoiceLines[270],
    &s_BattleVoiceLines[279],
    &s_BattleVoiceLines[288],
    &s_BattleVoiceLines[297],
    0,
    &s_BattleVoiceLines[306],
    &s_BattleVoiceLines[315],
    &s_BattleVoiceLines[324],
    0,
    &s_BattleVoiceLines[335],
    &s_BattleVoiceLines[344],
    &s_BattleVoiceLines[354],
    &s_BattleVoiceLines[356],
    &s_BattleVoiceLines[358],
    &s_BattleVoiceLines[367],
    0,
    0,
    &s_BattleVoiceLines[376],
    &s_BattleVoiceLines[386],
    &s_BattleVoiceLines[396],
    &s_BattleVoiceLines[406],
    &s_BattleVoiceLines[416],
    &s_BattleVoiceLines[426],
    &s_BattleVoiceLines[436],
    &s_BattleVoiceLines[446],
    &s_BattleVoiceLines[456],
    &s_BattleVoiceLines[466],
    0,
    0,
    &s_BattleVoiceLines[476],
    &s_BattleVoiceLines[486],
    &s_BattleVoiceLines[496],
    &s_BattleVoiceLines[506],
    &s_BattleVoiceLines[516],
    &s_BattleVoiceLines[526],
    &s_BattleVoiceLines[536],
    &s_BattleVoiceLines[546],
    &s_BattleVoiceLines[556],
    &s_BattleVoiceLines[566],
    &s_BattleVoiceLines[576],
    &s_BattleVoiceLines[586],
    &s_BattleVoiceLines[596],
    &s_BattleVoiceLines[606],
    &s_BattleVoiceLines[616],
    &s_BattleVoiceLines[626],
    &s_BattleVoiceLines[636],
    &s_BattleVoiceLines[646],
    &s_BattleVoiceLines[656],
    &s_BattleVoiceLines[666],
    &s_BattleVoiceLines[676],
    &s_BattleVoiceLines[686],
    &s_BattleVoiceLines[696],
    &s_BattleVoiceLines[706],
    &s_BattleVoiceLines[716],
    &s_BattleVoiceLines[726],
    &s_BattleVoiceLines[736],
    &s_BattleVoiceLines[746],
    &s_BattleVoiceLines[756],
    &s_BattleVoiceLines[766],
    &s_BattleVoiceLines[776],
    &s_BattleVoiceLines[786],
    &s_BattleVoiceLines[795],
    &s_BattleVoiceLines[805],
    0,
    &s_BattleVoiceLines[815],
    &s_BattleVoiceLines[824],
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    &s_BattleVoiceLines[834],
    0,
    0,
    &s_BattleVoiceLines[852],
    &s_BattleVoiceLines[862],
    &s_BattleVoiceLines[872],
    0,
    &s_BattleVoiceLines[881],
    0,
    &s_BattleVoiceLines[890],
    0,
    0,
    &s_BattleVoiceLines[899],
    &s_BattleVoiceLines[906],
    0,
    0,
    0,
    0,
    &s_BattleVoiceLines[913],
    0,
    0,
    0,
    &s_BattleVoiceLines[920],
    &s_BattleVoiceLines[927],
    0,
    0,
    &s_BattleVoiceLines[934],
    &s_BattleVoiceLines[941],
    &s_BattleVoiceLines[948],
    &s_BattleVoiceLines[955],
    0,
    0,
    &s_BattleVoiceLines[962],
    &s_BattleVoiceLines[969],
    &s_BattleVoiceLines[376],
    &s_BattleVoiceLines[386],
    &s_BattleVoiceLines[396],
    &s_BattleVoiceLines[406],
    &s_BattleVoiceLines[416],
    &s_BattleVoiceLines[426],
    &s_BattleVoiceLines[436],
    &s_BattleVoiceLines[446],
    &s_BattleVoiceLines[456],
    &s_BattleVoiceLines[466],
    &s_BattleVoiceLines[476],
    &s_BattleVoiceLines[486],
    &s_BattleVoiceLines[496],
    &s_BattleVoiceLines[506],
    &s_BattleVoiceLines[516],
    &s_BattleVoiceLines[526],
    &s_BattleVoiceLines[536],
    &s_BattleVoiceLines[546],
    &s_BattleVoiceLines[556],
    &s_BattleVoiceLines[566],
    &s_BattleVoiceLines[576],
    &s_BattleVoiceLines[586],
    &s_BattleVoiceLines[596],
    &s_BattleVoiceLines[606],
    &s_BattleVoiceLines[616],
    &s_BattleVoiceLines[626],
    &s_BattleVoiceLines[636],
    &s_BattleVoiceLines[646],
    &s_BattleVoiceLines[656],
    &s_BattleVoiceLines[666],
    &s_BattleVoiceLines[676],
    &s_BattleVoiceLines[686],
    &s_BattleVoiceLines[696],
    &s_BattleVoiceLines[706],
    &s_BattleVoiceLines[716],
    &s_BattleVoiceLines[726],
    &s_BattleVoiceLines[736],
    &s_BattleVoiceLines[746],
    &s_BattleVoiceLines[756],
    &s_BattleVoiceLines[766],
    &s_BattleVoiceLines[776],
    &s_BattleVoiceLines[805],
    &s_BattleVoiceLines[976],
};
