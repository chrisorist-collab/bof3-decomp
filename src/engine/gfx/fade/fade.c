/* The screen fades to and from black. */
#include "engine/slus/slus.h"
#include "hooks/viewport.h"

static s32 GFX_FadeUpdateScreen(u16* level, s32 delta, char semi_trans, u32 order, u8 blend_mode);

static void GFX_FadeRunWhite(s32 delta, s32 semi_trans, s32 order);

static void GFX_FadeRunBlack(s32 delta, s32 semi_trans, s32 order);

/* Arms the full-screen tint fade with delta 0x800, semi-transparency 1 and order 0 through GFX_FadeRunBlack. */
/* func_8014EDF0 */
MATCH void GFX_FadeToBlack(void) {
    GFX_FadeRunBlack(0x800, 1, 0);
}

/* Calls GFX_FadeRunBlack with delta -0x800, semi-transparency 1 and order 0. */
/* func_8014EE18 */
MATCH void GFX_FadeFromBlack(void) {
    GFX_FadeRunBlack(-0x800, 1, 0);
}

/* Calls GFX_FadeRunBlack with delta 0x2000, semi-transparency 1 and order 0. */
/* func_8014EE40 */
MATCH void GFX_FadeToBlackFast(void) {
    GFX_FadeRunBlack(0x2000, 1, 0);
}

/* Calls GFX_FadeRunBlack with delta -0x2000, semi-transparency 1 and order 0. */
/* func_8014EE68 */
MATCH void GFX_FadeFromBlackFast(void) {
    GFX_FadeRunBlack(-0x2000, 1, 0);
}

/* Calls GFX_FadeRunBlack with delta 0x400, semi-transparency 1 and order 0. */
/* func_8014EE90 */
MATCH void GFX_FadeToBlackSlow(void) {
    GFX_FadeRunBlack(0x400, 1, 0);
}

/* Calls GFX_FadeRunBlack with delta -0x400, semi-transparency 1 and order 0. */
/* func_8014EEB8 */
MATCH void GFX_FadeFromBlackSlow(void) {
    GFX_FadeRunBlack(-0x400, 1, 0);
}

/* Calls GFX_FadeRunBlack with delta 0x800, semi-transparency 1 and order 2. */
/* func_8014EEE0 */
MATCH void GFX_FadeToBlackFront(void) {
    GFX_FadeRunBlack(0x800, 1, 2);
}

/* Calls GFX_FadeRunBlack with delta -0x800, semi-transparency 1 and order 2. */
/* func_8014EF08 */
MATCH void GFX_FadeFromBlackFront(void) {
    GFX_FadeRunBlack(-0x800, 1, 2);
}

/* Calls GFX_FadeRunWhite with delta 0x800, semi-transparency 1 and order 0. */
/* func_8014EF30 */
MATCH void GFX_FadeToWhite(void) {
    GFX_FadeRunWhite(0x800, 1, 0);
}

/* Calls GFX_FadeRunWhite with delta -0x800, semi-transparency 1 and order 0. */
/* func_8014EF58 */
MATCH void GFX_FadeFromWhite(void) {
    GFX_FadeRunWhite(-0x800, 1, 0);
}

/* Advances both coordinate words of the shared target and counts its distance cell down while the step reports incomplete; then releases the thread. */
/* func_8014EF80 */
MATCH void GFX_ZoomToBlackSlow(void) {
    s32          flag;
    CameraAngle* angle;
    u16          fade_level;
    u16          angle_x;
    u16          angle_z;
    u16          offset_z;

    flag       = 2;
    angle      = &g_AreaCameraAngle;
    fade_level = 0;

loop:
    if ((GFX_FadeUpdateScreen(&fade_level, 0x400, 1, GFX_LAYER_TOP, flag) & BYTE_MASK) == 0) {
        angle_x                  = angle->vx;
        offset_z                 = g_AreaCameraOffsetZ;
        g_AreaCameraRefreshCount = flag;
        angle_x += 0xB;
        angle->vx = angle_x;
        /* FAKE: hold the second coordinate load after the first store. */
        do {
            angle_z = angle->vz;
        } while (0);
        offset_z -= 0x32;
        /* FAKE: hold the count store ahead of the coordinate add. */
        do {
            g_AreaCameraOffsetZ = offset_z;
        } while (0);
        angle->vz = angle_z + 0xB;
        SYS_ThreadWait(1);
        /* Retail keeps this spin as a goto loop (as in GFX_SpinToBlack). */
        goto loop;
    }

    SYS_ThreadExit();
}

/* Initializes two coordinates and fades them toward an endpoint while waiting for the scheduler. */
/* func_8014F024 */
MATCH void GFX_ZoomFromBlackSlow(void) {
    u16          level;
    s32          iterations;
    s32          status;
    s32          masked_status;
    CameraAngle* coordinates;
    u16*         second_coordinate;
    u16          first_value;
    u16          second_value;
    u16          countdown;

    status                   = 0;
    iterations               = 0;
    level                    = 0x7FFF;
    g_AreaCameraAngle.vx     = -341;
    g_AreaCameraAngle.vz     = 853;
    g_AreaCameraRefreshCount = 2;

    do {
        GFX_FadeUpdateScreen(&level, -0x400, 1, GFX_LAYER_TOP, TPAGE_ABR_SUB);
        SYS_ThreadWait(1U);
        iterations++;
    } while (iterations < 5);

    masked_status     = status & BYTE_MASK;
    coordinates       = &g_AreaCameraAngle;
    second_coordinate = (u16*)&coordinates->vz;
    do {
        if (masked_status == 0) {
            status = GFX_FadeUpdateScreen(&level, -0x400, 1, GFX_LAYER_TOP, TPAGE_ABR_SUB);
        }
        first_value              = coordinates->vx;
        second_value             = coordinates->vz;
        g_AreaCameraRefreshCount = 2;
        first_value -= 0xB;
        coordinates->vx = first_value;
        /* FAKE: keep counter load ordered. */
        FAKE_BARRIER();
        countdown = g_AreaCameraOffsetZ;
        second_value -= 0xB;
        coordinates->vz = second_value;
        countdown += 0x32;
        g_AreaCameraOffsetZ = countdown;
        if ((s16)countdown == 0x5DC) {
            break;
        }
        SYS_ThreadWait(1U);
        masked_status = status & BYTE_MASK;
    } while (1);

    coordinates->vx          = -0x2AA;
    *second_coordinate       = 0x200;
    g_AreaCameraRefreshCount = 2;
    SYS_ThreadExit();
}

/* Arms the fade timer and mode byte, then calls GFX_FadeRunBlack with delta -0x800, semi-transparency 1 and order 0. */
/* func_8014F16C */
MATCH void GFX_StartBlackFade(void) {
    g_AreaCameraOffsetZ      = 0x5DC;
    g_AreaCameraRefreshCount = 2;
    GFX_FadeRunBlack(-0x800, 1, 0);
}

/* Calls GFX_FadeRunBlack with delta 0x200, semi-transparency 1 and order 0. */
/* func_8014F1AC */
MATCH void GFX_FadeToBlackSlower(void) {
    GFX_FadeRunBlack(0x200, 1, 0);
}

/* Calls GFX_FadeRunBlack with delta -0x200, semi-transparency 1 and order 0. */
/* func_8014F1D4 */
MATCH void GFX_FadeFromBlackSlower(void) {
    GFX_FadeRunBlack(-0x200, 1, 0);
}

/* Calls GFX_FadeRunWhite with delta 0x200, semi-transparency 1 and order 0. */
/* func_8014F1FC */
MATCH void GFX_FadeToWhiteSlower(void) {
    GFX_FadeRunWhite(0x200, 1, 0);
}

/* Calls GFX_FadeRunWhite with delta -0x200, semi-transparency 1 and order 0. */
/* func_8014F224 */
MATCH void GFX_FadeFromWhiteSlower(void) {
    GFX_FadeRunWhite(-0x200, 1, 0);
}

/* Spins GFX_FadeUpdateScreen until it reports a nonzero masked status. */
/* func_8014F24C */
MATCH void GFX_ZoomToBlackSlower(void) {
    s32          refresh_count;
    CameraAngle* angle;
    u16          fade_level;
    u16          angle_x;
    u16          angle_z;
    u16          offset_z;

    refresh_count = 2;
    angle         = &g_AreaCameraAngle;
    fade_level    = 0;

loop:
    if ((GFX_FadeUpdateScreen(&fade_level, 0x200, 1, GFX_LAYER_TOP, refresh_count) & BYTE_MASK) == 0) {
        angle_x                  = angle->vx;
        offset_z                 = g_AreaCameraOffsetZ;
        g_AreaCameraRefreshCount = refresh_count;
        angle_x += 0xB;
        angle->vx = angle_x;
        /* FAKE: hold the second coordinate load after the first store. */
        do {
            angle_z = angle->vz;
        } while (0);
        offset_z -= 0x32;
        /* FAKE: hold the count store ahead of the coordinate add. */
        do {
            g_AreaCameraOffsetZ = offset_z;
        } while (0);
        angle->vz = angle_z + 0xB;
        SYS_ThreadWait(1);
        /* Retail keeps this spin as a goto loop (as in GFX_SpinToBlack). */
        goto loop;
    }
    SYS_ThreadExit();
}

/* Moves two shared coordinates toward a limit while waiting for the scheduler. */
/* func_8014F2F0 */
MATCH void GFX_FadeCameraZoomOut(void) {
    u16          level;
    s32          iteration;
    s32          result;
    s32          active_result;
    CameraAngle* position;
    u16*         next_position;
    u16          first_coordinate;
    u16          second_coordinate;
    u16          offset_z;

    result                   = 0;
    iteration                = 0;
    level                    = 0x7FFF;
    g_AreaCameraAngle.vx     = -341;
    g_AreaCameraAngle.vz     = 853;
    g_AreaCameraRefreshCount = 2;

    do {
        GFX_FadeUpdateScreen(&level, -0x400, 1, GFX_LAYER_TOP, TPAGE_ABR_SUB);
        SYS_ThreadWait(1U);
        iteration++;
    } while (iteration < 5);

    active_result = result & BYTE_MASK;
    position      = &g_AreaCameraAngle;
    next_position = (u16*)&position->vz;
    for (;;) {
        if (active_result == 0) {
            result = GFX_FadeUpdateScreen(&level, -0x400, 1, GFX_LAYER_TOP, TPAGE_ABR_SUB);
        }

        first_coordinate         = position->vx;
        second_coordinate        = position->vz;
        g_AreaCameraRefreshCount = 2;
        first_coordinate -= 0xB;
        position->vx = first_coordinate;
        /* FAKE: keep offset_z load ordered. */
        FAKE_BARRIER();
        offset_z = g_AreaCameraOffsetZ;
        second_coordinate -= 0xB;
        position->vz = second_coordinate;
        offset_z += 0x32;
        g_AreaCameraOffsetZ = offset_z;
        if ((s16)offset_z == 1500) {
            break;
        }
        SYS_ThreadWait(1U);
        active_result = result & BYTE_MASK;
    }

    position->vx             = -0x2AA;
    *next_position           = 0x200;
    g_AreaCameraRefreshCount = 2;
    SYS_ThreadExit();
}

/* Calls GFX_FadeRunBlack with delta 0x100, semi-transparency 1 and order 0. */
/* func_8014F438 */
MATCH void GFX_FadeToBlackSlowest(void) {
    GFX_FadeRunBlack(0x100, 1, 0);
}

/* Spins the shared tint step on the g_AreaCameraAngle.vz rotation cell until the step reports completion, then clears the six tint bytes and releases the thread. */
/* func_8014F460 */
MATCH void GFX_SpinToBlack(void) {
    s32  flag;
    u16* angle;
    u16  fade_level;

    flag       = 2;
    angle      = (u16*)&g_AreaCameraAngle.vz;
    fade_level = 0;

loop:
    if ((GFX_FadeUpdateScreen(&fade_level, 0x800, 1, GFX_LAYER_TOP, flag) & BYTE_MASK) == 0) {
        *angle = (*angle + 0x20) & ANGLE_MASK;
        SYS_ThreadWait(1);
        /* Retail keeps this spin as a goto loop (as in GFX_FadeRunWhite). */
        goto loop;
    }

    g_GfxBuffers[1].draw.b0 = 0;
    g_GfxBuffers[1].draw.g0 = 0;
    g_GfxBuffers[1].draw.r0 = 0;
    g_GfxBuffers[0].draw.b0 = 0;
    g_GfxBuffers[0].draw.g0 = 0;
    g_GfxBuffers[0].draw.r0 = 0;
    SYS_ThreadExit();
}

/* Fades the full-screen tint in a loop, then exits the callback thread. */
/* func_8014F514 */
MATCH static void GFX_FadeRunBlack(s32 delta, s32 semi_trans, s32 order) {
    s16 delta16;
    s16 level;
    s32 step;
    s32 blend_mode;
    s32 semi_trans_copy;
    s32 order_copy;

    delta16         = delta;
    semi_trans_copy = semi_trans;
    order_copy      = order;
    if ((s32)((u32)delta << 0x10) <= 0) {
        level = 0x7FFF;
    } else {
        level = 0;
    }
    step       = delta16;
    blend_mode = 2;
    while ((GFX_FadeUpdateScreen(&level, step, semi_trans_copy & BYTE_MASK, order_copy & BYTE_MASK, blend_mode) &
            BYTE_MASK) == 0) {
        SYS_ThreadWait(1);
    }
    if (step > 0) {
        g_GfxBuffers[1].draw.b0 = 0;
        g_GfxBuffers[1].draw.g0 = 0;
        g_GfxBuffers[1].draw.r0 = 0;
        g_GfxBuffers[0].draw.b0 = 0;
        g_GfxBuffers[0].draw.g0 = 0;
        g_GfxBuffers[0].draw.r0 = 0;
    }
    SYS_ThreadExit();
}

/* Fades the full-screen tint in a loop, then exits the callback thread. */
/* func_8014F5F0 */
MATCH static void GFX_FadeRunWhite(s32 delta, s32 semi_trans, s32 order) {
    s32 step;
    s16 delta16;
    u16 level;
    s32 blend_mode;
    s32 semi_trans_copy;
    s32 order_copy;

    delta16         = delta;
    semi_trans_copy = semi_trans;
    order_copy      = order;
    if ((s32)((u32)delta << 0x10) <= 0) {
        level = 0x7FFF;
    } else {
        level = 0;
    }
    if ((delta16) <= 0) {
        g_GfxBuffers[1].draw.b0 = 0;
        g_GfxBuffers[1].draw.g0 = 0;
        g_GfxBuffers[1].draw.r0 = 0;
        g_GfxBuffers[0].draw.b0 = 0;
        g_GfxBuffers[0].draw.g0 = 0;
        g_GfxBuffers[0].draw.r0 = 0;
    }
    step       = delta16;
    blend_mode = 1;
    while ((GFX_FadeUpdateScreen(&level, step, semi_trans_copy & BYTE_MASK, order_copy & BYTE_MASK, blend_mode) &
            BYTE_MASK) == 0) {
        SYS_ThreadWait(1);
    }
    if (step > 0) {
        g_GfxBuffers[1].draw.b0 = 0xFF;
        g_GfxBuffers[1].draw.g0 = 0xFF;
        g_GfxBuffers[1].draw.r0 = 0xFF;
        g_GfxBuffers[0].draw.b0 = 0xFF;
        g_GfxBuffers[0].draw.g0 = 0xFF;
        g_GfxBuffers[0].draw.r0 = 0xFF;
    }
    SYS_ThreadExit();
}

/* Draws a draw-mode primitive for blend_mode and a full-screen tint tile shaded by level >> 7. */
/* func_8014F704 */
MATCH static s32 GFX_FadeUpdateScreen(u16* level, s32 delta, char semi_trans, u32 order, u8 blend_mode) {
    TILE* sprite;
    u16   tpage;
    u8    shade;
    u32   mask;
    s32   sum;

    tpage = GetTPage(TPAGE_DEPTH_8BIT, blend_mode, 320, 0);

    GFX_ADD_LAYER_DRAW_MODE(order & BYTE_MASK, tpage);
    sprite = GFX_CURSOR(TILE);
    SetTile(sprite);
    mask      = semi_trans & BYTE_MASK;
    shade     = (*level >> 7);
    sprite->w = HOOK_VIEWPORT_WIDTH();
    setXY0(sprite, HOOK_VIEWPORT_LEFT(), 0);
    sprite->h  = SCREEN_HEIGHT;
    sprite->b0 = shade;
    sprite->g0 = shade;
    sprite->r0 = shade;
    SetSemiTrans(sprite, mask);
    GFX_AddPrim(order & BYTE_MASK, sizeof(TILE));
    sum = *level + delta;
    {
        s32 result = (((u32)sum << 16) >> 31);
        *level     = sum;
        return result;
    }
}
