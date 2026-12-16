#ifndef OVERLAY_WORLD02_AREA103_13_H
#define OVERLAY_WORLD02_AREA103_13_H

/* The world02/area103/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

enum {
    AREA103_CAMERA_SCRIPTS_COUNT        = 1,
    AREA103_SETUP_LISTS_COUNT           = 1,
    AREA103_RING_MODE_HANDLERS_COUNT    = 3,
    AREA103_PT_COUNT                    = 4,
    AREA103_RING_SOUND_BANK_FLAGS_COUNT = 4,
    AREA103_SCRIPT0_BYTES               = 4,
    AREA103_SCRIPT14_0_BYTES            = 4,
    AREA103_SCRIPT14_1_BYTES            = 4,
    AREA103_SCRIPT14_5_BYTES            = 4,
    AREA103_SPIRAL_MODE_HANDLERS_COUNT  = 4,
    AREA103_STEP_HANDLERS_COUNT         = 4,
    AREA103_SCRIPTS_COUNT               = 5,
    AREA103_AREA_SCRIPTS_COUNT          = 6,
    AREA103_SCRIPTS14_COUNT             = 6,
    AREA103_SCRIPT4_BYTES               = 8,
    AREA103_LIGHT_PILLAR_QUADS_COUNT    = 16,
    AREA103_SCENE_STEP_HANDLERS_COUNT   = 16,
    AREA103_SCRIPT2_BYTES               = 28,
    AREA103_SCRIPT3_BYTES               = 28,
    AREA103_CAMERA_COUNT                = 32,
    AREA103_SETUP_CHAIN0_COUNT          = 32,
    AREA103_CAMERA_SCRIPT0_BYTES        = 48,
    AREA103_EXITS_BYTES                 = 48,
    AREA103_SCRIPT14_3_BYTES            = 56,
    AREA103_SCRIPT14_4_BYTES            = 56,
    AREA103_SCRIPT14_2_BYTES            = 60,
    AREA103_SCRIPT1_BYTES               = 128,
    AREA103_SETUP_STREAM_BYTES          = 160,
    AREA103_SPIN_EFFECT_PAD_BYTES       = 0x4BC - 0x16,
};

/* The projected cell, read unsigned: the primitives take it as a screen pixel. */
/* D_1F800034 viewed unsigned via SPAD_SCREEN_U16 in sys/scratchpad.h. */

/* One light-pillar quad: the four corner depth scales, the texture-page bit and the two phase
 * tiles. */
typedef struct LightPillarQuad {
    u8 shade[QUAD_VERTEX_COUNT];
    u8 page;
    u8 tile[VEC2_AXIS_COUNT];
    u8 pad;
} LightPillarQuad;

ASSERT_SIZE(LightPillarQuad, 8);

/* The sixteen quad records Area_ZubloSceneDrawPatch draws around the actor. */
extern LightPillarQuad g_AreaZubloLightPillarQuads[AREA103_LIGHT_PILLAR_QUADS_COUNT];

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

extern PORT(const) Callback g_AreaZubloSpiralModeHandlers[AREA103_SPIRAL_MODE_HANDLERS_COUNT];
extern u8 g_AreaZubloRingSoundBankFlags[AREA103_RING_SOUND_BANK_FLAGS_COUNT];
/* D_801F5948 */
extern PORT(const) Callback g_AreaZubloRingModeHandlers[AREA103_RING_MODE_HANDLERS_COUNT];
/* D_801F5954 */
extern PORT(const) Callback g_AreaZubloSceneStepHandlers[AREA103_SCENE_STEP_HANDLERS_COUNT];
#define AREA103_SCENE_FRAME_COUNT  10
#define AREA103_TAGGED_CHAR_COUNT  4
#define AREA103_CAMERA_SHAKE_COUNT 8

extern Vec2U8 g_AreaZubloSceneFrameOrigins[AREA103_SCENE_FRAME_COUNT];
extern u8     g_AreaZubloTaggedCharacterIds[AREA103_TAGGED_CHAR_COUNT];
extern s8     g_AreaZubloCameraShakeOffsets[AREA103_CAMERA_SHAKE_COUNT];

/* One of the three spinning effects the area program keeps at the work window;
 * they are 0x4BC bytes apart and Area_ZubloInitSpirals seeds the first 0x16 bytes. */
typedef struct AreaSpinEffect {
    Vec3S32 pos;    /* 0x00 - actor position, z plus 0x03800000 */
    s32     pad_0C; /* 0x0C */
    s16     angle;  /* 0x10 - row index * 0x1000 / 3 */
    s16     scale;  /* 0x12 */
    s16     shade;  /* 0x14 */
    u8      pad_16[AREA103_SPIN_EFFECT_PAD_BYTES];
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

extern PORT(const) Callback g_AreaStepHandlers[AREA103_STEP_HANDLERS_COUNT];

#endif
