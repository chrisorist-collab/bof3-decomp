#ifndef OVERLAY_WORLD03_AREA118_13_H
#define OVERLAY_WORLD03_AREA118_13_H

/* The world03/area118/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

FAKE_ALIAS_DECL(u8 D_80144ED0[]);
extern u8       g_AreaFactoryPulseShades[];
extern Callback g_AreaFactoryClockModeHandlers[];
extern Callback g_AreaFactoryPulseModeHandlers[];
extern u8       D_801F5138[];
extern u16      D_801F513C[];
extern u16      D_801F514C[];
extern u8       D_801F515C[];
extern u8       D_801F515D[];
extern Callback g_AreaFactoryGateStepHandlers[];
extern Callback g_AreaFactoryMirrorGateStepHandlers[];
extern u8       g_AreaFactoryWallFlags[];
extern Callback g_AreaFactoryWallStepHandlers[];
/* The cell coordinate byte pairs and the half distances of the slots the seed
 * step indexes: the pair at D_801F51B0[slot * 2], the half distance at D_801F51B4[slot]. */
extern u8       D_801F51B0[];
extern u8       D_801F51B1[];
extern u16      D_801F51B4[];
extern u8       D_801F5994[];
extern u8       D_801F5998[];
extern u8       D_801F5999[];
extern u8       D_801F59E0[];
extern u8       D_801F59E1[];
extern u8       D_801F59E2[];
extern u8       D_801F59E3[];
extern u16      D_801F59E4;
extern u8       D_801F59E8;
extern u8       D_801F59EC;

/* The work bound lookup of the party row's trigger box. */
/* func_801F4CD0 */
void Area_FactoryTriggerWalkSync(void);
/* The resident field-step helpers the party sync calls. */

/* func_801F502C */
s32 Area_FactorySwitchHook(s32 x, s32 y);

#endif
