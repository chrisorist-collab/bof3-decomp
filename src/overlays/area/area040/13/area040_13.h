#ifndef OVERLAY_WORLD01_AREA040_13_H
#define OVERLAY_WORLD01_AREA040_13_H

/* The world01/area040/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

/* The bundle record's command tag: the high byte of its first word. The
 * palette records the grid probe tests carry tags 0x23 to 0x25. */
#define BUNDLE_COMMAND_MASK (0xFF << 24)
#define BUNDLE_COMMAND(tag) ((tag) << 24)

/* The game-overlay state bytes the cancel path resets. */

FAKE_ALIAS_DECL(u8 D_80144EA9);

/* The 4x4 cell palette Area_IsPuzzleSolved tests each cell's value against. */
extern u8 g_AreaMomoTowerPuzzleGrid[4][4];
extern u8 g_AreaMomoTowerPuzzleActorSpawn[];

/* The event's lookup table of pad-direction overrides, indexed by the held pad's top nibble. */
extern u8 g_AreaMomoTowerPuzzleDpadRemap[];

s32 Area_PuzzleArriveHook(s32 x, s32 y);

#endif
