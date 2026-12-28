/* The escape command: the chance, the scroll out and back, success and failure. */
#include "battle_15.h"
#include "platform/seams.h"

static u8 Battle_CalcEscapeChance(s32 diff);

/* func_8009B274 */
MATCH void Battle_RunEscapeCommand(void) {
    g_BattleEscapeCommandStepHandlers[g_Battle.ui_step]();
}

/* Non-volatile alias for the battler count at 0x801462F0, read as the player
 * loop bound. FAKE: the volatile read keeps the bound load behind the slot
 * increment, retail loads it first; pure C reached 85.71% with the volatile
 * symbol and 98.06% with the alias.
 */

/* func_8009B2B0 */
MATCH static void Battle_TryEscape(void) {
    u8* counter_byte;
    s32 slot;
    u32 player_sum;
    u32 enemy_sum;
    s32 roll;
    u8  counter;
    u32 divisor;

    counter_byte  = &g_Battle.outcome.attempts;
    player_sum    = 0;
    enemy_sum     = 0;
    counter       = *counter_byte + 1;
    *counter_byte = counter;
    if (BATTLE_IS_SCRIPTED()) {
        g_Battle.ui_step = g_Battle.ui_step + 1;
    } else if (counter >= 3) {
        g_Battle.ui_step = 2;
    } else {
        for (slot = 3; slot < COMBATANT_COUNT; slot++) {
            if (Battle_SlotIsBlocked((u8)slot) == 0) {
                enemy_sum +=
                    g_BattleEnemyBattlers[Seam_EnemyBattlerIndex(slot, BATTLE_PARTY_CHARACTERS_COUNT)].stats.agility;
            }
        }
        divisor = g_Battle.living_enemy_count;
        PORT(if (divisor != 0))
        enemy_sum /= divisor;

        for (slot = 0; slot < g_Battle.party_count; slot++) {
            if (Battle_SlotIsBlocked((u8)slot) == 0) {
                player_sum += g_Game.members[slot].chr.stats.agility;
            }
        }
        PORT(if (g_Battle.living_party_count != 0))
        player_sum /= g_Battle.living_party_count;

        roll = Battle_CalcEscapeChance(player_sum - enemy_sum) & BYTE_MASK;
        if (roll >= RANDOM_MASK(0x3F)) {
            /* FAKE: keeps roll live across the compare so the slt result takes v0 as in retail; pure C best 98.06%,
             * no source spelling of the compare moves the result register. */
            FAKE_USE(roll);
            g_Battle.ui_step = 2;
        } else if (g_Battle.outcome.surprise == 1) {
            g_Battle.ui_step = 2;
        } else {
            g_Battle.ui_step = 1;
        }
    }
}

/* func_8009B44C */
MATCH static void Battle_RunEscapeFailMode(void) {
    g_BattleEscapeFailModeHandlers[g_Battle.ui_mode]();
}

/* Seeds the battle work rows for the next phase: resets the scratch markers, folds the speed table into the
 * phase words, records the damage-delta shift, streams the three enemy slots and clears every active row's action
 * bytes. */
/* Sign-extending the height moves the branch target at +0xBC by four bytes. */
/* func_8009B488 */
MATCH static void Battle_StartEscapeScroll(void) {
    s32          speed_offset;
    u8           value;
    s32          count;
    u8           index;
    u8           state;
    volatile u8* phase;

    index                        = 2;
    g_BattleEventSlots[0].active = 0;
    Battle_QueueEvent(1, 0, 0, 60, s_BattleActionNames[10]);
    g_BattleMessageState = 1;
    g_AreaCameraSpeed    = 0x20;
    LOHU(COORD_INT(g_AreaScrollTargetCoordX)) += g_BattleScrollDeltas[g_Battle.scroll_dir].x;
    value = g_BattleScrollDeltas[g_Battle.scroll_dir].y;
    LOHU(COORD_INT(g_AreaScrollTargetCoordY)) += (s8)value;
    if (g_Battle.ui_step == 2) {
        g_AreaCameraHeightDelta = (TO_COORD((FAKE_CALL_WORD2(Area_HeightSample)(g_AreaScrollTargetCoordX.fixed,
                                                                                g_AreaScrollTargetCoordY.fixed) -
                                             g_AreaCameraHeight)) >>
                                   21);
    } else {
        g_AreaCameraHeightDelta = 0;
    }
    EMI_ArchiveLoad(EMI_SLOT_BATL_SE);
    index = 5;
    if (g_Game.members[0].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(g_Game.members[0].u.turn.choice, g_Game.members[0].u.turn.command.id);
    }
    if (g_Game.members[1].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(g_Game.members[1].u.turn.choice, g_Game.members[1].u.turn.command.id);
    }
    if (g_Game.members[2].u.turn.command.type == BATTLE_COMMAND_ITEM) {
        Battle_RestoreItem(g_Game.members[2].u.turn.choice, g_Game.members[2].u.turn.command.id);
    }
    count = 0;
    if (g_Battle.party_count != 0) {
        do {
            index = count & BYTE_MASK;
            if (!(Battle_SlotIsBlocked(index) & BYTE_MASK)) {
                g_Game.members[index].u.turn.command.type = BATTLE_COMMAND_EXAMINE;
                g_Game.members[index].header.mode         = 2;
                state                                     = g_Game.members[index].facing;
                g_Game.members[index].header.step         = 0;
                g_Game.members[index].sub.sub_step        = 0;
                g_Game.members[index].pick.vars           = 0;
                g_Game.members[index].facing              = state ^ 0x2;
            }
            count++;
        } while ((u32)(count & BYTE_MASK) < g_Battle.party_count);
    }
    phase = &g_Battle.ui_mode;
    *phase += 1;
}

/* func_8009B700 */
MATCH static void Battle_ScrollEscapeOut(void) {
    volatile u16* scroll_a;
    volatile u16* scroll_b;
    u8            ui_mode;
    s8            delta;
    u32           index;

    if (g_AreaCameraMoving == 0) {
        index             = g_Battle.scroll_dir;
        g_AreaCameraSpeed = 0x80;
        scroll_a          = &COORD_INT(g_AreaScrollTargetCoordX);
        *scroll_a -= g_BattleScrollDeltas[index].x;
        ui_mode          = g_Battle.ui_mode;
        delta            = g_BattleScrollDeltas[index].y;
        g_Battle.ui_mode = ui_mode + 2;
        scroll_b         = &COORD_INT(g_AreaScrollTargetCoordY);
        *scroll_b -= delta;
    }
}

/* func_8009B794 */
MATCH static void Battle_ScrollEscapeBack(void) {
    volatile u16* scroll_a;
    volatile u16* scroll_b;
    u8            counter;
    s8            delta;
    u32           index;

    if (g_AreaCameraMoving == 0) {
        index             = g_Battle.scroll_dir;
        g_AreaCameraSpeed = 0x40;
        scroll_a          = &COORD_INT(g_AreaScrollTargetCoordX);
        *scroll_a += g_BattleScrollDeltas[index].x;
        counter          = g_Battle.ui_mode;
        delta            = g_BattleScrollDeltas[index].y;
        g_Battle.ui_mode = counter + 1;
        scroll_b         = &COORD_INT(g_AreaScrollTargetCoordY);
        *scroll_b += delta;
    }
}

/* arms every idle battler slot and starts the battle phase when the
 * battle scene has not been entered yet.
 */
/* FAKE: retail reads g_Battle.flags as volatile. */
/* func_8009B828 */
MATCH static void Battle_FailEscape(void) {
    u8 i;
    u8 flags;

    if (g_AreaCameraMoving == 0) {
        Battle_BuildTurnOrder();
        i = 0;
        while (i < g_Battle.party_count) {
            if (!Battle_SlotIsBlocked(i)) {
                flags                         = g_Game.members[i].facing;
                g_Game.members[i].header.mode = 2;
                g_Game.members[i].facing      = flags ^ 0x2;
                Battle_RestoreQueuedItem(i);
                Battle_CancelTurn(i);
            }
            i++;
        }
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_CANT_ESCAPE));
        g_BattleMode    = BATTLE_MODE_TURNS;
        g_BattleStep    = 0;
        g_BattleSubStep = 0;
        g_BattleUIStep  = 0;
        g_BattleUIState = 0;
        g_Battle.flags |= 8;
    }
}

/* func_8009B964 */
MATCH static void Battle_RunEscapeSuccessMode(void) {
    g_BattleEscapeScrollModeHandlers[g_Battle.ui_mode]();
}

/* func_8009B9A0 */
MATCH static void Battle_SucceedEscape(void) {
    s32          count;
    u8           index;
    volatile u8* cell;

    if (g_AreaCameraMoving == 0) {
        count = 0;
        Area_ScrollAdvance(Area_HeightSample(g_AreaScrollTargetCoordX.fixed, g_AreaScrollTargetCoordY.fixed));
        do {
            index = (count & BYTE_MASK);
            GFX_PaletteFreeFadeTarget(&g_BattleEnemyBattlers[index]);
            count++;
        } while ((count & BYTE_MASK) < 8U);
        Battle_ClearEnemyBattlers();
        Battle_OpenPanel();
        Battle_QueueEvent(2u, 0u, 0u, 45u, UI_MessageGetText(BATTLE_TEXT_ESCAPED));
        cell = &g_Battle.ui_mode;
        cell[0] += 1;
    }
}

/* func_8009BA7C */
MATCH static void Battle_EndEscape(void) {
    if (g_Battle.outcome.event_flags == 0) {
        g_Battle.phase.mode     = BATTLE_MODE_RESULT;
        g_AreaCameraSpeed       = 0;
        g_Battle.phase.step     = 3;
        g_Battle.phase.sub_step = 0;
        g_Battle.ui_step        = 0;
        g_Battle.ui_mode        = 0;
    }
}

/* maps an agility difference to an escape threshold: table value for
 * the 16-wide bucket of diff + 0x20, +8 when the flag byte is 2, +8 when a live
 * slot has bit 0x2000 set, capped at 0x40.
 */
/* func_8009BACC */
MATCH static u8 Battle_CalcEscapeChance(s32 diff) {
    u8 result;
    u8 slot;

    result = 0;
    diff += 0x20;
    diff = diff / 16;
    if (diff < 0) {
        result = 0x1C;
    }
    if (diff >= 6) {
        result = 0x38;
    }
    if (result == 0) {
        result = g_BattleEscapeThresholds[diff];
    }
    if (g_Battle.outcome.attempts == 2) {
        result += 8;
    }
    for (slot = 0; slot < g_Battle.party_count; slot++) {
        if (!Battle_SlotIsBlocked(slot) && HAS_STATUS(g_Game.members[slot], 0x2000)) {
            result += 8;
            break;
        }
    }
    result = MIN(result, 0x40);
    return result;
}

/* D_800B44C0 */
BattleScrollDelta g_BattleScrollDeltas[BATTLE_SCROLL_DIR_COUNT] = {
    {-4, 0 },
    {0,  -4},
    {4,  0 },
    {0,  4 }
};
/* D_800B44C8 */
PORT(const)
Callback g_BattleEscapeCommandStepHandlers[BATTLE_ESCAPE_COMMAND_STEP_COUNT] = {
    Battle_TryEscape, Battle_RunEscapeFailMode, Battle_RunEscapeSuccessMode};
/* D_800B44D4 */
PORT(const)
Callback g_BattleEscapeFailModeHandlers[BATTLE_ESCAPE_FAIL_MODE_COUNT] = {
    Battle_StartEscapeScroll, Battle_ScrollEscapeOut, Battle_ScrollEscapeBack, Battle_FailEscape};
/* D_800B44E4 */
PORT(const)
Callback g_BattleEscapeScrollModeHandlers[BATTLE_ESCAPE_SCROLL_MODE_COUNT] = {Battle_StartEscapeScroll,
                                                                              Battle_SucceedEscape, Battle_EndEscape};
/* D_800B44F0 */
u8       g_BattleEscapeThresholds[BATTLE_ESCAPE_THRESHOLD_COUNT]           = {
    0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x00, 0x00,
};
/* D_800B44F8 */
u8 g_BattleAbilityEffectIds[BATTLE_ACTION_SELECTION_COUNT] = {
    0x00, 0x01, 0x26, 0x67, 0x02, 0x27, 0x28, 0x1F, 0x1E, 0x12, 0x00, 0x1F, 0x1F, 0x20, 0x29, 0x23, 0x21, 0x22,
    0x1F, 0x2A, 0x6A, 0x3E, 0x3F, 0x00, 0x00, 0x81, 0x6B, 0x1B, 0x16, 0x27, 0x00, 0x00, 0x07, 0x07, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x6C, 0x00, 0x79, 0x6E, 0x62, 0x43, 0x03, 0x40, 0x40, 0x1A, 0x44, 0x45, 0x46, 0x5A, 0x04,
    0x47, 0x04, 0x64, 0x69, 0x6F, 0x70, 0x00, 0x5E, 0x00, 0x5B, 0x4B, 0x1F, 0x59, 0x24, 0x00, 0x4A, 0x07, 0x07,
    0x07, 0x07, 0x07, 0x05, 0x1C, 0x1D, 0x17, 0x16, 0x00, 0x46, 0x00, 0x00, 0x00, 0x00, 0x2F, 0x2B, 0x00, 0x00,
    0x00, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x73, 0x5B, 0x1A,
    0x1B, 0x72, 0x68, 0x00, 0x00, 0x04, 0x04, 0x10, 0x04, 0x48, 0x04, 0x49, 0x06, 0x7C, 0x40, 0x40, 0x40, 0x40,
    0x5B, 0x40, 0x49, 0x04, 0x7A, 0x41, 0x42, 0x27, 0x27, 0x27, 0x27, 0x04, 0x04, 0x80, 0x00, 0x49, 0x16, 0x04,
    0x04, 0x00, 0x00, 0x00, 0x00, 0x5D, 0x04, 0x00, 0x4C, 0x71, 0x3F, 0x27, 0x27, 0x7F, 0x57, 0x78, 0x5C, 0x63,
    0x66, 0x6D, 0x00, 0x58, 0x75, 0x77, 0x65, 0x1C, 0x26, 0x22, 0x68, 0x60, 0x07, 0x07, 0x07, 0x07, 0x07, 0x05,
    0x1C, 0x1D, 0x17, 0x16, 0x00, 0x00, 0x00, 0x00, 0x2F, 0x2B, 0x00, 0x00, 0x00, 0x04, 0x04, 0x04, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x73, 0x5B, 0x1A, 0x1B, 0x72, 0x68, 0x00, 0x00, 0x10,
    0x00, 0x00, 0x42, 0x42, 0x40, 0x42, 0x04, 0x40, 0x42, 0x1B, 0x7C, 0x7C, 0x00, 0x00, 0x00, 0x00,
};


#ifdef BOF3_GODOT_ONLINE
/* Original battle escape probability and original successful field-scroll
 * pipeline, separated so a failed real-time attempt does not pause everyone. */
MOD_HELPER int OnlineRt_NativeEscapeRoll(void){
    u8 previous=g_Battle.ui_step;
    int success;
    g_Battle.ui_step=0;Battle_TryEscape();
    success=g_Battle.ui_step==2;g_Battle.ui_step=previous;return success;
}
MOD_HELPER void OnlineRt_NativeEscapePresentation(void){Battle_RunEscapeCommand();}
#endif
