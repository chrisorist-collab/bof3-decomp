/* The identity matrix and the triangle winding. */
#include "engine/game/00/game_00.h"

/* func_801AFF64 */
MATCH void MATH_SetIdentity(MATRIX* matrix) {
    matrix->m[0][0] = ONE;
    matrix->m[0][1] = 0;
    matrix->m[0][2] = 0;
    matrix->m[1][0] = 0;
    matrix->m[1][1] = ONE;
    matrix->m[1][2] = 0;
    matrix->m[2][0] = 0;
    matrix->m[2][1] = 0;
    matrix->m[2][2] = ONE;
}

/* The cross product of (first - origin) and (second - first). */
/* func_801AFF90 */
MATCH s32 MATH_TriangleWinding(Pos2* origin, Pos2* first_point, Pos2* second_point) {
    s16 first_x;
    s16 first_y;
    s16 winding;

    first_x = first_point->vx;
    first_y = first_point->vy;
    winding = ((first_x - origin->vx) * (second_point->vy - first_y)) -
              ((first_y - origin->vy) * (second_point->vx - first_x));
    return winding;
}
