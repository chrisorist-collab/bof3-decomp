#include "commu00_00.h"

/* D_801EEC44 */
const char g_FairyRecordFormat[FAIRY_VILLAGE_FMT_SIZE] = "%d";

/* D_801EEC48 */
const FairyGift g_FairyGifts[FAIRY_GIFT_COUNT] = {
    {1,   ITEM_HEALING_HERB,      ITEM_CATEGORY_ITEM     },
    {2,   ITEM_ANTIDOTE,          ITEM_CATEGORY_ITEM     },
    {4,   ITEM_VITAMIN,           ITEM_CATEGORY_ITEM     },
    {7,   ITEM_FISH_HEAD,         ITEM_CATEGORY_ITEM     },
    {8,   ITEM_VITAMIN,           ITEM_CATEGORY_ITEM     },
    {11,  ITEM_PANACEA,           ITEM_CATEGORY_ITEM     },
    {16,  ITEM_MULTIVITAMIN,      ITEM_CATEGORY_ITEM     },
    {21,  ITEM_FIRECRACKER,       ITEM_CATEGORY_ITEM     },
    {26,  ITEM_ICICLE,            ITEM_CATEGORY_ITEM     },
    {31,  ITEM_LIFE_SHARD,        ITEM_CATEGORY_ITEM     },
    {41,  ITEM_MAGIC_SHARD,       ITEM_CATEGORY_ITEM     },
    {51,  ITEM_POWER_FOOD,        ITEM_CATEGORY_ITEM     },
    {61,  ITEM_PROTEIN,           ITEM_CATEGORY_ITEM     },
    {71,  ITEM_SWALLOW_EYE,       ITEM_CATEGORY_ITEM     },
    {77,  ACCESSORY_COUPONS,      ITEM_CATEGORY_ACCESSORY},
    {78,  ITEM_SWALLOW_EYE,       ITEM_CATEGORY_ITEM     },
    {81,  ITEM_FISH_HEAD,         ITEM_CATEGORY_ITEM     },
    {91,  ITEM_WISDOM_FRUIT,      ITEM_CATEGORY_ITEM     },
    {201, ACCESSORY_SHAMANS_RING, ITEM_CATEGORY_ACCESSORY},
    {500, ACCESSORY_SPIRIT_RING,  ITEM_CATEGORY_ACCESSORY},
};

/* D_801EEC98 */
const FairyRewardRoll g_FairyExploreRewardRolls[FAIRY_EXPLORE_TRIP_COUNT] = {
    {65, {30, 5, 100} },
    {55, {25, 20, 100}},
    {25, {30, 30, 15} },
};
