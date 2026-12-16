#ifndef OVERLAY_WORLD04_AREA198_13_H
#define OVERLAY_WORLD04_AREA198_13_H

/* The world04/area198/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA198_MYRIA_FIGHT_FADE_STEP_HANDLERS_COUNT 3
#define AREA198_MYRIA_FIGHT_DESCEND_SCRIPT_IDS_BYTES 4
#define AREA198_MYRIA_FIGHT_SHAKE_OFFSETS_BYTES      16
#define AREA198_MYRIA_FIGHT_PALETTE_FRAMES_COUNT     17
#define AREA198_MYRIA_FIGHT_ALT_PALETTE_FRAMES_COUNT 17
#define AREA198_MYRIA_FIGHT_DEBRIS_SPAWN_BYTES       20
#define AREA198_MYRIA_FIGHT_PART_OFFSETS_COUNT       3
#define AREA198_MODE_HANDLERS_COUNT                  2

/* The scenario state byte the update gates on. */
/* The global state byte this entry tests. */
/* The object pointer whose palette field this entry updates. */

/* The current map row in the field-loader table. */
/* The scratchpad work pointer the palette pass reads. */
/* The state handler banks the step dispatchers index. */
/* D_801F3DFC */
extern PORT(const) Callback g_AreaMyriaFightFadeStepHandlers[AREA198_MYRIA_FIGHT_FADE_STEP_HANDLERS_COUNT];
/* The script steps the scene entry starts, one per count phase. */
extern u8 g_AreaMyriaFightDescendScriptIds[AREA198_MYRIA_FIGHT_DESCEND_SCRIPT_IDS_BYTES];
extern s8 g_AreaMyriaFightShakeOffsets[AREA198_MYRIA_FIGHT_SHAKE_OFFSETS_BYTES];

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
extern u8*          g_AreaMyriaFightPaletteFrames[AREA198_MYRIA_FIGHT_PALETTE_FRAMES_COUNT];
/* The palette source bytes passed to the slot claim. */
extern u8*          g_AreaMyriaFightAltPaletteFrames[AREA198_MYRIA_FIGHT_ALT_PALETTE_FRAMES_COUNT];
/* The spark trail the spawn starts. */
extern u8           g_AreaMyriaFightDebrisSpawn[AREA198_MYRIA_FIGHT_DEBRIS_SPAWN_BYTES];
/* One sprite offset per actor type, indexed by SELF(Actor)->vars[3]. */
extern SpriteOffset g_AreaMyriaFightPartOffsets[AREA198_MYRIA_FIGHT_PART_OFFSETS_COUNT];

/* D_801F43EC */
extern PORT(const) Callback g_AreaModeHandlers[AREA198_MODE_HANDLERS_COUNT];

/* The state update's fallback handler. */

#endif
