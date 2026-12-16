#ifndef AREA_PART_H
#define AREA_PART_H

#include "types.h"

/* The z/y/x vertex view of one part word: the part functions double the signed
 * byte offsets x and y around the projected origin and take the depth word
 * through `raw` (func_80156000, func_80156228, func_8015707C). */
#define SCENE_PART_PICK_LIMIT_COUNT 2

typedef struct {
    s16 z;
    s8  y;
    s8  x;
} PartVertex;

ASSERT_SIZE(PartVertex, 0x4);

/* One word of a scene part list: a packed cell, the record header (id and run count), the four colour bytes of a part, or a run's frame pick. */
typedef union ScenePart {
    u32        raw;
    PartVertex vertex;

    struct {
        s16 id;
        u8  count;
        u8  unk_03;
    } head;

    struct {
        u8 b;
        u8 g;
        u8 r;
        u8 tpage;
    } color;

    struct {
        u8 table;
        u8 extra;
        u8 limit[SCENE_PART_PICK_LIMIT_COUNT];
    } pick;
} ScenePart;

ASSERT_SIZE(ScenePart, 0x4);

/* Quake spell cell-draw callbacks registered in g_AreaCellDrawHandlers[40..43] (owned by magic102/03). */
/* func_801EFEFC */
void BMagic_QuakeDrawTile(ScenePart* parts, s32 shift_x, s32 shift_y);
/* func_801F016C */
void Effect_DrawShadedQuads(ScenePart* parts, s32 shift_x, s32 shift_y);
/* func_801F0488 */
void BMagic_QuakeMapCellDrawSpinQuads(ScenePart* part_list, s32 x, s32 y);
/* func_801F0778 */
void BMagic_QuakeDrawGroundSprite(u8* record, s32 origin_x, s32 origin_y);

#endif
