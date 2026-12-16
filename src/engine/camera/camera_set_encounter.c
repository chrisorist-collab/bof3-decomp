#include "engine/game/00/game_00.h"

/* Sums the heights of the live candidate cells and the queued entries, then centres and installs the battle camera matrix. */
/* func_801C7244 */
MATCH void Camera_SetEncounter(s32 mode) {
    EncounterEnemy* entry;
    SVECTOR*        rot;
    SVECTOR         angle;
    VECTOR          vec;
    MATRIX          matrix;
    s32             index;
    s32             count;
    s32             mode_index;
    s32             offset_x;
    s32             offset_y;

    mode_index               = mode;
    count                    = 0;
    entry                    = g_EncounterEnemies;
    index                    = 0;
    g_EncounterAverageHeight = 0;
    do {
        if (entry->active != 0) {
            count += 1;
            {
                Coord sample_x = {entry->pos.x};
                Coord sample_y = {entry->pos.y};

                g_EncounterAverageHeight += Area_HeightSample(sample_x.fixed, sample_y.fixed);
            }
        }
        entry++;
        index += 1;
    } while ((index & BYTE_MASK) < 8U);

    index = 0;
    while ((u8)index < (Party_CountOrder(PARTY_ORDER_BATTLE) & BYTE_MASK)) {
        count += 1;
        g_EncounterAverageHeight += Area_HeightSample(g_AreaEncounterPlacement.party[(u8)index].x.fixed,
                                                      g_AreaEncounterPlacement.party[(u8)index].y.fixed);
        index += 1;
    }
    rot                      = &g_AreaCamera.angle;
    g_EncounterAverageHeight = ((g_EncounterAverageHeight / count) >> 5) << 5;
    RotMatrix(rot, &matrix);
    offset_x = g_CameraEncounterOffsets[mode_index & BYTE_MASK].vx;
    offset_y = g_CameraEncounterOffsets[mode_index & BYTE_MASK].vy;
    angle.vz = (g_EncounterAverageHeight >> 1);
    angle.vx = 16384 - ((g_AreaEncounterPlacement.origin.x.fixed + (offset_x << 0x10)) >> 9);
    angle.vy = 16384 - ((g_AreaEncounterPlacement.origin.y.fixed + (offset_y << 0x10)) >> 9);
    ApplyMatrix(&matrix, &angle, &vec);
    matrix.t[0] = vec.vx + g_AreaCameraOffsetX;
    matrix.t[1] = vec.vy + g_AreaCameraOffsetY;
    matrix.t[2] = vec.vz + g_AreaCameraOffsetZ + 0x1194;
    RotMatrix(rot, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}
