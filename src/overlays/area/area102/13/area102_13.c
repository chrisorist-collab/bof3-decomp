/* area102: one source file; the bytes show no boundary inside this image. */
#include "area102_13.h"

#define AREA102_MOUNT_ZUBLO_EXIT_LIST_STREAM_BYTES 24
#define AREA102_MOUNT_ZUBLO_EXIT_LISTS_COUNT       1
#define AREA102_MOUNT_ZUBLO_SETUP_STREAM_BYTES     196
#define AREA102_MOUNT_ZUBLO_SCRIPTS_COUNT          1

static void Area_PillarDraw(s32 steps);
static void Area_LeaningPillarDraw(s32 steps);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F2C48 */
MATCH static void Area_PillarStart(void) {
    Actor* work;

    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    work                          = SELF(Actor);
    work->counter =
        g_AreaMountZubloPillarDelays[(COORD_INT(work->pos.x) & 0x1) | ((COORD_INT(work->pos.y) & 0x1) << 1)];
    SELF(Actor)->timer = SELF(Actor)->counter + (RANDOM_MASK(0x2F));
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0);
    SELF(Actor)->header.step++;
}

/* func_801F2D04 */
MATCH static void Area_TickTaskTimer(void) {
    AREA_TICK_TASK_TIMER();
}

/* func_801F2D84 */
MATCH static void Area_PillarRise(void) {
    Area_PillarDraw(SELF(Actor)->timer);
    SELF(Actor)->timer += 1;
    if ((u8)SELF(Actor)->timer >= 8U) {
        Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0x8A);
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2E28 */
MATCH static void Area_PillarHold(void) {
    Area_PillarDraw(7);
    SELF(Actor)->timer += 1;
    if ((u8)SELF(Actor)->timer >= 31U) {
        Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0);
        SELF(Actor)->timer = 31;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2EC0 */
MATCH static void Area_PillarSink(void) {
    Area_PillarDraw(SELF(Actor)->timer >> 2);
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer < 8U) {
        SELF(Actor)->timer       = SELF(Actor)->counter;
        SELF(Actor)->header.step = 1;
    }
}

/* Draws eight stacked, widening quads over the task's cell, swaying with the frame count. */
/* func_801F2F44 */
MATCH static void Area_PillarDraw(s32 steps) {
    POLY_FT4* prim;
    /* FAKE: retail keeps the scratchpad vector base in s7; a plain pointer or direct members move every saved register. */
    FAKE_REG(SVECTOR*, corners, "s7");
    s16* out;
    s32  p;
    s32  flag;
    s32  height;
    s32  i;
    s32  order;
    s32  phase;
    s32  spread;
    s32  step;
    s32  x;
    s32  y;
    s32  shade;

    phase   = (g_FrameCount * 4) & 7;
    step    = phase * steps;
    x       = (COORD_INT(SELF(Actor)->pos.x) - 0x80) << 7;
    y       = (COORD_INT(SELF(Actor)->pos.y) - 0x80) << 7;
    height  = (s16) - (COORD_INT(SELF(Actor)->pos.z) / 2);
    i       = 0;
    corners = g_ScratchPadVectors;
    out     = g_ScratchPad.screen;
    order   = 0;
loop:
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    corners->vx               = x;
    g_ScratchPadVectors[0].vz = height - step - (order << 3);
    g_ScratchPadVectors[0].vy = y;
    RotTransPers(corners, (s32*)g_ScratchPad.screen, &p, &flag);
    spread   = step / 16 + 4 + ((i < 4) ? order / 2 : steps * 2);
    shade    = (7 - i) * 8 + 7;
    shade    = ((shade - phase) << 17) / (8 - steps);
    prim->x0 = prim->x2 = out[0] - spread;
    prim->x1 = prim->x3 = out[0] + spread;
    prim->y0 = prim->y1 = out[1] - spread;
    prim->y2 = prim->y3 = out[1] + spread;
    Area_ApplyTileToQuad((shade & 0xF80000) | AREA_CELL_QUAD_CODE, prim, 1);
    order += steps;
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
    i++;
    if (i < 8) {
        goto loop;
    }
}

/* func_801F3194 */
MATCH s32 Area_IsPillarOnScreen(void) {
    s32 vx;
    s32 vy;
    s16 vz;
    s32 depth;
    s32 flag;

    vx = (COORD_INT(SELF(Actor)->pos.x) - 0x80) << 7;
    vy = (COORD_INT(SELF(Actor)->pos.y) - 0x80) << 7;
    vz = -(COORD_INT(SELF(Actor)->pos.z) / 2);
    setVector(&g_ScratchPadVectors[0], vx, vy, vz);
    RotTransPers(g_ScratchPadVectors, (s32*)g_ScratchPad.screen, &depth, &flag);
    if ((u16)(g_ScratchPad.screen[0] + 0x14) >= 0x169 || (u16)(g_ScratchPad.screen[1] + 0x14) >= 0x169) {
        return 0;
    }
    return 1;
}

/* func_801F3264 */
MATCH static void Area_RunLeaningPillar(void) {
    SYS_DISPATCH_BYTE(g_AreaMountZubloLeaningPillarStepHandlers, SELF(Actor)->header.step);
}

/* func_801F32A8 */
MATCH static void Area_LeaningPillarStart(void) {
    Actor* gate;
    Actor* level;
    Actor* from;
    Actor* position;
    Actor* state;
    u8     countdown;
    s32    distance;
    s16    offset_distance;

    level                      = SELF(Actor);
    countdown                  = g_AreaMountZubloLeaningPillarDelaysAndExits[(COORD_INT(level->pos.x) & 1) |
                                                                             ((COORD_INT(level->pos.y) & 1) << 1)];
    level->counter             = countdown;
    level->timer               = countdown;
    from                       = SELF(Actor);
    distance                   = Area_HeightSample(from->pos.x.fixed, from->pos.y.fixed);
    position                   = SELF(Actor);
    COORD_INT(position->pos.z) = distance;
    offset_distance = Area_HeightSample(position->pos.x.fixed + COORD_HALF, position->pos.y.fixed - COORD_HALF);
    gate            = SELF(Actor);
    if (COORD_INT(gate->pos.z) < offset_distance) {
        gate->vel.x = 0;
        gate->vel.y = 1;
    } else {
        gate->vel.x = 1;
        gate->vel.y = 0;
    }
    state = SELF(Actor);
    state->header.step++;
}

/* func_801F3388 */
MATCH static void Area_LeaningPillarWait(void) {
    AREA_TICK_TASK_TIMER();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_TimedDrawStep.inc.c"

/* Area_DrawTimedStep */
/* Area_DrawTimedStep */
/* func_801F3408 */
MATCH void Area_DrawTimedStep(void) {
    AREA_TIMED_DRAW_STEP(Area_LeaningPillarDraw);
}

/* Points the game at the party member each of the two cells behind the actor
 * holds, applies that member's status change, then advances the step timer. */
/* func_801F3490 */
MATCH static void Area_LeaningPillarHurt(void) {
    Actor*       work;
    PartyMember* member;
    Actor*       saved;
    s8           index;
    u8           result;
    s32          i;
    s32          x;
    s32          y;

    for (i = 0; i < 2; i++) {
        work  = SELF(Actor);
        x     = work->pos.x.fixed + (i + 1) * TO_COORD(work->vel.x);
        y     = work->pos.y.fixed + (i + 1) * TO_COORD(work->vel.y);
        index = Game_FindPartyMemberAt(x, y, 0);
        if (index < 0) {
            continue;
        }
        member      = &g_Game.members[index];
        saved       = SELF(Actor);
        g_GameState = member;
        SELF_SET(member);
        result = Char_CountEquipped(g_GameState->character_index, EQUIP_GROUP_ACCESSORY, ACCESSORY_BALANCE_RING);
        if (result == 0) {
            if ((g_SaveData.characters[g_GameState->character_index].status & 0x20) == 0) {
                Party_FlashDamage(PARTY_DAMAGE_COLOR_YELLOW);
            }
            Party_FloorDamageApply(5);
        }
        SELF_SET(saved);
    }
    Area_LeaningPillarDraw(7);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 31) {
        SELF(Actor)->timer = 31;
        SELF(Actor)->header.step++;
    }
}

/* func_801F3630 */
MATCH static void Area_LeaningPillarSink(void) {
    Area_LeaningPillarDraw(SELF(Actor)->timer >> 2);
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer < 8U) {
        SELF(Actor)->timer       = SELF(Actor)->counter;
        SELF(Actor)->header.step = 1;
    }
}

/* Draws eight stacked quads over the task's cell, each row raised by the task's
 * velocity and swaying with the frame count. */
/* func_801F36B4 */
MATCH static void Area_LeaningPillarDraw(s32 steps) {
    POLY_FT4* prim;
    /* FAKE: retail keeps the scratchpad vector base in s7; a plain pointer or direct members move every saved register. */
    FAKE_REG(SVECTOR*, corners, "s7");
    s16* out;
    s32  depth;
    s32  flag;
    s32  height;
    s32  i;
    s32  order;
    s32  phase;
    s32  rise;
    s32  spread;
    s32  step;
    s32  x;
    s32  y;
    s32  shade;

    phase   = (g_FrameCount * 4) & 7;
    step    = phase * steps;
    x       = (COORD_INT(SELF(Actor)->pos.x) - 0x80) << 7;
    y       = (COORD_INT(SELF(Actor)->pos.y) - 0x80) << 7;
    height  = (s16) - (COORD_INT(SELF(Actor)->pos.z) / 2);
    i       = 0;
    corners = g_ScratchPadVectors;
    out     = g_ScratchPad.screen;
    order   = 0;
loop:
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    rise                      = step + (order << 3);
    corners->vx               = x + rise * SELF(Actor)->vel.x;
    g_ScratchPadVectors[0].vy = y + rise * SELF(Actor)->vel.y;
    g_ScratchPadVectors[0].vz = height;
    RotTransPers(corners, (s32*)g_ScratchPad.screen, &depth, &flag);
    spread   = step / 16 + 4 + ((i < 4) ? order / 2 : steps * 2);
    shade    = (7 - i) * 8 + 7;
    shade    = ((shade - phase) << 17) / (8 - steps);
    /* Not setXYWH: retail adds the radius to each corner and stores the far corners first. */
    prim->x0 = prim->x2 = out[0] - spread;
    prim->x1 = prim->x3 = out[0] + spread;
    prim->y0 = prim->y1 = out[1] - spread;
    prim->y2 = prim->y3 = out[1] + spread;
    Area_ApplyTileToQuad((shade & 0xF80000) | AREA_CELL_QUAD_CODE, prim, 1);
    prim->b0 = 0;
    order += steps;
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 3, sizeof(POLY_FT4));
    i++;
    if (i < 8) {
        goto loop;
    }
}

/* D_801F3930 */
PORT(const)
Callback g_AreaStepHandlers[AREA102_STEP_HANDLER_COUNT] = {Area_PillarStart, Area_TickTaskTimer, Area_PillarRise,
                                                           Area_PillarHold, Area_PillarSink};

/* D_801F3944 */
u8 g_AreaMountZubloPillarDelays[AREA102_MOUNT_ZUBLO_PILLAR_DELAYS_BYTES] = {0x55, 0x2D, 0x3C, 0x1E};

/* D_801F3948 */
PORT(const)
Callback g_AreaMountZubloLeaningPillarStepHandlers[AREA102_MOUNT_ZUBLO_LEANING_PILLAR_STEP_HANDLERS_COUNT] = {
    Area_LeaningPillarStart, Area_LeaningPillarWait, Area_DrawTimedStep, Area_LeaningPillarHurt,
    Area_LeaningPillarSink};

/* D_801F395C */
u8 g_AreaMountZubloLeaningPillarDelaysAndExits[AREA102_MOUNT_ZUBLO_LEANING_PILLAR_DELAYS_AND_EXITS_BYTES] = {
    0x73, 0x4B, 0x5A, 0x3C, 0x3D, 0x5F, 0x66, 0x00, 0x80, 0x06, 0x00, 0x27, 0x00, 0x02, 0x01, 0x00, 0x06, 0x28, 0x66,
    0x00, 0x80, 0x3D, 0x00, 0x60, 0x00, 0x02, 0x05, 0x00, 0x43, 0x2E, 0x66, 0x00, 0x00, 0x29, 0x80, 0x4E, 0x01, 0x02,
    0x03, 0x00, 0x28, 0x4E, 0x66, 0x00, 0x00, 0x42, 0x80, 0x2E, 0x01, 0x02, 0x07, 0x00, 0x1C, 0x04, 0x67, 0x00, 0x80,
    0x1C, 0x00, 0x43, 0x00, 0x02, 0x01, 0x00, 0x06, 0x6F, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x0D, 0x00, 0x02, 0x05, 0x00};
/* D_801F39A8 */
u8 g_AreaMountZubloExitListStream[AREA102_MOUNT_ZUBLO_EXIT_LIST_STREAM_BYTES] = {
    0xC3, 0x00, 0x80, 0x19, 0x00, 0x0D, 0x08, 0x00, 0x05, 0x00, 0x61, 0x00,
    0x80, 0x19, 0x00, 0x0D, 0x00, 0x00, 0x05, 0x00, 0x01, 0x00, 0x00, 0x00};
/* D_801F39C0 */
u8* g_AreaMountZubloExitLists[AREA102_MOUNT_ZUBLO_EXIT_LISTS_COUNT]     = {g_AreaMountZubloExitListStream};
/* D_801F39C4 */
u8  g_AreaMountZubloSetupStream[AREA102_MOUNT_ZUBLO_SETUP_STREAM_BYTES] = {
    0xF4, 0x08, 0xF6, 0x00, 0xE0, 0x18, 0x00, 0x07, 0x00, 0x67, 0x1C, 0xE0, 0x18, 0x00, 0x07, 0x00, 0x5A, 0x1C,
    0xE0, 0x18, 0x00, 0x15, 0x00, 0x64, 0x1C, 0xE0, 0x18, 0x00, 0x20, 0x00, 0x56, 0x1C, 0xE0, 0x18, 0x00, 0x14,
    0x00, 0x44, 0x1C, 0xE0, 0x18, 0x00, 0x15, 0x00, 0x42, 0x1C, 0xE0, 0x18, 0x00, 0x1E, 0x00, 0x57, 0x1C, 0xE0,
    0x18, 0x00, 0x2A, 0x00, 0x46, 0x1C, 0xE0, 0x18, 0x00, 0x39, 0x00, 0x64, 0x1C, 0xF8, 0xF6, 0x01, 0xE0, 0x18,
    0x00, 0x08, 0x00, 0x1D, 0x1C, 0xE0, 0x18, 0x00, 0x07, 0x00, 0x1E, 0x1C, 0xE0, 0x18, 0x00, 0x15, 0x00, 0x20,
    0x1C, 0xE0, 0x18, 0x00, 0x11, 0x00, 0x19, 0x1D, 0xE0, 0x18, 0x00, 0x18, 0x00, 0x19, 0x1D, 0xE0, 0x18, 0x00,
    0x1C, 0x00, 0x15, 0x1D, 0xE0, 0x18, 0x00, 0x23, 0x00, 0x0A, 0x1D, 0xE0, 0x18, 0x00, 0x29, 0x00, 0x0A, 0x1D,
    0xE0, 0x18, 0x00, 0x2C, 0x00, 0x0A, 0x1D, 0xE0, 0x18, 0x00, 0x2F, 0x00, 0x0A, 0x1D, 0xE0, 0x18, 0x00, 0x32,
    0x00, 0x0A, 0x1D, 0xE0, 0x18, 0x00, 0x34, 0x00, 0x0A, 0x1D, 0xF8, 0xF5, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x33,
    0x00, 0x2D, 0x37, 0x0C, 0x02, 0x10, 0x00, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x29, 0x00, 0x35, 0x38, 0x14, 0xFF,
    0x00, 0x00, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x39, 0x00, 0x09, 0x39, 0x0B, 0x03, 0x00, 0x00, 0xFF};
/* D_801F3A88 */
u8*      g_AreaMountZubloScripts[AREA102_MOUNT_ZUBLO_SCRIPTS_COUNT] = {(u8*)g_AreaMountZubloScripts};
/* D_801F3A8C */
AreaLoad g_AreaLoad                                                 = {
    g_AreaMountZubloSetupStream,
    NULL,
    &g_AreaLoad,
    NULL,
    g_AreaMountZubloScripts,
    NULL,
    NULL,
    NULL,
    g_AreaMountZubloLeaningPillarDelaysAndExits + 0x4,
    (u8*)g_AreaMountZubloExitLists,
    g_AreaMountZubloExitListStream + 0x14,
    NULL,
    5,
    0,
    0,
    0,
    NULL,
    NULL,
    NULL,
    NULL,
};
