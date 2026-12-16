/* magic073: code that recurs in other battle magic overlays. */
#include "magic073_03.h"
#include "platform/seams.h"

/* func_801F03E8 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0454 */
MATCH void BMagic_VitalizeEffectClear(void) {
    BMAGIC_CLEAR_ORBIT_HEADER(g_BMagicVitalizeSparkle);
}

/* func_801F04A4 */
MATCH u8 BMagic_VitalizeCountBusy(void) {
    s32 i;
    s32 count;

    count = 0;
    i     = 0;
    do {
        if (!(Battle_SlotIsBlocked((i + 3) & BYTE_MASK) & BYTE_MASK) &&
            PORT_EXPR(g_BattleEnemyBattlers[(i & BYTE_MASK) + 3].header.mode == 6,
                      ((i & BYTE_MASK) + 3 < BATTLE_ENEMY_SLOT_COUNT) &&
                          g_BattleEnemyBattlers[(i & BYTE_MASK) + 3].header.mode == 6)) {
            count++;
        }
        i++;
    } while ((u32)(i & BYTE_MASK) < 8);
    i = 0;
    do {
        if (!(Battle_SlotIsBlocked(i & BYTE_MASK) & BYTE_MASK) && g_Game.members[i & BYTE_MASK].header.mode == 6) {
            count++;
        }
        i++;
    } while ((u32)(i & BYTE_MASK) < 3);
    return count;
}
