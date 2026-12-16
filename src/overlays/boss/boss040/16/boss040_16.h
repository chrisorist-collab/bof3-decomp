#ifndef OVERLAY_BOSS_BOSS040_16_H
#define OVERLAY_BOSS_BOSS040_16_H

/* The boss/boss040/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1B28 */
extern u16      g_BossEnemySoundIds[];
/* D_800C1B6C */
extern Callback g_BossHugeSlugModeHandlers[];
/* D_800C1B9C */
extern Callback g_BossHugeSlugScriptHandlers[];

void Boss_DoNothing(void);
void Boss_Sample2ScriptIdle1(void);
void Boss_Sample2ScriptIdle2(void);
void Boss_HugeSlugScriptIdle0(void);
void Boss_HugeSlugScriptIdle2(void);

#endif
