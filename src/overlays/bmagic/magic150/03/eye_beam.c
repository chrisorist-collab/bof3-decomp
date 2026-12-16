/* magic150: one source file; the bytes show no boundary inside this image. */
#include "magic150_03.h"

#include "overlays/bmagic/shared/BMagic_UpdateBattlerMode.inc.c"

static void BMagic_EyeBeamSparksClear(void);

static void BMagic_EyeBeamSparksSpawn(void);
static u8   BMagic_EyeBeamSparksDraw(void);
static void BMagic_EyeBeamDraw(void);

/* func_801EECA4 */
MATCH void BMagic_EyeBeamStart(void) {
    setVector(&g_BMagicEyeBeamState.origin, g_BattleActiveEffect->target.party->pos.x.fixed + 0x14000,
              g_BattleActiveEffect->target.party->pos.y.fixed,
              g_BattleActiveEffect->target.party->pos.z.fixed + (0x2C0 << 16));
    g_BMagicEyeBeamState.radius = 0;
    g_BMagicEyeBeamState.offset = 0;
    g_BMagicEyeBeamState.angle  = 0;
    BMagic_EyeBeamSparksClear();
    SELF(PartyMember)->arg.count = 0x3C;
    SELF(PartyMember)->header.mode += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EED60 */
MATCH void BMagic_EyeBeamCharge(void) {
    u8 timer;

    BMagic_EyeBeamSparksSpawn();
    BMagic_EyeBeamSparksDraw();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* func_801EEDCC */
MATCH void BMagic_EyeBeamWaitSparks(void) {
    if (BMagic_EyeBeamSparksDraw() == 0) {
        SELF(PartyMember)->arg.count   = 4;
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* func_801EEE24 */
MATCH void BMagic_EyeBeamWiden(void) {
    s16* radius;
    u8   timer;

    radius = &g_BMagicEyeBeamState.radius;
    *radius += 0x40;
    g_BMagicEyeBeamState.offset += 96;
    BMagic_EyeBeamDraw();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->arg.count = 120;
        SELF(PartyMember)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_801EEEC4 */
MATCH void BMagic_EyeBeamFire(void) {
    u8 count;

    g_BMagicEyeBeamState.radius = ((g_FrameCount & 0x1) * 16) + 256;
    g_BMagicEyeBeamState.angle -= ANGLE_45;
    BMagic_EyeBeamDraw();
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->arg.count = 4;
        SELF(PartyMember)->header.mode += 1;
        Battle_MarkDamaged(g_Battle.target_selector);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
    }
}

/* func_801EEF80 */
MATCH void BMagic_EyeBeamShrink(void) {
    s16* radius;
    u8   timer;

    radius = &g_BMagicEyeBeamState.radius;
    *radius -= 0x40;
    g_BMagicEyeBeamState.offset -= 96;
    BMagic_EyeBeamDraw();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

static void BMagic_EyeBeamDrawPath(void);

/* func_801EF040 */
MATCH static void BMagic_EyeBeamDrawRing(void) {
    POLY_F4* prim;
    DVECTOR  screen;
    s32      pos[VEC3_AXIS_COUNT];
    u16      angle;
    u8       i;

    angle = 0;
    for (i = 0; i < 16; i++) {
        prim = GFX_CURSOR(POLY_F4);
        SetPolyF4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        pos[0] = g_BMagicEyeBeamState.origin.vx;
        pos[1] = g_BMagicEyeBeamState.origin.vy + ((g_BMagicEyeBeamState.radius * rcos(angle)) >> 4);
        pos[2] = g_BMagicEyeBeamState.origin.vz + ((g_BMagicEyeBeamState.radius * rsin(angle)) << 4);
        Camera_ProjectPoint(pos, &screen);
        setXY0(prim, screen.vx, screen.vy);
        pos[0] = g_BMagicEyeBeamState.origin.vx + TO_COORD(16);
        Camera_ProjectPoint(pos, &screen);
        prim->x1 = screen.vx;
        prim->y1 = screen.vy;
        angle += 0x100;
        pos[0] = g_BMagicEyeBeamState.origin.vx;
        pos[1] = g_BMagicEyeBeamState.origin.vy + ((g_BMagicEyeBeamState.radius * rcos(angle)) >> 4);
        pos[2] = g_BMagicEyeBeamState.origin.vz + ((g_BMagicEyeBeamState.radius * rsin(angle)) << 4);
        Camera_ProjectPoint(pos, &screen);
        prim->x2 = screen.vx;
        prim->y2 = screen.vy;
        pos[0]   = g_BMagicEyeBeamState.origin.vx + TO_COORD(16);
        Camera_ProjectPoint(pos, &screen);
        prim->x3 = screen.vx;
        prim->y3 = screen.vy;
        setRGB0(prim, 128, 0, 0);
        if (MATH_TriangleWinding((Pos2*)&prim->x0, (Pos2*)&prim->x1, (Pos2*)&prim->x2) < 0) {
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
        }
    }
}

/* func_801EF254 */
MATCH static void BMagic_EyeBeamDraw(void) {
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x2C0, 0x100) & HALF_MASK);
    func_801AFE18();
    BMagic_EyeBeamDrawRing();
    BMagic_EyeBeamDrawPath();
}

/* Projects the point and the points half a unit to its left and right to the screen. */
/* func_801EF2C0 */
MATCH static void BMagic_ProjectSpan(ProjectedSpan* span) {
    Camera_ProjectPoint(&span->pos.vx, &span->screen[1]);
    span->pos.vx -= COORD_HALF;
    Camera_ProjectPoint(&span->pos.vx, &span->screen[0]);
    span->pos.vx += TO_COORD(1);
    Camera_ProjectPoint(&span->pos.vx, &span->screen[2]);
}

/* Draws the beam segment between two projected spans. */
/* func_801EF324 */
MATCH static void BMagic_EyeBeamDrawSpiralSegment(Magic150SpanPair* pair) {
    POLY_G4* quad;
    LINE_F2* line;

    quad = GFX_BeginPolyG4(1);
    setXY4(quad, pair->previous.screen[1].vx, pair->previous.screen[1].vy, pair->previous.screen[0].vx,
           pair->previous.screen[0].vy, pair->current.screen[1].vx, pair->current.screen[1].vy,
           pair->current.screen[0].vx, pair->current.screen[0].vy);
    setRGB0(quad, 64, 64, 0);
    setRGB1(quad, 0, 0, 0);
    setRGB2(quad, 64, 64, 0);
    setRGB3(quad, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));

    quad     = GFX_CURSOR(POLY_G4);
    *quad    = quad[-1];
    quad->x1 = pair->previous.screen[2].vx;
    quad->y1 = pair->previous.screen[2].vy;
    quad->x3 = pair->current.screen[2].vx;
    quad->y3 = pair->current.screen[2].vy;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));

    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY2(line, pair->previous.screen[1].vx, pair->previous.screen[1].vy, pair->current.screen[1].vx,
           pair->current.screen[1].vy);
    setRGB0(line, 32, 32, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Draws the beam along its path. */
/* func_801EF4E0 */
MATCH static void BMagic_EyeBeamDrawPath(void) {
    s32 x;
    s32 step;
    u16 angle;
    u16 i;

    func_801AFE18();
    angle = g_BMagicEyeBeamState.angle;
    x     = g_BMagicEyeBeamState.origin.vx;
    setVector(&g_BMagicEyeBeamSpan.current.pos, x,
              g_BMagicEyeBeamState.origin.vy + ((g_BMagicEyeBeamState.offset * rcos(angle)) >> 4),
              g_BMagicEyeBeamState.origin.vz + ((g_BMagicEyeBeamState.offset * rsin(angle)) << 4));
    BMagic_ProjectSpan(&g_BMagicEyeBeamSpan.current);
    step = 0x1000;
    i    = 0;
    do {
        g_BMagicEyeBeamSpan.previous = g_BMagicEyeBeamSpan.current;
        angle += 0x80;
        x += step;
        setVector(&g_BMagicEyeBeamSpan.current.pos, x + RANDOM_MASK(0xFFF) * 16 - 0x8000,
                  g_BMagicEyeBeamState.origin.vy + ((g_BMagicEyeBeamState.offset * rcos(angle)) >> 4),
                  g_BMagicEyeBeamState.origin.vz + ((g_BMagicEyeBeamState.offset * rsin(angle)) << 4));
        step += 0x40;
        i++;
        BMagic_ProjectSpan(&g_BMagicEyeBeamSpan.current);
        BMagic_EyeBeamDrawSpiralSegment(&g_BMagicEyeBeamSpan);
    } while (i < 0x80);
}

/* func_801EF6B0 */
MATCH static void BMagic_EyeBeamSparksClear(void) {
    u8 i;

    g_BMagicEyeBeamSparkCursor = g_BMagicEyeBeamState.sparks;
    i                          = 0;
    do {
        i++;
        g_BMagicEyeBeamSparkCursor->active = 0;
        g_BMagicEyeBeamSparkCursor += 1;
    } while (i < 8);
}

/* func_801EF6F8 */
MATCH static void BMagic_EyeBeamSparksSpawn(void) {
    u8 i;
    g_BMagicEyeBeamSparkCursor = g_BMagicEyeBeamState.sparks;
    i                          = 0;
    do {
        if (g_BMagicEyeBeamSparkCursor->active == 0) {
            g_BMagicEyeBeamSparkCursor->active = 1;
            g_BMagicEyeBeamSparkCursor->offset = 0x300;
            g_BMagicEyeBeamSparkCursor->angle  = (RANDOM_MASK(BYTE_MASK)) << 4;
            g_BMagicEyeBeamSparkCursor->life   = 8;
            break;
        }
        g_BMagicEyeBeamSparkCursor += 1;
        i++;
    } while (i < 8);
}

/* func_801EF790 */
MATCH static void BMagic_EyeBeamSparkDrawDisc(s32 x, s32 y, s16 radius, u8 color, u8 alpha) {
    POLY_G3* prim;
    u16      angle;
    u16      next;

    for (angle = 0; angle < ONE; angle += 0x100) {
        prim = GFX_BeginPolyG3(1);
        setXY2(prim, x, y, x + FIXED_MUL(radius, rcos(angle)), y + FIXED_MUL(radius, rsin(angle)));
        next     = angle + 0x100;
        prim->x2 = x + FIXED_MUL(radius, rcos(next));
        prim->y2 = y + FIXED_MUL(radius, rsin(next));
        setRGB0(prim, color, 0, 0);
        setRGB1(prim, alpha, 0, 0);
        setRGB2(prim, alpha, 0, 0);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
    }
}

/* func_801EF8EC */
MATCH static u8 BMagic_EyeBeamSparksDraw(void) {
    s32     origin[VEC3_AXIS_COUNT];
    DVECTOR screen;
    u8      i;
    u8      drawn;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x2C0, 0x100));
    func_801AFE18();
    drawn                      = 0;
    g_BMagicEyeBeamSparkCursor = g_BMagicEyeBeamState.sparks;
    for (i = 0; i < 8; i++) {
        if (g_BMagicEyeBeamSparkCursor->active != 0) {
            origin[0] = g_BMagicEyeBeamState.origin.vx;
            origin[1] = g_BMagicEyeBeamState.origin.vy +
                        ((g_BMagicEyeBeamSparkCursor->offset * rcos(g_BMagicEyeBeamSparkCursor->angle)) >> 4);
            origin[2] = g_BMagicEyeBeamState.origin.vz +
                        ((g_BMagicEyeBeamSparkCursor->offset * rsin(g_BMagicEyeBeamSparkCursor->angle)) << 4);
            Camera_ProjectPoint(origin, &screen);
            BMagic_EyeBeamSparkDrawDisc(screen.vx, screen.vy, g_BMagicEyeBeamSparkCursor->life, GFX_COLOR_NEUTRAL, 0);
            drawn                              = 1;
            g_BMagicEyeBeamSparkCursor->angle  = g_BMagicEyeBeamSparkCursor->angle + 128;
            g_BMagicEyeBeamSparkCursor->offset = g_BMagicEyeBeamSparkCursor->offset - 96;
            g_BMagicEyeBeamSparkCursor->life   = g_BMagicEyeBeamSparkCursor->life - 1;
            if (g_BMagicEyeBeamSparkCursor->offset == 0) {
                g_BMagicEyeBeamSparkCursor->active = 0;
            }
        }
        g_BMagicEyeBeamSparkCursor += 1;
    }
    return drawn;
}
