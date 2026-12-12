/* The examine command: choosing the enemy to examine. */
#include "battle_15.h"

/* func_800980A8 */
MATCH void Battle_UpdateExamineCommand(void) {
    g_BattleExamineStepHandlers[g_Battle.ui_step]();
}

/* func_800980E4 */
MATCH static void Battle_StartExamineTarget(void) {
    u8 result;

    result                            = Battle_TargetNext(3);
    g_BattleActorTurn->command.target = result;

    Battle_SetTextActionName(2, 0);

    g_Battle.selection_latch = 1;
    g_InputRepeatButtons     = 0;
    g_Battle.ui_step         = (g_Battle.ui_step + 1u);
}

/* func_80098144 */
MATCH static void Battle_SelectExamineEnemyTarget(void) {
    u16 held;
    s32 trigger;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_step = 3u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_step = 2u;
        return;
    }
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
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

/* func_80098254 */
MATCH static void Battle_ConfirmExamine(void) {
    u8 counter;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_Battle.selection_latch        = 0;
    g_BattleActorTurn->command.type = BATTLE_COMMAND_EXAMINE;
    g_BattleActorTurn->damage_flags.value |= BATTLER_DAMAGE_EXAMINING;

    g_BattleMessageSlot->header.mode = 2;
    counter                          = g_Battle.command_count;
    g_Battle.phase.step              = 1;
    g_Battle.phase.sub_step          = 0;
    g_Battle.ui_step                 = 0;
    g_Battle.command_count           = counter + 1;
}

/* func_800982E4 */
MATCH static void Battle_CancelExamine(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    g_UIPanelTasks[3].state = 1u;
    g_UIPanelTasks[2].state = 1u;
    Battle_ShowMessage(g_BattleMessageSlot);
    g_Battle.selection_latch = 0u;

    g_Battle.phase.step     = 2u;
    g_Battle.phase.sub_step = 0u;
    g_Battle.ui_step        = 0u;
}

/* D_800B4418 */
Callback g_BattleExamineStepHandlers[4] = {Battle_StartExamineTarget, Battle_SelectExamineEnemyTarget,
                                           Battle_ConfirmExamine, Battle_CancelExamine};
