/* area109: one source file; the bytes show no boundary inside this image. */
#include "area109_13.h"

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(109);

static s32 Area_SwitchPatternState(void);

/* area109's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_SwitchPatternUpdate(void) {
    u8  step;
    u16 height;
    s32 shade;
    s32 row;
    s32 col;

    step = SELF(Actor)->header.step;
    if (step != Area_SwitchPatternState()) {
        SELF(Actor)->header.step      = Area_SwitchPatternState();
        height                        = g_AreaStepHeights[SELF(Actor)->header.step];
        COORD_INT(SELF(Actor)->pos.z) = height;
        shade                         = ((s16)height != -0x80) << 4;
        for (row = 3; row < 7; row++) {
            for (col = 0x42; col < 0x45; col++) {
                *(g_AreaCellCodes + row * AREA_MAP_BUNDLE->width + col) = shade;
            }
        }
    }
    g_AreaSceneMode = g_AreaStepModes[SELF(Actor)->header.step];
}

/* func_801F2D04 */
MATCH static s32 Area_SwitchPatternState(void) {
    s32 i;
    s32 flags;

    flags = 0;
    i     = 0;
    do {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, g_AreaSwitchPatternRows[i]) != 0) {
            flags |= 1 << i;
        }
        i++;
    } while (i < 3);
    return flags + 1;
}

/* func_801F2D78 */
MATCH s32 Area_SwitchHook(s32 cell_x, s32 cell_y) {
    s32 roll;
    u8* flag_id;

    if ((cell_x & BYTE_MASK) != 0x1C) {
        return 0;
    }
    if ((cell_y & BYTE_MASK) != 6) {
        return 0;
    }
    if (g_Game.members[0].facing != FACING_RIGHT) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    flag_id = g_AreaSwitchPatternRows;
    roll    = Area_SwitchPatternState() % 6;
    do {
        SYS_ClearFlag(g_SaveData.scene_event_flags, *flag_id);
        if (roll & 1) {
            SYS_SetFlag(g_SaveData.scene_event_flags, *flag_id);
        }
        flag_id += 1;
        roll >>= 1;
    } while ((sptr)flag_id < (sptr)(g_AreaSwitchPatternRows + 3));
    Scene_StartToggleLock(15);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x06));
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
    return 1;
}
