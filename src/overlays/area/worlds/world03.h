#ifndef WORLD03_FAMILY_H
#define WORLD03_FAMILY_H

#include "overlays/area/area.h"
#include "overlays/area/shared/UI_MessageShowParty.h"
#include "overlays/area/shared/WorldAreaRequest.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x2E
#define ACTOR_SCREEN_X_STEP      0x10
#define ACTOR_SCREEN_X_THRESHOLD 0x10

/* The work-window byte offset and row stride this overlay clears. */
#define SCRATCH_COLUMN_OFFSET    0
#define SCRATCH_COLUMN_STRIDE    0x28

/* One 0x28-byte row of the area work window as the world03 sprites read it:
 * area125 writes the size at +0x04 and the projected origin at +0x08
 * (func_801F31B0), area134 claims a free row (func_801F48B0) and draws the
 * same cells (func_801F46EC). The AreaSprite in AreaSprite.h is another view
 * of the window, used by world00 to world02: it names +0x04 as its origin. */
typedef struct AreaQuadSprite {
    u8      active;
    u8      stage;
    u8      count;
    u8      shade;     /* the shade of the sprite */
    u16     half_size; /* the projected half-size */
    u8      unk_06[2];
    Offset2 origin;
    s32     origin_z;
    s32     unk_14;
    s32     vx;
    s32     vy;
    s32     unk_20;
    s32     unk_24;
} AreaQuadSprite;

ASSERT_OFFSET(AreaQuadSprite, shade, 0x03);
ASSERT_OFFSET(AreaQuadSprite, half_size, 0x04);
ASSERT_OFFSET(AreaQuadSprite, origin, 0x08);
ASSERT_SIZE(AreaQuadSprite, 0x28);

#define AREA_QUAD_SPRITES AREA_WORK_AS(AreaQuadSprite)

/* The global state byte the area update gates on. */

/* The scenario state byte the request writes. */
/* The actor-record byte the copy reads. */
/* The battle record rows whose first byte is a slot tag. */

/* The world-overlay position resolver used by the origin handlers. */

#endif
