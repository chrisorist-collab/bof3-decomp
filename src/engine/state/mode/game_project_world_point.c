#include "engine/game/00/game_00.h"

/* func_801AFFD8 */
MATCH void Game_ProjectWorldPoint(const void* world_position, void* screen_xy, void* projection) {
    const WorldPos* pos = (const WorldPos*)world_position;
    VECTOR          projected;
    SVECTOR         rot;
    s32             flag;
    s16*            in;
    s16*            out;

    in  = (s16*)screen_xy;
    out = (s16*)projection;
    setVector(&rot, ((LOW(pos->x.fixed) >> 9) - 0x4000), ((LOW(pos->y.fixed) >> 9) - 0x4000),
              (-LOH(COORD_INT(pos->z)) / 2));
    RotTrans(&rot, &projected, &flag);
    PORT(if (projected.vz == 0) {
        out[0] = 0;
        out[1] = 0;
        return;
    })
    out[0] = ((in[0] * 1000) / projected.vz);
    out[1] = ((in[1] * 1000) / projected.vz);
}
