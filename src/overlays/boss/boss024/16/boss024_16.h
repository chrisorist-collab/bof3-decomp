#ifndef OVERLAY_BOSS_BOSS024_16_H
#define OVERLAY_BOSS_BOSS024_16_H

/* The boss/boss024/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1B44 */
extern u8       g_BossEnemyScripts[];
/* D_800C1B50 */
extern u16      g_BossEnemySoundIds[];
/* D_800C1B94 */
extern Callback g_BossSample10ModeHandlers[];
/* D_800C1BC4 */
extern Callback g_BossSample10ScriptHandlers[];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss024+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Boss_DoNothing(void);
void Boss_StallionScriptIdle1(void);
void Boss_StallionScriptIdle2(void);
void Boss_Sample10ScriptIdle0(void);
void Boss_Sample10ScriptIdle1(void);
void Boss_Sample10ScriptIdle2(void);

#endif
