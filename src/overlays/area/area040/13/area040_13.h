#ifndef OVERLAY_WORLD01_AREA040_13_H
#define OVERLAY_WORLD01_AREA040_13_H

/* The world01/area040/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA040_MOMO_TOWER_PUZZLE_GRID_ROWS         4
#define AREA040_MOMO_TOWER_PUZZLE_GRID_BYTES        4
#define AREA040_MOMO_TOWER_PUZZLE_ACTOR_SPAWN_BYTES 20
#define AREA040_MOMO_TOWER_PUZZLE_DPAD_REMAP_BYTES  16

/* The bundle record's command tag: the high byte of its first word. The
 * palette records the grid probe tests carry tags 0x23 to 0x25. */
#define BUNDLE_COMMAND_MASK                         (0xFFu << 24)
#define BUNDLE_COMMAND(tag)                         ((0u + (tag)) << 24)

/* The game-overlay state bytes the cancel path resets. */

FAKE_ALIAS_DECL(u8 g_Scenario4FlagByte1);

/* The 4x4 cell palette Area_IsPuzzleSolved tests each cell's value against. */
extern u8 g_AreaMomoTowerPuzzleGrid[AREA040_MOMO_TOWER_PUZZLE_GRID_ROWS][AREA040_MOMO_TOWER_PUZZLE_GRID_BYTES];
extern u8 g_AreaMomoTowerPuzzleActorSpawn[AREA040_MOMO_TOWER_PUZZLE_ACTOR_SPAWN_BYTES];

/* The event's lookup table of pad-direction overrides, indexed by the held pad's top nibble. */
extern u8 g_AreaMomoTowerPuzzleDpadRemap[AREA040_MOMO_TOWER_PUZZLE_DPAD_REMAP_BYTES];

s32 Area_PuzzleArriveHook(s32 x, s32 y);

#endif
