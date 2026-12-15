/* sce15ef1: orb effect. */
#include "sce15ef1_00.h"
#include "overlays/scenario/shared/Scene_AppendTrailDots.h"

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

/* func_801D0C48 */
MATCH void Scene_Scenario15OrbStart(void) {
    Actor* work;

    work           = SELF(Actor);
    work->angle.x  = g_Game.members[0].pos.x.fixed;
    work->angle.y  = g_Game.members[0].pos.y.fixed;
    work->angle.z  = g_Game.members[0].pos.z.fixed + TO_COORD(128);
    work->timer    = 8;
    work->screen_x = 0;
    SELF(Actor)->header.mode += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 11));
}

/* func_801D0CC0 */
MATCH void Scene_Scenario15OrbGrow(void) {
    u16 screen_x;
    u8  mode;

    screen_x              = SELF(Actor)->screen_x + 0x20;
    SELF(Actor)->screen_x = screen_x;
    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)screen_x, 6);
    mode               = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = mode;
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->timer = 64;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D0D54 */
MATCH void Scene_Scenario15OrbHold(void) {
    u8 mode;

    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)SELF(Actor)->screen_x, 6);
    mode               = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = mode;
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D0DD8 */
MATCH void Scene_Scenario15OrbRise(void) {
    SpinEffect* spin;
    u8          timer;
    u8          i;

    SELF(Actor)->angle.z += TO_COORD(12);
    SELF(Actor)->screen_x -= 6;
    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)SELF(Actor)->screen_x, 6);
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if ((timer & BYTE_MASK) == 0) {
        SELF(Actor)->timer   = 32;
        SELF(Actor)->vars[3] = 0;
        SELF(Actor)->header.mode++;
        Scene_Scenario15OrbClearSparks();
        SELF(Actor)->pos.x.fixed = SELF(Actor)->angle.x;
        SELF(Actor)->pos.y.fixed = SELF(Actor)->angle.y;
        SELF(Actor)->pos.z.fixed = SELF(Actor)->angle.z;
        spin                     = g_WorldSpins;
        i                        = 0;
        do {
            Area_InitSpin(spin);
            i++;
            spin++;
        } while (i < 16);
        while (i < 32) {
            spin->scale = 0;
            spin->fade  = 0;
            spin++;
            i++;
        }
    }
}

/* func_801D0F10 */
MATCH void Scene_Scenario15OrbSparkle(void) {
    s32 origin_x;
    s32 origin_y;
    s32 origin_z;
    u8  mode;

    if ((SELF(Actor)->vars[3]++ & 0x3) == 0) {
        Scene_Scenario15OrbSpawnSpark();
    }
    Scene_Scenario15OrbDrawShards();
    Scene_Scenario15OrbDrawSparks();
    if (g_ScriptVars[0] == 0x14) {
        origin_x                 = SELF(Actor)->angle.x;
        origin_y                 = SELF(Actor)->angle.y;
        origin_z                 = SELF(Actor)->angle.z;
        mode                     = SELF(Actor)->header.mode + 1;
        SELF(Actor)->vel.x       = 0;
        SELF(Actor)->vel.y       = 0;
        SELF(Actor)->vel.z       = 0;
        SELF(Actor)->args[0]     = origin_x;
        SELF(Actor)->args[1]     = origin_y;
        SELF(Actor)->gravity     = origin_z;
        SELF(Actor)->angle.x     = (0x2F8000 - SELF(Actor)->angle.x) >> 7;
        SELF(Actor)->angle.y     = (0x278000 - SELF(Actor)->angle.y) >> 7;
        SELF(Actor)->angle.z     = (TO_COORD(3840) - SELF(Actor)->angle.z) >> 7;
        SELF(Actor)->header.mode = mode;
    }
}

/* func_801D0FEC */
MATCH void Scene_Scenario15OrbLaunch(void) {
    if ((SELF(Actor)->vars[3]++ & 0x3) == 0) {
        Scene_Scenario15OrbSpawnSpark();
    }
    Scene_Scenario15OrbDrawShards();
    Scene_Scenario15OrbDrawSparks();
    SELF(Actor)->timer = 32;
    SELF(Actor)->header.mode += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x09));
}

/* func_801D106C */
MATCH void Scene_Scenario15OrbFly(void) {
    Actor*      work;
    SpinEffect* spin;
    u8          timer;
    u8          i;

    if ((SELF(Actor)->vars[3]++ & 0x3) == 0) {
        Scene_Scenario15OrbSpawnSpark();
    }
    Scene_Scenario15OrbDrawSparks();
    Scene_Scenario15OrbDrawShards();
    Scene_Scenario15OrbDrawTrail(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, 0x40);

    work = SELF(Actor);
    work->vel.x += work->angle.x;
    work->vel.y += work->angle.y;
    work->vel.z += work->angle.z;
    work->args[0] += work->vel.x;
    work->args[1] += work->vel.y;
    work->gravity += work->vel.z;
    if (work->args[0] <= 0x2F7FFF) {
        work->args[0] = 0x2F8000;
        work->args[1] = 0x278000;
        work->gravity = TO_COORD(3840);
    }

    SELF(Actor)->vars[0] -= 4;
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        Scene_SwapWords(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->args[0]);
        Scene_SwapWords(&SELF(Actor)->pos.y.fixed, &SELF(Actor)->args[1]);
        Scene_SwapWords(&SELF(Actor)->pos.z.fixed, &SELF(Actor)->gravity);
        spin = &g_WorldSpins[16];
        i    = 16;
        do {
            Area_InitSpin(spin);
            i++;
            spin++;
        } while (i < 32);
        Scene_SwapWords(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->args[0]);
        Scene_SwapWords(&SELF(Actor)->pos.y.fixed, &SELF(Actor)->args[1]);
        Scene_SwapWords(&SELF(Actor)->pos.z.fixed, &SELF(Actor)->gravity);
        SELF(Actor)->timer = 128;
        SELF(Actor)->header.mode++;
    }
}

/* func_801D12A0 */
MATCH void Scene_Scenario15OrbFlyWait(void) {
    if ((SELF(Actor)->vars[3]++ & 0x3) == 0) {
        Scene_Scenario15OrbSpawnSpark();
        Scene_SwapWords(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->args[0]);
        Scene_SwapWords(&SELF(Actor)->pos.y.fixed, &SELF(Actor)->args[1]);
        Scene_SwapWords(&SELF(Actor)->pos.z.fixed, &SELF(Actor)->gravity);
        Scene_Scenario15OrbSpawnSpark();
        Scene_SwapWords(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->args[0]);
        Scene_SwapWords(&SELF(Actor)->pos.y.fixed, &SELF(Actor)->args[1]);
        Scene_SwapWords(&SELF(Actor)->pos.z.fixed, &SELF(Actor)->gravity);
    }
    Scene_Scenario15OrbDrawSparks();
    Scene_Scenario15OrbDrawShards();
    Scene_Scenario15OrbDrawTrail(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, 0x40);
    if (g_ScriptVars[0] == 0x17) {
        SELF(Actor)->vars[0] = 0x80;
        SELF(Actor)->timer   = 8;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0A));
    }
}

/* func_801D13F4 */
MATCH void Scene_Scenario15OrbFade(void) {
    u8 remaining;

    SELF(Actor)->screen_x -= 0x10;
    SELF(Actor)->vars[0] -= 8;
    Scene_Scenario15OrbDrawSparks();
    Scene_Scenario15OrbDrawTrail(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, SELF(Actor)->vars[0]);
    remaining          = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = remaining;
    if (!(remaining & BYTE_MASK)) {
        Actor_Clear();
    }
}
