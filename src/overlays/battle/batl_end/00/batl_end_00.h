#ifndef OVERLAY_BATTLE_BATL_END_00_H
#define OVERLAY_BATTLE_BATL_END_00_H

#include "overlays/battle/battle.h"
#include "menu/save_data.h"
#include "platform/platform.h"

#define BATTLE_REWARD_FORMAT_SIZE       8
#define BATTLE_GAIN_FORMAT_SIZE         4
#define BATTLE_DROP_FORMAT_SIZE         8
#define BATTLE_VICTORY_STEP_COUNT       3
#define BATTLE_VICTORY_EXP_MODE_COUNT   5
#define BATTLE_VICTORY_LEVELUP_MODES    2
#define BATTLE_VICTORY_REWARDS_MODES    4
#define BATTLE_ZENNY_UNIT_TEXT_SIZE     4
#define BATTLE_ITEM_ICON_TEXTURE_COUNT  12
#define BATTLE_RESULT_PANEL_MODE_COUNT  6
#define BATTLE_RESULT_SUB_HANDLER_COUNT 2

/* D_801EEC04 */
extern const char g_BattleRewardFormat[BATTLE_REWARD_FORMAT_SIZE];
/* D_801EEC40 */
extern const char g_BattleGainFormat[BATTLE_GAIN_FORMAT_SIZE];
/* D_801EEC44 */
extern const char g_BattleExpFormat[BATTLE_GAIN_FORMAT_SIZE];
/* D_801EEC48 */
extern const char g_BattleLevelFormat[BATTLE_GAIN_FORMAT_SIZE];
/* D_801EEC4C */
extern const char g_BattleZennyFormat[BATTLE_GAIN_FORMAT_SIZE];
/* D_801EEC50 */
extern const char g_BattleDropFormat[BATTLE_DROP_FORMAT_SIZE];
/* func_801EF928 */
u16               Battle_GetLevelUpGain(s32 id, s32 flag);
void              Battle_AdvanceUIModeOnPress(void);
void              Battle_NextLevelUpMember(void);
void              Battle_DrawBlendedLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
extern PORT(const) Callback g_BattleVictoryStepHandlers[BATTLE_VICTORY_STEP_COUNT];
extern PORT(const) Callback g_BattleVictoryExpModeHandlers[BATTLE_VICTORY_EXP_MODE_COUNT];
extern PORT(const) Callback g_BattleVictoryLevelUpModeHandlers[BATTLE_VICTORY_LEVELUP_MODES];
extern PORT(const) Callback g_BattleVictoryRewardsModeHandlers[BATTLE_VICTORY_REWARDS_MODES];
extern char g_BattleZennyUnitText[BATTLE_ZENNY_UNIT_TEXT_SIZE];
extern u8
    g_BattleItemIconTextures[BATTLE_ITEM_ICON_TEXTURE_COUNT]; /* item icon texture index, by Item_GetIcon result */

#endif
