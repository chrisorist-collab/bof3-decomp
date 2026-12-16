#include "shop_00.h"

static char s_InventoryTitleItem[8]   = "ITEM";
static char s_InventoryTitleWeapon[8] = "WEAPON";
static char s_InventoryTitleArmor[8]  = "ARMOR";
static char s_InventoryTitleOption[8] = "OPTION";
static char s_InventoryTitleVital[8]  = "VITAL";

/* D_801E5B48 */
u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT] = {
    (u8*)s_InventoryTitleItem,   (u8*)s_InventoryTitleWeapon, (u8*)s_InventoryTitleArmor,
    (u8*)s_InventoryTitleOption, (u8*)s_InventoryTitleVital,
};

static u8 s_AbilityTitleHeal[8]   = "HEAL";
static u8 s_AbilityTitleAssist[8] = "ASSIST";
static u8 s_AbilityTitleAttack[8] = "ATTACK";
static u8 s_AbilityTitleSkill[8]  = "SKILL";

/* D_801E5B7C */
u8* g_MenuAbilityListNames[4] = {
    s_AbilityTitleHeal,
    s_AbilityTitleAssist,
    s_AbilityTitleAttack,
    s_AbilityTitleSkill,
};

static char s_EquipTitleItem[8]   = "ITEM";
static char s_EquipTitleWeapon[8] = "WEAPON";
static char s_EquipTitleArmor[8]  = "ARMOR";
static char s_EquipTitleOption[8] = "OPTION";
static char s_EquipTitleVital[8]  = "VITAL";

/* D_801E5BB4 */
u8* g_MenuEquipTitles[ITEM_CATEGORY_COUNT] = {
    (u8*)s_EquipTitleItem,   (u8*)s_EquipTitleWeapon, (u8*)s_EquipTitleArmor,
    (u8*)s_EquipTitleOption, (u8*)s_EquipTitleVital,
};
