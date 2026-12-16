#ifndef OVERLAY_AREA_SPRITE_H
#define OVERLAY_AREA_SPRITE_H

#include "common/geometry.h"
#include "platform/platform.h"

typedef struct AreaSprite {
    u8      flags;
    u8      stage;
    u8      count;
    u8      timer;
    Vec3S32 origin;
    s32     pad_10; /* 0x10 VECTOR 4th word */
    VECTOR  normal;
    u16     half_size;
    u8      color_mask;
    u8      pad_27;
} AreaSprite;

ASSERT_OFFSET(AreaSprite, origin, 0x04);
ASSERT_OFFSET(AreaSprite, normal, 0x14);
ASSERT_OFFSET(AreaSprite, half_size, 0x24);
ASSERT_OFFSET(AreaSprite, color_mask, 0x26);
ASSERT_SIZE(AreaSprite, 0x28);

/* The sprite rows the world00 to world02 programs keep in the area work memory. */
#define AREA_SPRITES AREA_WORK_AS(AreaSprite)

#endif
