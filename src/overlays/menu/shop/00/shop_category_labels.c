#include "shop_00.h"

static char D_801E5B20[8] = "ITEM";
static char D_801E5B28[8] = "WEAPON";
static char D_801E5B30[8] = "ARMOR";
static char D_801E5B38[8] = "OPTION";
static char D_801E5B40[8] = "VITAL";

/* D_801E5B48 */
u8* g_MenuInventoryTitles[ITEM_CATEGORY_COUNT] = {
    (u8*)D_801E5B20, (u8*)D_801E5B28, (u8*)D_801E5B30, (u8*)D_801E5B38, (u8*)D_801E5B40,
};

static u8 D_801E5B5C[8] = "HEAL";
static u8 D_801E5B64[8] = "ASSIST";
static u8 D_801E5B6C[8] = "ATTACK";
static u8 D_801E5B74[8] = "SKILL";

/* D_801E5B7C */
u8* g_MenuAbilityListNames[4] = {
    D_801E5B5C,
    D_801E5B64,
    D_801E5B6C,
    D_801E5B74,
};

static char D_801E5B8C[8] = "ITEM";
static char D_801E5B94[8] = "WEAPON";
static char D_801E5B9C[8] = "ARMOR";
static char D_801E5BA4[8] = "OPTION";
static char D_801E5BAC[8] = "VITAL";

/* D_801E5BB4 */
u8* g_MenuEquipTitles[ITEM_CATEGORY_COUNT] = {
    (u8*)D_801E5B8C, (u8*)D_801E5B94, (u8*)D_801E5B9C, (u8*)D_801E5BA4, (u8*)D_801E5BAC,
};
