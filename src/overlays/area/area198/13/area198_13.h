#ifndef OVERLAY_WORLD04_AREA198_13_H
#define OVERLAY_WORLD04_AREA198_13_H

/* The world04/area198/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

/* The scenario state byte the update gates on. */
/* The global state byte this entry tests. */
/* The object pointer whose palette field this entry updates. */

/* The current map row in the field-loader table. */
/* The scratchpad work pointer the palette pass reads. */
/* The state handler banks the step dispatchers index. */
/* D_801F3DFC */
extern Callback g_AreaMyriaFightFadeStepHandlers[];
/* The script steps the scene entry starts, one per count phase. */
extern u8       g_AreaMyriaFightDescendScriptIds[];
extern s8       g_AreaMyriaFightShakeOffsets[];

typedef struct AreaSceneSeed {
    u16 scene_id;
    u8  script;
    u8  pad;
} AreaSceneSeed;

ASSERT_SIZE(AreaSceneSeed, 4);

/* One row per actor type supplies the draw offset and the initial scene and script. */
typedef struct SpriteOffset {
    s16           x;
    s16           y;
    AreaSceneSeed seed;
} SpriteOffset;

ASSERT_OFFSET(SpriteOffset, seed, 4);
ASSERT_SIZE(SpriteOffset, 8);

/* The setup callback table. */
extern u8*          g_AreaMyriaFightPaletteFrames[17];
/* The palette source bytes passed to the slot claim. */
extern u8*          g_AreaMyriaFightAltPaletteFrames[17];
/* The spark trail the spawn starts. */
extern u8           g_AreaMyriaFightDebrisSpawn[];
/* One sprite offset per actor type, indexed by SELF(Actor)->vars[3]. */
extern SpriteOffset g_AreaMyriaFightPartOffsets[];

/* D_801F43EC */
extern Callback g_AreaModeHandlers[];

/* The state update's fallback handler. */

#endif
