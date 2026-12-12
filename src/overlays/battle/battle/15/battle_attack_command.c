/* The attack command: choosing the attack, its target and its confirmation. */
#include "battle_15.h"

/* func_80096A74 */
MATCH void Battle_UpdateAttackCommand(void) {
    g_BattleAttackCommandStepHandlers[g_Battle.ui_step]();
}

/* func_80096AB0 */
MATCH static void Battle_ShowAttackName(void) {
    Battle_SetTextActionName(0, 0);
    g_Battle.ui_step += 1;
}

/* func_80096AE8 */
MATCH static void Battle_UpdateAttackCommandMode(void) {
    g_BattleAttackCommandStepHandlers[g_Battle.ui_mode + 2]();
}

/* func_80096B24 */
MATCH static void Battle_StartAttackTarget(void) {
    u8 ui_state;

    g_BattleActorTurn->command.target = Battle_TargetNext(3);
    ui_state                          = g_BattleUIState;
    g_Battle.selection_latch          = 1;
    g_InputRepeatButtons              = 0;
    g_Battle.ui_mode                  = ui_state + 1;
}

/* func_80096B7C */
MATCH static void Battle_SelectAttackEnemyTarget(void) {
    u16 held;
    s32 trigger;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 4u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    if ((trigger & (PADLup | PADLdown)) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(0);
        g_Battle.ui_mode += 1u;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        return;
    }
    if ((trigger & PADLright) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetNext(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((trigger & PADLleft) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetPrev(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_80096CC8 */
MATCH static void Battle_SelectAttackPartyTarget(void) {
    u16 held;
    s32 trigger;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 4u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    if ((trigger & (PADLup | PADLdown)) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(3);
        g_Battle.ui_mode -= 1u;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        return;
    }
    if ((trigger & PADLright) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetNext(Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((trigger & PADLleft) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetPrev(Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_80096E14 */
MATCH static void Battle_ConfirmAttack(void) {
    u8 counter;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_Battle.selection_latch        = 0;
    g_BattleActorTurn->command.type = BATTLE_COMMAND_ATTACK;

    g_BattleMessageSlot->header.mode = 2;
    counter                          = g_Battle.command_count;
    g_Battle.phase.step              = 1;
    g_Battle.phase.sub_step          = 0;
    g_Battle.ui_step                 = 0;
    g_Battle.ui_mode                 = 0;
    g_Battle.command_count           = counter + 1;
}

/* func_80096E90 */
MATCH static void Battle_CancelAttack(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    g_UIPanelTasks[3].state = 1u;
    g_UIPanelTasks[2].state = 1u;
    Battle_ShowMessage(g_BattleMessageSlot);
    g_Battle.selection_latch = 0u;

    g_Battle.phase.step     = 2u;
    g_Battle.phase.sub_step = 0u;
    g_Battle.ui_step        = 0u;
    g_Battle.ui_mode        = 0u;
}

/* D_800B43B8 */
Callback g_BattleAttackCommandStepHandlers[7] = {Battle_ShowAttackName,
                                                 Battle_UpdateAttackCommandMode,
                                                 Battle_StartAttackTarget,
                                                 Battle_SelectAttackEnemyTarget,
                                                 Battle_SelectAttackPartyTarget,
                                                 Battle_ConfirmAttack,
                                                 Battle_CancelAttack};
