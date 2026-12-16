/* magic216: one source file; the bytes show no boundary inside this image. */
#include "magic216_00.h"
#include "hooks/mods.h"

/* func_801EEC70 */
static void BMagic_StealStart(void);
static void BMagic_StealRoll(void);
static void BMagic_StealEndWhenIdle(void);

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x1B7, {{BMagic_StealStart, BMagic_StealRoll, BMagic_StealEndWhenIdle}}};

static void BMagic_SetTextItemName(s32 index, s32 category);

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH static void BMagic_StealStart(void) {
    PartyMember* work;
    PartyMember* actor;
    s32          z;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    work                      = SELF(PartyMember);
    actor                     = g_BattleEffectBattler;
    work->pos.x.fixed         = actor->pos.x.fixed;
    work->pos.y.fixed         = actor->pos.y.fixed;
    z                         = actor->pos.z.fixed;
    work->param.timer         = 0;
    work->pos.z.fixed         = z;
    SELF(PartyMember)->header.mode += 1;
}

/* Rolls the steal: the chance is the drop rate entry of the target enemy scaled by the agility lead of the acting battler. */
/* func_801EECDC */
MATCH static void BMagic_StealRoll(void) {
    s32 value;
    s32 active;
    s32 slot;
    s32 scale;
    s32 category;

    active = g_BattleActiveBattler;
    slot   = g_BattleTargetSelector;
    value  = g_Game.members[active].chr.stats.agility - g_BattleEnemyBattlers[slot - 3].stats.agility;
    scale  = 12;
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
    value = g_BattleEnemyBattlers[slot - 3].drops[0].rate;
    value = g_BMagicStealOddsScale[value] * scale;
    if (RANDOM_MASK(0xFF) < value) {
        value = g_BattleEnemyBattlers[g_BattleTargetSelector - 3].drops[0].item;
        if (value != 0) {
            category = value >> 8;
            if (Item_Add(category, value & BYTE_MASK,
                         HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_STEAL, category, value & BYTE_MASK), 0)) {
                BMagic_SetTextItemName(value & BYTE_MASK, category & BYTE_MASK);
                Battle_AddMessage(1, 0xFF, UI_MessageGetText(0x38));
                g_BattleEnemyBattlers[g_BattleTargetSelector - 3].drops[0].rate = 0;
                g_BattleEnemyBattlers[g_BattleTargetSelector - 3].drops[0].item = 0;
            } else {
                Battle_AddMessage(1, 0xFF, UI_MessageGetText(0x39));
            }
        } else {
            Battle_AddMessage(1, 0xFF, UI_MessageGetText(0x3A));
        }
    } else if (g_BattleEnemyBattlers[g_BattleTargetSelector - 3].drops[0].rate != 0) {
        Battle_AddMessage(1, 0xFF, UI_MessageGetText(0x39));
    } else {
        Battle_AddMessage(1, 0xFF, UI_MessageGetText(0x3A));
    }
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEF58 */
MATCH static void BMagic_StealEndWhenIdle(void) {
    u16* flags;

    if (D_801EC2E4 == 0) {
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
        Effect_Reset();
    }
}

/* func_801EEF98 */
MATCH static void BMagic_SetTextItemName(s32 index, s32 category) {
    switch (category & BYTE_MASK) {
        case ITEM_CATEGORY_ITEM:
        default:
            SYS_CopyString(g_TextVariables[0], g_Items[index & BYTE_MASK].name, 12);
            break;
        case ITEM_CATEGORY_WEAPON:
            SYS_CopyString(g_TextVariables[0], g_Weapons[index & BYTE_MASK].header.name, 12);
            break;
        case ITEM_CATEGORY_ARMOR:
            SYS_CopyString(g_TextVariables[0], g_Armors[index & BYTE_MASK].header.name, 12);
            break;
        case ITEM_CATEGORY_ACCESSORY:
            SYS_CopyString(g_TextVariables[0], g_Accessories[index & BYTE_MASK].header.name, 12);
            break;
    }
}
