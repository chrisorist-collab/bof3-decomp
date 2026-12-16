/* area174: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area174_13.h"

#define AREA174_ELLIPSE_COUNT 2

static void      Area_MyriaRoomClearParticles(void);
static AreaShot* Area_MyriaRoomFindParticle(void);
static void      Area_MyriaRoomInitParticle(AreaShot* shot);
static u8        Area_UpdateShots(void);
static void Area_MyriaRoomDrawBurst(s32* pos, s16 radius_x, s16 radius_y, u16 rotation, u8 center_shade, u8 rim_shade);
static u16  Area_MyriaRoomScreenAngle(s32* from, s32* to);

/* func_801F2C04 */
MATCH static void Area_MyriaRoomParticlesUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaRoomParticleModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_MyriaRoomParticlesStop(void) {
    if (SELF(Actor)->vars[3] != 0) {
        Area_MyriaRoomClearParticles();
    }
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* func_801F2CA8 */
MATCH void Area_MyriaRoomParticlesEmit(void) {
    AreaShot* result;

    if (!(SELF(Actor)->timer & 0x7)) {
        result = Area_MyriaRoomFindParticle();
        if (result != 0) {
            Area_MyriaRoomInitParticle(result);
        }
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->vars[3] != 0) {
        Area_UpdateShots();
    }
    if (g_PartyActors[0].pos.x.fixed == TO_COORD(60) + COORD_HALF) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2D68 */
MATCH void Area_MyriaRoomParticlesEmitOn(void) {
    AreaShot* result;

    if (!(SELF(Actor)->timer & 0x7)) {
        result = Area_MyriaRoomFindParticle();
        if (result != 0) {
            Area_MyriaRoomInitParticle(result);
        }
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->vars[3] != 0) {
        Area_UpdateShots();
    }
    if (g_PartyActors[0].pos.x.fixed == TO_COORD(64) + COORD_HALF) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E28 */
MATCH void Area_MyriaRoomShotsRun(void) {
    if (!(Area_UpdateShots() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* The area174 rows are 0x2C bytes apart; the byte this overlay clears is at
 * +0x03. The counter is 16-bit here, unlike the shared body's u8 member. */

/* func_801F2E5C */
MATCH static void Area_MyriaRoomClearParticles(void) {
    u8* p;
    u16 i;

    p = (u8*)AREA_SHOTS;
    i = 0;
    do {
        p[3] = 0;
        i++;
        p += 0x2C;
    } while (i < 32);
}

/* The first row of the area174 work window whose byte at +0x03 is clear, or
 * NULL. The counter is 16-bit here, unlike the shared body's u8 member. */

/* func_801F2E88 */
MATCH static AreaShot* Area_MyriaRoomFindParticle(void) {
    AreaShot* p;
    u16       i;

    p = AREA_SHOTS;
    for (i = 0; i < 32; i++) {
        if (p->active == 0) {
            return p;
        }
        p++;
    }
    return NULL;
}

/* func_801F2EC4 */
MATCH static u8 Area_UpdateShots(void) {
    MATRIX    camera;
    AreaShot* shot;
    Actor*    work;
    u8        active;
    u16       i;
    u8        life;

    active = 0;
    Camera_SetMatrix(&camera);
    shot = AREA_SHOTS;
    i    = 0;
    do {
        if (shot->active != 0) {
            active = 1;
            work   = SELF(Actor);
            shot->pos.x.fixed += shot->velocity.x;
            shot->pos.y.fixed += shot->velocity.y;
            shot->pos.z.fixed += shot->velocity.z;
            shot->angle = Area_MyriaRoomScreenAngle(&work->pos.x.fixed, &work->vel.x);
            life        = shot->timer - 1;
            shot->timer = life;
            if (life == 0 || shot->pos.x.fixed >= g_PartyActors[0].pos.x.fixed - TO_COORD(1)) {
                shot->active = 0;
            }
            Area_MyriaRoomDrawBurst(&shot->pos.x.fixed, shot->radius_x, shot->radius_y, shot->angle, 128, 0);
        }
        shot++;
        i++;
    } while (i < 32);
    return active;
}

/* Draws a shot's ground ring: sixteen Gouraud wedges around the projected point, each
 * corner on the ellipse the two radii span, rotated by the given angle. */
/* func_801F2FEC */
MATCH static void Area_MyriaRoomDrawBurst(s32* pos, s16 radius_x, s16 radius_y, u16 rotation, u8 center_shade,
                                          u8 rim_shade) {
    DVECTOR  screen;
    DVECTOR  size;
    DVECTOR  scale;
    POLY_G3* prim;
    u16      angle;
    s16      ellipse[AREA174_ELLIPSE_COUNT];
    u8       i;
    s32      rot;
    u16      tpage;

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    angle = 0;
    i     = 0;
    rot   = rotation;
    {
        Coord cell_x = {pos[0]};
        Coord cell_y = {pos[1]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
    }

    Camera_ProjectPoint(pos, &screen);
    size.vx = radius_x;
    size.vy = radius_y;
    Game_ProjectWorldPoint(pos, &size, &scale);
    scale.vx += g_FrameCount & 1;
    scale.vy += g_FrameCount & 1;

    do {
        prim = GFX_BeginPolyG3(1);
        setXY0(prim, screen.vx, screen.vy);
        ellipse[0] = FIXED_MUL(scale.vx, rcos(angle));
        ellipse[1] = FIXED_MUL(scale.vy, rsin(angle));
        prim->x1   = screen.vx + ((ellipse[0] * rcos(rot) - ellipse[1] * rsin(rot)) >> 12);
        prim->y1   = screen.vy + ((ellipse[0] * rsin(rot) + ellipse[1] * rcos(rot)) >> 12);
        angle += ONE / 16;
        ellipse[0] = FIXED_MUL(scale.vx, rcos(angle));
        ellipse[1] = FIXED_MUL(scale.vy, rsin(angle));
        prim->x2   = screen.vx + ((ellipse[0] * rcos(rot) - ellipse[1] * rsin(rot)) >> 12);
        prim->y2   = screen.vy + ((ellipse[0] * rsin(rot) + ellipse[1] * rcos(rot)) >> 12);
        setRGB0(prim, center_shade, center_shade, center_shade);
        setRGB1(prim, rim_shade, rim_shade, rim_shade);
        setRGB2(prim, rim_shade, rim_shade, rim_shade);
        {
            Coord cell_x = {pos[0]};
            Coord cell_y = {pos[1]};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(POLY_G3));
        }
        i++;
    } while (i < 16);
}

/* func_801F3320 */
MATCH static u16 Area_MyriaRoomScreenAngle(s32* from, s32* to) {
    DVECTOR start;
    DVECTOR end;

    Camera_ProjectPoint(from, &start);
    Camera_ProjectPoint(to, &end);
    return ratan2(end.vy - start.vy, end.vx - start.vx);
}

/* func_801F3378 */
MATCH static void Area_MyriaRoomInitParticle(AreaShot* shot) {
    shot->active     = 1;
    shot->unk_04     = 0;
    shot->pos.x      = SELF(Actor)->pos.x;
    shot->pos.y      = SELF(Actor)->pos.y;
    shot->pos.z      = SELF(Actor)->pos.z;
    shot->velocity.x = (SELF(Actor)->vel.x - SELF(Actor)->pos.x.fixed) >> 5;
    shot->velocity.y = (SELF(Actor)->vel.y - SELF(Actor)->pos.y.fixed) >> 5;
    shot->velocity.z = (SELF(Actor)->vel.z - SELF(Actor)->pos.z.fixed) >> 5;
    shot->radius_x   = 0x40;
    shot->radius_y   = 0x20;
    shot->timer      = 32;
    shot->angle      = Area_MyriaRoomScreenAngle(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x);
}

/* func_801F344C */
MATCH static void Area_MyriaRoomCellLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaRoomCellLiftStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F3490 */
MATCH void Area_MyriaRoomCellLiftPlace(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    work->direction        = COORD_INT(work->pos.y) == 0;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, u8, 0x10, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, u8, 0x11, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, u16, 0, pair);
    cell->gravity          = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, s32, 8, entry * 4);
    cell->screen_x         = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, u16, 4, pair);
    cell->header.step += 1;
    cell->screen_y = 0;
    AREA_ENTRY_CELL_AWAY_STEP(128, 1)
    Area_Update();
}

/* func_801F363C */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"
