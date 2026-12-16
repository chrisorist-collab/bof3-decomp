#ifndef OVERLAY_WORLD03_AREA120_13_H
#define OVERLAY_WORLD03_AREA120_13_H

/* The world03/area120/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "battle/records.h"

enum {
    AREA120_SPARK_MODE_COUNT       = 4,
    AREA120_TILE_MODE_COUNT        = 5,
    AREA120_PULSE_STEP_COUNT       = 7,
    AREA120_PULSE_CELL_COUNT       = 2,
    AREA120_EXIT_BYTES             = 132,
    AREA120_SETUP_STREAM_BYTES     = 504,
    AREA120_SCRIPT_STREAM_BYTES    = 452,
    AREA120_SCRIPT_COUNT           = 7,
    AREA120_SCRIPTS14_STREAM_BYTES = 1472,
    AREA120_SCRIPTS14_COUNT        = 29,
    AREA120_CAMERA_STREAM_BYTES    = 32,
    AREA120_CAMERA_SCRIPT_COUNT    = 2,
    AREA120_SETUP_CHAIN_BYTES      = 28,
    AREA120_SETUP_LIST_COUNT       = 2,
    AREA120_STEP_COUNT             = 3,
    AREA120_TILE_HEIGHT_COUNT      = 80,
    AREA120_TAIL_PAD_HALVES        = 2,
};

/* D_801F43B8 */
extern RectU16 g_AreaCliffGaistImageRect;
/* D_801F43C0 */
extern PORT(const) Callback g_AreaCliffGaistSparkModeHandlers[AREA120_SPARK_MODE_COUNT];
/* D_801F43D0 */
extern PORT(const) Callback g_AreaCliffGaistTileModeHandlers[AREA120_TILE_MODE_COUNT];

/* The captured image is 80 x 72 pixels (0x2D00 bytes of work memory). */
#define AREA_GAIST_PIXELS 80 * 72
#define AREA_GAIST_SPARKS AREA_WORK_AS(AreaEffect)

extern u8 g_AreaCliffGaistSparkSideToggle;
extern PORT(const) Callback g_AreaCliffGaistPulseStepHandlers[AREA120_PULSE_STEP_COUNT];

/* D_801F4FD4 */
extern u16 g_AreaCliffGaistRiseTileCount;

/* The work window's effects: a byte table of 0x1C-byte records. */
#define AREA_EFFECT_COUNT  0x100
#define AREA_EFFECT_STRIDE 0x1C

/* One field effect record the steps animate: its active, timer and
 * state bytes, then the 16.16 position the steps move. */
typedef struct AreaEffect {
    u8  active; /* 0x00 nonzero while the record is in use */
    u8  timer;  /* 0x01 counts down to the next state */
    u8  state;  /* 0x02 step index */
    u8  side;   /* 0x03 selects the direction */
    s32 speed;  /* 0x04 16.16 speed */
    u16 angle;  /* 0x08 direction, 0x1000 per turn */
    u16 pad_0A; /* 0x0A */
    s32 x;      /* 0x0C 16.16 x */
    s32 z;      /* 0x10 16.16 z */
    s32 y;      /* 0x14 16.16 y */
    s32 pad_18; /* 0x18 */
} AreaEffect;

ASSERT_OFFSET(AreaEffect, active, 0x00);
ASSERT_OFFSET(AreaEffect, timer, 0x01);
ASSERT_OFFSET(AreaEffect, state, 0x02);
ASSERT_OFFSET(AreaEffect, side, 0x03);
ASSERT_OFFSET(AreaEffect, speed, 0x04);
ASSERT_OFFSET(AreaEffect, angle, 0x08);
ASSERT_OFFSET(AreaEffect, x, 0x0C);
ASSERT_OFFSET(AreaEffect, z, 0x10);
ASSERT_OFFSET(AreaEffect, y, 0x14);
ASSERT_SIZE(AreaEffect, AREA_EFFECT_STRIDE);

/* One rising tile in the area work window: a screen position, a growth step clipped by
 * the height table, and an RGB555 colour the state nibble brightens. */
typedef struct AreaRiseTile {
    u8  flags; /* 0x00 bit 0 active, bits 4-7 state */
    u8  timer; /* 0x01 counts down to the next state */
    u16 color; /* 0x02 RGB555 */
    u16 x;     /* 0x04 */
    u16 y;     /* 0x06 */
    u16 step;  /* 0x08 grows by 2 each frame */
    s16 limit; /* 0x0A index into D_801F4F34 */
} AreaRiseTile;

ASSERT_OFFSET(AreaRiseTile, timer, 0x01);
ASSERT_OFFSET(AreaRiseTile, color, 0x02);
ASSERT_OFFSET(AreaRiseTile, x, 0x04);
ASSERT_OFFSET(AreaRiseTile, y, 0x06);
ASSERT_OFFSET(AreaRiseTile, step, 0x08);
ASSERT_OFFSET(AreaRiseTile, limit, 0x0A);
ASSERT_SIZE(AreaRiseTile, 0x0C);

/* The height limit of each rising tile, by the row's limit index. */
/* D_801F4F34 */
extern s16 g_AreaCliffGaistTileHeightLimits[AREA120_TILE_HEIGHT_COUNT];

/* g_GameMode and the byte after it, read as one word. */
FAKE_ALIAS_DECL(u32 g_GameEntryStateWord);
#define AREA120_GAIST_PULSE_STATE_BYTES (AREA120_PULSE_CELL_COUNT * sizeof(EnemyBattler))
extern u8    D_801EB748[AREA120_GAIST_PULSE_STATE_BYTES];
/* D_801F4404 */
extern Cell2 g_AreaCliffGaistPulseCells[AREA120_PULSE_CELL_COUNT];

void Area_GaistSparksStart(void);
void Area_GaistSparksGather(void);
void Area_GaistSparksWait(void);
/* func_801F2DB0 */
void Area_GaistSparksClear(void);
void Area_GaistTilesCapture(void);
/* func_801F2F84 */
void Area_GaistTilesReadImage(void);
void Area_GaistTilesScatter(void);
/* func_801F3224 */
void Area_GaistTilesActivate(void);
void Area_GaistTilesFall(void);
void Area_GaistPulsePlace(void);
void Area_GaistPulseWaitBattle(void);
/* func_801F3B84 */
void Area_GaistPulseTrackBattle(void);
/* func_801F3D14 */
void Area_GaistPulseFadeOut(void);
/* func_801F3D94 */
void Area_GaistPulseFlare(void);
void Area_GaistPulseStep(void);
/* func_801F3E7C */
void Area_GaistPulseRecoil(void);
void Area_AnswerPickScript(void);
void Area_AnswerGaistScript(void);
void Area_AnswerTakeYourTime(void);

#endif
