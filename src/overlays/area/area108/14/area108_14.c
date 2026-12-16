/* area108: one source file; the bytes show no boundary inside this image. */
#include "area108_14.h"

#define AREA108_SCRATCH_BYTES 32
#define AREA108_ARGS_COUNT    3

static void Area_ZombieDragonInitShards(void);
static void Area_ZombieDragonSplitModel(void);
static void Area_ZombieDragonStepPieces(void);
static s32  Area_ZombieDragonDrawShards(void);
static void Area_ZombieDragonTurnPiece(u8* dest, u8* src, AreaTransform* state);
static void Area_ZombieDragonRefreshSprites(void);
static void Area_DrawExpandQuad(s32 step, s32 shade);
static void Area_SetCellsRaised(u8 raise);

/* func_801F2C44 */
MATCH static void Area_ZombieDragonShardsUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaZombieDragonShardsModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C88 */
MATCH static void Area_ZombieDragonShardsStart(void) {
    Actor* work;

    Area_ZombieDragonInitShards();
    Area_ZombieDragonSplitModel();
    work = SELF(Actor);
    work->header.mode += 1;
}

/* func_801F2CC8 */
MATCH static void Area_ZombieDragonShardsBurst(void) {
    /* FAKE: unused frame, 16 bytes; pure C compiles a 24-byte frame. */
    FAKE_STACK_PADS(u8, 16);

    Area_ZombieDragonStepPieces();
    if ((Area_ZombieDragonDrawShards() & BYTE_MASK) == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2D18 */
MATCH static void Area_ZombieDragonShardsEnd(void) {
    g_PartyActors[1].header.flags = 0;
    Actor_Clear();
}

#include "overlays/area/shared/Area_DrawShardQuad.inc.c"

/* func_801F2D40 */
MATCH static void Area_ZombieDragonDrawShard(void* sprite) {
    Area_DrawShardQuad(sprite, TPAGE_ABR_SUB);
}

/* func_801F2F1C */
MATCH static void Area_ZombieDragonShardInit(AreaSprite* work) {
    Area_InitShardSprite(work, SELF(Actor));
}

/* func_801F2FC8 */
MATCH static void Area_ZombieDragonInitShards(void) {
    u8 i;

    g_AreaZombieDragonShardCursor = (u8*)AREA_ZOMBIE_DRAGON_WORK->shards;
    i                             = 0u;
    do {
        Area_ZombieDragonShardInit((AreaSprite*)g_AreaZombieDragonShardCursor);
        g_AreaZombieDragonShardCursor += 0x28;
        i += 1u;
    } while (i < 16u);
}

/* func_801F3034 */
MATCH static s32 Area_ZombieDragonDrawShards(void) {
    u8  scratch[AREA108_SCRATCH_BYTES];
    u8  i;
    s32 result;

    Camera_SetMatrix(scratch);

    result                        = 0;
    g_AreaZombieDragonShardCursor = (u8*)AREA_ZOMBIE_DRAGON_WORK->shards;
    i                             = 0u;

    do {
        if (g_AreaZombieDragonShardCursor[0] != 0u) {
            g_AreaZombieDragonShardStepHandlers[g_AreaZombieDragonShardCursor[1]]();
            Area_ZombieDragonDrawShard(g_AreaZombieDragonShardCursor);
            result = 1;
        }

        g_AreaZombieDragonShardCursor += 0x28;
        i += 1u;
    } while (i < 16u);

    return result;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SpriteExpandStep.inc.c"

/* func_801F30FC */
MATCH static void Area_ZombieDragonShardFly(void) {
    AREA_SPRITE_EXPAND_STEP(g_AreaZombieDragonShardCursor);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SpriteDriftStep.inc.c"

/* func_801F3198 */
MATCH static void Area_ZombieDragonShardDrift(void) {
    AREA_SPRITE_DRIFT_STEP(g_AreaZombieDragonShardCursor);
}

/* func_801F321C */
MATCH static void Area_ZombieDragonSplitModel(void) {
    s32               args[AREA108_ARGS_COUNT];
    s32               count;
    s32               n;
    u16*              p;
    AreaVertex*       dest;
    AreaTransform*    state;
    const AreaVertex* in;

    dest  = (AreaVertex*)AREA108_VERTEX_DEST;
    state = AREA108_STATE_BASE;
    count = 0;
    in    = (const AreaVertex*)g_PartyActors[1].script;
    do {
        *dest         = *in;
        state->base_x = ((dest->points[0].x + dest->points[1].x + dest->points[2].x + dest->points[3].x) >> 2);
        state->base_y = ((dest->points[0].y + dest->points[1].y + dest->points[2].y + dest->points[3].y) >> 2);
        state->base_z = ((dest->points[0].z + dest->points[1].z + dest->points[2].z + dest->points[3].z) >> 2);
        args[0]       = (s16)state->base_x;
        args[1]       = (s16)state->base_y;
        args[2]       = (s16)state->base_z;
        VectorNormalS((VECTOR*)args, &state->normal.vec);
        state->rotation.vx    = 0;
        state->rotation.vy    = 0;
        state->rotation.vz    = 0;
        state->normal.word[0] = ((s32)(state->normal.word[0] << 16) >> 23);
        state->normal.word[1] = ((state->normal.word[1] << 16) >> 23);
        state->normal.word[2] = ((state->normal.word[2] << 16) >> 23);
        p                     = (u16*)&dest->points[0].x;
        n                     = 0;
        do {
            *p = *p - state->base_x;
            p++;
            *p = *p - state->base_y;
            p++;
            *p = *p - state->base_z;
            p++;
            n++;
        } while ((n & BYTE_MASK) < 4u);
        state++;
        dest++;
        in++;
        count += 1;
    } while (((count & BYTE_MASK)) < 55u);
}

/* func_801F34B8 */
MATCH static void Area_ZombieDragonStepPieces(void) {
    u8*            dest;
    AreaTransform* state;
    u16*           base;
    u16            phase;
    u16            step;
    u16            speed;
    u16            t0;
    u16            t1;
    u16            t2;
    s32            count;
    u8*            src;
    /* FAKE: volatile fixes the load order; the last store goes through base. */
    volatile u16*  work;

    src   = g_PartyActors[1].script;
    dest  = AREA108_VERTEX_DEST;
    state = AREA108_STATE_BASE;
    count = 0;
    work  = AREA108_STATE_OFFSET;
    for (;; work += 12) {
        phase         = work[4];
        step          = work[2];
        work[4]       = phase + 1;
        state->base_x = state->base_x + step;
        t0            = work[-1];
        speed         = work[3];
        t1            = work[0];
        t2            = work[4];
        work[-1]      = t0 + speed;
        base          = (u16*)work;
        *base         = t1 + t2;
        Area_ZombieDragonTurnPiece(dest, src, state);
        dest += 0x28;
        src += 0x28;
        state++;
        count += 1;
        if ((count & BYTE_MASK) >= 0x37u) {
            break;
        }
    }
}

/* Projects the four corners of one row through a random rotation around the row's state centre. */
/* func_801F3588 */
MATCH static void Area_ZombieDragonTurnPiece(u8* dest, u8* src, AreaTransform* state) {
    MATRIX  rot;
    SVECTOR in;
    VECTOR  vtx;
    s32     flag;
    s16*    corner;
    s16*    result;
    s32     index;

    state->rotation.vx = RANDOM_MASK(0xFC0);
    state->rotation.vy = RANDOM_MASK(0xFC0);
    state->rotation.vz = RANDOM_MASK(0xFC0);
    RotMatrix(&state->rotation, &rot);
    rot.t[0] = 0;
    rot.t[1] = 0;
    rot.t[2] = 0;
    SetTransMatrix(&rot);
    SetRotMatrix(&rot);

    corner = ((PanelPiece*)dest)->vertices[0];
    result = ((PanelPiece*)src)->vertices[0];
    index  = 0;
    do {
        setVector(&in, *corner++, *corner++, *corner++);
        RotTrans(&in, &vtx, &flag);
        *result++ = state->base_x + vtx.vx;
        *result++ = state->base_y + vtx.vy;
        *result++ = state->base_z + vtx.vz;
        index += 1;
    } while ((index & BYTE_MASK) < 4U);
}

/* func_801F36A4 */
MATCH static void Area_ZombieDragonDiscUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaZombieDragonDiscModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F36E8 */
MATCH void Area_ZombieDragonDiscStart(void) {
    Actor* work;

    SELF(Actor)->pos.x.fixed      = TO_COORD(36);
    SELF(Actor)->pos.y.fixed      = TO_COORD(65) + COORD_HALF;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(SELF(Actor)->pos.x.fixed, TO_COORD(65) + COORD_HALF);
    SELF(Actor)->args[0]          = 0;
    SELF(Actor)->tint.rgb.flags   = 0x3D;
    SELF(Actor)->header.mode      = 1;
    work                          = SELF(Actor);
    work->tint.rgb.b              = 0;
    work->tint.rgb.g              = 0;
    work->tint.rgb.r              = 0;
}

/* func_801F376C */
MATCH static void Area_ZombieDragonDiscGrow(void) {
    Actor* task;
    u16*   screen;
    u16    screen_y;

    screen = (u16*)g_ScratchPad.screen;
    Camera_ProjectPoint((s32*)&SELF(Actor)->pos, (DVECTOR*)screen);
    SELF(Actor)->screen_x = screen[0];
    screen_y              = screen[1];
    SELF(Actor)->screen_y = screen_y;
    GFX_DrawShadedDisc(SELF(Actor)->screen_x, (s16)screen_y, SELF(Actor)->args[0], 0xFF, SELF(Actor)->tint.rgb.flags);
    task = SELF(Actor);
    task->tint.rgb.flags += 2;
    task->args[0] += 5;
    if (SELF(Actor)->args[0] >= 0x191) {
        SELF(Actor)->timer = 15;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F384C */
MATCH static void Area_ZombieDragonDiscHold(void) {
    u16 y;
    u8  timer;

    Camera_ProjectPoint(&SELF(Actor)->pos.x.fixed, (DVECTOR*)g_ScratchPad.screen);
    SELF(Actor)->screen_x = g_ScratchPad.screen[0];
    y                     = g_ScratchPad.screen[1];
    SELF(Actor)->screen_y = y;
    GFX_DrawShadedDisc((s16)SELF(Actor)->screen_x, (s16)y, (s16)SELF(Actor)->args[0], 0xFF, 0xFF);
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if ((timer & BYTE_MASK) == 0) {
        Actor* task;

        task             = SELF(Actor);
        task->tint.rgb.b = 0x60;
        task->tint.rgb.g = 0x60;
        task->tint.rgb.r = 0x60;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F3920 */
MATCH static void Area_ZombieDragonDiscShrink(void) {
    Actor* task;
    u16    y;

    Camera_ProjectPoint(&SELF(Actor)->pos.x.fixed, (DVECTOR*)g_ScratchPad.screen);
    SELF(Actor)->screen_x = g_ScratchPad.screen[0];
    y                     = g_ScratchPad.screen[1];
    SELF(Actor)->screen_y = y;
    GFX_DrawShadedDisc((s16)SELF(Actor)->screen_x, (s16)y, (s16)SELF(Actor)->args[0], 0xFF,
                       SELF(Actor)->tint.rgb.flags);
    Area_DrawScreenTint();
    Area_ZombieDragonRefreshSprites();
    task = SELF(Actor);
    task->tint.rgb.flags -= 2;
    task->args[0] -= 0xA;
    if (SELF(Actor)->args[0] <= 0) {
        g_ScriptVars[0]++;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F3A14 */
MATCH static void Area_ZombieDragonDiscWaitCue(void) {
    if (g_ScriptVars[0] == 0x2B) {
        SELF(Actor)->timer       = 16;
        SELF(Actor)->header.mode = 5;
    }
    Area_DrawScreenTint();
    Area_ZombieDragonRefreshSprites();
}

/* func_801F3A6C */
MATCH static void Area_ZombieDragonDiscFade(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.rgb.r -= 6;
        SELF(Actor)->tint.rgb.g -= 6;
        SELF(Actor)->tint.rgb.b -= 6;
    } else {
        SELF(Actor)->header.mode = 6;
    }
    Area_DrawScreenTint();
    Area_ZombieDragonRefreshSprites();
}

/* func_801F3B18 */
MATCH static void Area_ZombieDragonDiscEnd(void) {
    Actor* saved = SELF(Actor);
    u8     i;

    for (i = 0; i < g_PartySize; i++) {
        SELF_SET(&g_Game.members[i]);
        SELF(Actor)->draw_layer = 6;
    }
    SELF_SET(saved);
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

/* func_801F3BA0 */
MATCH void Area_DrawScreenTint(void) {
    GFX_DrawTintLayer(GFX_LAYER_SCENE_BACK,
                      (GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK));
}

/* func_801F3C84 */
MATCH static void Area_ZombieDragonRefreshSprites(void) {
    PartyMember* saved;
    Actor*       actor;
    PartyMember* battler;
    u8           i;
    u8           j;

    saved = SELF(PartyMember);
    for (i = 0; i < ACTOR_COUNT; i++) {
        actor = &g_Actors[i];
        SELF_SET(actor);
        if (actor->header.flags & 0x1) {
            actor->draw_layer = 5;
            Area_AddGridActor();
        }
    }
    for (j = 0; j < g_PartySize; j++) {
        battler = &g_Game.members[j];
        SELF_SET(battler);
        battler->draw_layer = 5;
        Area_AddGridActor();
    }
    SELF_SET(saved);
}

/* Shared code, placed here for link order. */
#include "shared/GFX_DrawShadedDisc.inc.c"

/* func_801F3F34 */
MATCH static void Area_CellPaletteFlash(void) {
    Actor* actor;

    SELF(Actor)->timer++;
    actor = SELF(Actor);
    if (actor->timer == 1) {
        Area_CellSetPalette((s16)(COORD_INT(actor->pos.x) + 1), COORD_INT(actor->pos.y));
    }
    actor = SELF(Actor);
    if (actor->timer == 5) {
        Area_CellSetPalette(COORD_INT(actor->pos.x), COORD_INT(actor->pos.y));
    }
    if (SELF(Actor)->timer == 15) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 28);
        Actor_Clear();
    }
}

/* func_801F3FF8 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F403C */
MATCH void Area_AdvanceActorStepOp(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->header.step++;
}

/* func_801F405C */
MATCH void Area_ExpandQuadRun(void) {
    u8 frame;

    if (*g_ScriptVars == 0xE) {
        frame = SELF(Actor)->timer;
        Area_DrawExpandQuad(frame, frame);
        SELF(Actor)->timer += 1;
        if (SELF(Actor)->timer >= 109U) {
            g_AreaSceneMode = 1;
            *g_ScriptVars   = 0xF;
            SELF(Actor)->header.step += 1;
        }
    }
}

/* func_801F4108 */
MATCH void Area_ExpandQuadAdvance(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->header.step++;
}

/* func_801F4128 */
MATCH void Area_ExpandQuadEnd(void) {
    if (g_ScriptVars[0] == 0x1C) {
        g_AreaSceneMode = 0;
        Actor_Clear();
    }
}

/* func_801F4160 */
MATCH static void Area_DrawExpandQuad(s32 step, s32 shade) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       size;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    size                      = step * 4;
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = -0x3500 - size;
    g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = size - 0x3500;
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = -0x1F00 - size;
    g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = size - 0x1F00;
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz =
        -0x80;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(AREA108_QUAD_WORD + ((shade & 0xF8) << 16), prim, 1);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));
}

/* func_801F4298 */
MATCH void Area_ChoiceSetStoryFlag(void) {
    u8* flags;
    u8  flag;

    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        goto next_step;
    }
    if (g_UIMessageChoice == 1) {
        goto after_check;
    }
    return;
next_step:
    flags  = &g_SaveData.scene_event.selection;
    *flags = 3;
    flags += 0x63B;
    flag = 0x1E;
    goto end_step;
after_check:
    flags  = &g_SaveData.scene_event.selection;
    *flags = 2;
    flags += 0x63B;
    flag = 0x1F;
end_step:
    SYS_SetFlag(flags, flag);
    g_SaveData.scene_event.mode = SCENE_EVENT_MINE_ENTRY;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* Clear the area request slot and, when the selection byte is clear, reset the
 * game-overlay state bytes to this image's cancel values. */
#include "overlays/area/shared/UI_MessageClear.inc.c"

/* func_801F43A4 */
MATCH void Area_ClearScriptVar1Pair0(void) {
    u8* state;

    state = &g_ScriptVars[1];
    *state &= 0xFC;
}

/* func_801F43C0 */
MATCH void Area_ClearScriptVar1Pair1(void) {
    u8* state;

    state = &g_ScriptVars[1];
    *state &= 0xF3;
}

/* func_801F43DC */
MATCH void Area_ClearScriptVar1Pair2(void) {
    u8* state;

    state = &g_ScriptVars[1];
    *state &= 0xCF;
}

/* func_801F43F8 */
MATCH void Area_ClearScriptVar1Pair3(void) {
    u8* state;

    state = &g_ScriptVars[1];
    *state &= 0x3F;
}

/* Steps the scene event the party leader's answer picks: the cell table row the leader's facing and
 * cell select chooses the branch, the party cells build the scene run and the actor step follows. */
/* func_801F4414 */
MATCH void Area_ZombieDragonPlaceScene(void) {
    u8  facing;
    u8  index;
    u8  i;
    u8  mask;
    u8  step;
    u8* leader;
    u8* active;

    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    leader = &g_Game.members[0].chr.character_id;
    /* FAKE: the leader id's address must stay in a0 for the facing read at -0x71(a0); a plain
     * member load folds to an absolute lui/lbu and grows the body by 4 bytes (0x508 against 0x504). */
    FAKE_OPAQUE(leader);
    if (*leader != CHAR_ID_GARR) {
        return;
    }
    facing = leader[-0x71] & 7;
    for (index = 0; index < 5; index++) {
        if (facing == g_AreaZombieDragonFacingCells[index].facing &&
            g_PartyActor1CellX[0] == g_AreaZombieDragonFacingCells[index].x &&
            g_PartyActor1CellX[2] == g_AreaZombieDragonFacingCells[index].y) {
            break;
        }
    }
    switch (index) {
        case 0:
            mask = 0;
            for (i = 1; i < g_Game.party_size; i++) {
                if (COORD_INT(g_Game.members[i].pos.x) >= 0x28 &&
                    (u16)(COORD_INT(g_Game.members[i].pos.y) - 0x53) < 2) {
                    mask |= 1 << (i - 1);
                }
            }
            Scene_SetupParty(mask);
            if (!SYS_TestFlag(g_SaveData.scene_event_flags, 0x18)) {
                g_CurrentActor->script_index = 1;
            } else if (!SYS_TestFlag(g_SaveData.scene_event_flags, 0x19)) {
                Area_SetCellsRaised(1);
                g_CurrentActor->script_index = 2;
            } else if (!SYS_TestFlag(g_SaveData.scene_event_flags, 0x1A)) {
                g_CurrentActor->script_index = 3;
            } else {
                g_CurrentActor->script_index = 4;
            }
            break;
        case 1:
            mask = 0;
            for (i = 1; i < g_Game.party_size; i++) {
                if (COORD_INT(g_Game.members[i].pos.x) < 0x39 && (u16)(COORD_INT(g_Game.members[i].pos.y) - 0x53) < 2) {
                    mask |= 1 << (i - 1);
                }
            }
            Scene_SetupParty(mask);
            step                         = index + 4;
            g_CurrentActor->script_index = step;
            break;
        case 2:
            mask = 0;
            for (i = 1; i < g_Game.party_size; i++) {
                if (COORD_INT(g_Game.members[i].pos.y) >= 0x3B &&
                    (u16)(COORD_INT(g_Game.members[i].pos.x) - 0x33) < 2) {
                    mask |= 1 << (i - 1);
                }
            }
            Scene_SetupParty(mask);
            Area_SetCellsRaised(0);
            step                         = index + 4;
            g_CurrentActor->script_index = step;
            break;
        case 3:
            mask = 0;
            for (i = 1; i < g_Game.party_size; i++) {
                if (COORD_INT(g_Game.members[i].pos.x) >= 0x22 &&
                    (u16)(COORD_INT(g_Game.members[i].pos.y) - 0x41) < 2) {
                    mask |= 1 << (i - 1);
                }
            }
            Scene_SetupParty(mask);
            step                         = index + 4;
            g_CurrentActor->script_index = step;
            break;
        case 4:
            mask = 0;
            for (i = 1; i < g_Game.party_size; i++) {
                if (COORD_INT(g_Game.members[i].pos.y) < 0x41 && (u16)(COORD_INT(g_Game.members[i].pos.x) - 0x1C) < 2) {
                    mask |= 1 << (i - 1);
                }
            }
            Scene_SetupParty(mask);
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1B)) {
                g_CurrentActor->script_index = 9;
            } else {
                g_CurrentActor->script_index = 8;
            }
            break;
        case 5:
        default:
            return;
    }
    g_CurrentActor->script_cursor = 0;
    /* FAKE: holds the actor's clear store before the scene-state byte's address load; without the
     * fence the address fills the store's load delay. */
    FAKE_ORDER_FENCE();
    active = &g_ActorTurnRamps[1].flags;
    *active |= 1;
    Game_SetScriptActive();
    g_SaveData.scene_event.mode  = 0xC;
    g_SaveData.scene_event.step  = 0;
    g_SaveData.scene_event_timer = 15;
}

/* Area_PlaceActor */
/* Area_PlaceActor */
/* func_801F4918 */
MATCH void Area_PlaceActor(void) {
    AREA_PLACE_ACTOR(g_AreaZombieDragonActorPositions);
}

/* Area_ZombieDragonPlaceActor */
/* Area_ZombieDragonPlaceActor */
/* func_801F4998 */
MATCH void Area_ZombieDragonPlaceActor(void) {
    AREA_PLACE_ACTOR(g_AreaZombieDragonBossPositions);
}

/* func_801F4A18 */
MATCH void Area_PickScriptByFlags(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 30)) {
        g_CurrentActor->script_index = 0x12;
    } else if (SYS_TestFlag(g_SaveData.scene_event_flags, 31)) {
        g_CurrentActor->script_index = 0x11;
    }
    g_CurrentActor->script_cursor = 0xFFFE;
}

/* func_801F4A98 */
MATCH void Area_SetFlagForSlot5Leader(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_CharSlot[g_Game.members[0].chr.character_id] == 5) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 48U);
        Area_CellSetPalette(1, 11);
        SELF(Actor)->header.flags = 0;
    }
}

/* func_801F4B14 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* func_801F4B58 */
MATCH void Area_FadeActorInit(void) {
    Actor* flags_set;
    Actor* flags_clear;
    Actor* tint;

    g_CurrentActor->fade_slot = GFX_PaletteAllocFade(SELF(Actor), 0U, 0U, 0U, 1);
    flags_set                 = SELF(Actor);
    flags_set->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    flags_clear = SELF(Actor);
    flags_clear->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->tint.rgb.flags   = 1;
    tint                          = SELF(Actor);
    tint->tint.delta.b            = -0x80;
    tint->tint.delta.g            = -0x80;
    tint->tint.delta.r            = -0x80;
    SELF(Actor)->vars[1]          = 1;
    g_CurrentActor->script_cursor = (g_CurrentActor->script_cursor - 2);
}

/* func_801F4C28 */
MATCH void Area_FadeActorStep(void) {
    s8     tune_a;
    s8     tune_b;
    s8     tune_c;
    Actor* spad;
    Actor* spad2;
    Actor* spad3;
    Actor* spad4;

    spad   = SELF(Actor);
    tune_a = spad->tint.delta.r;
    if (tune_a < -0x30) {
        spad->tint.delta.r = (tune_a + 1);
    }
    spad2  = SELF(Actor);
    tune_b = spad2->tint.delta.g;
    if (tune_b < -0x30) {
        spad2->tint.delta.g = (tune_b + 1);
        spad2               = SELF(Actor);
    }
    tune_c = spad2->tint.delta.b;
    if (tune_c < -0x30) {
        spad2->tint.delta.b = (tune_c + 1);
    }
    if ((SELF(Actor)->tint.raw & ~0xFF) == 0xD0D0D000) {
        GFX_PaletteFreeFade(g_CurrentActor->fade_slot);
        spad3                       = SELF(Actor);
        spad3->header.flags         = (spad3->header.flags & 0xDF);
        SELF(Actor)->tint.rgb.flags = 0;
        spad4                       = SELF(Actor);
        spad4->tint.rgb.b           = 0;
        spad4->tint.rgb.g           = 0;
        spad4->tint.rgb.r           = 0;
        SELF(Actor)->vars[1]        = 0;
        return;
    }
    g_CurrentActor->script_cursor = (g_CurrentActor->script_cursor - 2);
}

/* func_801F4D60 */
MATCH void Area_ReserveActorSlot(void) {
    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    if (SELF(Actor)->param.actor_slot == GAME_NONE) {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F4DC8 */
MATCH void Area_ZombieDragonSpawnEffect(void) {
    SpawnedActor* slot;
    u8            index;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    index                         = SELF(Actor)->param.actor_slot;
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->pos.x.fixed  = TO_COORD(21) + COORD_HALF;
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x51;
        slot->header.mode  = 0xA;
        slot->pos.y.fixed  = TO_COORD(65) + COORD_HALF;
        slot->pos.z.fixed  = Area_HeightSample(slot->pos.x.fixed, TO_COORD(65) + COORD_HALF) << 0x10;
        return;
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F4E9C */
MATCH void Area_PinActorDrawLayer(void) {
    Actor* actor;

    actor = SELF(Actor);
    actor->active_flags |= 0x10;
}

/* func_801F4EBC */
MATCH void Area_PauseBGM(void) {
    SND_BGMPause(g_SaveData.snd_bgm_id);
}

/* func_801F4EE4 */
MATCH void Area_ResumeBGM(void) {
    SND_BGMResume(g_SaveData.snd_bgm_id);
}

/* func_801F4F0C */
MATCH void Area_ScriptWaitLowerCells(void) {
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        Area_SetCellsRaised(0);
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F4F60 */
MATCH static u8 Area_TestCellFacing(s32 x, s32 y) {
    u8  actor_slot;
    s32 i;

    for (i = 0; i < AREA108_TRIGGER_COUNT; i++) {
        if ((u8)x == g_AreaZombieDragonTriggers[i].x && (u8)y == g_AreaZombieDragonTriggers[i].y &&
            (g_AreaZombieDragonTriggers[i].facing & 0xF) == g_Game.members[0].facing) {
            break;
        }
    }
    if (i == AREA108_TRIGGER_COUNT) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, g_AreaZombieDragonTriggers[i].step);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
    actor_slot = Actor_FindFreeSpawned();
    if (actor_slot != GAME_NONE) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 0x1C);
        g_SpawnedActors[actor_slot].type             = 0x18;
        g_SpawnedActors[actor_slot].link             = 0x1B;
        g_SpawnedActors[actor_slot].header.mode      = 0;
        g_SpawnedActors[actor_slot].header.flags     = ACTOR_FLAG_IN_USE;
        COORD_INT(g_SpawnedActors[actor_slot].pos.x) = g_AreaZombieDragonTriggers[i].x;
        COORD_INT(g_SpawnedActors[actor_slot].pos.y) = g_AreaZombieDragonTriggers[i].y;
    }
    return 1;
}

/* func_801F50F0 */
MATCH void Area_ZombieDragonPlaceEvent(void) {
    SceneSample* track;
    u8           i;
    u8           index;

    switch (g_SaveData.scene_event.step) {
        case 0:
            if (--g_SaveData.scene_event_timer == 0) {
                g_AreaScrollTargetX = g_PartyActors[1].pos.x.fixed;
                g_AreaScrollTargetY = g_PartyActors[1].pos.y.fixed;
                g_AreaCameraSpeed   = g_RouteSpeedScale[3] * 8;
                g_SaveData.scene_event.step++;
            }
            break;
        case 1:
            if (!g_AreaCameraMoving) {
                Area_ScrollStartRoute((u8)(g_PartyActors[1].script_index - 1));
                g_ScrollActor.script_state.move_mode = 4;
                g_ScriptVars[3]                      = 1;
                g_SaveData.scene_event.step++;
            }
            break;
        case 2:
            if (g_ScriptVars[3] == 2) {
                g_ScriptVars[3] = 0;
                if (g_PartyActors[1].script_index == 9) {
                    g_SaveData.scene_event.step = 4;
                } else {
                    g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
                    g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
                    g_AreaCameraSpeed   = g_RouteSpeedScale[4] * 8;
                    g_SaveData.scene_event.step++;
                }
            }
            break;
        case 3:
            if (!g_AreaCameraMoving) {
                Area_ScrollAdvance(Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY));
                g_SaveData.scene_event.step = 0;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                Game_ClearScriptActive();
            }
            break;
        case 4:
            if (g_ScriptVars[3] == 4) {
                SpawnedActor* slot;

                index = Actor_FindFreeSpawned() & BYTE_MASK;
                if (index != GAME_NONE) {
                    slot               = &g_SpawnedActors[index];
                    slot->pos.x.fixed  = 0x218000;
                    slot->header.flags = ACTOR_FLAG_IN_USE;
                    slot->type         = 0x35;
                    slot->pos.y.fixed  = 0x2F8000;
                    slot->pos.z.fixed  = Area_HeightSample(slot->pos.x.fixed, slot->pos.y.fixed);
                }
                g_SaveData.scene_event_timer              = 30;
                g_SaveData.scene_event.step               = 5;
                g_AreaZombieDragonShatterSamples[0].flags = (g_AreaZombieDragonShatterSamples[0].flags & 0xF0) | 0x41;
            }
            break;
        case 5: {
            u16* timer;

            timer = &g_SaveData.scene_event_timer;
            if (--*timer != 0) {
                i     = 0;
                track = MEM_PTR(SceneSample, (uptr)g_AreaZombieDragonShatterSamples[0].tracks);
                if (g_AreaZombieDragonShatterSamples[0].count > 0) {
                    do {
                        track->sample[0] += track->weight[0] >> 8;
                        track->sample[1] += track->weight[1] >> 8;
                        track->sample[2] += track->weight[2] >> 8;
                        track->sample[3] += track->weight[0] >> 8;
                        track->sample[4] += track->weight[1] >> 8;
                        track->sample[5] += track->weight[2] >> 8;
                        track->sample[6] += track->weight[0] >> 8;
                        track->sample[7] += track->weight[1] >> 8;
                        track->sample[8] += track->weight[2] >> 8;
                        track->sample[9] += track->weight[0] >> 8;
                        track->sample[10] += track->weight[1] >> 8;
                        track->sample[11] += track->weight[2] >> 8;
                        i++;
                        track++;
                    } while (i < g_AreaZombieDragonShatterSamples[0].count);
                }
                g_PartyActors[0].tint.rgb.r -= 4;
                g_PartyActors[0].tint.rgb.b -= 4;
                g_PartyActors[0].tint.rgb.g -= 4;
            } else {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x1D);
                Area_CellSetPalette(0x20, 0x2F);
                g_PartyActors[0].header.flags = 0;
                *timer                        = 30;
                g_SaveData.scene_event.step   = 9;
            }
        } break;
        case 9:
            if (--g_SaveData.scene_event_timer == 0) {
                g_SaveData.scene_event.step = 0;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_ScenarioState.step        = 3;
                g_ScenarioState.sub_step    = 0;
            }
            break;
    }
}

/* func_801F55F0 */
MATCH static void Area_SetCellsRaised(u8 raise) {
    u8  i;
    s16 x;
    s16 y;

    if (raise != 0) {
        for (i = 0; i < 4; i++) {
            x = g_AreaZombieDragonRaisedCells[i].vx;
            y = g_AreaZombieDragonRaisedCells[i].vy;
            Area_HeightSet(x, y, 0xE);
            Area_CellSetCode(x, y, 0x11);
        }
    } else {
        for (i = 0; i < 4; i++) {
            x = g_AreaZombieDragonRaisedCells[i].vx;
            y = g_AreaZombieDragonRaisedCells[i].vy;
            Area_HeightSet(x, y, 0);
            Area_CellSetCode(x, y, 0);
        }
    }
}

/* func_801F56E0 */
MATCH void Area_DoNothing(void) {
}

/* D_801F56E8 */
PORT(const)
Callback g_AreaZombieDragonShardsModeHandlers[AREA108_ZOMBIE_DRAGON_SHARDS_MODE_HANDLERS_COUNT] = {
    Area_ZombieDragonShardsStart, Area_ZombieDragonShardsBurst, Area_ZombieDragonShardsEnd};
/* D_801F56F4 */
PORT(const)
Callback g_AreaZombieDragonShardStepHandlers[AREA108_ZOMBIE_DRAGON_SHARD_STEP_HANDLERS_COUNT] = {
    Area_ZombieDragonShardFly, Area_ZombieDragonShardDrift};
/* D_801F56FC */
PORT(const)
Callback g_AreaZombieDragonDiscModeHandlers[AREA108_ZOMBIE_DRAGON_DISC_MODE_HANDLERS_COUNT] = {
    Area_ZombieDragonDiscStart,   Area_ZombieDragonDiscGrow, Area_ZombieDragonDiscHold, Area_ZombieDragonDiscShrink,
    Area_ZombieDragonDiscWaitCue, Area_ZombieDragonDiscFade, Area_ZombieDragonDiscEnd};
