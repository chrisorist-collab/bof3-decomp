/* magic065: one source file; the bytes show no boundary inside this image. */
#include "magic065_00.h"
#include "hooks/mods.h"

static void BMagic_SetTextItemName(u8 item_id, u8 category);

typedef StepHandlers4 BMagicPilferCloneStepHandlers;

static const BMagicPilferCloneStepHandlers s_BMagicPilferCloneStepHandlers;

#include "overlays/bmagic/shared/BMagic_UpdateRingSteps.inc.c"

/* Sets the steal task up from the effect battler, queues the stolen-item effect, then rolls the steal. */
/* func_801EEC90 */
MATCH void BMagic_PilferStart(void) {
    Battler* row;
    s32      value;
    s32      scale;
    u32      slot;
    s32      item;

    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x1E;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(12, 2);
    slot                                           = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x45);
    g_BattleEffects[slot & BYTE_MASK].target.party = SELF(PartyMember);
    row                                            = (Battler*)&g_Game.members[g_Battle.active_battler];
    *(Battler*)&g_BattleEffects[slot & BYTE_MASK]  = *row;
    g_BattleEffects[slot & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[slot & BYTE_MASK].header.mode  = 0;
    g_BattleEffects[slot & BYTE_MASK].header.step  = 0;
    g_BattleEffects[slot & BYTE_MASK].effect_type  = 69;
    SELF(PartyMember)->param.timer++;
    g_BattleEffectBattler->header.flags |= ACTOR_FLAG_HIDDEN;

    value = g_Game.members[g_Battle.active_battler].chr.stats.agility -
            g_BattleEnemyBattlers[g_Battle.target_selector - 3].stats.agility;
    scale = 12;
    if (value < 49) {
        scale = 11;
    }
    if (value < 29) {
        scale = 10;
    }
    if (value < 19) {
        scale = 9;
    }
    if (value < 9) {
        scale = 8;
    }
    if (value < -10) {
        scale = 7;
    }
    if (value < -20) {
        scale = 6;
    }
    if (value < -30) {
        scale = 5;
    }
    if (value < -50) {
        scale = 4;
    }
    value = g_BattleEnemyBattlers[g_Battle.target_selector - 3].drops[0].rate;
    value = g_BMagicPilferOddsScale[value] * scale;
    if (RANDOM_MASK(0xFF) < value) {
        item = g_BattleEnemyBattlers[g_Battle.target_selector - 3].drops[0].item;
        if (item != 0) {
            if (Item_Add(item >> 8, item & BYTE_MASK,
                         HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_STEAL, item >> 8, item & BYTE_MASK), 0)) {
                SELF(PartyMember)->timer                                          = 56;
                SELF(PartyMember)->script_section.value                           = item;
                g_BattleEnemyBattlers[g_Battle.target_selector - 3].drops[0].rate = 0;
                g_BattleEnemyBattlers[g_Battle.target_selector - 3].drops[0].item = 0;
            } else {
                SELF(PartyMember)->timer = 57;
            }
        } else {
            SELF(PartyMember)->timer = 58;
        }
    } else if (g_BattleEnemyBattlers[g_Battle.target_selector - 3].drops[0].rate != 0) {
        SELF(PartyMember)->timer = 57;
    } else {
        SELF(PartyMember)->timer = 58;
    }
}

/* func_801EF08C */
MATCH void BMagic_PilferWait(void) {
    u8 counter;

    if (SELF(PartyMember)->param.timer == 0) {
        if (SELF(PartyMember)->arg.count == 0x1E) {
            Battle_SelectActiveBattlerScript(4, 0);
            g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        }
        counter                      = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = counter;
        if (!(counter & BYTE_MASK)) {
            SELF(PartyMember)->header.mode += 1;
        }
    }
}

/* func_801EF134 */
MATCH void BMagic_PilferReport(void) {
    u16 item;

    if (D_801EC2E4 == 0) {
        if (SELF(PartyMember)->timer == 56) {
            item = SELF(PartyMember)->script_section.value;
            BMagic_SetTextItemName(item & BYTE_MASK, item >> 8);
        }
        Battle_AddMessage(1, 0x1E, UI_MessageGetText(SELF(PartyMember)->timer));
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF1CC */
MATCH void BMagic_PilferEndWhenIdle(void) {
    u16* battle_flags;

    if (D_801EC2E4 == 0) {
        battle_flags = &g_Battle.flags;
        *battle_flags |= 4;
        Effect_Reset();
    }
}

/* func_801EF20C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF250 */
MATCH static void BMagic_PilferCloneTask(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicPilferCloneStepHandlers, s_BMagicPilferCloneStepHandlers)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetDuration.inc.c"

/* func_801EF328 */
MATCH static void BMagic_PilferCloneRun(void) {
    u8 timer;

    Script_AnimStepOnce();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        Battle_PlayActiveBattlerSE(0, 4);
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF394 */
MATCH static void BMagic_PilferCloneMarkDamaged(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF408 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* func_801EF428 */
MATCH static void BMagic_SetTextItemName(u8 item_id, u8 category) {
    switch (category) {
        case ITEM_CATEGORY_ITEM:
        default:
            SYS_CopyString(g_TextVariables[0], g_Items[item_id].name, ITEM_NAME_LENGTH);
            break;
        case ITEM_CATEGORY_WEAPON:
            SYS_CopyString(g_TextVariables[0], g_Weapons[item_id].header.name, ITEM_NAME_LENGTH);
            break;
        case ITEM_CATEGORY_ARMOR:
            SYS_CopyString(g_TextVariables[0], g_Armors[item_id].header.name, ITEM_NAME_LENGTH);
            break;
        case ITEM_CATEGORY_ACCESSORY:
            SYS_CopyString(g_TextVariables[0], g_Accessories[item_id].header.name, ITEM_NAME_LENGTH);
            break;
    }
}

/* D_801EEC14 */
static const BMagicPilferCloneStepHandlers s_BMagicPilferCloneStepHandlers = {
    {Effect_SetDuration, BMagic_PilferCloneRun, BMagic_PilferCloneMarkDamaged, Effect_End}
};

/* D_801EF508 */
s8 g_BMagicPilferOddsScale[BMAGIC_PILFER_ODDS_SCALE_COUNT] = {0, 1, 3, 6, 12, 16, 32, 32};

/* D_801EF510 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_PilferCloneTask};
