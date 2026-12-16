/* Runs one step of the sparkle effect and draws its disc, rays, and wedges while active. */
#define EFFECT_SPARKLE_STEP_BODY(handlers_type, handlers_src, work, in_use_flag)       \
    handlers_type handlers;                                                            \
    u8            radius;                                                              \
    handlers = (handlers_src);                                                         \
    handlers.steps[(work)->header.step]();                                             \
    if (((work)->header.flags & (in_use_flag)) && (work)->header.step != 0) {          \
        Effect_SparkleDrawDisc();                                                      \
        if ((work)->phase_0C & 3) {                                                    \
            Effect_SparkleDrawRays(g_FrameCount >> 1, (work)->radius);                 \
            radius = (work)->radius;                                                   \
            Effect_SparkleDrawWedges((g_FrameCount >> 1) + 4, radius + (radius >> 1)); \
        }                                                                              \
    }
