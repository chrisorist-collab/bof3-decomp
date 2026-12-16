#ifndef OVERLAY_WORLD01_AREA044_13_H
#define OVERLAY_WORLD01_AREA044_13_H

/* The world01/area044/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

enum {
    AREA044_PLATFORM_CELL_COUNT = 4,
    AREA044_SWITCH_COUNT        = 4,
};

/* Switch cell, required facing, toggled scene-event flag, and next scene-event mode for Momo's Tower platforms. */
typedef struct Area044SwitchTrigger {
    u8 x;
    u8 y;
    u8 facing;
    u8 flag;
    u8 scene_mode;
} Area044SwitchTrigger;

ASSERT_SIZE(Area044SwitchTrigger, 0x5);

/* D_801F3FB4 */
extern Cell2                g_AreaMomoTowerPlatform0Cells[AREA044_PLATFORM_CELL_COUNT];
/* D_801F3FBC */
extern Cell2                g_AreaMomoTowerPlatform1Cells[AREA044_PLATFORM_CELL_COUNT];
/* D_801F3FC4 */
extern Area044SwitchTrigger g_AreaMomoTowerSwitchTriggers[AREA044_SWITCH_COUNT];

/* func_801F2DF4 */
void Area_MomoTowerUpdatePlatformCells(void);
/* func_801F318C */
void Area_MomoTowerSlidePlatform(u8 facing, u8 actor_index);
/* func_801F33A8 */
s32  Area_MomoTowerTryTriggerSwitch(s32 x, s32 y);
/* func_801F34A0 */
void Area_MomoTowerRunSwitchAScene(void);
/* func_801F3740 */
void Area_MomoTowerRunSwitchBScene(void);

#endif
