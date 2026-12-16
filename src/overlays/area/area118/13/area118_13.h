#ifndef OVERLAY_WORLD03_AREA118_13_H
#define OVERLAY_WORLD03_AREA118_13_H

/* The world03/area118/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA118_FACTORY_PULSE_SHADES_BYTES              8
#define AREA118_FACTORY_CLOCK_MODE_HANDLERS_COUNT       3
#define AREA118_FACTORY_PULSE_MODE_HANDLERS_COUNT       2
#define AREA118_FACTORY_GATE_STEP_HANDLERS_COUNT        6
#define AREA118_FACTORY_MIRROR_GATE_STEP_HANDLERS_COUNT 5
#define AREA118_FACTORY_WALL_FLAGS_BYTES                4
#define AREA118_FACTORY_WALL_STEP_HANDLERS_COUNT        5

#define AREA_FACTORY_GATE_FLAG_COUNT                    4
#define AREA_FACTORY_GATE_COUNT                         8
#define AREA_FACTORY_WALL_COUNT                         2
#define AREA_FACTORY_PARTY_CLAIM_BYTES                  12
#define AREA_FACTORY_TRIGGER_BOX_COUNT                  1
#define AREA_FACTORY_SWITCH_TRIGGER_BYTES               4

FAKE_ALIAS_DECL(u8 D_80144ED0[SCENE_FLAG_ROW_BYTES]);
extern u8                g_AreaFactoryPulseShades[AREA118_FACTORY_PULSE_SHADES_BYTES];
extern Callback          g_AreaFactoryClockModeHandlers[AREA118_FACTORY_CLOCK_MODE_HANDLERS_COUNT];
extern Callback          g_AreaFactoryPulseModeHandlers[AREA118_FACTORY_PULSE_MODE_HANDLERS_COUNT];
extern u8                g_AreaFactoryGateFlags[AREA_FACTORY_GATE_FLAG_COUNT];
extern u16               g_AreaFactoryGateHeights[AREA_FACTORY_GATE_COUNT];
extern u16               g_AreaFactoryGateTileOffsets[AREA_FACTORY_GATE_COUNT];
extern Cell2             g_AreaFactoryGateCells[AREA_FACTORY_GATE_COUNT];
extern Callback          g_AreaFactoryGateStepHandlers[AREA118_FACTORY_GATE_STEP_HANDLERS_COUNT];
extern Callback          g_AreaFactoryMirrorGateStepHandlers[AREA118_FACTORY_MIRROR_GATE_STEP_HANDLERS_COUNT];
extern u8                g_AreaFactoryWallFlags[AREA118_FACTORY_WALL_FLAGS_BYTES];
extern Callback          g_AreaFactoryWallStepHandlers[AREA118_FACTORY_WALL_STEP_HANDLERS_COUNT];
/* The cell coordinates and half distances of the slots Area_FactoryWallStart indexes. */
extern Cell2             g_AreaFactoryWallCells[AREA_FACTORY_WALL_COUNT];
extern u16               g_AreaFactoryWallHeights[AREA_FACTORY_WALL_COUNT];
extern u8                g_AreaFactoryPartyClaimScripts[AREA_FACTORY_PARTY_CLAIM_BYTES];
extern FlaggedTriggerBox g_AreaFactoryTriggerBoxes[AREA_FACTORY_TRIGGER_BOX_COUNT];
extern u8                g_AreaFactorySwitchTriggers[AREA_FACTORY_SWITCH_TRIGGER_BYTES];
extern u16               g_AreaFactoryClockState;
extern u8                g_AreaFactoryPulseShadeIndex;
extern u8                g_AreaFactoryPulseShade;

/* The work bound lookup of the party row's trigger box. */
/* func_801F4CD0 */
/* The resident field-step helpers the party sync calls. */

/* func_801F502C */
s32 Area_FactorySwitchHook(s32 x, s32 y);

#endif
