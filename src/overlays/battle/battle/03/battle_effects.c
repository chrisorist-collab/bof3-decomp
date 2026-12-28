/* The effect slots and the battler, magic and boss effect runners. */
#include "battle_03.h"
#include "hooks/online.h"

/* Dispatches each active queued slot through its selected handler.
 */
/* func_801E5824 */
MATCH void Battle_UpdateEffects(void) {
    ModeHandlers4 handlers;
    Callback*     funcs;
    BattleEffect* effect;
    PartyMember*  target;
    s32           i;

    handlers = g_BattleEffectModeHandlers;
    i        = 0;
    funcs    = handlers.modes;
    effect   = g_BattleEffects;
    do {
        if (g_BattleEffects[i].header.flags != 0u) {
            target               = g_BattleEffects[i].target.party;
            g_BattleActiveEffect = effect;
            SELF_SET(effect);
            g_BattleEffectBattler = target;
            PORT(if (HOOK_ONLINE_RT_EFFECT_BEGIN(i))) {
                funcs[effect->slot_mode]();
                PORT(HOOK_ONLINE_RT_EFFECT_END(i,effect->header.flags != 0);)
            }
#ifdef BOF3_GODOT_ONLINE
            else Effect_Reset();
#endif
        }
        PORT(else HOOK_ONLINE_RT_EFFECT_END(i,0);)
        effect++;
        i += 1;
    } while (i < BATTLE_EFFECT_COUNT);
}

/* Queued-slot entries (stride 0x78). */

/* func_801E590C */
MATCH u32 Battle_AllocEffect(BattleEffectMode mode, u32 effect_type) {
    u8 index;

    for (index = 0u; index < BATTLE_EFFECT_COUNT; index++) {
        if ((g_BattleEffects[index].header.flags & 0x1u) == 0u) {
            g_BattleEffects[index].header.flags |= 1u;
            g_BattleEffects[index].slot_mode   = mode;
            g_BattleEffects[index].effect_type = effect_type;
            PORT(HOOK_ONLINE_RT_EFFECT_ALLOC(index);)
            return index;
        }
    }
    return 0xFFu;
}

/* func_801E5988 */
MATCH void Effect_Reset(void) {
    g_BattleActiveEffect->header.flags = 0u;
    g_BattleActiveEffect->effect_type  = 0u;
    g_BattleActiveEffect->slot_mode    = 0u;
    g_BattleActiveEffect->header.mode  = 0u;
    g_BattleActiveEffect->header.step  = 0u;
    g_BattleActiveEffect->sub.vars     = 0u;
    g_BattleActiveEffect->pick.vars    = 0u;
    g_BattleActiveEffect->scale_flag   = 0u;
    g_BattleActiveEffect->tint.rgb.r   = 0u;
    g_BattleActiveEffect->tint.rgb.g   = 0u;
    g_BattleActiveEffect->tint.rgb.b   = 0u;
}

/* Queued-slot entries (stride 0x78) whose key-state bytes are cleared. */

/* func_801E5A38 */
MATCH void Battle_ClearEffectSlots(void) {
    u8 index;

    index = 0u;
    do {
        u32 n;

        n = index;
        index += 1u;
        g_BattleEffects[n].header.flags = 0u;
        g_BattleEffects[n].effect_type  = 0u;
        g_BattleEffects[n].slot_mode    = 0u;
        g_BattleEffects[n].header.mode  = 0u;
        g_BattleEffects[n].header.step  = 0u;
        g_BattleEffects[n].sub.vars     = 0u;
        g_BattleEffects[n].pick.vars    = 0u;
        g_BattleEffects[n].scale_flag   = 0u;
        g_BattleEffects[n].tint.rgb.r   = 0u;
        g_BattleEffects[n].tint.rgb.g   = 0u;
        g_BattleEffects[n].tint.rgb.b   = 0u;
    } while (index < BATTLE_EFFECT_COUNT);
}

/* func_801E5AEC */
MATCH void Battle_EffectIdle(void) {
}

/* func_801E5AF4 */
MATCH void Battle_RunBattlerEffect(void) {
    BattleBattlerEffectStepHandlers table = g_BattleBattlerEffectStepHandlers;

    table.steps[g_BattleActiveEffect->effect_type]();
}

/* func_801E5B8C */
MATCH void Battle_RunMagicEffect(void) {
    BattleMagicEffectStepHandlers table;

    table = g_BattleMagicEffectStepHandlers;
    table.steps[g_BattleActiveEffect->effect_type]();
}

/* func_801E5C1C */
MATCH void Battle_RunBossEffect(void) {
    StepHandlers8 handlers;

    handlers = g_BattleBossEffectStepHandlers;
    handlers.steps[g_BattleActiveEffect->effect_type]();
}
