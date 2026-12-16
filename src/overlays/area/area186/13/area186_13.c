/* area186: one source file; the bytes show no boundary inside this image. */
#include "area186_13.h"

#define AREA186_EXITS_BYTES           12
#define AREA186_SETUP_STREAM_BYTES    16
#define AREA186_SCRIPT_0_BYTES        4
#define AREA186_SCRIPT_1_BYTES        16
#define AREA186_SCRIPT_2_BYTES        16
#define AREA186_SCRIPTS_COUNT         3
#define AREA186_SCRIPT_14_0_BYTES     4
#define AREA186_SCRIPT_14_1_BYTES     8
#define AREA186_SCRIPT_14_2_BYTES     8
#define AREA186_SCRIPT_14_3_BYTES     8
#define AREA186_SCRIPTS_14_COUNT      4
#define AREA186_CAMERA_SCRIPT_0_BYTES 20
#define AREA186_CAMERA_SCRIPT_1_BYTES 20
#define AREA186_CAMERA_SCRIPTS_COUNT  2
#define AREA186_DEF_TARGET_0_COUNT    70
#define AREA186_DEF_ROWS_COUNT        1
#define AREA186_ROUTE_POINTS_BYTES    20

/* area186's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_RunLoopElevatorEvent(void) {
    u16 count;
    s8* step = &g_SaveData.scene_event.step;

    switch (*step) {
        case 0:
            if (g_AreaCameraY == 0x4400) {
                s32* target = &g_AreaScrollTargetY;
                s32* focus  = &g_AreaFocus.y.fixed;
                s32* party  = &g_PartyPos.y.fixed;

                g_AreaCameraY = 0x6200;
                g_AreaTileOriginY -= 0x1E;
                *target -= 0x1E0000;
                *focus -= 0x1E0000;
                *party -= 0x1E0000;
                Area_CellRefreshGrid();
            }
            count = g_SaveData.scene_event_timer;
            count--;
            g_SaveData.scene_event_timer = count;
            if (count == 0) {
                g_ScriptVars[3]              = 0x1C;
                g_SaveData.scene_event_timer = 15;
                *step                        = 1;
            }
            break;
        case 1:
            count = g_SaveData.scene_event_timer;
            count--;
            g_SaveData.scene_event_timer = count;
            if (count == 0) {
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_AFTER_SAMPLES, 0x120000, 0x460000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_SaveData.scene_event.mode = 0;
                *step                       = 0;
            }
            break;
        case 10:
            if (g_AreaCameraY == 0x6C00) {
                s32* target = &g_AreaScrollTargetY;
                s32* focus  = &g_AreaFocus.y.fixed;
                s32* party  = &g_PartyPos.y.fixed;

                g_AreaCameraY = 0x4E00;
                g_AreaTileOriginY += 0x1E;
                *target += 0x1E0000;
                *focus += 0x1E0000;
                *party += 0x1E0000;
                Area_CellRefreshGrid();
            }
            count = g_SaveData.scene_event_timer;
            count--;
            g_SaveData.scene_event_timer = count;
            if (count == 0) {
                g_ScriptVars[3]              = 0x1C;
                g_SaveData.scene_event_timer = 15;
                *step                        = 11;
            }
            break;
        case 11:
            count = g_SaveData.scene_event_timer;
            count--;
            g_SaveData.scene_event_timer = count;
            if (count == 0) {
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_AFTER_SAMPLES, 0x310000, 0x600000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_SaveData.scene_event.mode = 0;
                *step                       = 0;
            }
            break;
    }
}

/* func_801F2E58 */
MATCH static void Area_StartLoopElevator(s32 state) {
    s32 mode;

    g_AreaCameraAngle.vx = 256;
    g_AreaCameraOffsetZ  = 0x100;
    g_AreaCameraAngle.vz = 0;
    g_AreaCameraAngle.vy = 0;
    mode                 = 1;
    if ((u8)state == 0) {
        g_PartyActors[0].pos.x.fixed  = TO_COORD(4) + COORD_HALF;
        g_AreaFocus.y.fixed           = TO_COORD(10);
        g_PartyActors[0].script_index = 1;
        mode                          = 0;
    } else {
        g_PartyActors[0].pos.x.fixed  = TO_COORD(4) + COORD_HALF;
        g_AreaFocus.y.fixed           = TO_COORD(100);
        g_PartyActors[0].script_index = 2;
    }
    Area_ScrollStartRoute(mode);
    g_SaveData.scene_event_timer = 150;
    g_SaveData.scene_event.mode  = 0x27;
    g_SaveData.scene_event.step  = state;
}

/* func_801F2F24 */
MATCH void Area_LoopElevatorCheckTrigger(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 88)) {
        if (g_GameLastCellType == 1) {
            Area_StartLoopElevator(0xA);
        } else if (g_GameLastCellType == 2) {
            Area_StartLoopElevator(0);
        }
    }
}

u8 g_AreaExits[AREA186_EXITS_BYTES] = {9, 8, 23, 0, 0, 74, 128, 65, 0, 1, 7, 0};

u8 g_AreaSetupStream[AREA186_SETUP_STREAM_BYTES] = {181, 0, 18, 0, 67, 4, 4, 0, 128, 0, 0, 0, 255, 255, 255, 0};

u8 g_AreaScript0[AREA186_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA186_SCRIPT_1_BYTES] = {214, 212, 12, 0, 0, 0, 2, 0, 0, 242, 5, 100, 1, 255, 253, 0};

u8 g_AreaScript2[AREA186_SCRIPT_2_BYTES] = {214, 212, 12, 0, 0, 0, 2, 0, 0, 242, 1, 100, 1, 255, 253, 255};

u8* g_AreaScripts[AREA186_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2};

u8 g_AreaScript14_0[AREA186_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA186_SCRIPT_14_1_BYTES] = {248, 7, 0, 0, 1, 56, 255, 0};

u8 g_AreaScript14_2[AREA186_SCRIPT_14_2_BYTES] = {248, 7, 0, 1, 1, 56, 255, 0};

u8 g_AreaScript14_3[AREA186_SCRIPT_14_3_BYTES] = {248, 7, 0, 2, 1, 56, 255, 0};

u8* g_AreaScripts14[AREA186_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3};

u8 g_AreaCameraScript0[AREA186_CAMERA_SCRIPT_0_BYTES] = {232, 4,  10, 0,  4, 28, 6, 64, 2, 64,
                                                         1,   10, 1,  57, 1, 64, 0, 10, 2, 239};

u8 g_AreaCameraScript1[AREA186_CAMERA_SCRIPT_1_BYTES] = {232, 4,  10, 0,  4, 28, 6, 64, 2, 64,
                                                         1,   10, 1,  25, 1, 64, 0, 10, 2, 239};

u8* g_AreaCameraScripts[AREA186_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1};

PanelPiece g_AreaDefTarget0[AREA186_DEF_TARGET_0_COUNT] = {
    {3,
     {{-32, -96, -416}, {-32, -144, -416}, {32, -96, -416}, {32, -144, -416}},
     {0, 0, -ONE},
     {0xAACC, 0xA5CC, 0xAAD4, 0xA5D4}                                                                                               },
    {3,
     {{-64, -176, -384}, {64, -176, -384}, {-32, -144, -416}, {32, -144, -416}},
     {0, -2120, -3504},
     {0xA0C7, 0xA0D8, 0xA5CC, 0xA5D4}                                                                                               },
    {3,
     {{-64, -64, -384}, {-64, -176, -384}, {-32, -96, -416}, {-32, -144, -416}},
     {-2285, 0, -3399},
     {0xB0C7, 0xA0C7, 0xAACC, 0xA5CC}                                                                                               },
    {3,
     {{64, -64, -384}, {32, -96, -416}, {64, -176, -384}, {32, -144, -416}},
     {2285, 0, -3399},
     {0xB0D8, 0xAAD4, 0xA0D8, 0xA5D4}                                                                                               },
    {3,
     {{64, -64, -384}, {-64, -64, -384}, {32, -96, -416}, {-32, -96, -416}},
     {0, 2120, -3504},
     {0xB0D8, 0xB0C7, 0xAAD4, 0xAACC}                                                                                               },
    {3,
     {{-176, -144, -128}, {-176, -176, -128}, {-176, -144, -240}, {-176, -176, -240}},
     {-ONE, 0, 0},
     {0xC7B0, 0xC7B7, 0xB3B0, 0xB3B7}                                                                                               },
    {3,
     {{-176, -144, -368}, {-176, -144, -240}, {-176, -176, -368}, {-176, -176, -240}},
     {-ONE, 0, 0},
     {0xA0B0, 0xB3B0, 0xA0B7, 0xB3B7}                                                                                               },
    {3,
     {{176, -144, -128}, {176, -144, -240}, {176, -176, -128}, {176, -176, -240}},
     {ONE, 0, 0},
     {0xC7B0, 0xB3B0, 0xC7B7, 0xB3B7}                                                                                               },
    {3,
     {{176, -144, -368}, {176, -176, -368}, {176, -144, -240}, {176, -176, -240}},
     {ONE, 0, 0},
     {0xA0B0, 0xA0B7, 0xB3B0, 0xB3B7}                                                                                               },
    {3,
     {{-144, -144, -128}, {-176, -144, -128}, {-144, -144, -240}, {-176, -144, -240}},
     {0, ONE, 0},
     {0xC7AF, 0xC7A8, 0xB2AF, 0xB2A8}                                                                                               },
    {3,
     {{-144, -144, -368}, {-144, -144, -240}, {-176, -144, -368}, {-176, -144, -240}},
     {0, ONE, 0},
     {0xA0AF, 0xB2AF, 0xA0A8, 0xB2A8}                                                                                               },
    {3,
     {{144, -144, -128}, {144, -144, -240}, {176, -144, -128}, {176, -144, -240}},
     {0, ONE, 0},
     {0xC7A8, 0xB2A8, 0xC7AF, 0xB2AF}                                                                                               },
    {3,
     {{144, -144, -368}, {176, -144, -368}, {144, -144, -240}, {176, -144, -240}},
     {0, ONE, 0},
     {0xA0A8, 0xA0AF, 0xB2A8, 0xB2AF}                                                                                               },
    {3,
     {{-144, -176, -128}, {-144, -144, -128}, {-144, -176, -240}, {-144, -144, -240}},
     {ONE, 0, 0},
     {0xC7B7, 0xC7B0, 0xB3B7, 0xB3B0}                                                                                               },
    {3,
     {{-144, -176, -368}, {-144, -176, -240}, {-144, -144, -368}, {-144, -144, -240}},
     {ONE, 0, 0},
     {0xA0B7, 0xB3B7, 0xA0B0, 0xB3B0}                                                                                               },
    {3,
     {{144, -176, -128}, {144, -176, -240}, {144, -144, -128}, {144, -144, -240}},
     {-ONE, 0, 0},
     {0xC7B7, 0xB3B7, 0xC7B0, 0xB3B0}                                                                                               },
    {3,
     {{144, -176, -368}, {144, -144, -368}, {144, -176, -240}, {144, -144, -240}},
     {-ONE, 0, 0},
     {0xA0B7, 0xA0B0, 0xB3B7, 0xB3B0}                                                                                               },
    {3,
     {{64, -176, -368}, {144, -176, -368}, {64, -176, -240}, {144, -176, -240}},
     {0, ONE, 0},
     {0xC8D6, 0xC8DF, 0xDBD6, 0xDBDF}                                                                                               },
    {3,
     {{-64, -176, -368}, {-64, -176, -240}, {-144, -176, -368}, {-144, -176, -240}},
     {0, ONE, 0},
     {0xC8C2, 0xDBC2, 0xC8B8, 0xDBB8}                                                                                               },
    {3,
     {{-64, -176, -368}, {64, -176, -368}, {-64, -176, -240}, {64, -176, -240}},
     {0, ONE, 0},
     {0xC8C2, 0xC8D6, 0xDBC2, 0xDBD6}                                                                                               },
    {3,
     {{144, -176, -128}, {144, -176, -32}, {64, -176, -128}, {64, -176, -32}},
     {0, ONE, 0},
     {0xEFDF, 0xFFDF, 0xEFD6, 0xFFD6}                                                                                               },
    {3,
     {{-64, -176, -128}, {64, -176, -128}, {-64, -176, -32}, {64, -176, -32}},
     {0, ONE, 0},
     {0xEFC2, 0xEFD6, 0xFFC2, 0xFFD6}                                                                                               },
    {3,
     {{-144, -176, -128}, {-64, -176, -128}, {-144, -176, -32}, {-64, -176, -32}},
     {0, ONE, 0},
     {0xEFB8, 0xEFC2, 0xFFB8, 0xFFC2}                                                                                               },
    {3,
     {{144, -176, -240}, {144, -176, -128}, {64, -176, -240}, {64, -176, -128}},
     {0, ONE, 0},
     {0xDBDF, 0xEFDF, 0xDBD6, 0xEFD6}                                                                                               },
    {3,
     {{-144, -176, -240}, {-64, -176, -240}, {-144, -176, -128}, {-64, -176, -128}},
     {0, ONE, 0},
     {0xDBB8, 0xDBC2, 0xEFB8, 0xEFC2}                                                                                               },
    {3,
     {{-64, -176, -240}, {64, -176, -240}, {-64, -176, -128}, {64, -176, -128}},
     {0, ONE, 0},
     {0xDBC2, 0xDBD6, 0xEFC2, 0xEFD6}                                                                                               },
    {3,
     {{64, 96, -384}, {64, -64, -384}, {176, 16, -384}, {176, -64, -384}},
     {0, 0, -ONE},
     {0xC7D9, 0xB1D9, 0xB9E7, 0xB1E7}                                                                                               },
    {3,
     {{64, -176, -384}, {176, -176, -384}, {64, -64, -384}, {176, -64, -384}},
     {0, 0, -ONE},
     {0xA0D9, 0xA0E7, 0xB0D9, 0xB0E7}                                                                                               },
    {3,
     {{-64, 96, -384}, {-176, 16, -384}, {-64, -64, -384}, {-176, -64, -384}},
     {0, 0, -ONE},
     {0xC7C6, 0xB9B8, 0xB1C6, 0xB1B8}                                                                                               },
    {3,
     {{-64, -176, -384}, {-64, -64, -384}, {-176, -176, -384}, {-176, -64, -384}},
     {0, 0, -ONE},
     {0xA0C6, 0xB0C6, 0xA0B8, 0xB0B8}                                                                                               },
    {3,
     {{-64, 96, -384}, {-64, -64, -384}, {64, 96, -384}, {64, -64, -384}},
     {0, 0, -ONE},
     {0xC7C7, 0xB1C7, 0xC7D8, 0xB1D8}                                                                                               },
    {3,
     {{176, 16, -368}, {64, 96, -368}, {176, 16, -384}, {64, 96, -384}},
     {2438, 3291, 0},
     {0xADFF, 0xADE8, 0xA8FF, 0xA8E8}                                                                                               },
    {3,
     {{-176, 16, -368}, {-176, 16, -384}, {-64, 96, -368}, {-64, 96, -384}},
     {-2438, 3291, 0},
     {0xADFF, 0xA8FF, 0xADE8, 0xA8E8}                                                                                               },
    {3,
     {{176, -64, -368}, {176, 16, -368}, {176, -64, -384}, {176, 16, -384}},
     {ONE, 0, 0},
     {0xB5F1, 0xB5E8, 0xB0F1, 0xB0E8}                                                                                               },
    {3,
     {{-176, -64, -368}, {-176, -64, -384}, {-176, 16, -368}, {-176, 16, -384}},
     {-ONE, 0, 0},
     {0xB5F1, 0xB0F1, 0xB5E8, 0xB0E8}                                                                                               },
    {3,
     {{-64, 96, -368}, {-64, 96, -384}, {64, 96, -368}, {64, 96, -384}},
     {0, ONE, 0},
     {0xA5E8, 0xA0E8, 0xA5FF, 0xA0FF}                                                                                               },
    {3,
     {{176, -176, -368}, {176, -64, -368}, {176, -176, -384}, {176, -64, -384}},
     {ONE, 0, 0},
     {0xB5FF, 0xB5F1, 0xB0FF, 0xB0F1}                                                                                               },
    {3,
     {{-176, -176, -368}, {-176, -176, -384}, {-176, -64, -368}, {-176, -64, -384}},
     {-ONE, 0, 0},
     {0xB5FF, 0xB0FF, 0xB5F1, 0xB0F1}                                                                                               },
    {3,
     {{-144, 64, -32}, {-176, 64, -32}, {-144, 64, -48}, {-176, 64, -48}},
     {0, ONE, 0},
     {0xC757, 0xC753, 0xC257, 0xC253}                                                                                               },
    {3,
     {{144, 64, -32}, {144, 64, -48}, {176, 64, -32}, {176, 64, -48}},
     {0, ONE, 0},
     {0xC753, 0xC253, 0xC757, 0xC257}                                                                                               },
    {3,
     {{-176, -64, -128}, {-144, -64, -128}, {-176, 64, -48}, {-144, 64, -48}},
     {0, 2120, -3504},
     {0xB367, 0xB767, 0xB353, 0xB753}                                                                                               },
    {3,
     {{-144, 64, -32}, {-144, 64, -48}, {-144, -64, -32}, {-144, -64, -128}},
     {ONE, 0, 0},
     {0xC778, 0xC278, 0xC787, 0xB887}                                                                                               },
    {3,
     {{176, -64, -128}, {176, 64, -48}, {144, -64, -128}, {144, 64, -48}},
     {0, 2120, -3504},
     {0xB767, 0xB753, 0xB367, 0xB353}                                                                                               },
    {3,
     {{144, 64, -32}, {144, -64, -32}, {144, 64, -48}, {144, -64, -128}},
     {-ONE, 0, 0},
     {0xC778, 0xC787, 0xC278, 0xB887}                                                                                               },
    {3,
     {{-176, -176, -128}, {-144, -176, -128}, {-176, -64, -128}, {-144, -64, -128}},
     {0, 0, -ONE},
     {0xB377, 0xB777, 0xB368, 0xB768}                                                                                               },
    {3,
     {{176, -176, -128}, {176, -64, -128}, {144, -176, -128}, {144, -64, -128}},
     {0, 0, -ONE},
     {0xB777, 0xB768, 0xB377, 0xB368}                                                                                               },
    {3,
     {{-176, 64, -32}, {-176, -64, -32}, {-176, 64, -48}, {-176, -64, -128}},
     {-ONE, 0, 0},
     {0xC758, 0xC767, 0xC258, 0xB867}                                                                                               },
    {3,
     {{176, 64, -32}, {176, 64, -48}, {176, -64, -32}, {176, -64, -128}},
     {ONE, 0, 0},
     {0xC758, 0xC258, 0xC767, 0xB867}                                                                                               },
    {3,
     {{-144, -176, -32}, {-144, -64, -32}, {-144, -176, -128}, {-144, -64, -128}},
     {ONE, 0, 0},
     {0xC797, 0xC788, 0xB897, 0xB888}                                                                                               },
    {3,
     {{144, -176, -32}, {144, -176, -128}, {144, -64, -32}, {144, -64, -128}},
     {-ONE, 0, 0},
     {0xC797, 0xB897, 0xC788, 0xB888}                                                                                               },
    {3,
     {{-176, -64, -32}, {-176, -176, -32}, {-176, -64, -128}, {-176, -176, -128}},
     {-ONE, 0, 0},
     {0xC768, 0xC777, 0xB868, 0xB877}                                                                                               },
    {3,
     {{176, -64, -32}, {176, -64, -128}, {176, -176, -32}, {176, -176, -128}},
     {ONE, 0, 0},
     {0xC768, 0xB868, 0xC777, 0xB877}                                                                                               },
    {3,
     {{176, -64, -32}, {64, -64, -32}, {176, -176, -32}, {64, -176, -32}},
     {0, 0, -ONE},
     {0xD8AF, 0xD8A0, 0xC8AF, 0xC8A0}                                                                                               },
    {3,
     {{-64, -64, -32}, {-64, -176, -32}, {64, -64, -32}, {64, -176, -32}},
     {0, 0, -ONE},
     {0xD88E, 0xC88E, 0xD8A0, 0xC8A0}                                                                                               },
    {3,
     {{-176, -64, -32}, {-176, -176, -32}, {-64, -64, -32}, {-64, -176, -32}},
     {0, 0, -ONE},
     {0xD880, 0xC880, 0xD88E, 0xC88E}                                                                                               },
    {3,
     {{176, 64, -32}, {64, 64, -32}, {176, -64, -32}, {64, -64, -32}},
     {0, 0, -ONE},
     {0xE7AF, 0xE7A0, 0xD8AF, 0xD8A0}                                                                                               },
    {3,
     {{-176, 64, -32}, {-176, -64, -32}, {-64, 64, -32}, {-64, -64, -32}},
     {0, 0, -ONE},
     {0xE780, 0xD880, 0xE78E, 0xD88E}                                                                                               },
    {3,
     {{176, -176, 0}, {176, -64, 0}, {176, -176, -32}, {176, -64, -32}},
     {ONE, 0, 0},
     {0xC8B5, 0xD8B5, 0xC8B0, 0xD8B0}                                                                                               },
    {3,
     {{-176, -176, 0}, {-176, -176, -32}, {-176, -64, 0}, {-176, -64, -32}},
     {-ONE, 0, 0},
     {0xC8B5, 0xC8B0, 0xD7B5, 0xD7B0}                                                                                               },
    {3,
     {{-64, 64, -32}, {-64, -64, -32}, {64, 64, -32}, {64, -64, -32}},
     {0, 0, -ONE},
     {0xE78E, 0xD88E, 0xE7A0, 0xD8A0}                                                                                               },
    {3,
     {{176, 176, -32}, {64, 176, -32}, {176, 64, -32}, {64, 64, -32}},
     {0, 0, -ONE},
     {0xF7AF, 0xF7A0, 0xE7AF, 0xE7A0}                                                                                               },
    {3,
     {{-176, 176, -32}, {-176, 64, -32}, {-64, 176, -32}, {-64, 64, -32}},
     {0, 0, -ONE},
     {0xF780, 0xE780, 0xF78E, 0xE78E}                                                                                               },
    {3, {{176, -64, 0}, {176, 64, 0}, {176, -64, -32}, {176, 64, -32}},                {ONE, 0, 0}, {0xD8B5, 0xE7B5, 0xD8B0, 0xE7B0}},
    {3,
     {{-176, -64, 0}, {-176, -64, -32}, {-176, 64, 0}, {-176, 64, -32}},
     {-ONE, 0, 0},
     {0xD7B5, 0xD7B0, 0xE6B5, 0xE6B0}                                                                                               },
    {3,
     {{-64, 176, -32}, {-64, 64, -32}, {64, 176, -32}, {64, 64, -32}},
     {0, 0, -ONE},
     {0xF78E, 0xE78E, 0xF7A0, 0xE7A0}                                                                                               },
    {3, {{176, 176, 0}, {176, 176, -32}, {176, 64, 0}, {176, 64, -32}},                {ONE, 0, 0}, {0xF7B5, 0xF7B0, 0xE7B5, 0xE7B0}},
    {3,
     {{-176, 176, 0}, {-176, 64, 0}, {-176, 176, -32}, {-176, 64, -32}},
     {-ONE, 0, 0},
     {0xF7B5, 0xE6B5, 0xF7B0, 0xE6B0}                                                                                               },
    {3, {{64, 176, 0}, {64, 176, -32}, {176, 176, 0}, {176, 176, -32}},                {0, ONE, 0}, {0xFDA0, 0xF8A0, 0xFDAF, 0xF8AF}},
    {3,
     {{-64, 176, 0}, {-176, 176, 0}, {-64, 176, -32}, {-176, 176, -32}},
     {0, ONE, 0},
     {0xFD8E, 0xFD80, 0xF88E, 0xF880}                                                                                               },
    {3, {{-64, 176, 0}, {-64, 176, -32}, {64, 176, 0}, {64, 176, -32}},                {0, ONE, 0}, {0xFD8E, 0xF88E, 0xFDA0, 0xF8A0}},
};

AreaDefRow g_AreaDefRows[AREA186_DEF_ROWS_COUNT] = {
    {{70, 0, 1, 0}, g_AreaDefTarget0}
};

u8 g_AreaRoutePoints[AREA186_ROUTE_POINTS_BYTES] = {0,   0,   192, 255, 224, 255, 176, 255, 96, 0,
                                                    224, 255, 80,  0,   96,  0,   224, 255, 0,  0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       0,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       Area_LoopElevatorCheckTrigger};
