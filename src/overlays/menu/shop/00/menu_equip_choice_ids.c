#include "shop_00.h"

/* D_801E6144 */
u8 g_MenuEquipChoiceIds[INV_SLOTS_PER_CATEGORY] = {0};

/* D_801E61C4 */
u8 g_MenuEquipChoiceCounts[INV_SLOTS_PER_CATEGORY] = {0};

/* D_801E6244 */
u8                                  g_PartyStandby[SHOP_PARTY_STANDBY_COUNT]              = {0};
/* D_801E6248 */
PartySwapSlotFlags                  g_PartySwapSlotFlags[SHOP_PARTY_SWAP_SLOT_FLAG_COUNT] = {{0}};
/* D_801E6250 */
u8 g_PartySwapStandbyCount          ALIGNED(4)                                            = 0;
/* D_801E6254 */
u8 g_PartySwapLockedCharacter       ALIGNED(4)                                            = 0;
/* D_801E6258 */
u8 g_SkillInkMemberCount            ALIGNED(4)                                            = 0;
/* D_801E625C */
u8 g_SkillInkMemberIndex            ALIGNED(4)                                            = 0;
/* D_801E6260 */
volatile u8 g_SkillInkCommandCursor ALIGNED(4)                                            = 0;
/* D_801E6264 */
u8                                  g_SkillInkMemberIds[SHOP_SKILL_INK_MEMBER_SLOTS]      = {0};
