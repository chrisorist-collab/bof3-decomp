#ifndef SHARED_SCENE_APPEND_TRAIL_DOTS_H
#define SHARED_SCENE_APPEND_TRAIL_DOTS_H

/* Appends the frame's capture pixels to the dot trail. A statement macro: the declarations must start the function body. */
/* func_801D2474 (sce15ef1), func_801D30AC (sce15ef1) */
#define SCENE_APPEND_TRAIL_DOTS()                                                                                        \
    s32       pos[3];                                                                                                    \
    DVECTOR   screen;                                                                                                    \
    MATRIX    matrix;                                                                                                    \
    TrailDot* dot;                                                                                                       \
    u8        row;                                                                                                       \
    u8        col;                                                                                                       \
    u8        step;                                                                                                      \
    u16       n;                                                                                                         \
                                                                                                                         \
    Camera_SetMatrix(&matrix);                                                                                           \
    pos[0] = ((Actor*)SELF(Actor)->sprite_section)->pos.x.fixed;                                                         \
    pos[1] = ((Actor*)SELF(Actor)->sprite_section)->pos.y.fixed;                                                         \
    pos[2] = ((Actor*)SELF(Actor)->sprite_section)->pos.z.fixed;                                                         \
    Camera_ProjectPoint(pos, &screen);                                                                                   \
    for (row = (g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].h >> 1) * SELF(Actor)->timer;                     \
         row < (g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].h >> 1) * (SELF(Actor)->timer + 1); row++) {      \
        for (col = 0; col < g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].w; col++) {                           \
            if (*g_Scenario15CapturePixel != 0) {                                                                        \
                dot                        = g_Scenario15TrailDotCursor;                                                 \
                dot->color                 = *g_Scenario15CapturePixel;                                                  \
                dot->x                     = screen.vx - g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].x + col; \
                g_Scenario15TrailDotCursor = dot + 1;                                                                    \
                dot->y                     = screen.vy - g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].y + row; \
                n                          = g_Scenario15TrailDotCount + 1;                                              \
                g_Scenario15TrailDotCount  = n;                                                                          \
            }                                                                                                            \
            g_Scenario15CapturePixel++;                                                                                  \
        }                                                                                                                \
    }                                                                                                                    \
    step               = SELF(Actor)->timer + 1;                                                                         \
    SELF(Actor)->timer = step;                                                                                           \
    if (step == 2) {                                                                                                     \
        SELF(Actor)->header.mode += 1;                                                                                   \
    }

#endif
