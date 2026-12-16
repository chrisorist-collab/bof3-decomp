#ifndef COMMON_GEOMETRY_H
#define COMMON_GEOMETRY_H

#include "common/fixed.h"
#include "platform/platform.h"
#include "types.h"

/* Generic value types are Vec<n><U|S><bits>: n members x, y (and z) of that sign and width, packed.
 * Where the SDK has the exact layout, its type and name stand (DVECTOR, SVECTOR, VECTOR, RECT).
 * A 16.16 fixed-point member is a Coord.
 * A role type (Pos2, Cell2, Offset2, SpriteScale, Angle3) is a typedef of a generic one. */

typedef struct Vec2U8 {
    u8 x;
    u8 y;
} Vec2U8;

typedef struct Vec2S8 {
    s8 x;
    s8 y;
} Vec2S8;

typedef struct Vec2U16 {
    u16 x;
    u16 y;
} Vec2U16;

typedef struct Vec2S32 {
    s32 x;
    s32 y;
} Vec2S32;

typedef struct Vec3S16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3S16;

typedef struct Vec3S32 {
    s32 x;
    s32 y;
    s32 z;
} Vec3S32;

/* A screen or map position: the SDK's 2-D short vector. */
typedef DVECTOR Pos2;

/* An unsigned pixel origin (x, y) on screen, e.g. panel and window anchor tables. */
typedef Vec2U16 ScreenOrigin;

/* An unsigned byte-wide (width, height) pair stored as x/y, e.g. sprite cell sizes. */
typedef Vec2U8 Size2U8;

/* A map cell's column and row. */
typedef Vec2U8 Cell2;

/* A whole-unit offset or nudge on each axis. */
typedef Vec2S32 Offset2;

/* A byte-wide screen offset on each axis. */
typedef Vec2S8 Offset2S8;

/* The step one move takes on each axis, one byte wide; a table of them is indexed by direction. */
typedef Vec2S8 Step2;

/* A 16.16 pair. */
typedef struct Coord2 {
    Coord x;
    Coord y;
} Coord2;

typedef struct Coord3 {
    Coord x;
    Coord y;
    Coord z;
} Coord3;

/* Where an actor or effect stands: x, y and z in 16.16 world units. */
typedef Coord3 WorldPos;

/* Move `dest` to where `src` stands, one axis at a time. */
static inline void WorldPos_Copy(WorldPos* dest, WorldPos* src) {
    COORD3_COPY(*dest, *src);
}

/* Sets/copies 2D vector components (DVECTOR/SVECTOR/VECTOR/Pos2) without touching pad. */
#define setVector2(v, _x, _y) ((v)->vx = (_x), (v)->vy = (_y))
#define copyVector2(v0, v1)   ((v0)->vx = (v1)->vx, (v0)->vy = (v1)->vy)

/* A sprite's horizontal and vertical size, 16.16; 0x10000 is full size. */
typedef Offset2 SpriteScale;

/* A rotation accumulator per axis, in whole units. */
typedef Vec3S32 Angle3;

/* A half-open [start, end) or [min, max] byte index range. */
typedef struct RangeU8 {
    u8 start;
    u8 end;
} RangeU8;

ASSERT_OFFSET(RangeU8, end, 0x01);
ASSERT_SIZE(RangeU8, 0x02);

ASSERT_SIZE(Vec2U8, 0x02);
ASSERT_OFFSET(Vec2U8, y, 0x01);
ASSERT_SIZE(Vec2S8, 0x02);
ASSERT_OFFSET(Vec2S8, y, 0x01);
ASSERT_SIZE(Vec2U16, 0x04);
ASSERT_OFFSET(Vec2U16, y, 0x02);
ASSERT_SIZE(Vec2S32, 0x08);
ASSERT_OFFSET(Vec2S32, y, 0x04);
ASSERT_SIZE(Vec3S16, 0x06);
ASSERT_OFFSET(Vec3S16, z, 0x04);
ASSERT_SIZE(Vec3S32, 0x0C);
ASSERT_OFFSET(Vec3S32, y, 0x04);
ASSERT_OFFSET(Vec3S32, z, 0x08);
ASSERT_SIZE(DVECTOR, 0x04);
ASSERT_OFFSET(DVECTOR, vy, 0x02);

ASSERT_SIZE(Coord3, 0x0C);
ASSERT_OFFSET(Coord3, x, 0x00);
ASSERT_OFFSET(Coord3, y, 0x04);
ASSERT_OFFSET(Coord3, z, 0x08);

ASSERT_SIZE(Coord2, 0x08);

#endif
