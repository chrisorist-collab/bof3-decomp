/* area107: one source file; the bytes show no boundary inside this image. */
#include "area107_13.h"

#define AREA107_EXITS_BYTES        60
#define AREA107_SETUP_STREAM_BYTES 40
#define AREA107_SCRIPTS_COUNT      1

/* area107's code in link order: one translation unit for the whole .text run. */
/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2C48 */
MATCH static void Area_WaitForBattle(void) {
    Actor* state;

    if (g_GameRequest == GAME_REQUEST_BATTLE) {
        state              = SELF(Actor);
        state->header.mode = 1;
    }
}

/* func_801F2C74 */
MATCH static void Area_CheckBattleCount(void) {
    if (g_GameRequest != GAME_REQUEST_BATTLE) {
        if (g_SaveData.battle_count % 5 != 0) {
            SELF(Actor)->header.mode = 0;
        } else {
            Game_SetScriptActive();
            SELF(Actor)->header.mode = 2;
        }
    }
}

/* func_801F2CF0 */
MATCH static void Area_WaitInputToggleTide(void) {
    if (g_PadStates[0].held != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SYS_ToggleFlag(g_SaveData.scene_event_flags, 79);
        SELF(Actor)->timer       = 60;
        SELF(Actor)->header.mode = 3;
    }
}

/* func_801F2D4C */
MATCH static void Area_TidalQuakeStep(void) {
    Actor* work;
    s32    timer;
    s8     step;

    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (!(timer & BYTE_MASK)) {
        UI_MessageStartArea(MSG_AREA107_TIDE_LEVEL_CHANGED);
        work              = SELF(Actor);
        g_GameRequest     = GAME_REQUEST_MESSAGE;
        work->header.mode = 4;
    } else {
        step                     = g_AreaTidalQuakeShakeOffsets[SELF(Actor)->timer & 0x3];
        g_AreaCameraRefreshCount = 2;
        g_AreaCameraOffsetY += step * 4;
    }
}

/* func_801F2DFC */
MATCH static void Area_EndMessage(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        Game_ClearScriptActive();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SELF(Actor)->header.mode = 0;
    }
}

/* D_801F2E44 */
PORT(const)
Callback g_AreaModeHandlers[AREA107_MODE_HANDLERS_COUNT] = {
    Area_WaitForBattle, Area_CheckBattleCount, Area_WaitInputToggleTide, Area_TidalQuakeStep, Area_EndMessage};

/* D_801F2E58 */
u8       g_AreaTidalQuakeShakeOffsets[AREA107_TIDAL_QUAKE_SHAKE_OFFSETS_BYTES] = {0x00, 0x01, 0x00, 0xFF};
/* D_801F2E5C */
u8       g_AreaExits[AREA107_EXITS_BYTES] = {0x36, 0x26, 0x6A, 0x00, 0x80, 0x12, 0x00, 0x06, 0x00, 0x02, 0x05, 0x00,
                                             0x2A, 0x2C, 0x6A, 0x00, 0x00, 0x06, 0x80, 0x0C, 0x01, 0x02, 0x03, 0x00,
                                             0x27, 0x3D, 0x6A, 0x00, 0x00, 0x05, 0x80, 0x1E, 0x01, 0x02, 0x03, 0x00,
                                             0x3E, 0x34, 0x6A, 0x00, 0x00, 0x11, 0x80, 0x17, 0x01, 0x02, 0x03, 0x00,
                                             0x3E, 0x4B, 0x6A, 0x00, 0x00, 0x1A, 0x80, 0x2B, 0x01, 0x02, 0x03, 0x00};
/* D_801F2E98 */
u8       g_AreaSetupStream[AREA107_SETUP_STREAM_BYTES] = {0xF0, 0x08, 0x00, 0xE0, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                          0xFE, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x24, 0x00, 0x09, 0x56,
                                                          0x1E, 0x00, 0x00, 0x00, 0x90, 0x00, 0x55, 0x00, 0x00, 0x23,
                                                          0x00, 0x70, 0x58, 0x12, 0x03, 0x00, 0x00, 0xFF, 0x00, 0x00};
/* D_801F2EC0 */
u8*      g_AreaScripts[AREA107_SCRIPTS_COUNT]          = {(u8*)g_AreaScripts};
/* g_AreaLoad */
AreaLoad g_AreaLoad                                    = {g_AreaSetupStream,
                                                          NULL,
                                                          (u8*)&g_AreaLoad,
                                                          NULL,
                                                          (u8*)g_AreaScripts,
                                                          NULL,
                                                          NULL,
                                                          NULL,
                                                          g_AreaExits,
                                                          NULL,
                                                          NULL,
                                                          NULL,
                                                          4,
                                                          0,
                                                          0,
                                                          0,
                                                          NULL,
                                                          NULL,
                                                          NULL,
                                                          NULL};
