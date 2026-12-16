#include "battle_15.h"

/* D_800B6F50 */
u8                               s_BattleEquipment[EQUIP_SLOT_COUNT]                                      = {0x00};
/* D_800B6F58 */
u8 g_BattleDragonId              ALIGNED(4)                                                               = 0x00;
/* D_800B6F5C */
u8 g_BattleSelectedDragonPalette ALIGNED(4)                                                               = 0x00;
/* D_800B6F60 */
s8                               g_BattleGeneAffinity[GENE_AFFINITY_COUNT] ALIGNED(4)                     = {0x00};
/* D_800B6F70 */
u8                               g_MenuEquipChoiceIds[INV_SLOTS_PER_CATEGORY] ALIGNED(4)                  = {0x00};
/* D_800B6FF0 */
u8                               g_MenuEquipChoiceCounts[INV_SLOTS_PER_CATEGORY]                          = {0x00};
/* D_800B7070 */
u8                               g_BattleGeneGrid[BATTLE_GENE_GRID_ROW_COUNT][BATTLE_GENE_GRID_COL_COUNT] = {{0x00}};
/* D_800B7088 */
BattleGeneSlotState              g_BattleGeneSlotStates[GENE_ID_COUNT]                                    = {{0x00}};
/* D_800B70AC */
u8                               g_BattleGeneListScrollItems[BATTLE_GENE_LIST_SCROLL_COUNT]               = {0x00};
/* D_800B70B8 */
u8                               g_BattleCommandGridScrollItems[BATTLE_COMMAND_GRID_SCROLL_COUNT]         = {0x00};
