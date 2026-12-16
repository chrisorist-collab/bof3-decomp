#ifndef OVERLAY_BOSS_BOSS030_16_H
#define OVERLAY_BOSS_BOSS030_16_H

/* The boss/boss030/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       g_BossEnemyScript[];
/* D_800C1AC0 */
extern u8       g_BossScyllaCharybdisScripts[];
extern u16      g_BossEnemyActions[];
/* D_800C1AD4 */
extern u16      g_BossScyllaCharybdisSoundIds[];
/* D_800C1B18 */
extern Callback g_BossScyllaCharybdisModeHandlers[];
/* D_800C1B48 */
extern Callback g_BossScyllaCharybdisScriptHandlers[];

void Boss_DoNothing(void);
void Boss_GisshanScriptIdle1(void);
void Boss_GisshanScriptIdle2(void);

#endif
