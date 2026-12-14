#ifndef OVERLAY_BATTLE_BATL_END_00_H
#define OVERLAY_BATTLE_BATL_END_00_H

#include "overlays/battle/battle.h"
#include "menu/save_data.h"
#include "platform/platform.h"

/* D_801EEC04 */
extern const char g_BattleRewardFormat[8];
/* D_801EEC40 */
extern const char g_BattleGainFormat[4];
/* D_801EEC44 */
extern const char g_BattleExpFormat[4];
/* D_801EEC48 */
extern const char g_BattleLevelFormat[4];
/* D_801EEC4C */
extern const char g_BattleZennyFormat[4];
/* D_801EEC50 */
extern const char g_BattleDropFormat[8];
/* func_801EF928 */
u16               Battle_GetLevelUpGain(s32 id, s32 flag);
void              Battle_AdvanceUIModeOnPress(void);
void              Battle_NextLevelUpMember(void);
void              Battle_DrawBlendedLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
extern Callback   g_BattleVictoryStepHandlers[];
extern Callback   g_BattleVictoryExpModeHandlers[];
extern Callback   g_BattleVictoryLevelUpModeHandlers[];
extern Callback   g_BattleVictoryRewardsModeHandlers[];
extern char       g_BattleZennyUnitText[];
extern u8         g_BattleItemIconTextures[]; /* item icon texture index, by Item_GetIcon result */

#endif
