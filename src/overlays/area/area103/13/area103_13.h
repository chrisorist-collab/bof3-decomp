#ifndef OVERLAY_WORLD02_AREA103_13_H
#define OVERLAY_WORLD02_AREA103_13_H

/* The world02/area103/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* The projected cell, read unsigned: the primitives take it as a screen pixel. */
/* D_1F800034 viewed unsigned via SPAD_SCREEN_U16 in sys/scratchpad.h. */

/* One light-pillar quad: the four corner depth scales, the texture-page bit and the two phase
 * tiles. */
typedef struct LightPillarQuad {
    u8 shade[4];
    u8 page;
    u8 tile[2];
    u8 pad;
} LightPillarQuad;

ASSERT_SIZE(LightPillarQuad, 8);

/* The sixteen quad records Area_ZubloSceneDrawPatch draws around the actor. */
extern LightPillarQuad g_AreaZubloLightPillarQuads[];

/* Area_ZubloSceneScrollTexture */
/* Area_ZubloSceneScrollTexture */
/* func_801F482C */
void Area_ZubloSceneScrollTexture(void);
/* Area_ZubloSceneDrawPatch */
/* Area_ZubloSceneDrawPatch */
/* func_801F49A0 */
void Area_ZubloSceneDrawPatch(s32 phase);
/* Area_ZubloSceneCopyFrame */
/* Area_ZubloSceneCopyFrame */
/* func_801F4E70 */
void Area_ZubloSceneCopyFrame(s32 frame);
/* The word the effect start stores over the actor's active_flags byte and the three bytes after it. */
#define AREA_EFFECT_ACTIVE_WORD 16777216

/* The bit-flag word the area step reads: bit 0x4000 lets it advance the task's
 * step. */

extern Callback g_AreaZubloSpiralModeHandlers[];
extern u8       g_AreaZubloRingSoundBankFlags[];
/* D_801F5948 */
extern Callback g_AreaZubloRingModeHandlers[];
/* D_801F5954 */
extern Callback g_AreaZubloSceneStepHandlers[];
extern u8       D_801F5A14[];
extern u8       D_801F5A15[];
extern u8       D_801F5D64[];
extern s8       D_801F5D68[];

/* One of the three spinning effects the area program keeps at the work window;
 * they are 0x4BC bytes apart and Area_ZubloInitSpirals seeds the first 0x16 bytes. */
typedef struct AreaSpinEffect {
    Vec3S32 pos;    /* 0x00 - actor position, z plus 0x03800000 */
    s32     unk_0C; /* 0x0C */
    s16     angle;  /* 0x10 - row index * 0x1000 / 3 */
    s16     scale;  /* 0x12 */
    s16     shade;  /* 0x14 */
    u8      pad_16[0x4BC - 0x16];
} AreaSpinEffect;

ASSERT_SIZE(AreaSpinEffect, 0x4BC);

/* The shared frame tail of the scripted scene steps: every fifth frame it
 * advances the cell palette cycle, then draws both cell layers and the overlay. */
static inline void Area_StepSceneFrame(void) {
    s32 beat = g_FrameCount / 5;

    if (g_FrameCount == beat * 5) {
        Area_ZubloSceneCopyFrame(beat & 3);
    }
    Area_ZubloSceneDrawPatch(0);
    Area_ZubloSceneDrawPatch(1);
    Area_ZubloSceneScrollTexture();
}

/* Area_ColumnDraw */
/* Area_ColumnDraw */
/* Area_ColumnDrawRing */
/* Area_ColumnDrawRing */

#endif
