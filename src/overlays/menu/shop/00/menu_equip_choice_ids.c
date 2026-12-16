#include "shop_00.h"

/* D_801E6144 */
u8 g_MenuEquipChoiceIds[0x80] = {0};

/* D_801E61C4 */
u8 g_MenuEquipChoiceCounts[0x80] = {0};

/* D_801E6244 */
u8                                  g_PartyStandby[4]       = {0};
/* D_801E6248 */
PartySwapSlotFlags                  g_PartySwapSlotFlags[4] = {{0}};
/* D_801E6250 */
u8 g_PartySwapStandbyCount          ALIGNED(4)              = 0;
/* D_801E6254 */
u8 g_PartySwapLockedCharacter       ALIGNED(4)              = 0;
/* D_801E6258 */
u8 g_SkillInkMemberCount            ALIGNED(4)              = 0;
/* D_801E625C */
u8 g_SkillInkMemberIndex            ALIGNED(4)              = 0;
/* D_801E6260 */
volatile u8 g_SkillInkCommandCursor ALIGNED(4)              = 0;
/* D_801E6264 */
u8                                  g_SkillInkMemberIds[8]  = {0};
