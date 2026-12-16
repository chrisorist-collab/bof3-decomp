#ifndef OVERLAY_WORLD04_AREA199_13_H
#define OVERLAY_WORLD04_AREA199_13_H

/* The world04/area199/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The shade fan's triangle count: one triangle per 64-unit angle step. */
#define AREA_SHADE_FAN_SEGMENTS       64
#define AREA199_TRAIL_MEMBER_COUNT    2
#define AREA199_TRAIL_SLOT_COUNT      32
#define AREA199_BACKDROP_SPRITE_COUNT 8
#define AREA199_TRAIL_STEP_BYTES      4
#define AREA199_SCENE_MODE_COUNT      7

/* One backdrop cell sprite: the screen rectangle, the texture page and the four texture cells. */
typedef struct Area199CellSprite {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8  page;
    u8  u;
    u8  v;
    u8  u_size;
    u8  v_size;
    u8  pad;
} Area199CellSprite;

ASSERT_SIZE(Area199CellSprite, 0xE);

/* Top and bottom tile offsets for one member's trail footprints. */
typedef struct Area199TrailTiles {
    u8 top;
    u8 bottom;
} Area199TrailTiles;

ASSERT_SIZE(Area199TrailTiles, 0x2);

/* A trail slot of one member: the cell and its tile flag. */
typedef struct Area199TrailCell {
    u8 x;
    u8 y;
    u8 flag;
} Area199TrailCell;

ASSERT_SIZE(Area199TrailCell, 0x3);

/* Ring-buffer head index per member into g_Area199TrailCells. */
extern u8                g_AreaEndSaveTrailHeads[AREA199_TRAIL_MEMBER_COUNT];
/* The step handler bank. */
extern Callback          g_AreaEndSaveSceneModeHandlers[AREA199_SCENE_MODE_COUNT];
extern Area199CellSprite g_AreaEndSaveCellSprites[AREA199_BACKDROP_SPRITE_COUNT];
/* Trail tile offsets and Y step deltas for the two members. */
extern Area199TrailTiles g_AreaEndSaveTrailTiles[AREA199_TRAIL_MEMBER_COUNT];
extern s8                g_AreaEndSaveTrailStepY[AREA199_TRAIL_STEP_BYTES];
extern Area199TrailCell  g_Area199TrailCells[AREA199_TRAIL_SLOT_COUNT][AREA199_TRAIL_MEMBER_COUNT];

/* func_801F2CC0 */
void Area_EndSaveDrawBackdropStatic(void);
/* func_801F2CE0 */
void Area_EndSaveScrollBackdrop(void);
/* func_801F2DE8 */
void Area_EndSaveStartSlide(void);
/* func_801F2E14 */
void Area_EndSaveClearTrails(void);

void Area_AnswerPickStep(void);

#endif
