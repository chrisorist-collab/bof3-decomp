#ifndef OVERLAY_BMAGIC_MAGIC002_00_H
#define OVERLAY_BMAGIC_MAGIC002_00_H

/* The bmagic/magic002/00 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EC2E0 */
extern BattleEffect* g_BattleActiveEffect;

/* The direction the magic002 sphere's two shades are measured against. */
/* D_801EEC10 */
extern const SVECTOR g_BMagicOrbLightVector;

/* func_801EEDE4 */
void BMagic_OrbWait(void);
/* func_801EEE64 */
void BMagic_OrbUpdate(void);
/* func_801EEEBC */
void BMagic_OrbFly(void);
/* func_801EEF84 */
void BMagic_OrbDissolve(void);

void BMagic_OrbSpawn(void);

#endif
