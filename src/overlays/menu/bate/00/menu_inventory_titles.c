#include "bate_00.h"

static u8 s_InventoryTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM" T_END;
static u8 s_InventoryTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON" T_END;
static u8 s_InventoryTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR" T_END;
static u8 s_InventoryTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION" T_END;
static u8 s_InventoryTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL" T_END;

/* D_801D8E4C */
u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT] = {s_InventoryTitleItem, s_InventoryTitleWeapon, s_InventoryTitleArmor,
                                                  s_InventoryTitleOption, s_InventoryTitleVital};

static u8 s_AbilityTitleHeal[MENU_MEDIUM_LABEL_SIZE]   = "HEAL" T_END;
static u8 s_AbilityTitleAssist[MENU_MEDIUM_LABEL_SIZE] = "ASSIST" T_END;
static u8 s_AbilityTitleAttack[MENU_MEDIUM_LABEL_SIZE] = "ATTACK" T_END;
static u8 s_AbilityTitleSkill[MENU_MEDIUM_LABEL_SIZE]  = "SKILL" T_END;

/* D_801D8E80 */
u8* g_MenuAbilityListNames[MENU_ABILITY_LIST_COUNT] = {s_AbilityTitleHeal, s_AbilityTitleAssist, s_AbilityTitleAttack,
                                                       s_AbilityTitleSkill};

static u8 s_EquipTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM" T_END;
static u8 s_EquipTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON" T_END;
static u8 s_EquipTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR" T_END;
static u8 s_EquipTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION" T_END;
static u8 s_EquipTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL" T_END;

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
