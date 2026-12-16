#include "bate_00.h"

static u8 s_InventoryTitleItem[8]   = "ITEM" T_END;
static u8 s_InventoryTitleWeapon[8] = "WEAPON" T_END;
static u8 s_InventoryTitleArmor[8]  = "ARMOR" T_END;
static u8 s_InventoryTitleOption[8] = "OPTION" T_END;
static u8 s_InventoryTitleVital[8]  = "VITAL" T_END;

/* D_801D8E4C */
u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT] = {s_InventoryTitleItem, s_InventoryTitleWeapon, s_InventoryTitleArmor,
                                                  s_InventoryTitleOption, s_InventoryTitleVital};

static u8 s_AbilityTitleHeal[8]   = "HEAL" T_END;
static u8 s_AbilityTitleAssist[8] = "ASSIST" T_END;
static u8 s_AbilityTitleAttack[8] = "ATTACK" T_END;
static u8 s_AbilityTitleSkill[8]  = "SKILL" T_END;

/* D_801D8E80 */
u8* g_MenuAbilityListNames[4] = {s_AbilityTitleHeal, s_AbilityTitleAssist, s_AbilityTitleAttack, s_AbilityTitleSkill};

static u8 s_EquipTitleItem[8]   = "ITEM" T_END;
static u8 s_EquipTitleWeapon[8] = "WEAPON" T_END;
static u8 s_EquipTitleArmor[8]  = "ARMOR" T_END;
static u8 s_EquipTitleOption[8] = "OPTION" T_END;
static u8 s_EquipTitleVital[8]  = "VITAL" T_END;

/* D_801D8EB8 */
u8* g_MenuEquipTitles[ITEM_CATEGORY_COUNT] = {s_EquipTitleItem, s_EquipTitleWeapon, s_EquipTitleArmor,
                                              s_EquipTitleOption, s_EquipTitleVital};

/* D_801D8ECC */
u16       g_BateEquipPreviewStats[EQUIP_PREVIEW_STAT_COUNT] = {0};
/* D_801D8ED4 */
BateState g_BateEquipState                                  = {0};
/* D_801D8EE8 */
s32       g_BateTrainingGains[BATE_TRAINING_STAT_COUNT]     = {0};
/* D_801D8F00 */
s32       g_BateTrainingShown[BATE_TRAINING_STAT_COUNT]     = {0};
