/* The shatter shards, the dust puffs and the effect actors drawn with them. */
#include "engine/game/00/game_00.h"

#define SHATTER_MATRIX_BYTES 32

static void Actor_ShatterWriteShard(ShatterShard* quad, s16* out);

/* func_8019D648 */
/* Builds the 24 shards of a broken model from its quads. */
/* func_8019D648 */
MATCH void Actor_ShatterBuildShards(void) {
    s32 args[VEC3_AXIS_COUNT];
    s32 count;
    /* FAKE: retail keeps the source row in s1. */
    FAKE_REG(s16*, src, "s1");
    u16* base;
    u16* dest;
    /* FAKE: retail keeps the auxiliary base in s0. */
    FAKE_REG(u16*, aux, "s0");
    s32  row;
    u16* current;
    s16* dest_next;
    s16* out;

    dest = (u16*)SHATTER_WORK->shards;
    row  = 0;
    base = (u16*)SELF(Actor)->script;
    aux  = (u16*)&SHATTER_WORK->shards[0].rotation.vz;
    src  = (s16*)(base + 12);
    do {
        *dest   = ((src[-11] + src[-8] + src[-5] + src[-2]) >> 2);
        aux[-9] = ((src[-10] + src[-7] + src[-4] + src[-1]) >> 2);
        current = base + 1;
        count   = 0;
        aux[-8] = ((src[-9] + src[-6] + src[-3] + src[0]) >> 2);
        do {
            out     = (s16*)(dest + (count & BYTE_MASK) * 4);
            out[12] = (current[0] - *dest);
            current += 1;
            out[13] = (current[0] - aux[-9]);
            current += 1;
            out[14] = (current[0] - aux[-8]);
            count += 1;
            current += 1;
        } while ((count & BYTE_MASK) < 4u);
        src += 20;
        base += 20;
        args[0]   = (s16)*dest;
        dest_next = (s16*)(dest + 4);
        args[1]   = (s16)aux[-9];
        dest += 28;
        args[2] = (s16)aux[-8];
        VectorNormalS((VECTOR*)args, (SVECTOR*)dest_next);
        row += 1;
        aux[-2] = 0;
        aux[-1] = 0;
        aux[0]  = 0;
        aux[-6] = ((aux[-6] << 0x10) >> 0x16);
        aux[-5] = ((aux[-5] << 0x10) >> 0x16);
        aux[-4] = ((aux[-4] << 0x10) >> 0x16);
        aux += 28;
    } while ((row & BYTE_MASK) < 24u);
}

/* func_8019D800 */
/* Moves the 24 shards and writes their vertices. */
/* func_8019D800 */
MATCH void Actor_ShatterSpinShards(void) {
    s16*          src;
    volatile u16* dest;
    volatile u16* work;
    s32           count;
    u16           temp;
    u16           t0;
    u16           t1;
    u16           t2;
    u16           a;
    u16           b;

    dest  = (u16*)SHATTER_WORK->shards;
    count = 0;
    work  = (u16*)&SHATTER_WORK->shards[0].pos.z;
    src   = (s16*)SELF(Actor)->script;
    for (;; work += 0x1C) {
        a                      = work[4];
        b                      = work[2];
        work[4]                = (a + 2);
        dest[0]                = (dest[0] + b);
        t0                     = work[-1];
        temp                   = work[3];
        t1                     = work[0];
        t2                     = work[4];
        work[-1]               = (t0 + temp);
        *(u16*)(void*)&work[0] = (t1 + t2);
        Actor_ShatterWriteShard((ShatterShard*)dest, src);
        dest += 0x1C;
        src += 0x14;
        count += 1;
        if (((u32)(count & BYTE_MASK)) >= 0x18) {
            break;
        }
    }
}

/* func_8019D8C0 */
/* Writes one shard's four corners rotated by a random tumble at its centre. */
/* func_8019D8C0 */
MATCH static void Actor_ShatterWriteShard(ShatterShard* quad, s16* out) {
    MATRIX rot;
    VECTOR vtx;
    s32    flag;
    s16*   dest;
    s32    index;

    dest = out;
    PushMatrix();
    dest += 1;
    setVector(&quad->rotation, (RANDOM_MASK(0xFC0)), (RANDOM_MASK(0xFC0)), (RANDOM_MASK(0xFC0)));
    RotMatrix(&quad->rotation, &rot);
    rot.t[0] = 0;
    rot.t[1] = 0;
    rot.t[2] = 0;
    SetTransMatrix(&rot);
    SetRotMatrix(&rot);
    index = 0;
    do {
        RotTrans(&quad->corners[index & BYTE_MASK], &vtx, &flag);
        index += 1;
        *dest = quad->pos.x + vtx.vx;
        dest += 1;
        *dest = quad->pos.y + vtx.vy;
        dest += 1;
        *dest = quad->pos.z + vtx.vz;
        dest += 1;
    } while (((index & BYTE_MASK)) < 4U);
    PopMatrix();
}

/* func_8019D9C0 */
/* Starts the eight dust puffs at the actor with random velocities. */
/* func_8019D9C0 */
MATCH void Actor_ShatterStartDust(void) {
    Actor* work;
    s32*   dest;
    s32    count;
    s32*   dest2;

    dest                    = (s32*)SHATTER_WORK->puffs;
    count                   = 0;
    dest2                   = (s32*)&SHATTER_WORK->puffs[0].vel.vz;
    g_ShatterDustBrightness = 0x40;
    g_ShatterDustSize       = 0;
loop:
    work         = SELF(Actor);
    *dest        = work->pos.x.fixed;
    *(dest2 - 5) = work->pos.y.fixed;
    /* The third coord word follows y.fixed with no named field. */
    *(dest2 - 4) = ((s32*)&work->pos.x.fixed)[2];
    count += 1;
    *(dest2 - 2) = RANDOM_MASK(0xFF) - 0x80;
    *(dest2 - 1) = RANDOM_MASK(0xFF) - 0x80;
    *dest2       = RANDOM_MASK(0x7F);
    VectorNormal((VECTOR*)(dest + 4), (VECTOR*)(dest + 4));
    *dest2 = *dest2 << 9;
    dest += 8;
    dest2 += 8;
    if (((count & BYTE_MASK)) < 8U) {
        goto loop;
    }
}

/* func_8019DAA0 */
/* Draws one dust puff as a semi-transparent screen quad. */
/* func_8019DAA0 */
MATCH static void Actor_ShatterDrawPuff(s32* puff, s16 quad_size, u8 brightness) {
    DVECTOR   screen;
    u16       size[SCREEN_AXIS_COUNT];
    POLY_FT4* prim;

    prim = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    Camera_ProjectPoint(puff, &screen);
    size[0] = quad_size;
    size[1] = quad_size;
    Game_ProjectWorldPoint(puff, size, size);

    setXY4(prim, (u16)screen.vx - ((s16)size[0] >> 1), (u16)screen.vy - ((s16)size[1] >> 1),
           ((u16)screen.vx - ((s16)size[0] >> 1)) + size[0], (u16)screen.vy - ((s16)size[1] >> 1),
           (u16)screen.vx - ((s16)size[0] >> 1), ((u16)screen.vy - ((s16)size[1] >> 1)) + size[1],
           ((u16)screen.vx - ((s16)size[0] >> 1)) + size[0], ((u16)screen.vy - ((s16)size[1] >> 1)) + size[1]);
    setUV4(prim, 224u, 48u, 255u, 48u, 224u, 79u, 255u, 79u);
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setRGB0(prim, brightness, brightness, brightness);

    {
        Coord cell_x = {puff[0]};
        Coord cell_y = {puff[1]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 2, sizeof(POLY_FT4));
    }
}

/* func_8019DC6C */
/* Moves and draws the eight dust puffs, growing them first and then fading them. */
/* func_8019DC6C */
MATCH void Actor_ShatterRunDust(void) {
    u8           scratch[SHATTER_MATRIX_BYTES];
    ShatterPuff* rec;
    ShatterDust* state;
    s32          i;

    Camera_SetMatrix(scratch);
    state = &SHATTER_WORK->dust;
    rec   = SHATTER_WORK->puffs;
    i     = 0;
    do {
        Actor_ShatterDrawPuff((s32*)rec, state->size, state->brightness);
        if (SELF(Actor)->timer >= 12u) {
            rec->pos.vx += rec->vel.vx * 2;
            rec->pos.vy += rec->vel.vy * 2;
            rec->pos.vz += rec->vel.vz * 2;
        } else {
            rec->pos.vx += rec->vel.vx;
            rec->pos.vy += rec->vel.vy;
            rec->pos.vz += rec->vel.vz;
        }
        rec += 1;
        i++;
    } while ((i & BYTE_MASK) < 8u);
    if (SELF(Actor)->timer >= 12u) {
        state->size += 0x80;
    } else {
        state->brightness -= 5;
    }
}

/* func_8019DDCC */
MATCH void Actor_DebrisUpdate(void) {
    g_ActorDebrisModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019DE10 */
MATCH void Actor_DebrisBurstUpdate(void) {
    g_ActorDebrisBurstStepHandlers[SELF(Actor)->header.step]();
}

/* K&R call keeps a0 undisturbed; the callee ignores its mode argument. */

/* func_8019DE54 */
MATCH void Actor_DebrisBurstStart(void) {
    s32    i;
    u8     index;
    Actor* work;

    for (i = 0; i < 10; i++) {
        index = Actor_FindFreeSpawned() & BYTE_MASK;
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[index].type         = 0x34;
            g_SpawnedActors[index].header.step  = 2;
            g_SpawnedActors[index].area_slot    = i;
            work                                = SELF(Actor);
            g_SpawnedActors[index].pos.x.fixed  = work->pos.x.fixed;
            g_SpawnedActors[index].pos.y.fixed  = work->pos.y.fixed;
            g_SpawnedActors[index].pos.z.fixed  = work->pos.z.fixed;
        }
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 12));
    if (SELF(Actor)->param.value != 0) {
        g_AreaCameraRefreshCount = 3;
        g_AreaCameraOffsetZ      = (g_AreaCameraOffsetZ - 0x80);
        SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
        return;
    }
    Actor_Clear();
}

/* func_8019DF8C */
MATCH void Actor_DebrisBurstEnd(void) {
    g_AreaCameraOffsetZ = 0;
    Actor_Clear();
}

/* func_8019DFB4 */
MATCH void Actor_DebrisPieceStart(void) {
    s32    jitter;
    s32    step_x;
    s32    step_y;
    s32    value;
    s32    cue_id;
    s32    index;
    u16    world_id;
    u8     active;
    u16    counter;
    Actor* work_a;
    Actor* work_b;
    Actor* work_c;
    Actor* work_d;
    Actor* work_e;
    Actor* work_f;
    Actor* work_g;

    world_id = g_GameArea.area_id;
    index    = 8;
scan_loop:
    if (s_AreaSEIds[index] != world_id) {
        index -= 1;
        if (index >= 0) {
            goto scan_loop; /* keep scanning while the id does not match */
        }
    }
    cue_id = 0x212;
    if (index < 0) {
        cue_id = 0x1B;
    }
    if (Area_SceneSelectRecord(cue_id) & BYTE_MASK) {
        Actor_Clear();
        return;
    }
    jitter                    = rand();
    work_a                    = SELF(Actor);
    counter                   = COORD_INT(work_a->pos.z);
    work_a->active_flags      = 0;
    work_b                    = SELF(Actor);
    COORD_FRAC(work_a->pos.z) = 0;
    COORD_INT(work_a->pos.z)  = (u16)(counter + (jitter & 0x7F));
    work_b->mirror            = 0;
    work_c                    = SELF(Actor);
    work_c->rotation          = (u8)(work_c->rotation + 1);
    SELF(Actor)->scale_flag   = 0;
    step_x                    = RANDOM_MASK(0x7FFF);
    work_d                    = SELF(Actor);
    work_d->pos.x.fixed += step_x;
    step_y        = rand();
    work_e        = SELF(Actor);
    work_e->vel.z = 0xFFF80000;
    work_e->pos.y.fixed += (step_y & 0x7FFF);
    SELF(Actor)->vel.x = (s32)RANDOM_MASK(0xFFF);
    value              = RANDOM_MASK(0xFFF);
    work_f             = SELF(Actor);
    work_f->vel.y      = value;
    if (work_f->vel.x >= 2049) {
        active = 1;
    } else if (value >= 0x801) {
        work_f->mirror = 1;
        active         = 1;
    } else {
        active = 0;
    }
    Script_Select(active);
    ACTOR_CLEAR_TINT();
    SELF(Actor)->timer   = 16;
    SELF(Actor)->counter = 8;
    work_g               = SELF(Actor);
    work_g->header.step  = (u8)(work_g->header.step + 1);
}

/* func_8019E1A0 */
MATCH void Actor_DebrisPieceFly(void) {
    u8     scene_timer;
    u8     step_timer;
    Actor* work;
    Actor* record;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->pos.y.fixed += work->vel.y;
    work->pos.z.fixed += work->vel.z;
    Script_AnimStepLoop();
    record      = SELF(Actor);
    scene_timer = record->timer;
    if (scene_timer != 0) {
        record->timer = (u8)(scene_timer - 1);
        Area_SetDrawMode();
        return;
    }
    step_timer = record->counter;
    if (step_timer != 0) {
        record->counter = (u8)(step_timer - 1);
        if (g_FrameCount & 0x1) {
            Area_SetDrawMode();
        }
    } else {
        Actor_Clear();
    }
}

/* func_8019E264 */
MATCH void Actor_DebrisHopUpdate(void) {
    g_ActorDebrisHopStepHandlers[SELF(Actor)->header.step]();
}

/* func_8019E2A8 */
MATCH void Actor_DebrisHopStart(void) {
    Actor* work;
    Actor* state;
    Actor* other;
    Actor* flags;

    Area_SceneSelectRecord(0x18);
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    work                      = SELF(Actor);
    work->rotation            = (work->rotation + 1);
    SELF(Actor)->scale_flag   = 0;
    state                     = SELF(Actor);
    state->tint.delta.r       = 0;
    other                     = SELF(Actor);
    state->vel.z              = 64;
    state->gravity            = -8;
    other->tint.delta.g       = 0;
    SELF(Actor)->tint.delta.b = 0;
    Script_Select(8);
    flags              = SELF(Actor);
    flags->header.step = (flags->header.step + 1);
}

/* func_8019E36C */
MATCH void Actor_DebrisHopFall(void) {
    s32 add;
    s16 dist;
    s16 limit;

    add                = SELF(Actor)->vel.z + SELF(Actor)->gravity;
    SELF(Actor)->vel.z = add;
    COORD_INT(SELF(Actor)->pos.z) += add;
    Script_AnimStepLoop();
    dist  = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    limit = COORD_INT(SELF(Actor)->pos.z);
    if (dist >= limit) {
        Actor_Clear();
        return;
    }
    if ((dist + 256 < limit) || (g_FrameCount & 0x1)) {
        Area_SetDrawMode();
    }
}

/* func_8019E424 */
MATCH void Actor_DebrisRainUpdate(void) {
    g_ActorDebrisRainStepHandlers[SELF(Actor)->header.step]();
}

/* func_8019E468 */
MATCH void Actor_DebrisRainStart(void) {
    SELF(Actor)->timer   = 0;
    SELF(Actor)->counter = 5;
    SELF(Actor)->header.step++;
}

/* func_8019E4A8 */
MATCH void Actor_DebrisRainSpawn(void) {
    Actor* work;
    u8     index;

    SELF(Actor)->timer += 1;
    work = SELF(Actor);
    if (work->timer == 4) {
        work->timer = 0;
        index       = Actor_FindFreeSpawned();
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[index].type         = ACCESSORY_COUNT;
            g_SpawnedActors[index].header.mode  = 2;
            g_SpawnedActors[index].header.step  = 2;
            work                                = SELF(Actor);
            g_SpawnedActors[index].pos.x.fixed  = work->pos.x.fixed;
            g_SpawnedActors[index].pos.y.fixed  = work->pos.y.fixed;
            g_SpawnedActors[index].pos.z.fixed  = work->pos.z.fixed;
        }
        SELF(Actor)->counter -= 1;
        if (SELF(Actor)->counter == 0) {
            Actor_Clear();
        }
    }
}

/* func_8019E5D4 */
MATCH void Actor_DebrisRainPieceStart(void) {
    s32 value;
    u8  sel;

    Area_SceneSelectRecord(0x18);

    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->rotation++;
    SELF(Actor)->scale_flag = 0;

    value = rand();
    {
        Actor* coord = SELF(Actor);
        coord->pos.x.fixed += value & HALF_MASK;
    }
    value = rand();
    {
        Actor* record   = SELF(Actor);
        record->gravity = -8;
        record->vel.z   = 0;
        record->pos.y.fixed += value & HALF_MASK;
    }
    value = RANDOM_MASK(3);

    if (value >= 0) {
        sel = value;
        if (value >= 3) {
            sel = 2;
        }
    } else {
        sel = 0;
    }

    ACTOR_CLEAR_TINT();
    Script_Select(sel + 0xB);
    SELF(Actor)->header.step++;
}

/* func_8019E6F8 */
MATCH void Actor_DebrisRainPieceFall(void) {
    Actor* work;
    s32    vel_z;

    Script_AnimStepLoop();
    work        = SELF(Actor);
    vel_z       = work->vel.z + work->gravity;
    work->vel.z = vel_z;
    COORD_INT(work->pos.z) += vel_z;
    if (Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed) >= (s16)COORD_INT(work->pos.z)) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

/* func_8019E780 */
MATCH void Actor_DebrisFallUpdate(void) {
    g_ActorDebrisFallStepHandlers[SELF(Actor)->header.step]();
}

/* func_8019E7C4 */
MATCH void Actor_DebrisFallStart(void) {
    Actor* work;
    Actor* other;

    Area_SceneSelectRecord(0x18);

    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->rotation     = (SELF(Actor)->rotation + 1);
    SELF(Actor)->scale_flag   = 0;

    work              = SELF(Actor);
    work->tint.rgb.r  = 0;
    other             = SELF(Actor);
    work->vel.z       = 0;
    work->gravity     = -8;
    other->tint.rgb.g = 0;

    SELF(Actor)->tint.rgb.b = 0;
    Script_Select(9);

    SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
}

/* func_8019E884 */
MATCH void Actor_DebrisFallDrop(void) {
    Actor* work;
    s32    add;
    s16    dist;

    add                = SELF(Actor)->vel.z + SELF(Actor)->gravity;
    SELF(Actor)->vel.z = add;
    COORD_INT(SELF(Actor)->pos.z) += add;
    Script_AnimStepLoop();
    work = SELF(Actor);
    dist = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
    if (COORD_INT(work->pos.z) < dist) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

/* func_8019E918 */
MATCH void Actor_DebrisDriftRun(void) {
    Callback handler = g_ActorDebrisDriftStepHandlers[SELF(Actor)->header.step];
    handler();
}

/* func_8019E95C */
MATCH void Actor_DebrisDriftStart(void) {
    Actor* work;
    Actor* other;

    if ((u8)Area_SceneSelectRecord(0x46) != 0) {
        Actor_Clear();
        return;
    }

    SELF(Actor)->draw_layer   = (SELF(Actor)->draw_layer + 1);
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->rotation     = (SELF(Actor)->rotation + 1);
    SELF(Actor)->scale_flag   = 1;

    work                    = SELF(Actor);
    work->tint.rgb.r        = 0;
    other                   = SELF(Actor);
    work->vel.y             = -0x2000;
    work->vel.x             = 0;
    work->vel.z             = 64;
    other->tint.rgb.g       = 0;
    SELF(Actor)->tint.rgb.b = 0;
    Script_Select(0);
    SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
}

/* func_8019EA60 */
MATCH void Actor_DebrisDriftMove(void) {
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
    if ((SELF(Actor)->header.flags & ACTOR_FLAG_OFFSCREEN) != 0) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

/* func_8019EAD4 */
MATCH void Actor_DebrisEnd(void) {
    Actor_Clear();
}
