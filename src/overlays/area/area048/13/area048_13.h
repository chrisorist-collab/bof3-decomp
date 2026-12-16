#ifndef OVERLAY_WORLD01_AREA048_13_H
#define OVERLAY_WORLD01_AREA048_13_H

/* The world01/area048/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "platform/platform.h"

#define AREA_MOMO_TOWER_BEAM_COLOR_COUNT   4
#define AREA_MOMO_TOWER_LIGHT_FRAME_COUNT  4
#define AREA_MOMO_TOWER_LIGHT_GLOW_COUNT   4
#define AREA_MOMO_TOWER_EXITS_BYTES        132
#define AREA_MOMO_TOWER_TILE_RUNS_BYTES    112
#define AREA_MOMO_TOWER_SETUP_STREAM_BYTES 540

/* RGB colour triples for Momo's Tower beam barrier (3 bytes per beam color index). */
extern RGBU8    g_AreaMomoTowerBeamColors[AREA_MOMO_TOWER_BEAM_COLOR_COUNT];
/* D_801F4D68 */
extern Callback g_AreaModeHandlers[];
extern u8       D_801F4D78[];
extern u8       D_801F4D79[];
extern Callback g_AreaMomoTowerDoorStepHandlers[];
/* The vertex triplets the curtain projects: x, y and z bytes, four per quad. */
extern s8       g_AreaMomoTowerDoorQuadCorners[8][4][3];
#define AREA_DOOR_QUAD_COUNT 8
#define AREA_DOOR_MODE_COUNT 2

/* Two tile/palette words per door quad, indexed by the active mode bit. */
typedef struct AreaDoorTileVariants {
    u32 variants[AREA_DOOR_MODE_COUNT];
} AreaDoorTileVariants;

ASSERT_SIZE(AreaDoorTileVariants, 8);

/* The quad table the curtain walks: eight entries per variant, a word each. */
extern AreaDoorTileVariants g_AreaMomoTowerDoorQuadTiles[AREA_DOOR_QUAD_COUNT];

extern s8 g_AreaMomoTowerDoorQuadLayers[8][2][2];

extern Callback g_AreaMomoTowerLightColumnStepHandlers[];
extern u8       g_AreaMomoTowerLightUpFrames[AREA_MOMO_TOWER_LIGHT_FRAME_COUNT];
extern u8       g_AreaMomoTowerDimOutFrames[AREA_MOMO_TOWER_LIGHT_FRAME_COUNT];
extern u8       g_AreaMomoTowerFlickerFrames[AREA_MOMO_TOWER_LIGHT_FRAME_COUNT];
/* The ground patch tables Area_LightColumnDrawGlow samples by mode: cell x, cell y, height and radius. */
extern u8       g_AreaMomoTowerLightGlowCellsX[AREA_MOMO_TOWER_LIGHT_GLOW_COUNT];
extern u8       g_AreaMomoTowerLightGlowCellsY[AREA_MOMO_TOWER_LIGHT_GLOW_COUNT];
extern u8       g_AreaMomoTowerLightGlowHeights[AREA_MOMO_TOWER_LIGHT_GLOW_COUNT];
extern u8       g_AreaMomoTowerLightGlowRadii[AREA_MOMO_TOWER_LIGHT_GLOW_COUNT];

/* func_801F41F0 */
void Area_LightColumnCopyFrame(s32 page, s32 column);

/* func_801F3274 */
void Area_BeamBarrierDrawEnd(s32 x, s32 y, s16 radius, u16 angle);

/* Start the scripted move off the ledge: face `facing`, then take the high-ledge
 * route the event byte and the actor type pick. Every change must verify
 * Area_StartMoveDown and Area_StartMoveUp. */
static inline void Area_StartScriptedMove(u8 facing) {
    SELF(Actor)->direction = facing;
    g_ScriptState->steps   = D_8014686B * 4;
    if (g_ScriptState->steps != 0) {
        if (Actor_GetOwner() != 2) {
            Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
            g_ScriptState->flags |= 0x80;
        } else {
            Area_SetFacingOffsetX(SELF(Actor)->direction);
            g_AreaCameraHeightDelta = 0;
            g_ScriptState->flags |= 0x40;
        }
    }
    SELF(Actor)->vel.z            = 0;
    COORD_INT(SELF(Actor)->pos.z) = 1152;
}

void Area_BeamBarrierStart(void);
void Area_BeamBarrierOneBeam(void);
void Area_BeamBarrierTwoBeams(void);
void Area_ClearActor(void);
void Area_DoorPairShut(void);
void Area_DoorPairSwing(void);
void Area_DoorPairHold(void);
void Area_DoorPairSlide(void);
void Area_DoorPairOpen(void);
void Area_LightColumnStart(void);
void Area_LightColumnWaitLit(void);
void Area_LightColumnLightUp(void);
void Area_LightColumnLit(void);
void Area_LightColumnDimOut(void);
void Area_LightColumnFlicker(void);
/* func_801F4790 */
void Area_TowerAnswerConsole(void);
void Area_ToggleLightFlag(void);
void Area_LightCountBump(void);
void Area_StartMoveDown(void);
void Area_StartMoveUp(void);
void Area_PoseByLightCount(void);
void Area_LightCountReset(void);
void Area_PlayCellTypeSound(void);

#endif
