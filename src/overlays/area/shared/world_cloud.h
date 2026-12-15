#ifndef OVERLAY_AREA_WORLD_CLOUD_H
#define OVERLAY_AREA_WORLD_CLOUD_H

/* The texture window of an image's cloud layer, indexed by layer width (0 or 1). */
typedef struct WorldCloudTexture {
    u8 u_origin[4];
    u8 v_origin[4];
    u8 cell_size[2];
} WorldCloudTexture;

ASSERT_SIZE(WorldCloudTexture, 0xa);

/* The layer is skipped when the target cell is this many cells or more away on both axes. */
#define WORLDMAP_CLOUD_DRAW_RANGE    26

/* The view-space depth of the cloud quad. */
#define WORLD_CLOUD_DEPTH            (-0x300)

/* The packed tile word (texture window and draw mode) of a bright and a dim cloud layer. */
#define WORLD_CLOUD_BRIGHT_PART_WORD ((0xBB28u << 16) | 0xA100u)
#define WORLD_CLOUD_DIM_PART_WORD    ((0xBB50u << 16) | 0x9100u)

/* D_801F4E30 (area152), D_801F5020 (area115), D_801F503C (area033), D_801F51D8 (area016), D_801F534C (area065), D_801F5410 (area045), D_801F5504 (area151), D_801F580C (area087), D_801F6278 (area088) */
extern WorldCloudTexture g_WorldMapCloudTexture;

#endif
