#include "engine/game/00/game_00.h"

/* func_801A8728 */
MATCH s8 Area_RunCellHook(s32 entry_x, s32 entry_y) {
    if (!(Scene_TestReturnPoint(entry_x, entry_y) & BYTE_MASK)) {
        switch (g_GameArea.area_id) {
            case AREA_ID_NO_SCRIPT_36:
                return func_801F2C64(entry_x, entry_y);
            case AREA_ID_MOMO_TOWER_OUTSIDE:
                return func_801F4A18(entry_x, entry_y);
            case AREA_ID_RHAPALA_CHECKPOINT:
                return func_801F2CE4(entry_x, entry_y);
            case AREA_ID_PLANT:
                return func_801F2CC0(entry_x, entry_y);
            case AREA_ID_DURANDAL:
                return func_801F2E80(entry_x, entry_y);
            case AREA_ID_STEEL_BEACH:
                return func_801F3F68(entry_x, entry_y);
            case AREA_ID_LIGHTHOUSE_OUTSIDE:
                return func_801F2C04();
            case AREA_ID_MOUNT_ZUBLO_ENTRANCE:
                return func_801F2C98(entry_x, entry_y);
            case AREA_ID_WYNDIA_BASEMENT_TELEPORTER:
                return func_801F3A6C(entry_x, entry_y);
            case AREA_ID_TIDAL_CAVES_OUTSIDE:
                return func_801F3210(entry_x, entry_y);
            case AREA_ID_TIDAL_CAVES_INNER:
                return func_801F3CD4(entry_x, entry_y);
            case AREA_ID_RELAY_POINT_A_PORTAL:
                return func_801F3944(entry_x, entry_y);
            case AREA_ID_EMITAI_HOUSE:
                return func_801F2DB4(entry_x, entry_y);
            case AREA_ID_BLACK_SHIP_EARLY:
                return Area_BlackShipStepTrigger(entry_x, entry_y);
            case AREA_ID_FACTORY_BLOCK_ROOM:
                return func_801F42F4(entry_x, entry_y);
            case AREA_ID_DRAGNIER_SURFACE:
                return func_801F3D78(entry_x, entry_y);
            case AREA_ID_COLONY_OUTSIDE:
                return func_801F43DC(entry_x, entry_y);
            case AREA_ID_CONTAINER_YARD:
                return func_801F2C9C(entry_x, entry_y);
            case AREA_ID_OASIS:
                return func_801F2F58(entry_x, entry_y);
            case AREA_ID_MYRIA_STATION_HE_SHELLS:
                return func_801F53A4(entry_x, entry_y);
            case AREA_ID_MYRIA_STATION_PLANT_ROOM:
                return func_801F3CF0(entry_x, entry_y);
            case AREA_ID_EDEN_TEEPO_FIGHT:
                return Area_TeepoStepHook(entry_x, entry_y);
            case AREA_ID_MYRIA_STATION_MYRIA_ROOM:
                return func_801F4FA4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_DOLPHIN:
                return func_801F3F2C(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_176:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_177:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_178:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_179:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_180:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_181:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_182:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_183:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_184:
                return func_801F33E4(entry_x, entry_y);
            case AREA_ID_FAIRY_VILLAGE_185:
                return func_801F33E4(entry_x, entry_y);
            case 0xBF:
                return func_801F3658(entry_x, entry_y);
            case 0xC0:
                return func_801F3118(entry_x, entry_y);
            case AREA_ID_DESERT_ENTRANCE_CAMP:
                return Area_CheckDesertCampBoundary(entry_x, entry_y);
            case AREA_ID_MYRIA_STATION_CHIMERA:
                return func_801F41F4(entry_x, entry_y);
            default:
                return 0;
        }
    } else {
        return 1;
    }
}
