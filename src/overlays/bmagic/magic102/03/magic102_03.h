#ifndef OVERLAY_BMAGIC_MAGIC102_03_H
#define OVERLAY_BMAGIC_MAGIC102_03_H

/* The bmagic/magic102/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_1F800034 read unsigned: the screen x and y RotTransPers writes. */

/* D_801EEC04 */
extern BMagicCastStepHandlers g_BMagicOverlayModeHandlers;

/* This effect steps the shared tick counter (unk_09) by one per step and advances the magic step at its limit. */
#define EFFECT_TICK_INCREMENT     1
#define EFFECT_TICK_LIMIT         0x10
#define QUAKE_ORIGIN_OFFSET_BYTES 8
#define QUAKE_FACING_PAIR_COUNT   2
#define QUAKE_WAVE_ROWS           17
#define QUAKE_PREV_WAVE_ROWS      16
#define QUAKE_WAVE_COLS           15

/* The target cell offset of each facing: a signed x and y byte at facing * 2. */
/* D_801F0C94 */
extern s8 g_BMagicQuakeOriginOffsets[QUAKE_ORIGIN_OFFSET_BYTES];
/* Per facing pair (g_BMagicQuakeFacing >> 1): the divisor of the rise at each step from the target cell. */
/* D_801F0C9C */
extern u8 g_BMagicQuakeRiseDivisors[QUAKE_FACING_PAIR_COUNT][QUAKE_WAVE_COLS];

/* The caster's facing, the flag BMagic_QuakeStart raises for encounters 0x1C, 0x23, 0x2F and 0x34, and the target cell the effect starts from. */
/* D_801F0CBC */
extern u8  g_BMagicQuakeFacing;
/* D_801F0CC0 */
extern u8  g_BMagicQuakeClampEnemyFloor;
/* D_801F0CC4 */
extern s16 g_BMagicQuakeOriginX;
/* D_801F0CC8 */
extern s16 g_BMagicQuakeOriginY;
/* D_801F0CCC */
extern s8  g_BMagicQuakeWaveHeight[QUAKE_WAVE_ROWS][QUAKE_WAVE_COLS];
/* D_801F0DCC */
extern s8  g_BMagicQuakePrevWaveHeight[QUAKE_PREV_WAVE_ROWS][QUAKE_WAVE_COLS];
/* The height of each party member, enemy, field actor, actor row and actor slot over the ground. */
/* D_801F0ECC */
extern s16 g_BMagicQuakePartyHeightOffsets[BATTLE_PARTY_CHARACTERS_COUNT];
/* D_801F0ED4 */
extern s16 g_BMagicQuakeActorHeightOffsets[ACTOR_COUNT];
/* D_801F0F10 */
extern s16 g_BMagicQuakePartyActorHeightOffsets[PARTY_ACTOR_COUNT];
/* D_801F0F18 */
extern s16 g_BMagicQuakeSpawnedHeightOffsets[ACTOR_SLOT_COUNT];
/* D_801F0F40 */
extern s16 g_BMagicQuakeEnemyHeightOffsets[ENCOUNTER_ENEMY_COUNT];
/* D_801F0F50 */
extern s16 g_BMagicQuakeEnemyFloorZ[ENCOUNTER_ENEMY_COUNT];

/* The map bundle's width, and height byte k of the cell at (row, col). */
#define MAP_BUNDLE_WIDTH                (AREA_MAP_BUNDLE->width)
#define MAP_CELL_CORNER(row, col, k)    (((u8*)AREA_MAP_CELLS)[((col) + (row) * MAP_BUNDLE_WIDTH) * 4 + (k)])

/* The command byte of a scene part word picks the cell record's callback (g_AreaCellDrawHandlers[command]). */
#define PART_COMMAND(word)              ((u8)((word) >> 24))
#define PART_COMMAND_SET(word, command) (((word) & 0xFFFFFF) | ((command) << 24))

void BMagic_QuakeStart(void);
void BMagic_QuakeRumble(void);
void BMagic_QuakeHeave(void);
void BMagic_QuakeEnd(void);

#endif
