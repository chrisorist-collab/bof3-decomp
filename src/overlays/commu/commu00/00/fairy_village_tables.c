#include "commu00_00.h"

/* Copy-shop classes are {max price, battles that reach it, multiplier}. Task rows are {x seed, y seed, mode byte}:
 * the mode byte selects mode 0/state 1 (set) or mode 6/state 0 (clear). Variant rows hold three
 * {x seed, y seed, resource id} cells. */
/* clang-format off */
/* D_801F24FC */
FairyVillage g_FairyVillage = {
    {391, 392, 732, 733, 734, 735},
    {0x04, 0x05, 0x05, 0x04, 0x05, 0x05, 0x04, 0x05, 0x05, 0x05, 0x00, 0x00},
    {15, 18, 21, 24, 27, 30, 40},
    0x00,
    {0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0},
    {
        {100, 10, 60},
        {300, 12, 50},
        {500, 14, 40},
        {1000, 16, 35},
        {3000, 18, 30},
        {10000, 20, 25},
        {30000, 22, 20},
        {0xFFFF, 24, 10},
    },
    {8, 13, 17, 21, 25, 29, 33, 39},
};

/* D_801F2568 */
u8 g_FairyJobSpawnSpots[FAIRY_VILLAGE_TASK_ROW_COUNT][FAIRY_VILLAGE_TASK_ROW_FIELD_COUNT] = {
    {52, 14, 1}, {41, 31, 1}, {32, 11, 0}, {24, 13, 0}, {29, 7, 1},
    {28, 13, 0}, {26, 16, 1}, {28, 4, 1},  {46, 20, 1}, {35, 31, 1},
    {25, 7, 1},  {32, 7, 1},  {49, 15, 1}, {42, 22, 1}, {25, 32, 1},
    {46, 12, 1}, {55, 15, 1}, {45, 14, 1}, {26, 4, 1},  {42, 28, 1},
};

/* D_801F25A4 */
u8 g_FairyWorkerSpawnSpots[FAIRY_VILLAGE_VARIANT_ROW_COUNT][FAIRY_VILLAGE_VARIANT_ROW_FIELD_COUNT][FAIRY_VILLAGE_VARIANT_VARIANT_COUNT] = {
    {{45, 92, 5}, {48, 91, 5}, {42, 91, 5}},
    {{20, 71, 3}, {19, 69, 3}, {19, 74, 3}},
    {{20, 93, 3}, {19, 95, 3}, {19, 90, 3}},
    {{4, 75, 3},  {3, 73, 3},  {3, 77, 3}},
    {{4, 89, 3},  {3, 86, 3},  {3, 91, 3}},
    {{62, 76, 3}, {61, 74, 3}, {61, 79, 3}},
    {{65, 67, 3}, {64, 65, 3}, {64, 69, 3}},
    {{65, 87, 3}, {64, 84, 3}, {64, 89, 3}},
};

/* D_801F25EC */
PORT(const) Callback g_FairyCommu01StepHandlers[FAIRY_COMMU01_STEP_COUNT] = {
    Fairy_AskHelpTopic, Fairy_LoadCommu01, Fairy_EndEventLoad, Fairy_Commu01Update, Fairy_ReloadPartySprites, Fairy_EndCommu01,
};

/* D_801F2604 */
PORT(const) Callback g_FairyGiftStepHandlers[FAIRY_GIFT_STEP_COUNT] = {
    Fairy_GrantGift, Fairy_EndGiftScene, Fairy_WarnGiftItemsFull,
};

/* D_801F2610 */
PORT(const) Callback g_FairyExploreRewardStepHandlers[FAIRY_EXPLORE_REWARD_STEP_COUNT] = {
    Fairy_RollExploreReward, Fairy_EndGiftScene,
};

/* D_801F2618 */
FairyExploreReward g_FairyExploreRewards[FAIRY_EXPLORE_COUNT] = {
    {ITEM_CLAY_VASE, ITEM_CATEGORY_ITEM},
    {ITEM_CLAY_VASE, ITEM_CATEGORY_ITEM},
    {ITEM_MARBLES, ITEM_CATEGORY_ITEM},
    {ITEM_MARBLES, ITEM_CATEGORY_ITEM},
    {ITEM_MOLDY_VASE, ITEM_CATEGORY_ITEM},
    {ITEM_DIRTY_RAGS, ITEM_CATEGORY_ITEM},
    {ITEM_TEA_CUP, ITEM_CATEGORY_ITEM},
    {ITEM_BEADS, ITEM_CATEGORY_ITEM},
    {ITEM_LIFE_SHARD, ITEM_CATEGORY_ITEM},
    {ITEM_MAGIC_SHARD, ITEM_CATEGORY_ITEM},
    {ITEM_MOXA, ITEM_CATEGORY_ITEM},
    {ITEM_WISDOM_SEED, ITEM_CATEGORY_ITEM},
    {ARMOR_FLAME_SHIELD, ITEM_CATEGORY_ARMOR},
    {ARMOR_BREASTPLATE, ITEM_CATEGORY_ARMOR},
    {ARMOR_MITHRIL_HELM, ITEM_CATEGORY_ARMOR},
    {WEAPON_HIDDEN_DAGGER, ITEM_CATEGORY_WEAPON},
    {ITEM_DIRTY_RAGS, ITEM_CATEGORY_ITEM},
    {ITEM_TEA_CUP, ITEM_CATEGORY_ITEM},
    {ITEM_BEADS, ITEM_CATEGORY_ITEM},
    {ITEM_RARE_BOOK, ITEM_CATEGORY_ITEM},
    {ITEM_OLD_PAINTING, ITEM_CATEGORY_ITEM},
    {ITEM_MYRIA_ICON, ITEM_CATEGORY_ITEM},
    {ITEM_LADON_ICON, ITEM_CATEGORY_ITEM},
    {ITEM_POWER_FOOD, ITEM_CATEGORY_ITEM},
    {ITEM_PROTEIN, ITEM_CATEGORY_ITEM},
    {ITEM_SWALLOW_EYE, ITEM_CATEGORY_ITEM},
    {ITEM_FISH_HEAD, ITEM_CATEGORY_ITEM},
    {WEAPON_AP_SHELLS, ITEM_CATEGORY_WEAPON},
    {ACCESSORY_HAWKS_RING, ITEM_CATEGORY_ACCESSORY},
    {ACCESSORY_ARTEMIS_CAP, ITEM_CATEGORY_ACCESSORY},
    {ARMOR_MAGMA_ARMOR, ITEM_CATEGORY_ARMOR},
    {ARMOR_ICE_SHIELD, ITEM_CATEGORY_ARMOR},
    {ITEM_OLD_PAINTING, ITEM_CATEGORY_ITEM},
    {ITEM_MYRIA_ICON, ITEM_CATEGORY_ITEM},
    {ITEM_LADON_ICON, ITEM_CATEGORY_ITEM},
    {ITEM_LITHOGRAPH, ITEM_CATEGORY_ITEM},
    {ITEM_DRAGON_TEAR, ITEM_CATEGORY_ITEM},
    {ITEM_MOON_TEARS, ITEM_CATEGORY_ITEM},
    {ACCESSORY_IVORY_CHARM, ITEM_CATEGORY_ACCESSORY},
    {ACCESSORY_SPIRIT_RING, ITEM_CATEGORY_ACCESSORY},
    {ITEM_WISDOM_FRUIT, ITEM_CATEGORY_ITEM},
    {ARMOR_FORCE_ARMOR, ITEM_CATEGORY_ARMOR},
    {ARMOR_LACQUER_HELM, ITEM_CATEGORY_ARMOR},
    {ARMOR_MIND_SHIELD, ITEM_CATEGORY_ARMOR},
    {WEAPON_DEMONSBANE, ITEM_CATEGORY_WEAPON},
    {WEAPON_GHOSTBUSTER, ITEM_CATEGORY_WEAPON},
    {ITEM_BEADS, ITEM_CATEGORY_ITEM},
    {ITEM_RARE_BOOK, ITEM_CATEGORY_ITEM},
};

/* D_801F2678 */
PORT(const) Callback g_FairyCommu02StepHandlers[FAIRY_COMMU02_STEP_COUNT] = {
    Fairy_LoadCommu02, Fairy_EndEventLoad, Fairy_UpdateCommu02Events, Fairy_ReloadPartySprites, Fairy_EndCommu02Load,
};

/* D_801F268C */
PORT(const) Callback g_FairyCommu02Events[FAIRY_COMMU02_ENTRY_COUNT] = {
    FairyCasino_UpdateHighLow, FairyCasino_UpdateNumbers, Fairy_UpdateWordPhraseEvent, Fairy_UpdateNickname,
};

/* D_801F269C */
PORT(const) Callback g_FairyCommu03StepHandlers[FAIRY_COMMU03_STEP_COUNT] = {
    Fairy_LoadCommu03, Fairy_EndEventLoad, Fairy_RunMusicRoom, Fairy_ReloadPartySprites, Fairy_EndCommu02Load,
};

/* D_801F26B0 */
PORT(const) Callback g_FairyCommu04StepHandlers[FAIRY_COMMU04_STEP_COUNT] = {
    Fairy_GrantCopyResult, Fairy_EndGiftScene, Fairy_LoadCommu04, Fairy_EndEventLoad, Fairy_UpdateCopyShop, Fairy_ReloadPartySprites, Fairy_EndCommu02Load,
};

/* D_801F26CC */
FairyCopyOutcome g_FairyCopyOutcomes[FAIRY_COPY_OUTCOME_COUNT] = {
    {0x005E, 0xFFFF, {0x0000}},
    {0x0064, 0xFFFF, {0x0000}},
    {0x0065, 0x0066, {0x0002}},
    {0x0067, 0x00D6, {0x0001}},
    {0x0068, 0x00D7, {0x0001}},
};

/* D_801F26EC */
PORT(const) Callback g_FairyCommu05StepHandlers[FAIRY_COMMU05_STEP_COUNT] = {
    Fairy_LoadCommu05, Fairy_EndEventLoad, Fairy_UpdateVillageReport, Fairy_ReloadPartySprites, Fairy_EndCommu05Load,
};

/* D_801F2700 */
u8 g_Fairies[FAIRY_ROSTER_COUNT][FAIRY_ROSTER_ENTRY_BYTES] = {
    {'P', 'a', 'l', 'c', 'e', 3, 2, 2, 3},
    {'S', 'e', 'r', 'o', 'w', 0, 1, 2, 5},
    {'C', 'a', 'n', 'd', 'y', 4, 4, 1, 1},
    {'J', 'i', 'l', 'l', 0xFF, 2, 2, 5, 0},
    {'C', 'h', 'a', 'o', 0xFF, 4, 2, 1, 3},
    {'P', 'a', 'o', 0xFF, 0xFF, 5, 4, 0, 0},
    {'J', 'a', 'l', 'u', 'c', 2, 3, 4, 3},
    {'D', 'o', 'l', 'i', 'a', 1, 0, 3, 0},
    {'V', 'e', 'r', 'n', 'e', 2, 2, 2, 2},
    {'P', 'o', 'o', 'c', 'h', 0, 5, 2, 4},
    {'Q', 'u', 'i', 'n', 0xFF, 4, 5, 4, 5},
    {'C', 'o', 'o', 0xFF, 0xFF, 3, 3, 4, 3},
    {'A', 'l', 't', 'o', 0xFF, 3, 2, 0, 0},
    {'S', 'o', 'a', 'p', 0xFF, 1, 0, 1, 1},
    {'T', 'e', 'n', 'o', 'r', 2, 5, 2, 2},
    {'B', 'a', 's', 's', 0xFF, 2, 2, 4, 4},
    {'P', 'a', 's', 't', 'a', 4, 5, 4, 0},
    {'C', 'h', 'i', 'p', 0xFF, 0, 5, 2, 4},
    {'P', 'a', 'n', 0xFF, 0xFF, 0, 2, 0, 4},
    {'K', 'a', 'l', 'e', 'n', 3, 1, 3, 4},
    {'D', 'e', 'l', 't', 'a', 2, 4, 1, 1},
    {'P', 'o', 'p', 'o', 0xFF, 3, 3, 3, 3},
    {'G', 'r', 'e', 'e', 'n', 1, 0, 0, 5},
    {'P', 'i', 'n', 'k', 'y', 5, 1, 2, 2},
    {'S', 'i', 'l', 'v', 'y', 2, 3, 4, 2},
    {'S', 'p', 'i', 'c', 'e', 0, 4, 0, 0},
    {'M', 'a', 'r', 'i', 'n', 3, 3, 2, 2},
    {'A', 'l', 'p', 'h', 'a', 5, 3, 5, 5},
    {'W', 'i', 'n', 'k', 0xFF, 2, 4, 2, 2},
    {'C', 'o', 'm', 'e', 't', 5, 5, 0, 0},
    {'L', 'i', 'l', 'y', 0xFF, 2, 4, 5, 0},
    {'L', 'e', 'm', 'o', 'n', 1, 3, 0, 4},
    {'M', 'o', 'o', 'n', 0xFF, 5, 4, 0, 4},
    {'C', 'h', 'i', 'r', 'p', 3, 1, 3, 2},
    {'A', 'p', 'p', 'l', 'e', 0, 0, 5, 3},
    {'T', 'u', 'l', 'i', 'p', 5, 2, 3, 3},
    {'R', 'o', 's', 'e', 0xFF, 2, 5, 1, 1},
    {'M', 'i', 'n', 't', 0xFF, 1, 2, 4, 2},
    {'O', 'l', 'i', 'v', 'e', 5, 0, 0, 2},
    {'P', 'e', 'a', 'r', 0xFF, 3, 3, 3, 3},
    {'S', 'l', 'o', 't', 'h', 1, 0, 4, 5},
    {'G', 'r', 'a', 'p', 'e', 2, 3, 4, 5},
    {'M', 'e', 'l', 'o', 'n', 5, 4, 3, 2},
    {'S', 'p', 'i', 't', 'z', 3, 0, 3, 0},
    {'B', 'e', 'r', 'r', 'y', 1, 1, 2, 2},
    {'W', 'o', 'l', 'k', 'e', 3, 2, 4, 2},
    {'F', 'r', 'a', 'u', 0xFF, 0, 0, 3, 0},
    {'V', 'o', 'g', 'e', 'l', 2, 5, 5, 1},
    {'S', 'o', 'n', 'i', 'a', 3, 1, 2, 4},
    {'W', 'a', 'l', 'd', 0xFF, 2, 3, 2, 0},
    {'R', 'e', 'b', 'e', 0xFF, 4, 2, 0, 3},
    {'Y', 'i', 'p', 0xFF, 0xFF, 5, 2, 2, 5},
    {'S', 'c', 'a', 't', 0xFF, 2, 2, 3, 2},
    {'P', 'f', 'a', 'u', 0xFF, 5, 3, 5, 5},
    {'D', 'r', '>', 'K', 0xFF, 1, 0, 0, 2},
    {'A', 'p', 'f', 'e', 'l', 5, 3, 1, 4},
    {'M', 'r', '>', 'Q', 0xFF, 2, 4, 2, 4},
    {'E', 'i', 'n', 0xFF, 0xFF, 0, 5, 0, 5},
    {'Z', 'w', 'e', 'i', 0xFF, 3, 3, 0, 5},
    {'D', 'r', 'e', 'i', 0xFF, 2, 4, 5, 0},
};

/* D_801F291C */
u8 g_FairyAreaRoomLimits[FAIRY_AREA_LIMIT_COUNT] = {0x01, 0x01, 0x02, 0x03, 0x03, 0x04, 0x05, 0x05, 0x06, 0x07, 0x08, 0x00};

/* D_801F2928 */
volatile u8 g_FairyRoomTypeCounts[FAIRY_VILLAGE_VARIANT_COUNTER_COUNT] = {0, 0, 0, 0, 0, 0, 0, 0};

/* D_801F2930 */
u16 g_FairyFortuneMessages[FAIRY_VILLAGE_LABEL_ROW_COUNT][FAIRY_VILLAGE_LABEL_FIELD_COUNT] = {
    {0x0000, 0x0000, 0x0000},
    {0x0000, 0x0000, 0x0000},
    {0x0000, 0x0000, 0x0000},
};

/* D_801F2944 */
u8  g_CommuChoicePrimary ALIGNED(4) = 0;
/* D_801F2945 */
u8  g_CommuChoiceSecondary          = 0;
/* D_801F2948 */
u8* g_FairyActiveActor              = NULL;
/* D_801F294C */
u8  g_CommuStep                     = 0;
/* D_801F294D */
u8  g_CommuSubStep                  = 0;
/* D_801F294E */
u8  g_CommuSubSubStep               = 0;
/* D_801F294F */
u8  g_CommuExitFlag                 = 0;
/* clang-format on */
