#include "boss054_16.h"

/* D_800C1800 */
OverlayHeader  g_EmiOverlayHeader        = {0x13F};
/* D_800C1804 */
ModeHandlers10 g_BossBarrageModeHandlers = {
    {Boss_StartBarrageAnim, Boss_WaitBarrageSound, Boss_EndBarrageWindup, Boss_SpawnBarrageDrop, Boss_WaitBarrageHit,
     Boss_SpawnBarrageDrop, Boss_WaitBarrageHit, Boss_SpawnBarrageDrop, Boss_WaitBarrageHit, Effect_StartPlaying}
};
/* D_800C182C */
StepHandlers3 g_BossDropProjectileStepHandlers = {
    {Boss_InitDropProjectile, Boss_FallDropProjectile, Boss_HitDropProjectile}
};
