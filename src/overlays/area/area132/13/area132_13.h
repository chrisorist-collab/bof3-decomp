#ifndef OVERLAY_WORLD03_AREA132_13_H
#define OVERLAY_WORLD03_AREA132_13_H

/* The world03/area132/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA132_MODE_HANDLERS_COUNT                        3
#define AREA132_JUNK_BOAT_EFFECT_MODE_HANDLERS_COUNT       2
#define AREA132_JUNK_BOAT_EFFECT_BURST_STEP_HANDLERS_COUNT 2
#define AREA132_JUNK_BOAT_RING_MODE_HANDLERS_COUNT         3

/* D_801F3DD8 */
extern PORT(const) Callback g_AreaModeHandlers[AREA132_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaJunkBoatEffectModeHandlers[AREA132_JUNK_BOAT_EFFECT_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaJunkBoatEffectBurstStepHandlers[AREA132_JUNK_BOAT_EFFECT_BURST_STEP_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaJunkBoatRingModeHandlers[AREA132_JUNK_BOAT_RING_MODE_HANDLERS_COUNT];
extern u8* g_AreaJunkBoatEffectSlotCursor;

/* The spawn slot's draw and step; the update passes the slot it advances. */
/* func_801F3560 */
void Area_DrawEffectSlot(AreaSpawnSlot* slot);

/* func_801F3800 */
u8* Area_FindFreeEffectRow(void);

void Area_DoNothing(void);
void Area_RunStep(void);
void Area_SpawnPeriodicEffect(void);
/* func_801F2E88 */
void Area_EffectStreamStep(void);
/* func_801F2F20 */
void Area_EffectStreamDrain(void);

void Area_ZubloRingStart(void);
void Area_ZubloRingGrow(void);
void Area_ZubloRingFade(void);
void Area_PickAnimByDirection(void);
void Area_SpawnType73(void);
void Area_SpawnType73Pair(void);
void Area_SpawnType74(void);
void Area_JunkBoatDisableSceneMode(void);

#define AREA132_STEP_HANDLER_COUNT 3
extern PORT(const) Callback g_AreaStepHandlers[AREA132_STEP_HANDLER_COUNT];

#endif
