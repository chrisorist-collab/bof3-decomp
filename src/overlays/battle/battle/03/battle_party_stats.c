/* The party member records of a battle: experience, slots, stats kept for the end. */
#include "battle_03.h"
#include "hooks/online.h"

static u8 Battle_IsExpRecipient(u8 battler_index);

/* func_801DD59C */
MATCH s32 Battle_GivePartyExp(s32 exp_gain) {
    u32 i;
    u32 index;

    i = 0;
    if (g_Battle.party_count != 0u) {
        do {
            index = i & BYTE_MASK;
            if (Battle_IsExpRecipient(index) != 0u) {
                if ((g_SaveData.characters[HOOK_ONLINE_RECORD_SLOT(index, Battle_GetCharacterSlot(g_Game.members[index].chr.character_id))].exp +
                     exp_gain) <= 0x98967Eu) {
                    g_SaveData.characters[HOOK_ONLINE_RECORD_SLOT(index, Battle_GetCharacterSlot(g_Game.members[index].chr.character_id))].exp +=
                        exp_gain;
                } else {
                    g_SaveData.characters[HOOK_ONLINE_RECORD_SLOT(index, Battle_GetCharacterSlot(g_Game.members[index].chr.character_id))].exp =
                        9999999;
                }
            }
            i += 1u;
        } while ((i & BYTE_MASK) < g_Battle.party_count);
    }
    return exp_gain;
}

/* refreshes one local record's activation and reports whether its
 * `0x400` flag is clear.
 */
/* func_801DD704 */
MATCH static u8 Battle_IsExpRecipient(u8 battler_index) {
    u32 flags;

    if (Battle_SlotIsBlocked(battler_index) == 0u) {
        flags = g_Game.members[battler_index].u.turn.action_flags.value & BATTLER_ACTION_SELECT_EXCLUDED;
        return flags == 0u;
    }
    return 0u;
}

/* func_801DD760 */
MATCH static void* Battle_GetBattlerRecord(u8 battler_index) {
    if (BATTLER_IS_PLAYER(battler_index)) {
        return &g_Game.members[battler_index];
    }

    return &ENEMY_COMBATANT(battler_index);
}

/* func_801DD7AC */
MATCH u8 Battle_GetCharacterSlot(s32 selector) {
    u8 slot = g_CharSlot[selector & BYTE_MASK];

    if ((slot & BYTE_MASK) == 7) {
        slot = 0;
    }
    return slot;
}

/* func_801DD7D8 */
MATCH s32 Battle_WrapTargetIndex(s32 max_index, s32 min_index, s32 index) {
    s32 low_below_current;

    low_below_current = max_index < index;
    if (min_index > index) {
        return max_index;
    }
    if (low_below_current) {
        return min_index;
    }
    return index;
}

/* func_801DD800 */
MATCH void Battle_UpdateBlink(void) {
    u8* blink;

    u8 level;
    /* FAKE: without the copy, the blink address loads into a1 instead of a2 at +0x00. */
    FAKE_REG(u8, keep, "a1");
    /* FAKE: unpinned next reverses bne to beq at +0x44. */
    FAKE_REG(u8, next, "v0");

    blink = &g_Battle.blink;
    level = *blink;
    if (level > 30) {
        g_Battle.blink_down = 1;
    }
    keep = level;
    if (level == 0) {
        g_Battle.blink_down = 0;
    }
    if (g_Battle.blink_down == 1) {
        next = keep - 2;
    } else {
        next = level + 2;
    }
    *blink = next;
}

/* func_801DD858 */
MATCH void Battle_PlayEffectSE(u32 effect_index) {
    u16* base;
    u16* sounds;

    effect_index &= BYTE_MASK;
    base   = g_BattleEffectSEIds;
    sounds = base + effect_index * 3;

    SND_SEPlay(sounds[HOOK_ONLINE_SOUND_SECTION(g_Game.current->script_section.value)]);
}

/* func_801DD8AC */
MATCH void Battle_SaveMemberStats(u32 battler_index) {
    s32 character_index;
    u16 flags;

    battler_index &= BYTE_MASK;
    if (ACTOR_IN_USE(g_Game.members[battler_index])) {
        character_index                                  = g_Game.members[battler_index].character_index;
        g_SaveData.characters[character_index].hp        = g_Game.members[battler_index].chr.hp;
        g_SaveData.characters[character_index].ap        = g_Game.members[battler_index].chr.ap;
        g_SaveData.characters[character_index].willpower = g_Game.members[battler_index].chr.willpower;
        flags =
            g_Game.members[battler_index].chr.status & (STATUS_KO | STATUS_LOW_HP | STATUS_POISONED | STATUS_CONFUSED);
        g_Game.members[battler_index].chr.status      = flags;
        g_SaveData.characters[character_index].status = flags;
    }
}

/* func_801DD978 */
MATCH void Battle_PickTopLevelEnemy(void) {
    u8  max;
    u8  slot;
    u8  result;
    u16 min;
    u16 value;
    u16 base;
    u16 first;

    max = 0u;
    for (slot = BATTLE_PARTY_CHARACTERS_COUNT; slot < COMBATANT_COUNT; slot += 1u) {
        if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0u) {
            value = ENEMY_COMBATANT((slot & BYTE_MASK)).level;
            if (max < value) {
                max = value;
            }
        }
    }

    min    = 0xFFFFu;
    result = 0u;
    for (slot = BATTLE_PARTY_CHARACTERS_COUNT; slot < COMBATANT_COUNT; slot += 1u) {
        if (Battle_SlotIsBlocked(slot & BYTE_MASK) == 0u) {
            first = ENEMY_COMBATANT((slot & BYTE_MASK)).level;
            if (max == first) {
                base = ENEMY_COMBATANT((slot & BYTE_MASK)).hp;
                if (base <= min) {
                    min    = base;
                    result = slot;
                }
            }
        }
    }

    g_Battle.target_selector = result;
}
