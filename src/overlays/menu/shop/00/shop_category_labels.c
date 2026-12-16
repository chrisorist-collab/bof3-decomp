#include "shop_00.h"

static char s_InventoryTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM";
static char s_InventoryTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON";
static char s_InventoryTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR";
static char s_InventoryTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION";
static char s_InventoryTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL";

/* D_801E5B48 */
u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT] = {
    (u8*)s_InventoryTitleItem,   (u8*)s_InventoryTitleWeapon, (u8*)s_InventoryTitleArmor,
    (u8*)s_InventoryTitleOption, (u8*)s_InventoryTitleVital,
};

static u8 s_AbilityTitleHeal[MENU_MEDIUM_LABEL_SIZE]   = "HEAL";
static u8 s_AbilityTitleAssist[MENU_MEDIUM_LABEL_SIZE] = "ASSIST";
static u8 s_AbilityTitleAttack[MENU_MEDIUM_LABEL_SIZE] = "ATTACK";
static u8 s_AbilityTitleSkill[MENU_MEDIUM_LABEL_SIZE]  = "SKILL";

/* D_801E5B7C */
u8* g_MenuAbilityListNames[MENU_ABILITY_LIST_COUNT] = {
    s_AbilityTitleHeal,
    s_AbilityTitleAssist,
    s_AbilityTitleAttack,
    s_AbilityTitleSkill,
};

static char s_EquipTitleItem[MENU_MEDIUM_LABEL_SIZE]   = "ITEM";
static char s_EquipTitleWeapon[MENU_MEDIUM_LABEL_SIZE] = "WEAPON";
static char s_EquipTitleArmor[MENU_MEDIUM_LABEL_SIZE]  = "ARMOR";
static char s_EquipTitleOption[MENU_MEDIUM_LABEL_SIZE] = "OPTION";
static char s_EquipTitleVital[MENU_MEDIUM_LABEL_SIZE]  = "VITAL";

/* D_801E5BB4 */
u8* g_MenuEquipTitles[ITEM_CATEGORY_COUNT] = {
    (u8*)s_EquipTitleItem,   (u8*)s_EquipTitleWeapon, (u8*)s_EquipTitleArmor,
    (u8*)s_EquipTitleOption, (u8*)s_EquipTitleVital,
};
