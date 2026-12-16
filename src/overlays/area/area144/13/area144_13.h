#ifndef OVERLAY_WORLD03_AREA144_13_H
#define OVERLAY_WORLD03_AREA144_13_H

/* The world03/area144/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

#define AREA144_PANES_MODE_COUNT      9
#define AREA144_LIGHT_POINT_COUNT     5
#define AREA144_PANE_POINT_COUNT      14
#define AREA144_PANE_SOUND_SLOTS      4
#define AREA144_EXITS_STREAM_BYTES    1096
#define AREA144_SCRIPT_COUNT          15
#define AREA144_SCRIPT14_STREAM_BYTES 1304
#define AREA144_SCRIPT14_COUNT        30
#define AREA144_CAMERA_SCRIPT_BYTES   44
#define AREA144_CAMERA_SCRIPT_COUNT   2
#define AREA144_SETUP_CHAIN0_BYTES    32
#define AREA144_SETUP_LIST_COUNT      1
#define AREA144_AREA_SCRIPT_COUNT     9

/* The flag that gates the camera step. */
/* The state handler tables the dispatchers index. */
/* D_801F3E68 */
extern PORT(const) Callback g_AreaDragnierPanesModeHandlers[AREA144_PANES_MODE_COUNT];
/* The palette-dirty byte the setup step clears. */
extern u8 g_DragnierElderPaneSoundIndex;

/* The palette row clear the setup step enters. */

/* Draws one rising record of AREA_WORK as three semi-transparent triangles. */

/* Projects the 14 points, then steps and draws the six records at AREA_WORK; nonzero while any is active. */

/* One of the six rising light records at AREA_WORK: five projected points, a colour and its step state. */
typedef struct LightRow {
    /* 0x00 */ DVECTOR* points[AREA144_LIGHT_POINT_COUNT];
    /* 0x14 */ RGBU8    color;
    /* 0x17 */ u8       step;
    /* 0x18 */ u8       active;
    /* 0x19 */ u8       timer;
    /* 0x1A */ u8       script; /* the script the record selects ten frames into its first fade */
    /* 0x1B */ u8       layer;
} LightRow;

ASSERT_PSX_OFFSET(LightRow, color, 0x14);
ASSERT_PSX_SIZE(LightRow, 0x1C);

#define LIGHT_ROW_COUNT 6

#define g_LightRows     AREA_WORK_AS(LightRow)
/* The 14 projected points of g_DragnierPanePoints, after the six rows. */
#define g_LightPoints   ((DVECTOR*)(AREA_WORK_AS(u8) + LIGHT_ROW_COUNT * sizeof(LightRow)))

/* The 14 3D pane corners and midpoints projected each frame into g_LightPoints. */
extern VECTOR g_DragnierPanePoints[AREA144_PANE_POINT_COUNT];
/* The sound effect ids the rising light panes play in turn. */
extern u16    g_DragnierPaneSounds[AREA144_PANE_SOUND_SLOTS];

void Area_DragnierStart(void);
void Area_DragnierFadeWhenSettled(void);
void Area_DragnierWaitPanes(void);
void Area_DragnierRestoreDrawFlags(void);
void Area_AdvanceMode(void);
void Area_DragnierAdvanceMode5(void);
void Area_DragnierAdvanceMode6(void);
void Area_DragnierAdvanceMode7(void);
/* func_801F2DF0 */
void Area_DragnierEndPanes(void);
void Area_PickSceneScript(void);
/* func_801F3A20 */
void Area_DragnierWalkToY29Half(void);
/* func_801F3AB4 */
void Area_DragnierSkipIfThirdIsRei(void);
/* func_801F3AEC */
void Area_DragnierSkipIfThirdIsGarr(void);
/* func_801F3B24 */
void Area_DragnierWalkToY28LockScroll(void);
/* func_801F3BAC */
void Area_DragnierSpawnEffect85(void);
/* func_801F3C78 */
void Area_DragnierSnapPartyAndScroll(void);
void Area_AnswerPickScript(void);
void Area_AnswerDropIn(void);

#endif
