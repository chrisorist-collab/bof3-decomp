/* area198: one source file; the bytes show no boundary inside this image. */
#include "area198_13.h"

#define AREA198_EXITS_BYTES                       12
#define AREA198_SETUP_STREAM_BYTES                252
#define AREA198_SCRIPT_0_BYTES                    4
#define AREA198_SCRIPT_1_BYTES                    144
#define AREA198_SCRIPT_2_BYTES                    32
#define AREA198_SCRIPT_3_BYTES                    32
#define AREA198_SCRIPT_4_BYTES                    32
#define AREA198_SCRIPT_5_BYTES                    32
#define AREA198_SCRIPT_6_BYTES                    40
#define AREA198_SCRIPT_7_BYTES                    48
#define AREA198_SCRIPT_8_BYTES                    52
#define AREA198_SCRIPT_9_BYTES                    12
#define AREA198_SCRIPT_10_BYTES                   40
#define AREA198_SCRIPT_11_BYTES                   28
#define AREA198_SCRIPT_12_BYTES                   20
#define AREA198_SCRIPT_13_BYTES                   4
#define AREA198_SCRIPT_14_BYTES                   4
#define AREA198_SCRIPTS_COUNT                     15
#define AREA198_SCRIPT_14_0_BYTES                 8
#define AREA198_SCRIPT_14_1_BYTES                 8
#define AREA198_SCRIPT_14_2_BYTES                 8
#define AREA198_SCRIPT_14_3_BYTES                 32
#define AREA198_SCRIPT_14_4_BYTES                 16
#define AREA198_SCRIPT_14_5_BYTES                 16
#define AREA198_SCRIPT_14_6_BYTES                 32
#define AREA198_SCRIPT_14_7_BYTES                 28
#define AREA198_SCRIPT_14_8_BYTES                 28
#define AREA198_SCRIPT_14_9_BYTES                 12
#define AREA198_SCRIPT_14_10_BYTES                40
#define AREA198_SCRIPTS_14_COUNT                  11
#define AREA198_AREA_SCRIPTS_COUNT                12
#define AREA198_MYRIA_FIGHT_PALETTE_SCRIPTS_BYTES 72

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(198);

static void Area_MyriaFightFadePalette(s32 scale);

/* area198's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_MyriaFightFadeUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaFightFadeStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C48 */
MATCH void Area_MyriaFightFadeStart(void) {
    Area_MyriaFightFadePalette(0);
    SELF(Actor)->header.step += 1;
}

/* func_801F2C80 */
MATCH static void Area_MyriaFightFadeWait(void) {
    volatile u8* work;
    u8           flag;

    flag = g_ScriptVars[0];
    if (flag == 0xDu) {
        work    = SELF(u8);
        work[2] = (work[2] + 1u);
    }
}

/* func_801F2CB8 */
MATCH static void Area_MyriaFightFadeIn(void) {
    SELF(Actor)->timer += 1;
    Area_MyriaFightFadePalette(SELF(Actor)->timer);
    if (SELF(Actor)->timer >= 128) {
        Actor_Clear();
    }
}

/* func_801F2D28 */
MATCH static void Area_MyriaFightFadePalette(s32 scale) {
    s32        block;
    u16*       destination;
    const u16* source;
    u16*       out;
    const u16* in;
    u16*       limit;
    u32        color;
    u32        packed;
    s32        green;
    s32        blue;

    /* The two palette blocks this pass scales: destination then source. */
    block       = 0;
    destination = g_AreaPaletteCopy[4];
    source      = g_AreaPaletteArena[4];
    do {
        out   = destination;
        in    = source;
        limit = destination + 0x100;
        do {
            color  = *in;
            packed = ((s32)(color & 0x1F) * scale) / 0x80;
            green  = ((s32)((color & HALF_MASK) >> 5 & 0x1F) * scale) / 0x80;
            blue   = ((s32)((color & HALF_MASK) >> 10 & 0x1F) * scale) / 0x80;
            packed |= (blue << 10) | (green << 5);
            if (packed == 0 && (color & HALF_MASK) != 0) {
                packed = 0x8000;
            }
            *out++ = (u16)packed;
            in++;
        } while ((sptr)out < (sptr)limit);
        destination += 0x100;
        block++;
        source += 0x100;
    } while (block < 2);
    g_GfxPalettePending = 1;
}

/* func_801F2E04 */
MATCH static void Area_StartPaletteAnimation(void) {
    GFX_PaletteFreeSlotOwner(g_Self);
    GFX_PaletteStartAnimation(SELF(u8), (u8*)g_AreaMyriaFightPaletteFrames);
    SELF(Actor)->mirror = 1;
    Script_Select(0);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_BeginAreaScript.inc.c"

#include "overlays/area/shared/Area_ActorFreePalette.inc.c"

/* func_801F2FFC */
MATCH static void Area_MyriaDescendAndFade(void) {
    Actor* work;
    u8     count;
    s8     tint_a;
    s8     tint_b;
    s8     tint_c;

    work = SELF(Actor);
    COORD_INT(work->pos.z) -= 0x10;
    count = g_ScriptState->count;
    if (count < 0x80 && (count & 3) == 0) {
        Script_Begin(g_AreaMyriaFightDescendScriptIds[(count >> 2) & 3], (u16)(work->script_pc - 2));
    }
    g_ScriptState->count++;
    work = SELF(Actor);
    if (COORD_INT(work->pos.z) < -0x280) {
        tint_a = work->tint.delta.r;
        if (tint_a >= -0x7F) {
            work->tint.delta.r = tint_a - 1;
            work               = SELF(Actor);
        }
        tint_b = work->tint.delta.g;
        if (tint_b >= -0x7F) {
            work->tint.delta.g = tint_b - 1;
        }
        work   = SELF(Actor);
        tint_c = work->tint.delta.b;
        if (tint_c >= -0x7F) {
            work->tint.delta.b = tint_c - 1;
        }
    }
    if (COORD_INT(SELF(Actor)->pos.z) == -0xA00) {
        g_ScriptVars[0]++;
    }
    if (COORD_INT(SELF(Actor)->pos.z) >= -0xC7F) {
        g_ScriptState->cursor -= 2;
    } else {
        g_ScriptState->count = 0;
    }
}

/* func_801F319C */
MATCH static void Area_MyriaSpawnEffectA6Trio(void) {
    s32 slot;

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0xA6;
        g_SpawnedActors[slot].area_slot    = 1;
        g_SpawnedActors[slot].owner_slot   = g_CurrentActor - g_Actors;
    }
    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0xA6;
        g_SpawnedActors[slot].area_slot    = 0;
        g_SpawnedActors[slot].owner_slot   = g_CurrentActor - g_Actors;
    }
    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0xA6;
        g_SpawnedActors[slot].area_slot    = 2;
        g_SpawnedActors[slot].owner_slot   = g_CurrentActor - g_Actors;
    }
}

/* func_801F3388 */
MATCH static void Area_MyriaShakeAndFlash(void) {
    Actor* work;
    Actor* task;

    work = SELF(Actor);
    work->pos.x.fixed += g_AreaMyriaFightShakeOffsets[work->counter & 0xF] << 11;
    work->pos.y.fixed -= g_AreaMyriaFightShakeOffsets[work->counter & 0xF] << 11;
    COORD_INT(work->pos.z) += g_AreaMyriaFightShakeOffsets[work->counter & 0xF] * 16;
    work->counter -= 1;
    g_ScriptState->cursor -= 2;

    if (g_ScriptVars[1] != 0) {
        s32 index;

        index = Actor_FindFreeSpawned() & BYTE_MASK;
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[index].type         = 0xAC;
        }
        g_ScriptVars[1]    = 0;
        task               = SELF(Actor);
        task->tint.delta.b = -0x40;
        task->tint.delta.g = -0x40;
        task->tint.delta.r = -0x40;
    } else {
        if (SELF(Actor)->tint.delta.r != 0) {
            SELF(Actor)->tint.delta.r += 8;
        }
        if (SELF(Actor)->tint.delta.g != 0) {
            SELF(Actor)->tint.delta.g += 8;
        }
        if (SELF(Actor)->tint.delta.b != 0) {
            SELF(Actor)->tint.delta.b += 8;
        }
    }
}

/* func_801F3528 */
MATCH static void Area_MyriaSlideToX25(void) {
    s32 diff;

    diff = (TO_COORD(25) - SELF(Actor)->pos.x.fixed) >> 15;
    if (diff != 0) {
        g_ScriptState->steps   = abs(diff);
        SELF(Actor)->direction = FACING_RIGHT;
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_PaletteFreeOnChange.inc.c"

/* func_801F36B4 */
static void Area_MyriaSpawnDebrisActor(void);
/* func_801F3B98 */
static void Area_MyriaPartAttachSync(void);

/* func_801F3600 */
MATCH static void Area_MyriaStepDebrisSpawns(void) {
    /* FAKE: the best unpinned form differs in two instructions; retail reserves eight more frame bytes. */
    FAKE_STACK_PADS(u8, 8);

    if ((g_FrameCount & 7) == 0) {
        if (g_ScriptVars[0] >= 3) {
            /* FAKE: the best unpinned form differs in two instructions; retail loads the task byte into v1. */
            FAKE_REG(u8, task_step, "v1")    = SELF(Actor)->param.value;
            /* FAKE: the best unpinned form differs in two instructions; retail masks the byte into v0. */
            FAKE_REG(s32, masked_step, "v0") = task_step & 7;
            if (masked_step == 0) {
                /* FAKE: the best unpinned form differs in two instructions; retail passes zero in a0. */
                FAKE_REG(s32, sound_arg, "a0") = 0;
                SND_SEPlay(sound_arg);
            }
            Area_MyriaSpawnDebrisActor();
            if (g_ScriptVars[0] >= 4) {
                Area_MyriaSpawnDebrisActor();
            }
        }
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F36B4 */
MATCH static void Area_MyriaSpawnDebrisActor(void) {
    Actor* work;
    s16    slot;
    u8     x;
    u8     y;

    work = SELF(Actor);
    slot = g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
    if (slot != GAME_NONE) {
        Actor_SpawnFromRecord(g_AreaMyriaFightDebrisSpawn);
        SELF(Actor)->vel.z            = 8;
        SELF(Actor)->vel.y            = 0;
        SELF(Actor)->vel.x            = 0;
        SELF(Actor)->timer            = 16;
        COORD_INT(SELF(Actor)->pos.z) = (RANDOM_MOD(30) - 6) << 5;
        SELF(Actor)->rotation         = 1;
        do {
            x = RANDOM_MOD(14) + 0x10;
            y = RANDOM_MOD(25) + 0xB;
        } while (x - 0x15 < 5 && y - 0x10 < 5);
        SELF(Actor)->pos.x.fixed = TO_COORD(x);
        SELF(Actor)->pos.y.fixed = TO_COORD(y);
    }
    SELF_SET(work);
    work->param.value += 1;
}

/* func_801F3854 */
MATCH static void Area_MyriaSpawnEffectA7Above(void) {
    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    if (SELF(Actor)->param.actor_slot != GAME_NONE) {
        g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 0xA7;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.y.fixed  = SELF(Actor)->pos.y.fixed;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.z.fixed  = SELF(Actor)->pos.z.fixed + TO_COORD(256);
        return;
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F39B4 */
MATCH static void Area_StartPaletteAlt(void) {
    GFX_PaletteFreeSlotOwner(g_Self);
    GFX_PaletteStartAnimation(SELF(u8), (u8*)g_AreaMyriaFightAltPaletteFrames);
    SELF(Actor)->mirror = 1;
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    Script_Select(0);
}

/* func_801F3A24 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F3A68 */
MATCH static void Area_MyriaPartAttachStart(void) {
    SELF(Actor)->pos.x.fixed = g_Actors[SELF(Actor)->option_flags].pos.x.fixed;
    SELF(Actor)->pos.y.fixed = g_Actors[SELF(Actor)->option_flags].pos.y.fixed;
    SELF(Actor)->pos.z.fixed = g_Actors[SELF(Actor)->option_flags].pos.z.fixed;
    Area_SceneSelectRecord(g_AreaMyriaFightPartOffsets[SELF(Actor)->vars[3]].seed.scene_id);
    SELF(Actor)->scale_flag   = 1;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    Script_Select(g_AreaMyriaFightPartOffsets[SELF(Actor)->vars[3]].seed.script);
    SELF(Actor)->header.mode = 1;
    Area_MyriaPartAttachSync();
}

/* func_801F3B98 */
MATCH static void Area_MyriaPartAttachSync(void) {
    Actor* actor;

    actor                     = &g_Actors[SELF(Actor)->option_flags];
    SELF(Actor)->header.flags = actor->header.flags;
    Script_AnimStepLoop();
    Area_AddActor();
    SELF(Actor)->tint.rgb.flags = actor->tint.rgb.flags;
    SELF(Actor)->tint.rgb.r     = actor->tint.rgb.r;
    SELF(Actor)->tint.rgb.g     = actor->tint.rgb.g;
    SELF(Actor)->tint.rgb.b     = actor->tint.rgb.b;
    SELF(Actor)->clut_select    = actor->clut_select;
    SELF(Actor)->scale_flag     = actor->scale_flag;
    SELF(Actor)->scale.x        = actor->scale.x;
    SELF(Actor)->scale.y        = actor->scale.y;
    SELF(Actor)->screen_x       = actor->screen_x;
    SELF(Actor)->screen_y       = actor->screen_y;
    SELF(Actor)->sort_key       = actor->sort_key;
    SELF(Actor)->screen_depth   = actor->screen_depth;
    SELF(Actor)->draw_layer     = 6;
    if (SELF(Actor)->scale_flag != 0) {
        SELF(Actor)->screen_x += Area_RoundSpriteCoordinate(
            g_AreaMyriaFightPartOffsets[SELF(Actor)->vars[3]].x * SELF(Actor)->scale.x, SELF(Actor)->scale.x);
        SELF(Actor)->screen_y += Area_RoundSpriteCoordinate(
            g_AreaMyriaFightPartOffsets[SELF(Actor)->vars[3]].y * SELF(Actor)->scale.y, SELF(Actor)->scale.y);
    } else {
        SELF(Actor)->screen_x +=
            Area_RoundSpriteCoordinate(TO_COORD(g_AreaMyriaFightPartOffsets[SELF(Actor)->vars[3]].x), TO_COORD(1));
        SELF(Actor)->screen_y +=
            Area_RoundSpriteCoordinate(TO_COORD(g_AreaMyriaFightPartOffsets[SELF(Actor)->vars[3]].y), TO_COORD(1));
    }
}

#include "shared/Area_RoundSpriteCoordinate.inc.c"

/* D_801F3DFC */
PORT(const)
Callback g_AreaMyriaFightFadeStepHandlers[AREA198_MYRIA_FIGHT_FADE_STEP_HANDLERS_COUNT] = {
    Area_MyriaFightFadeStart, Area_MyriaFightFadeWait, Area_MyriaFightFadeIn};

u8 g_AreaExits[AREA198_EXITS_BYTES] = {9, 8, 23, 0, 0, 74, 128, 65, 0, 1, 7, 0};

u8 g_AreaSetupStream[AREA198_SETUP_STREAM_BYTES] = {
    240, 0,   15,  241, 2,   19,  0,  2,   97,  0,   3,   3,   0,   20,  0,   18,  4,   2,   0,   88,  255, 255, 1,
    0,   2,   97,  129, 1,   1,   0,  20,  0,   18,  4,   3,   0,   201, 255, 255, 2,   0,   2,   97,  129, 1,   1,
    0,   20,  0,   18,  4,   3,   0,  201, 255, 255, 3,   0,   2,   97,  129, 1,   1,   0,   20,  0,   18,  4,   3,
    0,   201, 255, 255, 4,   0,   2,  97,  129, 1,   1,   0,   20,  0,   18,  4,   3,   0,   201, 255, 255, 5,   112,
    3,   13,  1,   1,   0,   17,  0,  18,  4,   2,   0,   136, 255, 255, 6,   0,   224, 24,  0,   0,   0,   0,   101,
    253, 241, 2,   20,  8,   2,   97, 0,   3,   3,   5,   21,  0,   18,  4,   2,   0,   88,  255, 255, 7,   7,   3,
    23,  0,   3,   3,   5,   24,  0,  18,  4,   2,   0,   65,  255, 255, 8,   253, 241, 2,   21,  8,   2,   97,  0,
    3,   3,   5,   21,  0,   18,  4,  2,   0,   88,  255, 255, 9,   7,   3,   23,  0,   3,   3,   5,   24,  0,   18,
    4,   2,   0,   64,  255, 255, 10, 253, 241, 2,   22,  8,   2,   97,  0,   3,   3,   5,   21,  0,   18,  4,   2,
    0,   88,  255, 255, 11,  7,   3,  23,  0,   3,   3,   5,   24,  0,   18,  4,   2,   0,   64,  255, 255, 12,  0,
    3,   11,  0,   3,   3,   0,   0,  0,   0,   4,   2,   0,   9,   255, 255, 13,  254, 254, 254, 254, 254, 255};

u8 g_AreaScript0[AREA198_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA198_SCRIPT_1_BYTES] = {
    3, 0, 244, 4,   0,   0,  161, 1,  218, 95,  95,  227, 1,   3,   1,   2,   1,   84,  3,   1,   0,   1,   84,  3,
    1, 1, 1,   84,  3,   1,  0,   1,  84,  2,   236, 1,   227, 2,   95,  95,  162, 161, 3,   3,   1,   2,   1,   84,
    3, 1, 0,   1,   84,  3,  1,   1,  1,   84,  3,   1,   0,   1,   84,  2,   236, 3,   222, 2,   4,   1,   253, 3,
    1, 5, 1,   238, 227, 3,  222, 2,  11,  1,   253, 3,   1,   0,   1,   238, 162, 178, 5,   232, 3,   250, 7,   8,
    4, 0, 232, 2,   161, 5,  222, 10, 198, 248, 248, 248, 2,   252, 15,  203, 3,   11,  0,   1,   3,   11,  162, 198,
    8, 8, 8,   2,   252, 15, 95,  95, 227, 4,   162, 222, 4,   162, 161, 10,  178, 6,   95,  95,  162, 3,   3,   230};

u8 g_AreaScript2[AREA198_SCRIPT_2_BYTES] = {192, 0,   0, 0,  1,   198, 240, 240, 240, 14, 0,   1,   1,   244, 4, 0,
                                            0,   161, 4, 87, 235, 250, 7,   8,   4,   0,  235, 205, 230, 0,   0, 0};

u8 g_AreaScript3[AREA198_SCRIPT_3_BYTES] = {192, 0,   0, 0,  1,   198, 208, 208, 208, 14, 0,   1,   1,   244, 4, 0,
                                            0,   161, 4, 95, 235, 250, 7,   8,   4,   0,  235, 205, 230, 0,   0, 0};

u8 g_AreaScript4[AREA198_SCRIPT_4_BYTES] = {192, 0,   0, 0,  1,  198, 176, 176, 176, 14, 0, 1,   1,   244, 4, 0,
                                            0,   161, 4, 95, 87, 235, 250, 7,   8,   4,  0, 235, 205, 230, 0, 0};

u8 g_AreaScript5[AREA198_SCRIPT_5_BYTES] = {192, 0,   0, 0,  1,  198, 144, 144, 144, 14, 0, 1,   1,   244, 4,   0,
                                            0,   161, 4, 95, 95, 235, 250, 7,   8,   4,  0, 162, 235, 205, 230, 0};

u8 g_AreaScript6[AREA198_SCRIPT_6_BYTES] = {3,   5,  14,  13,  0,  1,   244, 240, 0,   0,   198, 128, 128, 128,
                                            161, 12, 244, 249, 0,  144, 244, 2,   0,   144, 161, 14,  198, 2,
                                            2,   2,  2,   252, 63, 162, 161, 1,   222, 6,   255, 0};

u8 g_AreaScript7[AREA198_SCRIPT_7_BYTES] = {3,  0,   14,  9,   1,  1,   218, 95, 95, 95, 95, 227, 5, 95,  95, 14,
                                            8,  1,   1,   227, 6,  95,  95,  14, 10, 1,  1,  227, 7, 95,  95, 95,
                                            95, 162, 145, 0,   40, 161, 2,   14, 8,  1,  1,  222, 8, 255, 0,  0};

u8 g_AreaScript8[AREA198_SCRIPT_8_BYTES] = {
    196, 2,  1, 0, 1, 0,  161, 2,  235, 195, 2,  0,  32, 0, 32, 2,  250, 7,  227, 8, 95,  95, 14,  14, 1,   0,
    84,  14, 3, 1, 0, 84, 14,  15, 1,   0,   84, 14, 3,  1, 0,  84, 14,  16, 1,   0, 227, 9,  160, 0,  255, 0};

u8 g_AreaScript9[AREA198_SCRIPT_9_BYTES] = {3, 0, 14, 8, 1, 1, 218, 222, 8, 255, 0, 0};

u8 g_AreaScript10[AREA198_SCRIPT_10_BYTES] = {14, 16, 1, 2,  10, 218, 14,  17, 1,   0,  253, 228, 84, 14,
                                              14, 1,  0, 84, 14, 3,   1,   0,  84,  14, 15,  1,   0,  84,
                                              14, 3,  1, 0,  84, 2,   236, 1,  227, 11, 162, 255};

u8 g_AreaScript11[AREA198_SCRIPT_11_BYTES] = {3,   0, 14, 9, 1, 1, 218, 227, 13,  145, 0,   40, 159, 162,
                                              161, 3, 14, 9, 1, 1, 162, 210, 222, 8,   255, 0,  0,   0};

u8 g_AreaScript12[AREA198_SCRIPT_12_BYTES] = {161, 1,   75, 28,  75,  162, 200, 3,   130, 95,
                                              95,  227, 14, 162, 161, 4,   210, 255, 0,   0};

u8 g_AreaScript13[AREA198_SCRIPT_13_BYTES] = {222, 9, 255, 0};

u8 g_AreaScript14[AREA198_SCRIPT_14_BYTES] = {230, 0, 0, 0};

u8* g_AreaScripts[AREA198_SCRIPTS_COUNT] = {g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,
                                            g_AreaScript4,  g_AreaScript5,  g_AreaScript6,  g_AreaScript7,
                                            g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11,
                                            g_AreaScript12, g_AreaScript13, g_AreaScript14};

u8 g_AreaScript14_0[AREA198_SCRIPT_14_0_BYTES] = {51, 7, 128, 128, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA198_SCRIPT_14_1_BYTES] = {3, 7, 128, 128, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA198_SCRIPT_14_2_BYTES] = {3, 7, 128, 128, 6, 6, 6, 0};

u8 g_AreaScript14_3[AREA198_SCRIPT_14_3_BYTES] = {160, 0,   13, 22, 0,   18, 0,   72, 161, 2, 98, 82, 228, 82, 162, 161,
                                                  6,   145, 0,  40, 161, 12, 196, 1,  0,   0, 0,  0,  255, 0,  0,   0};

u8 g_AreaScript14_4[AREA198_SCRIPT_14_4_BYTES] = {13, 23, 128, 17, 128, 72, 161, 12, 196, 1, 0, 0, 0, 0, 255, 0};

u8 g_AreaScript14_5[AREA198_SCRIPT_14_5_BYTES] = {13, 23, 128, 19, 128, 72, 161, 12, 196, 1, 0, 0, 0, 0, 255, 0};

u8 g_AreaScript14_6[AREA198_SCRIPT_14_6_BYTES] = {161, 2,  98,  82, 228, 82,  200, 3,   130, 222, 7,
                                                  14,  58, 0,   1,  178, 0,   233, 4,   0,   0,   64,
                                                  248, 0,  255, 0,  235, 160, 0,   255, 0,   0};

u8 g_AreaScript14_7[AREA198_SCRIPT_14_7_BYTES] = {161, 2,   98, 82,  228, 82, 200, 3,  130, 222, 7,   14, 58,  0,
                                                  1,   178, 1,  233, 4,   0,  0,   64, 248, 0,   255, 0,  235, 255};

u8 g_AreaScript14_8[AREA198_SCRIPT_14_8_BYTES] = {161, 2,   98, 82,  228, 82, 200, 3,  130, 222, 7,   14, 58,  0,
                                                  1,   178, 0,  233, 4,   0,  0,   64, 248, 0,   255, 0,  235, 255};

u8 g_AreaScript14_9[AREA198_SCRIPT_14_9_BYTES] = {160, 0, 13, 0, 0, 0, 0, 235, 255, 0, 0, 0};

u8 g_AreaScript14_10[AREA198_SCRIPT_14_10_BYTES] = {232, 2,   161, 4,   250, 7,   6,   3,   0, 161, 7,   244, 248, 128,
                                                    168, 161, 12,  244, 254, 0,   176, 244, 3, 128, 128, 162, 244, 3,
                                                    128, 48,  162, 161, 0,   250, 3,   8,   3, 128, 162, 239};

u8* g_AreaScripts14[AREA198_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3,
                                                 g_AreaScript14_4, g_AreaScript14_5, g_AreaScript14_6, g_AreaScript14_7,
                                                 g_AreaScript14_8, g_AreaScript14_9, g_AreaScript14_10};

PORT(const)
Callback g_AreaAreaScripts[AREA198_AREA_SCRIPTS_COUNT] = {
    Area_StartPaletteAnimation, Area_ActorBeginScript,       Area_ActorBeginScriptAtStart, Area_ActorFreePalette,
    Area_MyriaDescendAndFade,   Area_MyriaSpawnEffectA6Trio, Area_MyriaShakeAndFlash,      Area_MyriaSlideToX25,
    Area_PaletteFreeOnChange,   Area_MyriaStepDebrisSpawns,  Area_MyriaSpawnEffectA7Above, Area_StartPaletteAlt};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[3],
                       &g_AreaScripts14[10],
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       0,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F42DC */
u8 g_AreaMyriaFightPaletteScripts[AREA198_MYRIA_FIGHT_PALETTE_SCRIPTS_BYTES] = {
    8, 32, 7, 4, 8, 39, 7, 4, 8, 46, 7, 4, 8,   53, 7, 4, 8, 60, 7, 4, 8,   67, 7, 4,
    8, 74, 7, 4, 8, 81, 7, 4, 8, 88, 7, 4, 255, 9,  0, 0, 8, 33, 7, 4, 8,   40, 7, 4,
    8, 47, 7, 4, 8, 54, 7, 4, 8, 61, 7, 4, 8,   68, 7, 4, 8, 75, 7, 4, 255, 7,  0, 0};

/* D_801F4324 */
u8* g_AreaMyriaFightPaletteFrames[AREA198_MYRIA_FIGHT_PALETTE_FRAMES_COUNT] = {
    g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts,
    g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts,
    g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts,
    g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts,
    g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts,
    g_AreaMyriaFightPaletteScripts, g_AreaMyriaFightPaletteScripts};

/* D_801F4368 */
u8* g_AreaMyriaFightAltPaletteFrames[AREA198_MYRIA_FIGHT_ALT_PALETTE_FRAMES_COUNT] = {
    &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28],
    &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28],
    &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28],
    &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28],
    &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28],
    &g_AreaMyriaFightPaletteScripts[0x28], &g_AreaMyriaFightPaletteScripts[0x28]};

/* D_801F43AC */
u8 g_AreaMyriaFightDescendScriptIds[AREA198_MYRIA_FIGHT_DESCEND_SCRIPT_IDS_BYTES] = {1, 0, 2, 0};

/* D_801F43B0 */
s8 g_AreaMyriaFightShakeOffsets[AREA198_MYRIA_FIGHT_SHAKE_OFFSETS_BYTES] = {-1, 0, 1, 0, -1, 0, 1, 0,
                                                                            -1, 0, 1, 0, -1, 0, 1, 0};

/* D_801F43C0 */
u8 g_AreaMyriaFightDebrisSpawn[AREA198_MYRIA_FIGHT_DEBRIS_SPAWN_BYTES] = {0, 2, 192, 0, 3,   3,   0,  34, 0, 62,
                                                                          4, 2, 0,   8, 255, 255, 14, 0,  0, 0};

/* D_801F43D4 */
SpriteOffset g_AreaMyriaFightPartOffsets[AREA198_MYRIA_FIGHT_PART_OFFSETS_COUNT] = {
    {-60, -73, {0x030C, 1, 0}},
    {-47, 41,  {0x030D, 0, 0}},
    {0,   0,   {0x030C, 0, 0}},
};

/* D_801F43EC */
PORT(const)
Callback g_AreaModeHandlers[AREA198_MODE_HANDLERS_COUNT] = {Area_MyriaPartAttachStart, Area_MyriaPartAttachSync};
