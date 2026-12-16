/* area139: code that recurs in other area overlays. */
#include "area139_13.h"

#define AREA139_EXITS_BYTES        192
#define AREA139_SETUP_STREAM_BYTES 104
#define AREA139_SCRIPT0_BYTES      8
#define AREA139_SCRIPT_COUNT       1
#define AREA139_AREA_SCRIPT_COUNT  1

/* func_801F42F4 */
MATCH void Area_SetFlagForMomoLeader(void) {
    Actor* work;

    work = g_CurrentActor;
    work->interaction_flags &= 0xFE;
    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 77);
        Area_CellSetPalette(4, 13);
        SELF(Actor)->header.flags = 0;
    }
}

/* Sets the flag bit of the trigger record that matches the two cell coordinates and queues its cue. */
/* func_801F4364 */
MATCH s32 Area_FactoryOutsideCellHook(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;

    i = 0;
    x &= BYTE_MASK;
    y &= BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i < 2; i++, off += 4) {
        if (x == g_AreaFactoryOutsideCellTriggers[off] && y == g_AreaFactoryOutsideCellTriggers[off + 1] &&
            (g_AreaFactoryOutsideCellTriggers[off + 2] & 0xF) == *mode) {
            break;
        }
    }
    if (i == 2) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, g_AreaFactoryOutsideCellTriggers[i * 4 + 3]);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    return 1;
}

/* D_801F442C */
RGBU8 g_AreaFactoryOutsideRibbonColors[AREA139_RIBBON_COLOR_COUNT] ALIGNED(4) = {
    {128, 128, 0}
};

/* D_801F4430 */
PORT(const)
Callback g_AreaModeHandlers[AREA139_MODE_HANDLER_COUNT] = {Area_LineEffectStart, Area_LineEffectAlongZ,
                                                           Area_LineEffectAlongX, Area_LineEffectWatch};

/* D_801F4440 */
u8 g_AreaFactoryOutsideDoorRows[AREA139_DOOR_ROW_COUNT] = {10, 11, 12, 13};

/* D_801F4444 */
u8 g_AreaFactoryOutsideDoorColumns[AREA139_DOOR_COLUMN_COUNT] = {62, 63, 64, 65};

/* D_801F4448 */
PORT(const)
Callback g_AreaStepHandlers[AREA139_STEP_HANDLER_COUNT] = {Area_FactoryOutsideDoorStart, Area_ActorAdvanceWhenPartyNear,
                                                           Area_SlideScreenOffBottom, Area_ActorAdvanceWhenPartyAway,
                                                           Area_SlideScreenUp};

/* D_801F445C */
u8 g_AreaFactoryOutsideDoorSpawns[AREA139_DOOR_SPAWNS_BYTES] = {128, 255, 128, 255, 50, 1, 50, 1, 88, 11, 63, 64};

u8 g_AreaExits[AREA139_EXITS_BYTES] = {
    87, 44, 138, 0, 0,   31, 128, 16, 1, 2, 3, 0, 71, 6,  138, 0, 0,   44, 128, 11, 1, 2, 3, 0,
    66, 2,  139, 0, 0,   34, 128, 70, 1, 2, 7, 0, 35, 70, 139, 0, 0,   67, 128, 2,  1, 2, 3, 0,
    46, 9,  139, 0, 0,   96, 128, 16, 1, 2, 7, 0, 97, 16, 139, 0, 0,   47, 128, 9,  1, 2, 3, 0,
    25, 19, 139, 0, 128, 68, 0,   72, 0, 2, 1, 0, 68, 73, 139, 0, 128, 25, 0,   20, 0, 2, 5, 0,
    58, 75, 139, 0, 0,   75, 128, 33, 1, 2, 7, 0, 76, 33, 139, 0, 0,   60, 128, 75, 1, 2, 3, 0,
    4,  13, 139, 0, 0,   13, 128, 72, 1, 2, 7, 0, 14, 72, 139, 0, 0,   5,  128, 13, 1, 2, 3, 0,
    90, 7,  139, 0, 128, 34, 0,   6,  0, 2, 5, 0, 34, 5,  139, 0, 128, 90, 0,   6,  0, 2, 1, 0,
    88, 11, 140, 0, 0,   12, 128, 70, 1, 2, 7, 0, 63, 64, 140, 0, 128, 93, 0,   38, 0, 2, 1, 0};

u8 g_AreaSetupStream[AREA139_SETUP_STREAM_BYTES] = {
    240, 8,   0,   241, 12,  77, 0, 0,  24,  0,   3,  3,  0, 4, 1,  13, 4,   2,   0,  9, 255, 255, 0,   254, 254, 240,
    8,   2,   224, 111, 0,   0,  0, 0,  0,   224, 24, 0,  0, 0, 1,  39, 254, 240, 8,  3, 224, 111, 0,   0,   0,   0,
    0,   224, 24,  0,   1,   0,  0, 39, 254, 144, 0,  79, 0, 0, 40, 0,  76,  120, 14, 0, 0,   1,   144, 0,   75,  0,
    5,   32,  5,   9,   121, 61, 1, 0,  0,   144, 0,  75, 0, 0, 8,  0,  71,  153, 51, 1, 0,   0,   255, 0,   0,   0};

u8 g_AreaScript0[AREA139_SCRIPT0_BYTES] = {244, 1, 0, 0, 202, 0, 255, 0};

u8* g_AreaScripts[AREA139_SCRIPT_COUNT] = {g_AreaScript0};

PORT(const) Callback g_AreaAreaScripts[AREA139_AREA_SCRIPT_COUNT] = {Area_SetFlagForMomoLeader};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       15,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F45E4 */
u8 g_AreaFactoryOutsideCellTriggers[AREA139_CELL_TRIGGER_BYTES] = {90, 10, 1, 92, 62, 66, 7, 93};
