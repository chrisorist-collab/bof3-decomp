#include "engine/slus/slus.h"
#include "hooks/runtime.h"
#include "hooks/online.h"
#ifdef BOF3_GODOT_ONLINE
#define CAMERA_TARGET_X target_x
#define CAMERA_TARGET_Y target_y
#else
#define CAMERA_TARGET_X g_AreaScrollTargetX
#define CAMERA_TARGET_Y g_AreaScrollTargetY
#endif

/* Steps the field camera toward its scroll goal, wraps the tile origin when it passes 0x200 either way (each wrap calls one of the four edge refills), then rebuilds the rotation, view translation and projection matrix. */
/* func_801527E4 */
MATCH void Camera_Update(void) {
    SVECTOR view;
    VECTOR  trans;
    s32     dist;
    s32     value;
    s32     step_x;
    s32     step_y;
    s32     dir;
    s32     refilled;
#ifdef BOF3_GODOT_ONLINE
    s32 target_x=g_AreaScrollTargetX,target_y=g_AreaScrollTargetY;
    int bounded=Online_CameraTarget(&target_x,&target_y,0);
#endif

    refilled = 0;
    if (g_GameArea.area_id == AREA_ID_DESERT_OF_DEATH_MAP) {
        HOOK_FIELD_CAMERA_RESET();
        Area_DesertMapUpdateCamera();
        return;
    }
    /* FAKE: the block around the x step and one local for the x position, then the y distance: together they give both steps the retail register homes. */
    do {
        value = g_AreaCameraX;
        dist  = 0x800000 - ((value + 1) << 8) - (CAMERA_TARGET_X & ~0x7FFF);
        if (dist != 0) {
            g_AreaCameraMoving = 1;
            dir                = -1;
            if (dist > 0) {
                dir = 1;
            }
            step_x        = dir * g_AreaCameraSpeed;
#ifdef BOF3_GODOT_ONLINE
            if(bounded && abs(step_x*256)>abs(dist))step_x=dist/256;
#endif
            g_AreaCameraX = value + step_x;
            g_AreaTileRemainderX -= step_x;
            g_AreaTileRemainderY -= step_x;
        }
    } while (0);
    value = 0x800000 - (g_AreaCameraY << 8) - (CAMERA_TARGET_Y & ~0x7FFF);
    if (value != 0) {
        g_AreaCameraMoving = 1;
        dir                = -1;
        if (value > 0) {
            dir = 1;
        }
        step_y = dir * g_AreaCameraSpeed;
#ifdef BOF3_GODOT_ONLINE
        if(bounded && abs(step_y*256)>abs(value))step_y=value/256;
#endif
        g_AreaCameraY += step_y;
        g_AreaTileRemainderX += step_y;
        g_AreaTileRemainderY -= step_y;
    }
    if (g_AreaCameraMoving != 0) {
        #ifdef BOF3_GODOT_ONLINE
        if(!bounded)
#endif
        {
            g_AreaCameraHeight += g_AreaCameraHeightDelta;
            if (g_AreaMapBundle.scroll == 0) {
                g_AreaTileRemainderY -= g_AreaCameraHeightDelta * 2;
            }
        }
        g_AreaCameraRefreshCount = 2;
        dir                      = ((0x800000 - ((g_AreaCameraX + 1) << 8) - (CAMERA_TARGET_X & ~0x7FFF)) |
                                    (0x800000 - (g_AreaCameraY << 8) - (CAMERA_TARGET_Y & ~0x7FFF)));
        if (dir == 0) {
            g_AreaCameraMoving = 0;
        }
    }
#ifdef BOF3_GODOT_ONLINE
    if(bounded){
        s16 height;
        if(Online_CameraHeight(&height)&&height!=g_AreaCameraHeight)Area_ScrollAdvance(height);
    }
    Online_CameraReceipt();
#endif
    if ((s16)g_AreaTileRemainderX >= 0x200) {
        Area_CellLoadColumnNext();
        refilled                 = 1;
        g_AreaCameraRefreshCount = 2;
        g_AreaTileRemainderX -= 0x200;
    }
    if ((s16)g_AreaTileRemainderX < -0x1FF) {
        Area_CellLoadColumnPrev();
        refilled                 = 1;
        g_AreaCameraRefreshCount = 2;
        g_AreaTileRemainderX += 0x200;
    }
    if ((s16)g_AreaTileRemainderY >= 0x200) {
        Area_CellLoadRowsNext();
        refilled                 = 1;
        g_AreaCameraRefreshCount = 2;
        g_AreaTileRemainderY -= 0x200;
    }
    if ((s16)g_AreaTileRemainderY < -0x1FF) {
        Area_CellLoadRowsPrev();
        refilled                 = 1;
        g_AreaCameraRefreshCount = 2;
        g_AreaTileRemainderY += 0x200;
    }
    if (refilled != 0) {
        Area_CellIndex();
    }
    if (g_AreaCameraAngle.vx != g_AreaPreviousCameraAngle.vx || g_AreaCameraAngle.vy != g_AreaPreviousCameraAngle.vy ||
        g_AreaCameraAngle.vz != g_AreaPreviousCameraAngle.vz) {
        g_AreaCameraRefreshCount  = 3;
        g_AreaPreviousCameraAngle = g_AreaCameraAngle;
    }
    HOOK_FIELD_CAMERA(g_FrameCount, g_GameArea.area_id, g_AreaSceneMode, g_AreaCamera, g_AreaCameraOffsetX,
                      g_AreaCameraOffsetY, g_AreaCameraOffsetZ);
    RotMatrix(&g_AreaCameraAngle, &g_CameraMatrix);
    setVector(&view, (u32)g_AreaCameraX >> 1, g_AreaCameraY >> 1, (u32)g_AreaCameraHeight >> 1);
    ApplyMatrix(&g_CameraMatrix, &view, &trans);
    g_CameraMatrix.t[0] = trans.vx + g_AreaCameraOffsetX;
    g_CameraMatrix.t[1] = trans.vy + g_AreaCameraOffsetY;
    g_CameraMatrix.t[2] = trans.vz + g_AreaCameraOffsetZ + 0x1194;
    SetRotMatrix(&g_CameraMatrix);
    SetTransMatrix(&g_CameraMatrix);
    if (g_AreaCameraRefreshCount != 0) {
        Area_CellDrawRing();
        g_AreaCameraRefreshCount -= 1;
    }
}
