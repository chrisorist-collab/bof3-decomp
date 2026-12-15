/* Shared burst rise step for area098 (Deis) and area188 (Black Ship). */
/* func_801F3994 (area098), func_801F3484 (area188) */
static inline void Area_BurstRiseStep(s32 se_id) {
    SpinEffect* spin;
    u8          timer;
    u8          i;

    SELF(Actor)->angle.z += 0xC0000;
    SELF(Actor)->screen_x -= 6;
    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)SELF(Actor)->screen_x, 6);
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if ((timer & BYTE_MASK) == 0) {
        SELF(Actor)->timer   = 32;
        SELF(Actor)->vars[3] = 0;
        SELF(Actor)->header.mode += 1;
        Area_ClearWorkColumn();
        SELF(Actor)->pos.x.fixed = SELF(Actor)->angle.x;
        SELF(Actor)->pos.y.fixed = SELF(Actor)->angle.y;
        SELF(Actor)->pos.z.fixed = SELF(Actor)->angle.z;
        spin                     = AREA_BURST_WORK->spins;
        i                        = 0;
        do {
            Area_InitSpin(spin);
            i += 1;
            spin += 1;
        } while ((i & BYTE_MASK) < 0x10U);
        SND_SEPlay(se_id);
    }
}
