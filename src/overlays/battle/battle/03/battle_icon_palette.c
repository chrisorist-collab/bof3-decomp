#include "battle_03.h"

/* Overlay head .data, 0x801D0C64..0x801D0CA0: the icon CLUT row, the
 * format strings and the five-entry panel table. */

/* In-overlay dispatch targets (split assembly units). */

/* D_801D0C64 */
BattleIconPalette g_BattleIconPalette = {
    0x08, 0x09, 0x08, 0x09, 0x08, 0x08, 0x08,
};

/* D_801D0C6C */
char g_BattleSlashFormat[BATTLE_FORMAT_STR_SIZE] = "/";

/* D_801D0C70 */
char g_BattleColonFormat[BATTLE_COLON_STR_SIZE] = ":";

/* D_801D0C74 */
char g_BattleFormat4d[BATTLE_FORMAT_STR_SIZE] = "%4d";

/* D_801D0C78 */
s8 g_BattleFormat3d[BATTLE_FORMAT_STR_SIZE] = "%3d";

/* D_801D0C7C */
DamageSpread g_BattleDamageSpread = {
    {50, 50, 50, 50, 60, 60, 60, 70},
};

/* 0x801D0C84 */
/* D_801D0C84 */
StepHandlers5 g_BattleEvents = {
    Battle_DoNothing_801DE690, Battle_RunMessageEvent,    Battle_RunBannerEvent,
    Battle_DoNothing_801DE690, Battle_DoNothing_801DE7FC,
};

/* D_801D0C98 */
u8 s_BattleSEIds[8] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00, 0x00,
};
