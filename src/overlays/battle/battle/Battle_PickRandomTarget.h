/* Choose one random selectable battler id: collect the active slots 3-10 except excluded_slot, then return a random member. Readers: Battle_ChooseEnemyTarget, Battle_PickFormationOrRandom and Battle_PickRandomUnlessAlone pass the chosen slot plus three; Battle_CommitCommand passes the command slot plus three. */
/* func_800AB760 (battle), func_801E29B4 (battle) */
MATCH static u8 Battle_PickRandomTarget(u8 excluded_slot) {
    u8  choices[BATTLE_ENEMY_SLOT_COUNT];
    u8  count;
    u8  slot;
    s32 random_value;

    count = 0u;
    slot  = 3u;
    do {
        if ((Battle_SlotIsBlocked(slot) == 0u) && (excluded_slot != slot)) {
            choices[count] = slot;
            count += 1u;
        }
        slot += 1u;
    } while (slot < 11u);

    PORT(if (count == 0u) { return GAME_NONE; })
    random_value = rand();

    return choices[random_value % count];
}
