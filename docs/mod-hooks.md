# Mod hooks

`include/hooks/mods.h` declares two default-off hooks a host such as a PC port can define:

- `HOOK_VALUE(id, value, context...)` filters a value where the game computes it and returns the
  value, possibly changed, in the value's own type. The default is `value`.
- `HOOK_EVENT(id, context...)` notifies a lifecycle point. A nonzero result cancels where the site
  allows it; the default is `0`. Statement sites cast it to `void`.

`id` is one `enum HookId`. The context values identify the site (a reward source, a battler slot,
an item's category and id) and must not be written; two events pass a record the host may edit.
Without a host the build is the retail game and every image still matches; defining either hook in
a matching build is an `#error`. The host dispatches by the value's type (C11 `_Generic` or C++
overloads), so there is no per-type macro.

`HOOK_UPDATE(id, lvalue, context...)` is derived from `HOOK_VALUE` and needs no host definition. It
filters a stored value where the game has no expression to wrap. A self-assignment of a global
still emits a load and a store under GCC 2.7.2, which broke the `batl_end` image, so a matching
build drops `HOOK_UPDATE` entirely.

This page lists every site. `tools/checks/mod_hooks.py` (gate check `mod-hooks`) fails when an
`Item_Add`, `Party_AddZenny` or `Game_RewardZenny` call or a `g_SaveData.zenny` write is missing
from the inventory below, or when a row classified as a reward loses its hook.
`tools/harness/mod_hooks_prelude.h` defines both hooks as identity stubs for a native compile check.

## Ids

| Id                                                                    | Kind                  | Value                                     | Context                                                       |
| --------------------------------------------------------------------- | --------------------- | ----------------------------------------- | ------------------------------------------------------------- |
| `HOOK_REWARD_EXP`                                                     | value                 | EXP                                       | `enum HookSource`                                             |
| `HOOK_REWARD_ZENNY`                                                   | value                 | zenny                                     | `enum HookSource`                                             |
| `HOOK_REWARD_ITEM_COUNT`                                              | value                 | item count                                | source, category, id                                          |
| `HOOK_LIMIT_DAMAGE`, `_HP`, `_AP`, `_STAT`, `_ZENNY`, `_EXP`, `_ITEM` | value                 | a clamp's ceiling                         | —                                                             |
| `HOOK_DAMAGE`                                                         | value                 | computed damage, before the clamp         | attacker, target, element                                     |
| `HOOK_HIT_HP`, `HOOK_HIT_AP`                                          | value (`HOOK_UPDATE`) | the queued hit's change, before the clamp | target                                                        |
| `HOOK_STATUS`                                                         | value                 | status bits about to be inflicted         | target                                                        |
| `HOOK_DROP_CHANCE`                                                    | value                 | drop chance, 0–255 against a byte roll    | enemy type, drop slot                                         |
| `HOOK_AP_COST`                                                        | value                 | an ability's AP cost                      | character, ability                                            |
| `HOOK_ENCOUNTER`                                                      | value                 | steps a random battle needs               | steps walked                                                  |
| `HOOK_PRICE_BUY`, `HOOK_PRICE_SELL`                                   | value                 | price                                     | category, id                                                  |
| `HOOK_LEVEL_UP`                                                       | value                 | one stat's gain                           | character, level, `enum HookStat`                             |
| `HOOK_STATS`                                                          | event                 | —                                         | the `Character*` after its stats are rebuilt; may be edited   |
| `HOOK_BATTLE_BEFORE`                                                  | event                 | —                                         | encounter index                                               |
| `HOOK_BATTLE_START`, `HOOK_ROUND_START`, `HOOK_ROUND_END`             | event                 | —                                         | —                                                             |
| `HOOK_TURN_START`, `HOOK_TURN_END`                                    | event                 | —                                         | acting battler                                                |
| `HOOK_ENEMY_SPAWN`                                                    | event                 | —                                         | enemy slot; `g_BattleEnemyBattlers[slot]` may be edited       |
| `HOOK_ENEMY_DEFEATED`                                                 | event                 | —                                         | battler slot                                                  |
| `HOOK_BATTLE_END`                                                     | event                 | —                                         | 1 victory, 2 defeat, 3 escape or scripted exit                |
| `HOOK_FIELD_STEP`                                                     | event                 | —                                         | the step counter                                              |
| `HOOK_ITEM_USE`                                                       | event                 | —                                         | user (`HOOK_USER_FIELD` outside battle), target, category, id |

Sources (`enum HookSource`): `SOURCE_BATTLE`, `SOURCE_CHEST`, `SOURCE_PICKUP`, `SOURCE_SEARCH`,
`SOURCE_EVENT`, `SOURCE_CASINO`, `SOURCE_MINIGAME`, `SOURCE_FISHING`, `SOURCE_FAIRY`,
`SOURCE_MASTER`, `SOURCE_FORAGE`, `SOURCE_STEAL`. Stats (`enum HookStat`): `STAT_HP`, `STAT_AP`,
`STAT_POWER`, `STAT_DEFENSE`, `STAT_AGILITY`, `STAT_INTELLIGENCE`.

A host blocks random battles with
`HOOK_ENCOUNTER` (a threshold of `0xFFFFFFFF`).

## Text

| Id                  | Kind  | Default  | Context in call order                      |
| ------------------- | ----- | -------- | ------------------------------------------ |
| `HOOK_TEXT_GET`     | event | ignored  | source, family, group, slot, area          |
| `HOOK_TEXT_ADVANCE` | value | 8 pixels | glyph, style, source                       |
| `HOOK_TEXT_WRAP`    | value | 0        | x, y, left, style, source                  |
| `HOOK_TEXT_DRAW`    | event | 0        | x, y, glyph, style, palette, source, layer |

Each source is a borrowed `const u8*` valid during the call. Other arguments are promoted
to `int`. The host supplies archive and entry provenance from the loader and derives the clip
from the current draw state. Keep the original slot even when several offsets coincide.

- `HOOK_TEXT_DIALOGUE` observes area and request starts in group zero.
- `HOOK_TEXT_SHARED` observes the two group bits and 14-bit slot in `UI_MessageGetText`.
- `HOOK_TEXT_LINK` observes group zero at the first displayed byte of a linked string.
- `HOOK_TEXT_FIXED` identifies item rows by category and item id, party names by party slot,
  the live leader by slot zero and text variables by row. Raw strings have no implicit table id.

Wrap and advance are pure measurements. A nonzero wrap starts a line before this token.
Advances affect only this draw, including nested inserts and fallback sprites. Spaces also reach draw so the host can place a glyph there. A space emits no
fallback primitive. The three calls use the same token address, including the prefix of a two-byte
number or alternate glyph. The glyph argument carries its payload. The style selects the
sheet or animated path. A nonzero draw result replaces just the glyph primitive on the UI
layer. Script consumption, explicit breaks, cue updates and the stored cursor stay unchanged.

## Value and event placements

Reward call sites are in the inventory. Line numbers are a guide.

| Site                                                                                        | Id                                           | Effect                                                                                                                                                |
| ------------------------------------------------------------------------------------------- | -------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------- |
| `src/overlays/battle/batl_end/00/battle_victory.c:Battle_VictoryExpSplit:24`                | `HOOK_REWARD_EXP`                            | the per-member share; the results text and `Battle_GivePartyExp` use it. Bosses that set `reward_exp` directly (`boss013_16.c`) pass through here too |
| `src/overlays/battle/batl_end/00/battle_victory.c:Battle_EndVictoryScreen:212`              | `HOOK_REWARD_ZENNY` (`HOOK_UPDATE`)          | the total after the Midas Stone bonus and before the results text and `Battle_PayRewardZenny`                                                         |
| `src/overlays/battle/battle/03/battle_damage.c:Battle_CalcDamage:201`                       | `HOOK_DAMAGE`                                | before the ±9999 clamp                                                                                                                                |
| `src/overlays/battle/battle/15/battle_item_effects.c:Battle_ApplyQueuedHit:58,106`          | `HOOK_HIT_HP`, `HOOK_HIT_AP` (`HOOK_UPDATE`) | after the immunity check, before each clamp                                                                                                           |
| `src/overlays/battle/battle/15/battle_item_effects.c:Battle_ApplyQueuedHit:44`              | `HOOK_ITEM_USE`                              | item actions (not abilities), before the effect handler                                                                                               |
| `src/overlays/menu/start/08/menu_item_use.c:Menu_Item_Use:336`                              | `HOOK_ITEM_USE`                              | field use, before the effect handler                                                                                                                  |
| `src/overlays/battle/battle/15/battle_damage_rules.c:Battle_AddStatus:248`                  | `HOOK_STATUS`                                | the one status-infliction function (11 callers)                                                                                                       |
| `src/overlays/battle/battle/03/battle_enemy_events.c:Battle_RollEnemyDrops:25`              | `HOOK_DROP_CHANCE`                           | per drop slot; replaces per-frame writes to `g_BattleDropChances`                                                                                     |
| `src/engine/party/character/char_ability_get_cost.c:Char_AbilityGetCost:17,38`              | `HOOK_AP_COST`                               | every AP check, display and spend reads this function                                                                                                 |
| `src/engine/area/encounter/area_encounter_check.c:Area_EncounterCanStart:145`               | `HOOK_ENCOUNTER`                             | the step gate                                                                                                                                         |
| `src/engine/actor/motion/actor_cell_staging.c:Actor_EndFieldStep:143`                       | `HOOK_FIELD_STEP`                            | after `g_EncounterSteps` advances                                                                                                                     |
| `src/overlays/menu/shop/00/shop.c:Shop_BuyChooseItem:285`                                   | `HOOK_PRICE_BUY`                             | the price paid and the max count                                                                                                                      |
| `src/overlays/menu/shop/00/shop_panels.c:Shop_DrawItems:220`                                | `HOOK_PRICE_BUY`                             | the price list                                                                                                                                        |
| `src/overlays/menu/shop/00/shop_panels.c:Shop_DrawBuyCountWindow:316`                       | `HOOK_PRICE_BUY`                             | the buy-count total                                                                                                                                   |
| `src/overlays/menu/shop/00/shop.c:Shop_GetSellPrice:1046,1048`                              | `HOOK_PRICE_SELL`                            | both returns; the sell list, the payout (`Shop_SellConfirm`) and the antique shop follow                                                              |
| `src/overlays/area/area021/13/area021_13.c:Area_AnswerSellHerb:40`                          | `HOOK_PRICE_SELL`                            | the NPC herb sale: its text and payout                                                                                                                |
| `src/engine/party/character/char_apply_level_ups.c:Char_ApplyLevelUps:32–82`                | `HOOK_LEVEL_UP`                              | the six stat gains of each level                                                                                                                      |
| `src/engine/party/character/char_apply_master.c:Char_RebuildStats:147`                      | `HOOK_STATS`                                 | the end of the rebuild; equip previews (`Char_PreviewEquip`) see it too                                                                               |
| `src/engine/state/battle/game_battle_start.c:Game_BattleStartEncounter:503`                 | `HOOK_BATTLE_BEFORE`                         | encounter setup                                                                                                                                       |
| `src/engine/state/battle/game_battle_start_scripted.c:Game_BattleStartScripted:8`           | `HOOK_BATTLE_BEFORE`                         | scripted battle request                                                                                                                               |
| `src/overlays/battle/battle/03/battle_flow.c:Battle_EnterIntro:295`                         | `HOOK_BATTLE_START`                          | once, when the intro ends                                                                                                                             |
| `src/overlays/battle/battle/15/battle_enemy_roster.c:Battle_LoadEnemyBattler:128`           | `HOOK_ENEMY_SPAWN`                           | after the record is filled                                                                                                                            |
| `src/overlays/battle/battle/03/battle_round_end.c:Battle_RoundEndStartRound:272`            | `HOOK_ROUND_START`                           |                                                                                                                                                       |
| `src/overlays/battle/battle/03/battle_round_end.c:Battle_EndRound:538`                      | `HOOK_ROUND_END`                             |                                                                                                                                                       |
| `src/overlays/battle/battle/03/battle_turns.c:Battle_TurnNextStart:202`                     | `HOOK_TURN_START`                            |                                                                                                                                                       |
| `src/overlays/battle/battle/03/battle_round_end.c:Battle_TurnEnd:141`                       | `HOOK_TURN_END`                              |                                                                                                                                                       |
| `src/overlays/battle/battle/03/battle_enemy_events.c:Battle_DefeatEnemy:50`                 | `HOOK_ENEMY_DEFEATED`                        | before its EXP and zenny join the totals                                                                                                              |
| `src/overlays/battle/battle/03/battle_end.c:Battle_EndVictory/EndDefeat/EndToArea:34,40,46` | `HOOK_BATTLE_END`                            |                                                                                                                                                       |

## Limits

`%Nd` is a minimum width: a longer value still prints all its digits but runs into the next field.

| Limit                                | Clamp sites                                                                                                                                                                                                                                  | Drawn with                                                                                                                                                                                                    |
| ------------------------------------ | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| damage ±9999 (`HOOK_LIMIT_DAMAGE`)   | `battle_damage.c:Battle_CalcDamage:202–205`, `battle_item_effects.c:Battle_ApplyQueuedHit:59–62` (HP) and `:107–110` (AP), `battle_ability_effects.c:func_800A0C68:366–370` (super combo), `battle_slot_state.c:Battle_ScaleByPercent:58–59` | `Battle_DrawNumber` with `"%3d"` (`D_801D0C78`); `Battle_StartDamageNumber` rolls at most 3 digits before the final value is drawn                                                                            |
| max HP 999 (`HOOK_LIMIT_HP`)         | `char_apply_level_ups.c:Char_ApplyLevelUps:38–39`                                                                                                                                                                                            | battle panel `Battle_DrawSmallNumber` `"%4d"` (`D_801D0C74`); menus `"%3d/   "` and `"   /%3d"` (`g_MenuCurrentValueFormat`, `g_MenuMaxValueFormat`)                                                          |
| max AP 999 (`HOOK_LIMIT_AP`)         | `char_apply_level_ups.c:Char_ApplyLevelUps:48–49`                                                                                                                                                                                            | as max HP                                                                                                                                                                                                     |
| stats 999 (`HOOK_LIMIT_STAT`)        | `char_apply_level_ups.c:Char_ApplyLevelUps:58–88`, `char_stats_add.c:Char_AddCappedStat:12–18` and `Char_AddStat:50–55` (equipment and items; also max HP/AP raises), `battle_slot_state.c:Battle_ScaleStat:46–47`                           | `"%3d"` (`g_MenuStatFormat`)                                                                                                                                                                                  |
| zenny 9,999,999 (`HOOK_LIMIT_ZENNY`) | `party_zenny.c:Party_AddZenny:36–37`, `shop.c:Shop_SellConfirm:869–870`                                                                                                                                                                      | `"%7d"` (`g_MenuZennyFormat`, results `g_BattleZennyFormat`); shop prices `"%6dZ"` (`D_801D0E88`), buy total `"%7dZ"` (`D_801D0E90`); reward texts `"%d"` (`g_GameRewardZennyFormat`, `g_BattleRewardFormat`) |
| EXP 9,999,999 (`HOOK_LIMIT_EXP`)     | `battle_party_stats.c:Battle_GivePartyExp:18,23`                                                                                                                                                                                             | `"%8d"` (`g_MenuExperienceFormat`), level-up screen `"%6d"` (`g_BattleExpFormat`)                                                                                                                             |
| item stack 99 (`HOOK_LIMIT_ITEM`)    | `item_add.c:Item_Add:22` (a `u8`, so at most 255)                                                                                                                                                                                            | `"*%2d"` (`g_UIListCountFormat`, `D_801D0E98`, `g_BattleDropFormat`); shop `"%3d/%3d"`                                                                                                                        |
| level 99                             | not hooked: `Char_ApplyLevelUps` stops at `LEVEL_GROWTH_LEVEL_COUNT`, the size of `g_LevelGrowth`                                                                                                                                            | `"%2d"` (`g_BattleLevelFormat`, `g_SaveSlotLevelFormat`)                                                                                                                                                      |

The shop buy screen still caps the count at `99 - held` (`Shop_BuyChooseItem`). Willpower (99,
`Char_AddWillpower`) and the percentage stats (100, `Battle_ScaleRate`) are not hooked.
`Char_AbilityGetCost` returns a `u8`, so a filtered AP cost above 255 wraps.

## Pinned functions

| Question       | Function                                                                                                                                                                                                                                                                           |
| -------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| status apply   | `battle/15/battle_damage_rules.c:Battle_AddStatus` (callers `Battle_InflictStatus`, `Battle_TryAddStatus` and 9 more). `Battle_RoundEndStatuses` ticks statuses each round and inflicts none                                                                                       |
| fishing catch  | `area/area030/04/area030_04.c:Fishing_CatchPage` (the fish item); trades in `area030_05.c:Fishing_ShopConfirm`                                                                                                                                                                     |
| steal          | `bmagic/magic216/00/steal.c:BMagic_StealRoll` (Steal), `bmagic/magic065/00/pilfer.c:BMagic_PilferStart` (Pilfer)                                                                                                                                                                   |
| shop buy price | `shop.c:Shop_BuyChooseItem` (`Shop_ApplyPercent(Item_GetPrice(...))`), drawn again by `shop_panels.c:Shop_DrawItems` and `Shop_DrawBuyCountWindow`                                                                                                                                 |
| AP spend       | cost from `Char_AbilityGetCost`; spent in `battle/03/battle_party.c:Battle_PartyPayCommandAP`, `battle/03/battle_enemy_ai.c:Battle_EnemyPayCommandAP` and `menu/start/08/menu_ability_use.c:Menu_Ability_Use`; checked in `battle/03/battle_ability_select.c:Battle_SelectAbility` |

## Inventory

Every `Item_Add`, `Party_AddZenny` and `Game_RewardZenny` call and every `g_SaveData.zenny` write:
54 rewards and 31 other sites. The first column is `file:function:line`; a macro body names the
macro.

| Site                                                                                            | Call               | Classification                                                        | Hook                                                                  |
| ----------------------------------------------------------------------------------------------- | ------------------ | --------------------------------------------------------------------- | --------------------------------------------------------------------- |
| `include/hooks/gameplay.h:DECOMP_RESTORE_DISPLACED_ITEM:19`                                     | `Item_Add`         | not a reward: battle item rollback                                    | —                                                                     |
| `src/engine/actor/task/actor_facing_probe.c:Actor_FacingCheckHit:153`                           | `Game_RewardZenny` | reward (pickup): coin under a map cell                                | `HOOK_REWARD_ZENNY`, `SOURCE_PICKUP`                                  |
| `src/engine/actor/task/actor_facing_probe.c:Actor_FacingCheckHit:155`                           | `Game_RewardZenny` | reward (pickup): coin under a map cell                                | `HOOK_REWARD_ZENNY`, `SOURCE_PICKUP`                                  |
| `src/engine/actor/task/actor_turn_step.c:Actor_LeaderExamineChest:129`                          | `Game_RewardZenny` | reward (chest): zenny chest                                           | `HOOK_REWARD_ZENNY`, `SOURCE_CHEST`                                   |
| `src/engine/actor/task/actor_turn_step.c:Actor_LeaderExamineChest:137`                          | `Item_Add`         | reward (chest): item chest                                            | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_CHEST`                              |
| `src/engine/area/action/AreaAction_Roll.inc.c:AreaAction_Roll:26`                               | `Party_AddZenny`   | reward (pickup): coin tossed by a field action                        | `HOOK_REWARD_ZENNY`, `SOURCE_PICKUP`                                  |
| `src/engine/area/action/AreaAction_Roll.inc.c:AreaAction_Roll:32`                               | `Party_AddZenny`   | reward (pickup): coin tossed by a field action                        | `HOOK_REWARD_ZENNY`, `SOURCE_PICKUP`                                  |
| `src/engine/area/action/area_action_roll_fade.c:AreaAction_RollFade:29`                         | `Party_AddZenny`   | reward (pickup): coin tossed by a field action                        | `HOOK_REWARD_ZENNY`, `SOURCE_PICKUP`                                  |
| `src/engine/area/action/area_action_roll_fade.c:AreaAction_RollFade:35`                         | `Party_AddZenny`   | reward (pickup): coin tossed by a field action                        | `HOOK_REWARD_ZENNY`, `SOURCE_PICKUP`                                  |
| `src/engine/area/collision/area_climb_ladder.c:Area_SearchGive:163`                             | `Game_RewardZenny` | reward (search): zenny search spot                                    | `HOOK_REWARD_ZENNY`, `SOURCE_SEARCH`                                  |
| `src/engine/area/collision/area_climb_ladder.c:Area_SearchGive:178`                             | `Item_Add`         | reward (search): item search spot                                     | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_SEARCH`                             |
| `src/engine/party/party/party_zenny.c:Party_SpendZenny:12`                                      | `g_SaveData.zenny` | not a reward: Party_SpendZenny itself                                 | —                                                                     |
| `src/engine/party/party/party_zenny.c:Party_AddZenny:29`                                        | `g_SaveData.zenny` | not a reward: Party_AddZenny itself                                   | `HOOK_LIMIT_ZENNY` on its clamp                                       |
| `src/engine/state/mode/game_action_requests.c:Game_RewardZenny:10`                              | `Party_AddZenny`   | not a reward: Game_RewardZenny pays an amount its callers tagged      | —                                                                     |
| `src/overlays/area/area021/13/area021_13.c:Area_AnswerSellHerb:44`                              | `Party_AddZenny`   | not a reward: sale of a Healing Herb to an NPC                        | `HOOK_PRICE_SELL` on `amount`, before the price text                  |
| `src/overlays/area/area026/13/area026_13.c:Area_GiveEgg:166`                                    | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area030/04/area030_04.c:Fishing_CatchPage:4755`                              | `Item_Add`         | reward (fishing): the caught fish                                     | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_FISHING`                            |
| `src/overlays/area/area030/04/area030_04.c:Fishing_MenuEquipConfirm:5320`                       | `Item_Add`         | not a reward: rod or lure swapped back into the inventory             | —                                                                     |
| `src/overlays/area/area030/04/area030_04.c:Fishing_MenuEquipConfirm:5359`                       | `Item_Add`         | not a reward: rod or lure swapped back into the inventory             | —                                                                     |
| `src/overlays/area/area030/05/area030_05.c:Fishing_ShopConfirm:268`                             | `Item_Add`         | reward (fishing): fish-point trade prize                              | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_FISHING`                            |
| `src/overlays/area/area041/13/area041_13.c:Area_AnswerGiveCheese:380`                           | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area061/13/area061_13.c:Area_AnswerMasterApprenticeOffer:10`                 | `g_SaveData.zenny` | not a reward: a master takes all zenny                                | —                                                                     |
| `src/overlays/area/area062/13/area062_13.c:func_801F2C7C:40`                                    | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area114/13/area114_13.c:Area_GrantFishermanRankReward:94`                    | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area114/13/area114_13.c:Area_GrantFishermanRankReward:110`                   | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area114/13/area114_13.c:Area_GrantFishermanRankReward:117`                   | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area114/13/area114_13.c:Area_GrantFishermanRankReward:138`                   | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area114/13/area114_13.c:Area_GrantFishermanRankReward:145`                   | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area116/13/area116_13.c:func_801F2C04:13`                                    | `g_SaveData.zenny` | not a reward: master's 10000 fee                                      | —                                                                     |
| `src/overlays/area/area130/13/area_parch.c:Area_ParchGiveItemEvent:225`                         | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area130/13/area_parch.c:Area_ParchGiveItemEvent:231`                         | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area130/13/area_parch.c:Area_ParchGiveItemEvent:238`                         | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area130/13/area_parch.c:Area_ParchGiveItemEvent:245`                         | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area130/13/area_parch.c:Area_ParchGiveItemEvent:253`                         | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area130/13/area_parch.c:Area_ParchGiveItemEvent:261`                         | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area150/13/area150_13.c:Area_RefillWaterJugs:8`                              | `Item_Add`         | not a reward: water jugs refilled to capacity                         | —                                                                     |
| `src/overlays/area/area155/13/area155_13.c:func_801F2C04:17`                                    | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area170/13/area_he_shells.c:Area_HeShellsOpenChest:434`                      | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/area/area193/13/area193_13.c:Area_RefillWaterJugs:21`                             | `Item_Add`         | not a reward: water jugs refilled to capacity                         | —                                                                     |
| `src/overlays/battle/batl_end/00/battle_victory.c:Battle_PayRewardZenny:284`                    | `Party_AddZenny`   | not a reward site: pays the total filtered in Battle_EndVictoryScreen | —                                                                     |
| `src/overlays/battle/batl_end/00/battle_victory.c:Battle_PayRewardZenny:288`                    | `Party_AddZenny`   | not a reward site: pays the total filtered in Battle_EndVictoryScreen | —                                                                     |
| `src/overlays/battle/batl_end/00/battle_victory.c:Battle_PayRewardZenny:291`                    | `Party_AddZenny`   | not a reward site: pays the total filtered in Battle_EndVictoryScreen | —                                                                     |
| `src/overlays/battle/batl_end/00/battle_victory.c:Battle_GrantQueuedItems:305`                  | `Item_Add`         | reward (battle): queued enemy drops                                   | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_BATTLE`                             |
| `src/overlays/battle/battle/15/battle_equip_command.c:Battle_ApplyEquipment:555`                | `Item_Add`         | not a reward: battle equip swap                                       | —                                                                     |
| `src/overlays/battle/battle/15/battle_equip_command.c:Battle_Unequip:664`                       | `Item_Add`         | not a reward: battle unequip                                          | —                                                                     |
| `src/overlays/bmagic/magic065/00/pilfer.c:BMagic_PilferStart:75`                                | `Item_Add`         | reward (steal): Pilfer                                                | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_STEAL`                              |
| `src/overlays/bmagic/magic216/00/steal.c:BMagic_StealRoll:77`                                   | `Item_Add`         | reward (steal): Steal                                                 | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_STEAL`                              |
| `src/overlays/commu/commu00/00/fairy_events.c:Fairy_GrantGift:380`                              | `Item_Add`         | reward (fairy): gift                                                  | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_FAIRY`                              |
| `src/overlays/commu/commu00/00/fairy_events.c:Fairy_RollExploreReward:468`                      | `Item_Add`         | reward (fairy): exploration find                                      | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_FAIRY`                              |
| `src/overlays/commu/commu00/00/fairy_events.c:Fairy_GrantCopyResult:572`                        | `Item_Add`         | reward (fairy): copied item                                           | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_FAIRY`                              |
| `src/overlays/commu/commu02/08/bet_row.c:FairyCasino_HighLowEditBet:60`                         | `g_SaveData.zenny` | not a reward: casino stake                                            | —                                                                     |
| `src/overlays/commu/commu02/08/fairy_casino.c:FairyCasino_HighLowPay:402`                       | `Party_AddZenny`   | reward (casino): High-Low winnings                                    | `HOOK_REWARD_ZENNY`, `SOURCE_CASINO`                                  |
| `src/overlays/commu/commu02/08/fairy_casino.c:FairyCasino_NumbersPickAnswer:842`                | `g_SaveData.zenny` | not a reward: casino stake (500)                                      | —                                                                     |
| `src/overlays/commu/commu02/08/fairy_casino.c:FairyCasino_NumbersGivePrize:1092`                | `Item_Add`         | reward (casino): Numbers prize                                        | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_CASINO`                             |
| `src/overlays/menu/bate/00/equip_windows.c:Menu_ApplyEquipment:330`                             | `Item_Add`         | not a reward: menu equip swap                                         | —                                                                     |
| `src/overlays/menu/shop/00/menu_inn_save.c:Menu_InnMenuChooseStay:140`                          | `g_SaveData.zenny` | not a reward: inn fee                                                 | —                                                                     |
| `src/overlays/menu/shop/00/menu_inoculation.c:Menu_InoculationConfirm:153`                      | `g_SaveData.zenny` | not a reward: inoculation fee                                         | —                                                                     |
| `src/overlays/menu/shop/00/shop.c:Shop_BuyConfirm:415`                                          | `g_SaveData.zenny` | not a reward: shop buy payment                                        | price from `HOOK_PRICE_BUY` in Shop_BuyChooseItem                     |
| `src/overlays/menu/shop/00/shop.c:Shop_BuyConfirm:417`                                          | `Item_Add`         | not a reward: shop buy                                                | —                                                                     |
| `src/overlays/menu/shop/00/shop.c:Shop_SellConfirm:866`                                         | `g_SaveData.zenny` | not a reward: shop sell payout                                        | price from `HOOK_PRICE_SELL` in Shop_GetSellPrice; `HOOK_LIMIT_ZENNY` |
| `src/overlays/menu/shop/00/shop.c:SHOP_SWAP_EQUIPMENT:1097`                                     | `Item_Add`         | not a reward: worn item returned when equipping a bought one          | —                                                                     |
| `src/overlays/menu/sisyou/00/master.c:Master_LessonGrant:437`                                   | `Item_Add`         | reward (master): Cupid's Lyre lesson                                  | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_MASTER`                             |
| `src/overlays/menu/start/08/menu_item_use.c:Menu_Item_UseFaerieTiara:299`                       | `Item_Add`         | not a reward: Faerie Tiara given back by its own use effect           | —                                                                     |
| `src/overlays/menu/start/08/menu_start.c:Menu_StartSeedNewGame:76`                              | `g_SaveData.zenny` | not a reward: start-of-game loadout                                   | —                                                                     |
| `src/overlays/menu/start/08/menu_start.c:Menu_StartSeedNewGame:82`                              | `Item_Add`         | not a reward: start-of-game loadout                                   | —                                                                     |
| `src/overlays/menu/start/08/menu_start_items.c:Menu_EquipChooseSlot:1311`                       | `Item_Add`         | not a reward: menu unequip                                            | —                                                                     |
| `src/overlays/menu/start/08/menu_start_items.c:Menu_EquipCycleSlot:1537`                        | `Item_Add`         | not a reward: menu unequip                                            | —                                                                     |
| `src/overlays/menu/start/08/menu_start_items.c:Menu_EquipApplyPreview:1745`                     | `Item_Add`         | not a reward: menu equip swap                                         | —                                                                     |
| `src/overlays/plchar/plchar.h:CHAR_PROBE_CELL_CODE:145`                                         | `Item_Add`         | reward (forage): Berries from a field cell                            | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_FORAGE`                             |
| `src/overlays/plchar/shared/PlChar_PickUpCell.inc.c:PlChar_PickUpCell:25`                       | `Game_RewardZenny` | reward (pickup): coin under a map cell                                | `HOOK_REWARD_ZENNY`, `SOURCE_PICKUP`                                  |
| `src/overlays/plchar/shared/PlChar_PickUpCell.inc.c:PlChar_PickUpCell:40`                       | `Item_Add`         | reward (forage): Horseradish from a field cell                        | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_FORAGE`                             |
| `src/overlays/scenario/scena01/00/bunyan_plate.c:Scene_BunyanPlateRun:55`                       | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/scenario/scena02/00/cedar_woods_bunyan.c:Scene_GrantManorZenny:70`                | `Party_AddZenny`   | reward (event): scripted zenny                                        | `HOOK_REWARD_ZENNY`, `SOURCE_EVENT`                                   |
| `src/overlays/scenario/scena02/00/scenario_triggers.c:Scene_RunWalletEvent:28`                  | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/scenario/scena06/00/battle_28.c:Scene_RunBeaconLight:376`                         | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/scenario/scena06/00/beyd_training.c:Scene_BeydTrainingRun:82`                     | `Party_AddZenny`   | reward (event): scripted zenny                                        | `HOOK_REWARD_ZENNY`, `SOURCE_EVENT`                                   |
| `src/overlays/scenario/scena06/00/rhapala_dock.c:Scene_RunShisuDock:566`                        | `Party_AddZenny`   | reward (event): scripted zenny                                        | `HOOK_REWARD_ZENNY`, `SOURCE_EVENT`                                   |
| `src/overlays/scenario/scena08/00/dauna_mine_worker.c:Scene_RunMineWages:42`                    | `Party_AddZenny`   | reward (minigame): Dauna mine wages                                   | `HOOK_REWARD_ZENNY`, `SOURCE_MINIGAME`                                |
| `src/overlays/scenario/scena10/00/scena10_00.c:Scene_PickUpItem:2383`                           | `Item_Add`         | reward (pickup): a part picked up in the scene                        | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_PICKUP`                             |
| `src/overlays/scenario/scena11/00/cafe.c:Scene_CafeRun:164`                                     | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/scenario/scena11/00/ingredient_hunt.c:Scene_IngredientHuntRun:64`                 | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/scenario/scena11/00/ingredient_hunt.c:Scene_IngredientHuntRun:100`                | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/scenario/scena14/00/scene_frame.c:Scene_RunManmoFight:522`                        | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/scenario/shared/Scene_RunBeydGearLootBody.inc.c:SCENE_RUN_BEYD_GEAR_LOOT_BODY:18` | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
| `src/overlays/scenario/shared/Scene_RunBeydGearLootBody.inc.c:SCENE_RUN_BEYD_GEAR_LOOT_BODY:50` | `Item_Add`         | reward (event): scripted gift                                         | `HOOK_REWARD_ITEM_COUNT`, `SOURCE_EVENT`                              |
