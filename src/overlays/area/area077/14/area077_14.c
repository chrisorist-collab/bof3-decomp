/* area077: one source file; the bytes show no boundary inside this image. */
/* The shared area.h gives this symbol no arguments; this image's function reads two. */
#define Area_LighthouseDrawPanel Area_SharedVoidProto
#include "area077_14.h"

#define AREA077_SCRATCH_BYTES                      32
#define AREA077_MATRIX_BYTES                       40
#define AREA077_EXITS_BYTES                        96
#define AREA077_UNK_2_C_BYTES                      16
#define AREA077_SETUP_STREAM_BYTES                 296
#define AREA077_SCRIPT_0_BYTES                     8
#define AREA077_SCRIPT_1_BYTES                     4
#define AREA077_SCRIPT_2_BYTES                     52
#define AREA077_SCRIPT_3_BYTES                     12
#define AREA077_SCRIPT_4_BYTES                     136
#define AREA077_SCRIPT_5_BYTES                     24
#define AREA077_SCRIPT_6_BYTES                     4
#define AREA077_SCRIPTS_COUNT                      7
#define AREA077_LIGHTHOUSE_INSIDE_MODEL_DEFS_COUNT 3
#define AREA077_SCRIPT_14_0_BYTES                  4
#define AREA077_SCRIPT_14_1_BYTES                  4
#define AREA077_SCRIPT_14_2_BYTES                  4
#define AREA077_SCRIPT_14_3_BYTES                  4
#define AREA077_SCRIPT_14_4_BYTES                  4
#define AREA077_SCRIPT_14_5_BYTES                  4
#define AREA077_SCRIPT_14_6_BYTES                  4
#define AREA077_SCRIPT_14_7_BYTES                  8
#define AREA077_SCRIPT_14_8_BYTES                  28
#define AREA077_SCRIPT_14_9_BYTES                  4
#define AREA077_SCRIPT_14_10_BYTES                 4
#define AREA077_SCRIPT_14_11_BYTES                 24
#define AREA077_SCRIPT_14_12_BYTES                 4
#define AREA077_SCRIPT_14_13_BYTES                 4
#define AREA077_SCRIPT_14_14_BYTES                 16
#define AREA077_SCRIPT_14_15_BYTES                 4
#define AREA077_SCRIPT_14_16_BYTES                 4
#define AREA077_SCRIPT_14_17_BYTES                 20
#define AREA077_SCRIPT_14_18_BYTES                 16
#define AREA077_SCRIPT_14_19_BYTES                 20
#define AREA077_SCRIPT_14_20_BYTES                 12
#define AREA077_SCRIPT_14_21_BYTES                 12
#define AREA077_SCRIPT_14_22_BYTES                 12
#define AREA077_SCRIPT_14_23_BYTES                 48
#define AREA077_SCRIPT_14_24_BYTES                 28
#define AREA077_SCRIPT_14_25_BYTES                 32
#define AREA077_SCRIPT_14_26_BYTES                 20
#define AREA077_SCRIPT_14_27_BYTES                 4
#define AREA077_SCRIPT_14_28_BYTES                 4
#define AREA077_SCRIPT_14_29_BYTES                 240
#define AREA077_SCRIPT_14_30_BYTES                 108
#define AREA077_SCRIPT_14_31_BYTES                 168
#define AREA077_SCRIPTS_14_COUNT                   32
#define AREA077_CAMERA_SCRIPT_0_BYTES              24
#define AREA077_CAMERA_SCRIPT_1_BYTES              28
#define AREA077_CAMERA_SCRIPT_2_BYTES              20
#define AREA077_CAMERA_SCRIPTS_COUNT               3
#define AREA077_SETUP_CHAIN_0_BYTES                20
#define AREA077_SETUP_CHAIN_1_BYTES                32
#define AREA077_SETUP_CHAIN_2_BYTES                32
#define AREA077_SETUP_LISTS_COUNT                  3
#define AREA077_STEPS_COUNT                        23

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(77);

static void Area_LighthouseDrawTrace(s32 x, s32 y);
static void Area_LighthouseTrailPush(void);
static void Area_LighthouseDrawTrail(void);
static void Area_DrawSpinTriangle(const SpinEffect* spin);
static void Area_LighthouseDrawSpark(void);

static void Area_LighthouseDrawPanel(s16 x, s16 y);
static s16  Area_LighthouseTraceShift(s32 origin_x, s32 origin_y, s16 scroll_x, s16 scroll_y, s16 radius, s16 focus_x);
static void Area_LighthouseFillRect(s16 x, s16 y, s16 w, s16 h);
static void Area_LighthousePlotPoint(Pos2* pos, u8 shade);
static void Area_LighthouseDrawTraceLines(u8 count, Pos2* current, RECT* rect);
static void Area_DrawLine(Pos2 first, Pos2 second, u8 shade);
static void Area_LighthouseTrailClear(void);
static void Area_LighthouseDrawFan(s32* pos, s16 radius, u8 center_shade, u8 rim_shade);
static void Area_PaletteCopyRow(s32 src_x, s32 src_y, s32 dest_x, s32 dest_y);
static void Area_LighthouseSlideDraw(void);
static void Area_ActorInitSlot(s32 type);
#undef Area_LighthouseDrawPanel
static void Area_LighthouseDrawPanel(s16 x, s16 y);

/* func_801F2C04 */
MATCH static void Area_LighthouseTraceUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaLighthouseTraceModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_LighthouseTraceStart(void) {
    Pos2* points;
    u8    i;

    i      = 0;
    points = AREA_LIGHTHOUSE_TRACE;
    do {
        points[i].vx                = 0;
        /* The Y column is its own address in the original; the two halves load apart. */
        AREA_LIGHTHOUSE_TRACE[i].vy = 0;
        i++;
    } while (i < 32);

    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
    SELF(Actor)->screen_x   = 0;
    SELF(Actor)->screen_y   = 2560;
    SELF(Actor)->sort_key   = 0;
    SELF(Actor)->tint.rgb.r = 0;
    SELF(Actor)->header.mode++;
    if (SYS_TestFlag(g_SceneFlags, 0x25) != 0) {
        SND_SeqStop(0, 0);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* Slides the HUD banner down while its scene flag is set and steps the task out
 * on a cancel press or when the banner reaches its stop line. */
/* func_801F2D0C */
MATCH static void Area_LighthouseTraceTune(void) {
    u8  i;
    s16 count;

    /* FAKE: Area_LighthouseDrawPanel reads two arguments; the shared area prototype gives none. */
    Area_LighthouseDrawPanel(130, 10);
    i = 0;
    do {
        SELF(Actor)->screen_x++;
        if ((s16)SELF(Actor)->screen_x >= 72) {
            SELF(Actor)->screen_x = 0;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x25) != 0) {
            SELF(Actor)->screen_y -= 16;
            if (SELF(Actor)->screen_y < 512) {
                SELF(Actor)->screen_y = 512;
            }
            SELF(Actor)->sort_key = SELF(Actor)->sort_key + ((g_FrameCount & 3) == 0);
            if (SELF(Actor)->sort_key >= 25) {
                SELF(Actor)->sort_key = 24;
            }
            COORD_INT(SELF(Actor)->pos.x) = 0;
        }
        Area_LighthouseTraceShift(130, 10, SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->sort_key,
                                  COORD_INT(SELF(Actor)->pos.x));
        i++;
    } while (i < 2);

    Area_LighthouseDrawTrace(130, 10);
    if (LOW(SELF(Actor)->screen_y) == 0x180200) { /* screen_y 512 with the counter at 24 */
        SELF(Actor)->header.mode++;
    } else if (((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) != 0) ||
               ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CONFIRM]) != 0)) {
        SELF(Actor)->header.mode = 3;
    }
}

/* Slides and spins the banner at (130, 10) while its scene flag is set, then steps the task out
 * on a confirm press or when the banner stops on its line. */
/* func_801F2EC0 */
MATCH static void Area_LighthouseTraceAim(void) {
    u8 i;

    if ((COORD_INT(SELF(Actor)->pos.x) == 8) && ((s16)SELF(Actor)->screen_x == 0x20)) {
        SELF(Actor)->tint.delta.r = -0x80;
    }
    /* FAKE: Area_LighthouseDrawPanel reads two arguments; the shared area prototype gives none. */
    Area_LighthouseDrawPanel(130, 10);
    i = 0;
    do {
        SELF(Actor)->screen_x++;
        if ((s16)SELF(Actor)->screen_x >= 72) {
            SELF(Actor)->screen_x         = 0;
            COORD_INT(SELF(Actor)->pos.x) = (COORD_INT(SELF(Actor)->pos.x) - 8) & 0x1F;
        }
        Area_LighthouseTraceShift(130, 10, SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->sort_key,
                                  COORD_INT(SELF(Actor)->pos.x));
        if ((s16)SELF(Actor)->screen_x == 2) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
        }
        i++;
    } while (i < 2);

    Area_LighthouseDrawTrace(130, 10);
    if ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CONFIRM]) != 0) {
        if ((COORD_INT(SELF(Actor)->pos.x) == 8) && ((u32)(SELF(Actor)->screen_x - 0x1C) < 9)) {
            SYS_SetFlag(g_SceneFlags, 0x26);
        } else {
            SYS_ClearFlag(g_SceneFlags, 0x26);
        }
        SELF(Actor)->header.mode = 3;
    } else if ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) != 0) {
        SELF(Actor)->header.mode = 3;
    }
}

/* func_801F307C */
MATCH static void Area_LighthouseTraceEnd(void) {
    if (SYS_TestFlag(g_SceneFlags, 37)) {
        if (SYS_TestFlag(g_SceneFlags, 38)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x06));
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x04));
        }
    }
    SYS_ClearFlag(g_SceneFlags, 45);
    Actor_Clear();
}

/* func_801F30E8 */
MATCH static void Area_LighthouseDrawPanelLine(s16 x0, s16 y0, s16 x1, s16 y1) {
    LINE_F2* line = GFX_CURSOR(LINE_F2);

    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    line->r0 = g_AreaLighthousePanelR;
    line->g0 = g_AreaLighthousePanelG;
    setXY2(line, x0, y0, x1, y1);
    line->b0 = g_AreaLighthousePanelB;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801F3198 */
MATCH static void Area_AddBlendDrawMode(u8 blend_mode) {
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, blend_mode, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* Draws the village panel at (x, y): the two blended fills, the raised and lowered edge rows, the
 * eight-pixel grid with the bright centre row, and the tinted marks; then the actor tint steps down. */
/* func_801F31EC */
MATCH static void Area_LighthouseDrawPanel(s16 x, s16 y) {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    s16 inner_left;
    s16 inner_top;
    s16 inner_right;
    s16 inner_bottom;
    s16 step;
    s16 r;
    s16 g;
    u8  tint;

    left   = x;
    top    = y;
    right  = x + 0x47;
    bottom = y + 0x47;
    Area_AddBlendDrawMode(2);
    g_AreaLighthousePanelB = 0x40;
    g_AreaLighthousePanelG = 0x40;
    g_AreaLighthousePanelR = 0x40;
    Area_LighthouseFillRect(x, y, 0x48, 0x48);
    Area_AddBlendDrawMode(1);
    g_AreaLighthousePanelG = 0x40;
    g_AreaLighthousePanelB = 0;
    g_AreaLighthousePanelR = 0;
    Area_LighthouseFillRect(x, y, 0x48, 0x48);
    Area_AddBlendDrawMode(1);
    g_AreaLighthousePanelG = 0x40;
    g_AreaLighthousePanelB = 0;
    g_AreaLighthousePanelR = 0;
    inner_left             = x + 3;
    inner_bottom           = y + 0x44;
    inner_right            = x + 0x44;
    inner_top              = y + 3;
    Area_LighthouseDrawPanelLine(left, top, right, top);
    Area_LighthouseDrawPanelLine(left, top, left, bottom);
    Area_LighthouseDrawPanelLine(inner_left, inner_bottom, inner_right, inner_bottom);
    Area_LighthouseDrawPanelLine(inner_right, inner_top, inner_right, inner_bottom);
    Area_AddBlendDrawMode(2);
    Area_LighthouseDrawPanelLine(left, bottom, right, bottom);
    Area_LighthouseDrawPanelLine(right, top, right, bottom);
    Area_LighthouseDrawPanelLine(inner_left, inner_top, inner_right, inner_top);
    Area_LighthouseDrawPanelLine(inner_left, inner_top, inner_left, inner_bottom);
    Area_AddBlendDrawMode(1);
    for (step = 0xC; step < 0x44; step += 8) {
        if (step == 0x24) {
            r = 0x40;
            g = 0;
        } else {
            r = 0;
            g = 0x40;
        }
        g_AreaLighthousePanelR = 0;
        g_AreaLighthousePanelG = 0x40;
        Area_LighthouseDrawPanelLine(x + 4, y + step, x + 0x44, y + step);
        g_AreaLighthousePanelR = r;
        g_AreaLighthousePanelG = g;
        Area_LighthouseDrawPanelLine(x + step, y + 4, x + step, y + 0x44);
    }
    g_AreaLighthousePanelR = 0x80;
    tint                   = SELF(Actor)->tint.rgb.r;
    g_AreaLighthousePanelB = tint;
    g_AreaLighthousePanelG = tint;
    Area_LighthouseDrawPanelLine(x + 4, y + 0x24, x + 0xA, y + 0x24);
    Area_LighthouseDrawPanelLine(x + 0x3E, y + 0x24, x + 0x44, y + 0x24);
    Area_LighthouseDrawPanelLine(x + 0x21, y + 0xC, x + 0x27, y + 0xC);
    Area_LighthouseDrawPanelLine(x + 0x21, y + 0x3C, x + 0x27, y + 0x3C);
    if (SELF(Actor)->tint.rgb.r != 0) {
        SELF(Actor)->tint.rgb.r -= 0x10;
    }
}

/* Appends the banner's leading point to the trail and returns the point's sine offset. */
/* func_801F35E0 */
MATCH static s16 Area_LighthouseTraceShift(s32 origin_x, s32 origin_y, s16 scroll_x, s16 scroll_y, s16 radius,
                                           s16 focus_x) {
    Pos2* current;
    Pos2* next;
    s16   offset;
    s16   y;
    s32   angle;
    s8    i;

    i       = 0x22;
    next    = &AREA_LIGHTHOUSE_TRACE[1];
    current = AREA_LIGHTHOUSE_TRACE;
    do {
        next[i] = current[i];
        i--;
    } while (i >= 0);

    AREA_LIGHTHOUSE_TRACE[0].vx = origin_x + 4 + scroll_x;
    angle                       = ((s16)scroll_y << 4) * (scroll_x - focus_x - 0x20);
    if (angle < 0) {
        angle += 0x3F;
    }
    offset                      = FIXED_MUL((s16)radius, rsin((u16)((u32)angle >> 6)));
    y                           = offset + 0x24;
    AREA_LIGHTHOUSE_TRACE[0].vy = origin_y;
    AREA_LIGHTHOUSE_TRACE[0].vy += y;
    return offset;
}

/* func_801F36E8 */
MATCH static void Area_LighthouseDrawTrace(s32 x, s32 y) {
    RECT rect;

    setRECT(&rect, x + 4, y + 4, 64, 64);
    Area_AddBlendDrawMode(1);
    if (g_AreaLighthouseTraceHeadX >= rect.x && g_AreaLighthouseTraceHeadX < rect.x + rect.w) {
        Area_LighthousePlotPoint(AREA_LIGHTHOUSE_TRACE, 128);
    }
    Area_LighthouseDrawTraceLines(72, AREA_LIGHTHOUSE_TRACE, &rect);
}

/* func_801F3778 */
MATCH static void Area_LighthouseDrawTraceLines(u8 count, Pos2* current, RECT* rect) {
    u8 shade;
    u8 i;

    shade = 0x40;
    for (i = 0; i < count - 1; i++) {
        if (current[1].vx >= rect->x && current[1].vx < rect->x + rect->w) {
            if (current[0].vx >= current[1].vx) {
                Area_DrawLine(current[0], current[1], shade);
            } else {
                Area_LighthousePlotPoint(&current[1], shade);
            }
        }
        if (shade != 0) {
            shade -= 2;
        }
        current++;
    }
}

/* func_801F3898 */
MATCH static void Area_DrawLine(Pos2 first, Pos2 second, u8 shade) {
    Pos2 delta;
    Pos2 swap;
    s16  step;
    s16  error;
    u8   i;

    delta.vx = (second.vx > first.vx) ? second.vx - first.vx : first.vx - second.vx;
    delta.vy = (second.vy > first.vy) ? second.vy - first.vy : first.vy - second.vy;
    if (delta.vy < delta.vx || delta.vy == 0) {
        if (first.vx > second.vx) {
            swap   = first;
            first  = second;
            second = swap;
        }
        step  = (second.vy > first.vy) ? 1 : -1;
        error = -delta.vx;
        for (i = 0; i < delta.vx; i++) {
            Area_LighthousePlotPoint(&first, shade);
            first.vx++;
            error += (u16)delta.vy * 2;
            if (error > 0) {
                first.vy += step;
                error -= (u16)delta.vx * 2;
            }
        }
    } else {
        if (first.vy > second.vy) {
            swap   = first;
            first  = second;
            second = swap;
        }
        step  = (second.vx > first.vx) ? 1 : -1;
        error = -delta.vy;
        for (i = 0; i < delta.vy; i++) {
            Area_LighthousePlotPoint(&first, shade);
            first.vy++;
            error += (u16)delta.vx * 2;
            if (error > 0) {
                first.vx += step;
                error -= (u16)delta.vy * 2;
            }
        }
    }
}

/* func_801F3B48 */
MATCH static void Area_LighthousePlotPoint(Pos2* pos, u8 shade) {
    TILE_1* tile = GFX_CURSOR(TILE_1);

    SetTile1(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, pos->vx, pos->vy);
    setRGB0(tile, shade, shade, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE_1));
}

/* func_801F3BC4 */
MATCH static void Area_LighthouseFillRect(s16 x, s16 y, s16 w, s16 h) {
    TILE* tile = GFX_CURSOR(TILE);

    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    tile->r0 = g_AreaLighthousePanelR;
    tile->g0 = g_AreaLighthousePanelG;
    setXY0(tile, x, y);
    setWH(tile, w, h);
    tile->b0 = g_AreaLighthousePanelB;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801F3C74 */
MATCH static void Area_LighthouseTrailUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaLighthouseTrailModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3CB8 */
MATCH static void Area_LighthouseTrailStart(void) {
    WorldPos_Copy(&SELF(Actor)->pos, &g_ActorSlot1Pos);
    SELF(Actor)->vel.x = 180;
    Area_LighthouseTrailClear();
    SELF(Actor)->header.mode++;
}

/* func_801F3D24 */
MATCH static void Area_LighthouseTrailFollow(void) {
    Actor* task;

    PushMatrix();
    task = SELF(Actor);
    if (task->vel.x == 0xA5) {
        g_AreaLighthouseTrailSpinActive = 1;
    }
    if (task->vel.x >= 0x5B) {
        task->pos.x.fixed = g_ActorSlot1Pos.x.fixed;
        task->pos.y.fixed = g_ActorSlot1Pos.y.fixed;
        task->pos.z.fixed = g_ActorSlot1Pos.z.fixed;
    }
    Area_LighthouseTrailPush();
    Area_LighthouseDrawTrail();
    Area_LighthouseDrawFan((s32*)AREA_LIGHTHOUSE_TRAIL->slots, 128, 128, 0);
    PopMatrix();
    if (--SELF(Actor)->vel.x == 0) {
        Actor_Clear();
    }
}

/* func_801F3E04 */
MATCH static void Area_LighthouseScatterUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaLighthouseScatterModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3E48 */
MATCH static void Area_LighthouseScatterStart(void) {
    SpinEffect* spin;
    s32         i;

    SELF(Actor)->pos.x.fixed = 0x738000;
    SELF(Actor)->pos.y.fixed = 0xB8000;
    {
        Coord sample_x = {SELF(Actor)->pos.x.fixed};
        Coord sample_y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed)) + 0x800000;
    }
    PushMatrix();
    spin = AREA_LIGHTHOUSE_TRAIL->spins;
    i    = 0;
    do {
        Area_InitSpin(spin);
        i += 1;
        spin++;
    } while ((i & BYTE_MASK) < 0x20U);
    PopMatrix();
    SELF(Actor)->vel.x = 0;
    SELF(Actor)->header.mode += 1;
}

/* func_801F3F08 */
MATCH static void Area_LighthouseScatterSpread(void) {
    u8          scratch[AREA077_SCRATCH_BYTES];
    SpinEffect* spin;
    Actor*      work;
    s32         frame;
    u8          index;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    PushMatrix();
    Camera_SetMatrix(scratch);
    spin  = AREA_LIGHTHOUSE_TRAIL->spins;
    index = 0;
    do {
        Area_DrawSpinTriangle(spin);
        work = SELF(Actor);
        spin->spin_angle += 0x10;
        if (work->timer < 4) {
            spin->fade += 0x20;
        } else {
            spin->fade -= 2;
        }
        spin++;
        index += 1;
    } while (index < 0x20);

    PopMatrix();
    work        = SELF(Actor);
    frame       = work->vel.x + 1;
    work->vel.x = frame;
    if (frame >= 185) {
        Actor_Clear();
    }
}

/* func_801F4034 */
MATCH static void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(g_AreaLighthouseCrackleModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F4078 */
MATCH static void Area_LighthouseCrackleStart(void) {
    SELF(Actor)->pos.x.fixed = TO_COORD(116);
    SELF(Actor)->pos.y.fixed = TO_COORD(6);
    {
        Coord sample_x = {SELF(Actor)->pos.x.fixed};
        Coord sample_y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
    }
    SELF(Actor)->vel.x = 300;
    SELF(Actor)->header.mode++;
}

/* func_801F40D4 */
MATCH static void Area_LighthouseCrackle(void) {
    if (SELF(Actor)->vel.x % 30 == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 11));
    }
    if (SELF(Actor)->vel.x % 30 < 15) {
        Area_LighthouseDrawSpark();
    }
    if (--SELF(Actor)->vel.x == 0) {
        Actor_Clear();
    }
}

/* func_801F41B4 */
MATCH static void Area_LighthouseTrailClear(void) {
    AreaSlot* slot = AREA_LIGHTHOUSE_TRAIL->slots;
    u8        i;

    g_AreaLighthouseTrailAngle      = 0;
    g_AreaLighthouseTrailSpinActive = 0;
    for (i = 0; i < AREA_SLOT_COUNT; i++, slot++) {
        slot->pos.x = SELF(Actor)->pos.x.fixed;
        slot->pos.y = SELF(Actor)->pos.y.fixed;
        slot->pos.z = SELF(Actor)->pos.z.fixed;
        slot->angle = 0;
    }
}

/* func_801F4220 */
MATCH static void Area_LighthouseTrailPush(void) {
    AreaSlot* slot;
    s32       cos;
    s32       sin;
    u8        i;

    slot = AREA_LIGHTHOUSE_TRAIL->slots + (AREA_SLOT_COUNT - 2);
    i    = 0;
    do {
        slot[1] = slot[0];
        i++;
        slot--;
    } while (i < AREA_SLOT_COUNT - 1);

    slot        = AREA_LIGHTHOUSE_TRAIL->slots;
    slot->pos.x = SELF(Actor)->pos.x.fixed;
    slot->pos.y = SELF(Actor)->pos.y.fixed;
    slot->pos.z = SELF(Actor)->pos.z.fixed + (rsin((u16) ~(g_FrameCount << 7)) << 10);
    slot->angle = g_AreaLighthouseTrailAngle;
    if (g_AreaLighthouseTrailSpinActive != 0) {
        g_AreaLighthouseTrailAngle += 0x40;
        if (g_AreaLighthouseTrailAngle == 0) {
            g_AreaLighthouseTrailSpinActive = 0;
        }
    }

    i = 0;
    do {
        cos = rcos(slot->angle) << 3;
        sin = rsin(slot->angle) << 11;
        setVector(&slot->edges[0], slot->pos.x, slot->pos.y + cos, slot->pos.z + sin);
        setVector(&slot->edges[1], slot->pos.x, slot->pos.y - cos, slot->pos.z - sin);
        i++;
        slot++;
    } while (i < AREA_SLOT_COUNT);
}

/* Draws the trail ribbon: one fading quad per pair of neighbouring slot edges. */
/* func_801F43C8 */
MATCH static void Area_LighthouseDrawTrail(void) {
    DVECTOR   first;
    DVECTOR   second;
    MATRIX    matrix;
    POLY_G4*  prim;
    AreaSlot* slot;
    s32       tpage;
    u8        i;
    u8        shade;

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, tpage & HALF_MASK);
    Camera_SetMatrix(&matrix);
    Camera_ProjectPoint(&AREA_LIGHTHOUSE_TRAIL->slots->edges[0].vx, &first);
    Camera_ProjectPoint(&AREA_LIGHTHOUSE_TRAIL->slots->edges[1].vx, &second);

    slot  = AREA_LIGHTHOUSE_TRAIL->slots;
    shade = 0x40;
    i     = 0;
    do {
        prim = GFX_CURSOR(POLY_G4);
        slot++;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        i++;
        setXY2(prim, first.vx, first.vy, second.vx, second.vy);
        prim->r0 = prim->r1 = shade;
        prim->g0 = prim->b0 = prim->g1 = prim->b1 = shade / 2;
        Camera_ProjectPoint(&slot->edges[0].vx, &first);
        Camera_ProjectPoint(&slot->edges[1].vx, &second);
        shade--;
        prim->x2 = first.vx;
        prim->y2 = first.vy;
        prim->x3 = second.vx;
        prim->y3 = second.vy;
        prim->r2 = prim->r3 = shade;
        prim->g2 = prim->b2 = prim->g3 = prim->b3 = shade / 2;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    } while (i < AREA_SLOT_COUNT - 1);
}

/* func_801F4550 */
MATCH static void Area_LighthouseDrawGlow(s32* pos, s16 radius) {
    MATRIX matrix;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&matrix);
    Area_LighthouseDrawFan(pos, radius >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, (radius * 2) >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, (radius * 3) >> 2, 0x20, 0);
    Area_LighthouseDrawFan(pos, radius, 0x20, 0);
}

/* Draw a shaded disc at a world position: the projected centre and radius scale a 32-segment fan. */
/* func_801F462C */
MATCH static void Area_LighthouseDrawFan(s32* pos, s16 radius, u8 center_shade, u8 rim_shade) {
    DVECTOR  screen;
    Pos2     size;
    Vec2U16  projected;
    POLY_G3* packet;
    u16      angle;
    u16      next;
    u16      other;
    s16      screen_radius;
    s32      scale;

    Camera_ProjectPoint(pos, &screen);
    size.vx = radius;
    Game_ProjectWorldPoint(pos, &size, &projected);

    screen_radius = projected.x + (g_FrameCount & 1);
    angle         = 0;
    do {
        packet = GFX_BeginPolyG3(1);
        next   = angle + ONE / 32;
        other  = next & ANGLE_MASK;
        setXY2(packet, screen.vx, screen.vy, (s16)(screen.vx + (FIXED_MUL(screen_radius, rcos(angle)))),
               (s16)(screen.vy + (FIXED_MUL(screen_radius, rsin(angle)))));
        packet->x2 = (s16)(screen.vx + (FIXED_MUL(screen_radius, rcos(other))));
        scale      = rsin(other);
        packet->y2 = (s16)(screen.vy + (FIXED_MUL(screen_radius, scale)));
        setRGB0(packet, center_shade, center_shade, center_shade);
        setRGB1(packet, rim_shade, rim_shade, rim_shade);
        setRGB2(packet, rim_shade, rim_shade, rim_shade);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        angle = next;
    } while ((u16)angle < ONE);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

/* func_801F47C8 */
MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 1);
}

/* Shared code, placed here for link order. */
#include "shared/Area_InitSpin.inc.c"

/* func_801F4B80 */
MATCH static void Area_LighthouseDrawSpark(void) {
    VECTOR   first;
    VECTOR   second;
    DVECTOR  screen;
    MATRIX   camera;
    LINE_F2* line;

    second.vx = SELF(Actor)->pos.x.fixed;
    first.vx  = second.vx;
    second.vy = SELF(Actor)->pos.y.fixed;
    first.vy  = second.vy;
    second.vz = SELF(Actor)->pos.z.fixed;
    first.vz  = second.vz;

    first.vx += (RANDOM_MASK(0xFF) << 8) - 0x8000;
    first.vy += (RANDOM_MASK(0xFF) << 8) - 0x8000;
    second.vx += (RANDOM_MASK(0xFF) << 8) - 0x8000;
    second.vy += (RANDOM_MASK(0xFF) << 8) - 0x8000;

    PushMatrix();
    Camera_SetMatrix(&camera);
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    SetSemiTrans(line, 0);
    Camera_ProjectPoint(&first.vx, &screen);
    setXY0(line, screen.vx, screen.vy);
    Camera_ProjectPoint(&second.vx, &screen);
    line->x1 = screen.vx;
    line->y1 = screen.vy;
    line->r0 = line->g0 = line->b0 = 0xC0;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
    PopMatrix();
}

/* func_801F4CDC */
MATCH static void Area_LighthousePaletteUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaLighthousePaletteStepHandlers, SELF(Actor)->header.step);
}

/* func_801F4D20 */
MATCH static void Area_LighthousePaletteStart(void) {
    u16 tile;

    tile = COORD_INT(SELF(Actor)->pos.y);
    if (((LOW(g_SaveData.scene_event_flags[0]) >> 4) & ((tile >> 4) & 0xF)) == (tile & 0xF)) {
        SELF(Actor)->header.step = 3;
        Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 9,
                            g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 0);
    } else {
        SELF(Actor)->header.step += 1;
        Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 1,
                            g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 0);
    }
    Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.secondary[COORD_INT(SELF(Actor)->pos.x)], 8,
                        g_LighthouseInsidePaletteBanks.secondary[COORD_INT(SELF(Actor)->pos.x)], 0);
}

/* func_801F4DF8 */
MATCH static void Area_LighthousePaletteIdle(void) {
    u16 tile;

    Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 1,
                        g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 0);
    Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.secondary[COORD_INT(SELF(Actor)->pos.x)], 8,
                        g_LighthouseInsidePaletteBanks.secondary[COORD_INT(SELF(Actor)->pos.x)], 0);
    tile = COORD_INT(SELF(Actor)->pos.y);
    if (((LOW(g_SaveData.scene_event_flags[0]) >> 4) & ((tile >> 4) & 0xF)) == (tile & 0xF)) {
        SELF(Actor)->timer   = 0;
        SELF(Actor)->counter = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F4EC4 */
MATCH static void Area_LighthousePaletteFadeIn(void) {
    u8  ticks;
    u8  count;
    s32 row;

    ticks = SELF(Actor)->timer;
    if ((ticks % 5) == 0) {
        count = ticks / 5;
        row   = g_LighthouseInsidePaletteBanks.secondary[COORD_INT(SELF(Actor)->pos.x)];
        Area_PaletteCopyRow(row, 8 - count, row, 0);
    }
    SELF(Actor)->timer++;
    if (SELF(Actor)->counter < 9) {
        Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)],
                            SELF(Actor)->counter + 1,
                            g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 0);
    }
    SELF(Actor)->counter++;
    if (SELF(Actor)->timer >= 31) {
        SELF(Actor)->timer   = 0;
        SELF(Actor)->counter = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F4FFC */
MATCH static void Area_LighthousePalettePulse(void) {
    u16 tile;

    if ((SELF(Actor)->timer & 3) == 0) {
        Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.secondary[COORD_INT(SELF(Actor)->pos.x)],
                            g_LighthouseInsidePaletteRows[(SELF(Actor)->timer >> 2) % 6],
                            g_LighthouseInsidePaletteBanks.secondary[COORD_INT(SELF(Actor)->pos.x)], 0);
    }
    Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 9,
                        g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 0);
    tile = COORD_INT(SELF(Actor)->pos.y);
    if (((LOW(g_SaveData.scene_event_flags) >> 4) & ((tile >> 4) & 0xF)) != (tile & 0xF)) {
        if (((SELF(Actor)->timer >> 2) % 6) == 0) {
            SELF(Actor)->timer   = 0;
            SELF(Actor)->counter = 0;
            SELF(Actor)->header.step += 1;
        }
    }
    SELF(Actor)->timer++;
}

/* func_801F515C */
MATCH static void Area_LighthousePaletteFadeOut(void) {
    s32 row;
    u32 block;
    u32 count;
    u8  ticks;

    ticks = SELF(Actor)->timer;
    if ((u8)(ticks % 5) == 0) {
        row = g_LighthouseInsidePaletteBanks.secondary[COORD_INT(SELF(Actor)->pos.x)];
        Area_PaletteCopyRow(row, (u8)(ticks / 5) + 2, row, 0);
    }
    SELF(Actor)->timer++;
    block = SELF(Actor)->counter;
    if ((block & 1) == 0) {
        count = (u8)block;
        if (count < 9) {
            Area_PaletteCopyRow(g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)],
                                g_LighthouseInsideFadeOutRows[count >> 1],
                                g_LighthouseInsidePaletteBanks.primary[COORD_INT(SELF(Actor)->pos.x)], 0);
        }
    }
    SELF(Actor)->counter++;
    if (SELF(Actor)->timer >= 31) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->counter     = 0;
        SELF(Actor)->header.step = 1;
    }
}

/* func_801F529C */
MATCH static void Area_PaletteCopyRow(s32 src_x, s32 src_y, s32 dest_x, s32 dest_y) {
    uptr base;
    s32* src;
    s32* dest;
    s32  i;
    s32  word;

    base = (uptr)MEM_PTR(u8, AREA_PALETTE_WORK);
    i    = 0;
    dest = (s32*)((dest_x << 9) + ((dest_y << 5) + base));
    src  = (s32*)((src_x << 9) + ((src_y << 5) + base));
    do {
        word = *src;
        src += 1;
        i += 1;
        *dest = word;
        dest += 1;
    } while (i < 8);
    g_GfxPalettePending = 1;
}

/* func_801F52F8 */
MATCH static void Area_LighthouseSlideUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaLighthouseSlideStepHandlers, SELF(Actor)->header.step);
}

/* func_801F533C */
MATCH static void Area_LighthouseSlideStart(void) {
    Actor* work;

    work                   = SELF(Actor);
    COORD_INT(work->pos.z) = 800;
    work->header.step += 1;
    Area_LighthouseSlideDraw();
}

/* func_801F5374 */
MATCH static void Area_LighthouseSlideWaitScene(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step++;
    }
    Area_LighthouseSlideDraw();
}

/* func_801F53BC */
MATCH static void Area_LighthouseSlideOut(void) {
    Actor* work = SELF(Actor);

    work->pos.y.fixed += 0x2000;
    COORD_INT(work->pos.z) += 16;
    if (work->pos.y.fixed == TO_COORD(53)) {
        work->header.step++;
    }
    Area_LighthouseSlideDraw();
}

/* func_801F541C */
MATCH static void Area_LighthouseSlideWaitSceneEnd(void) {
    if (g_AreaSceneMode == 0) {
        SELF(Actor)->header.step++;
    }
    Area_LighthouseSlideDraw();
}

/* func_801F5464 */
MATCH static void Area_LighthouseSlideBack(void) {
    Actor* work = SELF(Actor);

    work->pos.y.fixed -= 0x2000;
    COORD_INT(work->pos.z) -= 16;
    if (work->pos.y.fixed == TO_COORD(52)) {
        work->header.step = 1;
    }
    Area_LighthouseSlideDraw();
}

/* func_801F54B8 */
MATCH static void Area_LighthouseSlideDraw(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       x;
    s32       y;

    prim = GFX_CURSOR(POLY_FT4);
    x    = SELF(Actor)->pos.x.fixed >> 9;
    y    = SELF(Actor)->pos.y.fixed >> 9;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = x - 0x4040;
    g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = x - 0x3F40;
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = y - 0x4030;
    g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = y - 0x3FD0;
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = COORD_INT(SELF(Actor)->pos.z) - 0x30;
    g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = COORD_INT(SELF(Actor)->pos.z) + 0x30;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(AREA_SPIN_QUAD_WORD, prim, 1);
    Area_CellAddPrim(0x5D0000, 0x340000, 0, sizeof(POLY_FT4));
}

/* func_801F5608 */
MATCH static void Area_LighthouseGlowUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaLighthouseGlowStepHandlers, SELF(Actor)->header.step);
}

/* func_801F564C */
MATCH static void Area_LighthouseGlowStart(void) {
    SELF(Actor)->timer = 0;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 7)) {
        SELF(Actor)->header.step = 3;
    } else {
        Area_PaletteCopyRow(3, 0, 3, 3);
        SELF(Actor)->header.step++;
    }
}

/* func_801F56C4 */
MATCH static void Area_LighthouseGlowWait(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 7) != 0) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F5710 */
MATCH static void Area_LighthouseGlowBrighten(void) {
    Area_PaletteCopyRow(3, (SELF(Actor)->timer >> 1) + 5, 3, 3);
    Area_PaletteCopyRow(6, (SELF(Actor)->timer >> 1) + 0xB, 6, 9);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 6U) {
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F57BC */
MATCH static void Area_LighthouseGlowCycle(void) {
    Area_PaletteCopyRow(0x3, g_LighthouseInsideGlowBank3Rows[SELF(Actor)->timer & 3], 3, 3);
    Area_PaletteCopyRow(7, g_LighthouseInsideGlowBank7Rows[SELF(Actor)->timer & 0x3], 6, 9);
    Area_PaletteCopyRow(7, g_LighthouseInsideGlowBank7Rows[SELF(Actor)->timer & 0x3] + 1, 6, 10);
    SELF(Actor)->timer++;
}

/* Matches the two cell coordinates and the scene mode against the payload's two trigger
 * records, sets the matched record's flag on the scene event bank and queues SE 0x201. */
/* func_801F5880 */
MATCH s32 Area_LighthouseToggleSwitch(s32 x, s32 y) {
    s32 i;
    u32 id0;
    u32 id1;
    u8* mode;

    if (SYS_TestFlag(g_Scenario6Flags, 0x2C) != 0) {
        return 0;
    }
    i    = 0;
    id0  = x & BYTE_MASK;
    id1  = y & BYTE_MASK;
    mode = &g_Game.members[0].facing;
    for (; i < 2; i++) {
        if (id0 == g_LighthouseInsideSwitchTriggers[i].x && id1 == g_LighthouseInsideSwitchTriggers[i].y &&
            g_LighthouseInsideSwitchTriggers[i].facing == *mode) {
            break;
        }
    }
    if (i == 2) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, g_LighthouseInsideSwitchTriggers[i].flag);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    Scene_StartToggleLock(15);
    return 1;
}

/* func_801F599C */
MATCH static void Area_StartGeneFoundEvent(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 7;
}

/* func_801F59DC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageAnswerSetFromAnswerMessages.inc.c"

/* func_801F5A08 */
MATCH static void Area_AnswerPickScript(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0;
            break;
    }
}

/* func_801F5A58 */
MATCH static void Area_LighthouseEnableSceneMode(void) {
    g_AreaSceneMode = 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}

/* func_801F5A84 */
MATCH static void Area_LighthouseDisableSceneMode(void) {
    g_AreaSceneMode = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}

/* func_801F5AAC */
MATCH static void Area_LighthouseSpawnType3AtMember0(void) {
    Area_ClaimPartyActor(0, g_LighthouseInsideMemberSpawns, 3);
}

/* func_801F5B2C */
MATCH static void Area_LighthouseSpawnType4AtMember0(void) {
    Area_ClaimPartyActor(0, g_LighthouseInsideMember4Slot0Spawns, 4);
}

/* func_801F5BAC */
MATCH static void Area_TakeFlameChrysm(void) {
    Item_Remove(ITEM_CATEGORY_WEAPON, WEAPON_FLAME_CHRYSM, 1, 0);
}

/* func_801F5BD8 */
MATCH static void Area_LighthouseSetSceneEventFlag4(void) {
    SYS_SetFlag(g_SaveData.scene_event_flags, 4U);
}

/* func_801F5C00 */
MATCH static void Area_LighthouseSpawnType2AtMember0(void) {
    Area_ClaimPartyActor(0, g_LighthouseInsideMember2Spawns, 2);
}

/* func_801F5C80 */
MATCH static void Area_LighthouseSpawnType3AtMember1(void) {
    Area_ClaimPartyActor(1, g_LighthouseInsideMember3Slot1Spawns, 3);
}

/* func_801F5D00 */
MATCH static void Area_LighthouseSpawnType3AtMember2(void) {
    Area_ClaimPartyActor(2, g_LighthouseInsideMember3Slot2Spawns, 3);
}

/* func_801F5D80 */
MATCH static void Area_LighthouseLowerCameraWithSound(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY - 0x14;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* func_801F5E04 */
MATCH static void Area_LighthouseSpawnType4AtMember1(void) {
    Area_ClaimPartyActor(1, g_LighthouseInsideMember4Spawn, 4);
}

/* func_801F5E84 */
MATCH static void Area_LighthouseSpawnType4AtMember2(void) {
    Area_ClaimPartyActor(2, g_LighthouseInsideMember4Spawn, 4);
}

/* func_801F5F04 */
MATCH static void Area_LighthouseSpawnType4AtMember0Alt(void) {
    Area_ClaimPartyActor(0, g_LighthouseInsideMember4Spawn, 4);
}

/* func_801F5F84 */
MATCH static void Area_LighthouseSpawnType1AtMember0(void) {
    Area_ClaimPartyActor(0, g_LighthouseInsideMember1Spawns, 1);
}

/* func_801F6004 */
MATCH static void Area_LighthouseSpawnType3AtMember0Alt(void) {
    Area_ClaimPartyActor(0, g_LighthouseInsideMember3AltSpawns, 3);
}

/* func_801F6084 */
MATCH static void Area_LighthouseInitActor4A(void) {
    Area_ActorInitSlot(0x4A);
}

/* func_801F60A4 */
MATCH static void Area_LighthouseInitActor4C(void) {
    Area_ActorInitSlot(0x4C);
}

/* func_801F60C4 */
MATCH static void Area_LighthouseStepJump(void) {
    AreaLoad*    load;
    ScriptState* state;
    u8**         table;
    u8*          base;
    u8*          entry;
    u8           index;
    ScriptState* record;
    u16          value;
    s32          distance;

    state = g_ScriptState;
    load  = g_AreaLoads[g_GameArea.area_id];
    table = (u8**)load->scripts;
    base  = table[state->script_index];
    entry = base + state->cursor;
    index = entry[2];
    if (Scene_StepJumpMove(state, g_LighthouseInsideJumpSteps[index].x, g_LighthouseInsideJumpSteps[index].y, 0x40,
                           -0x400, 4, 0)) {
        record = g_ScriptState;
        value  = record->cursor - 2;
    } else {
        if (index == 4) {
            distance                      = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
            COORD_INT(SELF(Actor)->pos.z) = distance;
            Script_Select(0);
        }
        record = g_ScriptState;
        value  = record->cursor + 1;
    }
    record->cursor = value;
}

/* func_801F61DC */
MATCH static void Area_SetSceneMode2(void) {
    g_AreaSceneMode = 2;
}

/* func_801F61F0 */
MATCH static void Area_ActorInitSlot(s32 type) {
    SpawnedActor* record;
    u8            slot;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        record               = &g_SpawnedActors[slot];
        record->header.flags = ACTOR_FLAG_IN_USE;
        record->type         = type;
    }
}

/* D_801F6250 */
PORT(const)
Callback g_AreaLighthouseTraceModeHandlers[AREA077_LIGHTHOUSE_TRACE_MODE_HANDLERS_COUNT] = {
    Area_LighthouseTraceStart, Area_LighthouseTraceTune, Area_LighthouseTraceAim, Area_LighthouseTraceEnd};

/* D_801F6260 */
PORT(const)
Callback g_AreaLighthouseTrailModeHandlers[AREA077_LIGHTHOUSE_TRAIL_MODE_HANDLERS_COUNT] = {Area_LighthouseTrailStart,
                                                                                            Area_LighthouseTrailFollow};

/* D_801F6268 */
PORT(const)
Callback g_AreaLighthouseScatterModeHandlers[AREA077_LIGHTHOUSE_SCATTER_MODE_HANDLERS_COUNT] = {
    Area_LighthouseScatterStart, Area_LighthouseScatterSpread};

/* D_801F6270 */
PORT(const)
Callback g_AreaLighthouseCrackleModeHandlers[AREA077_LIGHTHOUSE_CRACKLE_MODE_HANDLERS_COUNT] = {
    Area_LighthouseCrackleStart, Area_LighthouseCrackle};

/* D_801F6278 */
AreaLighthousePaletteBanks g_LighthouseInsidePaletteBanks = {
    {5, 11, 12, 13, 14},
    {6, 7, 8, 9, 10, 0, 0},
};

/* D_801F6284 */
PORT(const)
Callback g_AreaLighthousePaletteStepHandlers[AREA077_LIGHTHOUSE_PALETTE_STEP_HANDLERS_COUNT] = {
    Area_LighthousePaletteStart, Area_LighthousePaletteIdle, Area_LighthousePaletteFadeIn, Area_LighthousePalettePulse,
    Area_LighthousePaletteFadeOut};

/* D_801F6298 */
u8 g_LighthouseInsidePaletteRows[AREA077_PALETTE_ROW_COUNT] ALIGNED(4) = {2, 3, 4, 5, 4, 3, 0, 0};
/* D_801F62A0 */
u8 g_LighthouseInsideFadeOutRows[AREA077_PALETTE_ROW_COUNT] ALIGNED(4) = {9, 10, 11, 12, 1, 0, 0, 0};

/* D_801F62A8 */
PORT(const)
Callback g_AreaLighthouseSlideStepHandlers[AREA077_LIGHTHOUSE_SLIDE_STEP_HANDLERS_COUNT] = {
    Area_LighthouseSlideStart, Area_LighthouseSlideWaitScene, Area_LighthouseSlideOut, Area_LighthouseSlideWaitSceneEnd,
    Area_LighthouseSlideBack};

/* D_801F62BC */
PORT(const)
Callback g_AreaLighthouseGlowStepHandlers[AREA077_LIGHTHOUSE_GLOW_STEP_HANDLERS_COUNT] = {
    Area_LighthouseGlowStart, Area_LighthouseGlowWait, Area_LighthouseGlowBrighten, Area_LighthouseGlowCycle};

/* D_801F62CC */
s32 g_LighthouseInsideGlowBank3Rows[AREA077_LIGHTHOUSE_INSIDE_GLOW_BANK_3_ROWS_COUNT] = {9, 10, 11, 10};

/* D_801F62DC */
s32 g_LighthouseInsideGlowBank7Rows[AREA077_LIGHTHOUSE_INSIDE_GLOW_BANK_7_ROWS_COUNT] = {9, 11, 13, 11};

/* D_801F62EC */
u8 g_LighthouseInsideMember4Spawn[AREA077_LIGHTHOUSE_INSIDE_MEMBER_4_SPAWN_BYTES] = {20, 20, 48, 20, 40, 38, 18, 0};

u8 g_AreaMatrix[AREA077_MATRIX_BYTES] = {0, 16, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0,
                                         0, 0,  0, 0, 0, 0, 0, 0,  0, 0, 0, 0, 0, 14, 0, 0, 0, 0, 0, 16};

u8 g_AreaExits[AREA077_EXITS_BYTES] = {
    39, 18, 76, 0, 128, 32,  0,   48, 0, 2, 5, 0, 52,  48, 76, 0, 128, 33, 0,   74, 0, 2, 5, 0,
    9,  18, 77, 0, 128, 115, 0,   19, 0, 2, 1, 0, 115, 20, 77, 0, 128, 9,  0,   19, 0, 2, 5, 0,
    29, 51, 77, 0, 0,   91,  128, 53, 1, 2, 3, 0, 90,  53, 77, 0, 0,   28, 128, 51, 1, 2, 7, 0,
    97, 44, 77, 0, 128, 36,  0,   50, 0, 2, 1, 0, 36,  51, 77, 0, 128, 97, 0,   45, 0, 2, 5, 0};

u8 g_AreaUnk2C[AREA077_UNK_2_C_BYTES] = {90, 48, 135, 1, 7, 128, 1, 0, 39, 14, 129, 1, 1, 128, 1, 0};

u8 g_AreaSetupStream[AREA077_SETUP_STREAM_BYTES] = {
    181, 1,   115, 1,   11,  6,   0,   0,   0,   0,   0,   0,   255, 255, 181, 1,   115, 1,   11,  6,   0,   0,   0,
    1,   0,   1,   255, 255, 181, 1,   115, 1,   11,  6,   0,   0,   0,   2,   0,   2,   255, 255, 224, 24,  0,   0,
    0,   17,  5,   224, 24,  0,   1,   0,   49,  5,   224, 24,  0,   2,   0,   51,  5,   224, 24,  0,   3,   0,   115,
    5,   224, 24,  0,   4,   0,   119, 5,   244, 8,   246, 1,   224, 24,  0,   0,   0,   0,   31,  248, 246, 2,   224,
    24,  0,   93,  0,   52,  26,  248, 245, 249, 6,   244, 8,   246, 0,   241, 2,   39,  253, 241, 2,   42,  5,   1,
    92,  0,   1,   1,   0,   39,  0,   7,   4,   2,   0,   72,  128, 0,   1,   116, 1,   92,  1,   1,   0,   15,  0,
    13,  4,   2,   0,   72,  255, 255, 2,   0,   254, 254, 248, 246, 1,   241, 2,   42,  16,  0,   81,  0,   1,   1,
    1,   115, 1,   11,  6,   0,   0,   8,   0,   0,   253, 241, 2,   44,  0,   0,   81,  0,   1,   1,   1,   115, 1,
    11,  4,   2,   0,   8,   0,   0,   3,   3,   1,   134, 0,   1,   1,   0,   104, 0,   7,   4,   2,   0,   129, 0,
    0,   4,   0,   2,   208, 0,   1,   1,   0,   116, 0,   5,   4,   2,   0,   137, 0,   0,   5,   253, 17,  0,   81,
    0,   1,   1,   1,   115, 1,   11,  6,   0,   0,   8,   0,   0,   254, 254, 248, 245, 250, 144, 1,   2,   0,   0,
    25,  0,   22,  53,  88,  0,   16,  0,   144, 1,   2,   0,   0,   53,  0,   31,  171, 6,   3,   0,   0,   241, 16,
    7,   0,   2,   121, 0,   3,   3,   0,   108, 0,   12,  4,   2,   0,   72,  192, 2,   6,   254, 255};

u8 g_AreaScript0[AREA077_SCRIPT_0_BYTES] = {244, 0, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript1[AREA077_SCRIPT_1_BYTES] = {161, 27, 230, 0};

u8 g_AreaScript2[AREA077_SCRIPT_2_BYTES] = {161, 22,  232, 4,   222, 19,  0,  162, 222, 9,   80, 222, 10,
                                            222, 19,  1,   162, 222, 9,   80, 222, 10,  222, 19, 2,   162,
                                            222, 9,   80,  222, 10,  222, 19, 3,   162, 222, 9,  80,  222,
                                            10,  222, 19,  4,   162, 178, 12, 222, 11,  255, 0,  0,   0};

u8 g_AreaScript3[AREA077_SCRIPT_3_BYTES] = {161, 40, 14, 2, 0, 1, 95, 95, 95, 95, 162, 255};

u8 g_AreaScript4[AREA077_SCRIPT_4_BYTES] = {
    232, 4,   244, 254, 32,  0,   161, 46,  235, 222, 17,  250, 3,   140, 254, 32,  161, 51,  13, 116, 0,   2,   0,
    56,  244, 254, 64,  0,   162, 233, 0,   6,   0,   64,  248, 0,   14,  255, 244, 254, 128, 0,  14,  14,  1,   0,
    253, 161, 53,  14,  17,  1,   0,   253, 162, 161, 55,  14,  18,  1,   0,   253, 222, 20,  95, 95,  178, 9,   222,
    18,  95,  95,  95,  95,  95,  95,  162, 161, 58,  147, 250, 42,  159, 227, 31,  162, 161, 62, 238, 14,  10,  1,
    0,   253, 227, 32,  14,  9,   1,   0,   253, 162, 232, 4,   161, 64,  228, 222, 17,  250, 5,  6,   254, 128, 250,
    7,   8,   254, 128, 250, 3,   0,   254, 128, 161, 69,  250, 7,   14,  254, 128, 162, 230, 0,  0,   0};

u8 g_AreaScript5[AREA077_SCRIPT_5_BYTES] = {232, 3,   244, 255, 32,  0,  161, 64,  235, 14, 1, 0,
                                            1,   243, 5,   6,   253, 96, 162, 235, 230, 0,  0, 0};

u8 g_AreaScript6[AREA077_SCRIPT_6_BYTES] = {255, 0, 0, 0};

u8* g_AreaScripts[AREA077_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6};

/* D_801F65C0 */
AreaDefRow g_LighthouseInsideModelDefs[AREA077_LIGHTHOUSE_INSIDE_MODEL_DEFS_COUNT] = {
    {{21, 1, 0, 208}, (PanelPiece*)AREA_PANEL_BASE          },
    {{22, 1, 0, 208}, (PanelPiece*)(AREA_PANEL_BASE + 0x348)},
    {{2, 1, 0, 144},  (PanelPiece*)(AREA_PANEL_BASE + 0x690)},
};

u8 g_AreaScript14_0[AREA077_SCRIPT_14_0_BYTES] = {131, 0, 1, 2};

u8 g_AreaScript14_1[AREA077_SCRIPT_14_1_BYTES] = {131, 3, 4, 5};

u8 g_AreaScript14_2[AREA077_SCRIPT_14_2_BYTES] = {131, 6, 7, 8};

u8 g_AreaScript14_3[AREA077_SCRIPT_14_3_BYTES] = {131, 9, 10, 11};

u8 g_AreaScript14_4[AREA077_SCRIPT_14_4_BYTES] = {131, 12, 13, 14};

u8 g_AreaScript14_5[AREA077_SCRIPT_14_5_BYTES] = {131, 15, 16, 17};

u8 g_AreaScript14_6[AREA077_SCRIPT_14_6_BYTES] = {131, 18, 19, 20};

u8 g_AreaScript14_7[AREA077_SCRIPT_14_7_BYTES] = {3, 0, 128, 128, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA077_SCRIPT_14_8_BYTES] = {222, 0,   14,  16, 0,   0,  253, 222, 4, 227, 11, 14,  1, 0,
                                                  0,   253, 222, 1,  162, 95, 95,  160, 3, 161, 3,  239, 0, 0};

u8 g_AreaScript14_9[AREA077_SCRIPT_14_9_BYTES] = {161, 3, 239, 0};

u8 g_AreaScript14_10[AREA077_SCRIPT_14_10_BYTES] = {161, 3, 239, 0};

u8 g_AreaScript14_11[AREA077_SCRIPT_14_11_BYTES] = {95, 95, 95, 95, 222, 3,  159, 95,  95, 227, 13, 222,
                                                    5,  95, 95, 95, 95,  95, 95,  160, 1,  161, 1,  239};

u8 g_AreaScript14_12[AREA077_SCRIPT_14_12_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_13[AREA077_SCRIPT_14_13_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_14[AREA077_SCRIPT_14_14_BYTES] = {95, 95, 95, 95, 95, 95, 227, 14, 222, 2, 159, 160, 1, 161, 1, 239};

u8 g_AreaScript14_15[AREA077_SCRIPT_14_15_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_16[AREA077_SCRIPT_14_16_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_17[AREA077_SCRIPT_14_17_BYTES] = {222, 6,  159, 162, 161, 2,  13, 46,  0,  7,
                                                    0,   72, 161, 5,   95,  95, 95, 161, 10, 239};

u8 g_AreaScript14_18[AREA077_SCRIPT_14_18_BYTES] = {161, 2, 13, 48, 0, 6, 5, 72, 161, 5, 95, 95, 95, 161, 10, 239};

u8 g_AreaScript14_19[AREA077_SCRIPT_14_19_BYTES] = {161, 2,  13, 48, 0,   8,  5,   72, 162, 161,
                                                    5,   95, 95, 95, 160, 10, 161, 10, 239, 0};

u8 g_AreaScript14_20[AREA077_SCRIPT_14_20_BYTES] = {95, 95, 95, 222, 2, 159, 161, 15, 239, 0, 0, 0};

u8 g_AreaScript14_21[AREA077_SCRIPT_14_21_BYTES] = {95, 95, 95, 222, 7, 159, 161, 15, 239, 0, 0, 0};

u8 g_AreaScript14_22[AREA077_SCRIPT_14_22_BYTES] = {95, 95, 95, 222, 8, 159, 160, 15, 161, 15, 239, 0};

u8 g_AreaScript14_23[AREA077_SCRIPT_14_23_BYTES] = {
    222, 6, 159, 222, 9,   222, 10,  88, 222, 9,  222, 10, 88,  222, 11, 97, 222, 14, 159, 160, 21, 161, 24, 14,
    15,  0, 1,   44,  238, 228, 232, 4,  47,  47, 47,  47, 161, 27,  95, 95, 222, 3,  159, 161, 30, 239, 0,  0};

u8 g_AreaScript14_24[AREA077_SCRIPT_14_24_BYTES] = {161, 24,  14, 15, 0,  1,   44, 238, 228, 232, 4,   47, 47, 47,
                                                    47,  161, 27, 95, 95, 222, 12, 159, 161, 30,  239, 0,  0,  0};

u8 g_AreaScript14_25[AREA077_SCRIPT_14_25_BYTES] = {161, 24, 14, 15,  0,   1,   44, 238, 228, 232, 4,
                                                    47,  47, 47, 47,  161, 27,  95, 95,  222, 13,  159,
                                                    95,  95, 95, 160, 28,  161, 30, 239, 0,   0};

u8 g_AreaScript14_26[AREA077_SCRIPT_14_26_BYTES] = {14, 16, 0,  0,   253, 95,  95, 95,  228, 32,
                                                    40, 48, 56, 160, 40,  161, 99, 239, 0,   0};

u8 g_AreaScript14_27[AREA077_SCRIPT_14_27_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_28[AREA077_SCRIPT_14_28_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_29[AREA077_SCRIPT_14_29_BYTES] = {
    13,  116, 0,   7,   0,   56, 161, 42,  227, 28,  162, 145, 0,   34, 159, 161, 46, 72,  161, 48, 95,  95,  95,  148,
    0,   28,  159, 161, 50,  64, 56,  14,  49,  0,   0,   84,  14,  5,  0,   0,   82, 14,  41,  0,  0,   84,  14,  5,
    0,   0,   82,  14,  49,  0,  0,   84,  14,  5,   0,   0,   82,  14, 41,  0,   0,  84,  14,  5,  0,   0,   82,  162,
    161, 54,  64,  72,  16,  24, 162, 161, 56,  222, 14,  159, 14,  9,  0,   1,   58, 238, 14,  52, 0,   0,   253, 161,
    57,  222, 16,  159, 161, 59, 14,  1,   0,   0,   253, 162, 161, 61, 14,  45,  0,  0,   84,  14, 1,   0,   0,   82,
    14,  37,  0,   0,   84,  14, 1,   1,   0,   82,  88,  14,  45,  0,  0,   84,  14, 1,   0,   0,  82,  14,  37,  0,
    0,   84,  14,  1,   0,   0,  82,  14,  45,  0,   0,   84,  14,  1,  0,   0,   82, 14,  37,  0,  0,   84,  14,  1,
    0,   0,   82,  162, 161, 64, 14,  52,  0,   0,   253, 161, 65,  14, 74,  0,   0,  253, 14,  52, 0,   253, 14,  7,
    0,   0,   253, 161, 68,  14, 35,  0,   0,   84,  14,  7,   0,   0,  82,  161, 70, 147, 0,   30, 159, 161, 72,  95,
    95,  14,  51,  0,   0,   84, 14,  7,   0,   0,   82,  14,  43,  0,  0,   84,  14, 7,   0,   0,  82,  161, 73,  239};

u8 g_AreaScript14_30[AREA077_SCRIPT_14_30_BYTES] = {
    13,  114, 0,   8,   5,  56, 161, 44,  64,  72,  162, 161, 46,  72, 161, 49,  16,  72,  32, 162, 161, 52,
    222, 12,  159, 161, 56, 95, 84,  14,  52,  0,   0,   253, 161, 57, 222, 7,   159, 161, 60, 14,  1,   0,
    0,   253, 161, 64,  14, 52, 0,   0,   253, 161, 65,  14,  7,   0,  0,   253, 161, 68,  14, 35,  0,   0,
    84,  14,  7,   0,   0,  84, 162, 161, 70,  222, 7,   159, 161, 72, 95,  95,  14,  51,  0,  0,   84,  14,
    7,   0,   0,   82,  14, 43, 0,   0,   84,  14,  7,   0,   0,   82, 161, 73,  239, 0,   0,  0};

u8 g_AreaScript14_31[AREA077_SCRIPT_14_31_BYTES] = {
    13,  117, 0,   8,   5,   56,  161, 43,  100, 84,  228, 82,  99,  84,  228, 82,  100, 84,  228, 82,  99,
    84,  228, 82,  162, 161, 46,  14,  55,  0,   0,   253, 161, 48,  14,  53,  0,   0,   253, 95,  95,  95,
    228, 40,  227, 29,  32,  24,  16,  162, 161, 52,  222, 13,  159, 227, 30,  162, 161, 56,  95,  84,  14,
    52,  0,   0,   253, 95,  95,  95,  95,  162, 222, 8,   159, 95,  161, 57,  162, 161, 60,  14,  1,   0,
    0,   253, 162, 161, 63,  222, 13,  159, 227, 33,  162, 161, 64,  14,  52,  0,   0,   253, 161, 65,  14,
    7,   0,   0,   253, 227, 39,  162, 161, 67,  227, 34,  95,  95,  95,  95,  162, 14,  35,  0,   0,   84,
    14,  7,   0,   0,   82,  161, 70,  222, 8,   159, 95,  162, 161, 72,  95,  95,  14,  51,  0,   0,   84,
    14,  7,   0,   0,   82,  14,  43,  0,   0,   84,  14,  7,   0,   0,   82,  95,  162, 161, 73,  239, 0};

u8* g_AreaScripts14[AREA077_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31};

u8 g_AreaCameraScript0[AREA077_CAMERA_SCRIPT_0_BYTES] = {161, 1,  13, 38, 0, 7, 0, 131, 227, 15,  162, 161,
                                                         3,   95, 13, 46, 0, 7, 0, 131, 162, 239, 0,   0};

u8 g_AreaCameraScript1[AREA077_CAMERA_SCRIPT_1_BYTES] = {243, 7,   20, 2,   64, 160, 22, 161, 23, 13, 28,  5,   4, 5,
                                                         131, 232, 4,  161, 25, 13,  41, 5,   4,  5,  131, 239, 0, 0};

u8 g_AreaCameraScript2[AREA077_CAMERA_SCRIPT_2_BYTES] = {161, 45, 250, 7, 24, 253, 64, 162, 232, 4,
                                                         161, 47, 250, 3, 24, 253, 64, 162, 239, 0};

u8* g_AreaCameraScripts[AREA077_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

u8 g_AreaSetupChain0[AREA077_SETUP_CHAIN_0_BYTES] = {241, 2,   41,  208, 0, 0,  19,  208, 8, 128,
                                                     11,  253, 208, 0,   0, 19, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA077_SETUP_CHAIN_1_BYTES] = {241, 11, 7,   241, 11,  0,   208, 0,   32,  248, 253,
                                                     208, 0,  32,  249, 208, 8,   128, 33,  254, 253, 208,
                                                     0,   32, 249, 208, 8,   128, 33,  254, 255, 0};

u8 g_AreaSetupChain2[AREA077_SETUP_CHAIN_2_BYTES] = {241, 11, 7,   241, 11,  0,   208, 0,   32,  248, 253,
                                                     208, 0,  32,  249, 208, 8,   128, 34,  254, 253, 208,
                                                     0,   32, 249, 208, 8,   128, 34,  254, 255, 0};

u8* g_AreaSetupLists[AREA077_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2};

PORT(const)
Callback g_AreaSteps[AREA077_STEPS_COUNT] = {UI_MessageAnswerSetFromAnswerMessages,
                                             Area_AnswerPickScript,
                                             Area_LighthouseEnableSceneMode,
                                             Area_LighthouseDisableSceneMode,
                                             Area_LighthouseSpawnType3AtMember0,
                                             Area_LighthouseSpawnType4AtMember0,
                                             Area_TakeFlameChrysm,
                                             Area_LighthouseSetSceneEventFlag4,
                                             Area_LighthouseSpawnType2AtMember0,
                                             Area_LighthouseSpawnType3AtMember1,
                                             Area_LighthouseSpawnType3AtMember2,
                                             Area_LighthouseLowerCameraWithSound,
                                             Area_AddCameraOffsetY20,
                                             Area_ResetCameraOffsetY,
                                             Area_LighthouseSpawnType4AtMember1,
                                             Area_LighthouseSpawnType4AtMember2,
                                             Area_LighthouseSpawnType4AtMember0Alt,
                                             Area_LighthouseSpawnType1AtMember0,
                                             Area_LighthouseSpawnType3AtMember0Alt,
                                             Area_LighthouseInitActor4A,
                                             Area_LighthouseInitActor4C,
                                             Area_LighthouseStepJump,
                                             Area_SetSceneMode2};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_LighthouseInsideModelDefs,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[8],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       7,
                       1,
                       0,
                       0,
                       g_AreaSteps,
                       g_AreaMatrix,
                       &g_AreaSteps[2],
                       NULL};

/* D_801F6B14 */
AreaSwitchTrigger g_LighthouseInsideSwitchTriggers[AREA077_SWITCH_TRIGGER_COUNT] ALIGNED(4) = {
    {51, 29, 7, 5},
    {25, 29, 7, 6},
};

/* D_801F6B1C */
u16 g_AreaAnswerMessages[AREA077_ANSWER_MESSAGE_COUNT] = {2, 3, 4, 5, 6, 0xFFFF};

/* D_801F6B28 */
u8    g_LighthouseInsideMemberSpawns[AREA077_SPAWN_SIZE] ALIGNED(4)       = {28, 28, 58, 28, 44, 48, 20, 0};
/* g_LighthouseInsideMember4Slot0Spawns */
/* D_801F6B30 */
u8    g_LighthouseInsideMember4Slot0Spawns[AREA077_SPAWN_SIZE] ALIGNED(4) = {20, 20, 40, 20, 40, 38, 18, 0};
/* g_LighthouseInsideMember2Spawns */
/* D_801F6B38 */
u8    g_LighthouseInsideMember2Spawns[AREA077_SPAWN_SIZE] ALIGNED(4)      = {28, 28, 58, 28, 48, 38, 18, 0};
/* g_LighthouseInsideMember3Slot1Spawns */
/* D_801F6B40 */
u8    g_LighthouseInsideMember3Slot1Spawns[AREA077_SPAWN_SIZE] ALIGNED(4) = {28, 28, 48, 28, 48, 34, 20, 0};
/* g_LighthouseInsideMember3Slot2Spawns */
/* D_801F6B48 */
u8    g_LighthouseInsideMember3Slot2Spawns[AREA077_SPAWN_SIZE] ALIGNED(4) = {24, 28, 44, 28, 48, 34, 20, 0};
/* g_LighthouseInsideMember1Spawns */
/* D_801F6B50 */
u8    g_LighthouseInsideMember1Spawns[AREA077_SPAWN_SIZE] ALIGNED(4)      = {28, 28, 48, 28, 48, 38, 20, 0};
/* g_LighthouseInsideMember3AltSpawns */
/* D_801F6B58 */
u8    g_LighthouseInsideMember3AltSpawns[AREA077_SPAWN_SIZE] ALIGNED(4)   = {28, 28, 48, 28, 48, 38, 20, 0};
/* g_LighthouseInsideJumpSteps */
/* D_801F6B60 */
Step2 g_LighthouseInsideJumpSteps[AREA077_JUMP_STEP_COUNT] ALIGNED(4)     = {
    {0,  -12},
    {16, 0  },
    {10, 0  },
    {12, 0  },
    {10, 0  },
    {97, 107},
};
/* D_801F6B6C */
u8 g_AreaLighthousePanelR ALIGNED(4) = 0;
/* D_801F6B70 */
u8 g_AreaLighthousePanelG ALIGNED(4) = 0;
/* D_801F6B74 */
u8 g_AreaLighthousePanelB ALIGNED(4) = 0;
