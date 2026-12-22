/* scena03: scene modes. */
#include "scena03_00.h"
#include "common/palette_fades.h"
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

static void Scene_ArmBuildQuad(Scena03Quad* quad);

static void Scene_ArmDraw(s32* vertices);
static void Scene_ArmDrawTriangle(s32* vertices, s32 v0, s32 v1, s32 v2);
static void Scene_RayDrawLine(Scena03Line* line);

/* func_801F7A14 */
MATCH void Scene_FreePaletteFades(void) {
    ACTOR_FREE_PALETTE_FADES();
}

/* func_801F7A9C */
MATCH static void Scene_UpdateBurstArm(void) {
    SYS_DISPATCH_TASK(g_SceneBurstArmHandlers, mode, g_Self);
}

/* func_801F7AE0 */
MATCH void Scene_InitBurstArm(void) {
    Actor* work;

    work        = SELF(Actor);
    work->timer = 15;
    work        = SELF(Actor);
    work->header.mode++;
}

/* func_801F7B10 */
MATCH void Scene_ExtendBurstArm(void) {
    Actor* actor;
    s32*   quad;
    u8     frames_left;

    actor = SELF(Actor);
    quad  = &actor->vel.x;
    Scene_ArmBuildQuad((Scena03Quad*)quad);
    Scene_ArmDraw(quad);
    actor->tint.halves.burst_timer += 1;
    frames_left        = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = frames_left;
    if (!(frames_left & BYTE_MASK)) {
        SELF(Actor)->timer = 8;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F7BB0 */
MATCH void Scene_WidenBurstArm(void) {
    Actor* actor;
    s32*   quad;
    u8     frames_left;

    actor = SELF(Actor);
    quad  = &actor->vel.x;
    Scene_ArmBuildQuad((Scena03Quad*)quad);
    Scene_ArmDraw(quad);
    actor->script_pc += 4;
    frames_left        = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = frames_left;
    if (!(frames_left & BYTE_MASK)) {
        SELF(Actor)->timer = 8;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F7C50 */
MATCH void Scene_HoldBurstArm(void) {
    s32* quad;
    u8   frames_left;

    quad = &SELF(Actor)->vel.x;
    Scene_ArmBuildQuad((Scena03Quad*)quad);
    Scene_ArmDraw(quad);
    frames_left        = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = frames_left;
    if (!(frames_left & BYTE_MASK)) {
        SELF(Actor)->timer = 128;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F7CE0 */
MATCH void Scene_SpinBurstArm(void) {
    Actor* work;
    s32*   pos;
    u8     remaining;

    work = SELF(Actor);
    pos  = &work->vel.x;
    Scene_ArmBuildQuad((Scena03Quad*)pos);
    Scene_ArmDraw(pos);
    work->frame_cells -= 8;
    work->tint.halves.phase_angle -= 0x40;
    remaining          = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = remaining;
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F7D80 */
MATCH void Scene_CollapseBurstArm(void) {
    Actor* work;
    s32*   pos;
    s16    script_pc;

    work = SELF(Actor);
    pos  = &work->vel.x;
    Scene_ArmBuildQuad((Scena03Quad*)pos);
    Scene_ArmDraw(pos);
    script_pc       = work->script_pc - 8;
    work->script_pc = script_pc;
    if (script_pc < 0) {
        SELF(Actor)->vars[3] = 1;
        Actor_Clear();
    }
}

/* func_801F7DF0 */
MATCH static void Scene_UpdateBurst(void) {
    SYS_DISPATCH_TASK(g_SceneBurstHandlers, mode, g_Self);
}

/* func_801F7E34 */
MATCH void Scene_BurstStart(void) {
    Actor* work;

    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
    work = (Actor*)g_ScratchPad.self;
    work->header.mode += 1;
}

enum {
    SCENE_BURST_COUNT = 5
};

/* Five retail pointers occupy three velocity words and two arguments. Wider hosts store slot IDs. */
SEAM_HELPER static inline s32* Scene_BurstSlot(Actor* actor, u8 index) {
    s32* slots[SCENE_BURST_COUNT] = {&actor->vel.x, &actor->vel.y, &actor->vel.z, &actor->args[0], &actor->args[1]};

    return slots[index];
}

/* func_801F7E6C */
MATCH void Scene_BurstSpawn(void) {
    SpawnedActor** effects;
    SpawnedActor*  spawned;
    Actor*         record;
    Actor*         actor;
    u8             i;
    u8             slot;

    effects = (SpawnedActor**)&SELF(Actor)->vel.x;
    for (i = 0; i < SCENE_BURST_COUNT; i++) {
        slot = Actor_FindFreeSpawned();
        PORT(if (sizeof(void*) != 4) * Scene_BurstSlot(SELF(Actor), i) = slot;)
        if (slot != GAME_NONE) {
            spawned = &g_SpawnedActors[slot];
            if (sizeof(void*) == 4) {
                effects[i] = spawned;
            }
            spawned->header.flags           = ACTOR_FLAG_IN_USE;
            spawned->area_slot              = 0;
            spawned->type                   = 0x21;
            actor                           = SELF(Actor);
            spawned->vx                     = actor->pos.x.fixed;
            spawned->selection              = actor->pos.y.fixed;
            spawned->vz                     = actor->pos.z.fixed;
            record                          = (Actor*)spawned;
            record->script_pc               = 6;
            record->frame_cells             = 0;
            record->tint.halves.phase_angle = i * 819;
            record->tint.halves.burst_timer = 0;
        }
    }
    SELF(Actor)->header.mode += 1;
}

/* func_801F7F84 */
MATCH void Scene_BurstWait(void) {
    SpawnedActor** effects; /* the five effect slots spawned at +0x0C */
    u8             i;

    effects = (SpawnedActor**)&SELF(Actor)->vel.x;
    for (i = 0; i < SCENE_BURST_COUNT; i++) {
        SpawnedActor* eff;

        PORT(s32 slot = sizeof(void*) == 4 ? 0 : *Scene_BurstSlot(SELF(Actor), i);)
        PORT(if (slot == GAME_NONE) continue;)
        eff = SEAM_EXPR(effects[i], sizeof(void*) == 4 ? effects[i] : &g_SpawnedActors[slot]);

        if (eff->area_slot == 0) {
            return;
        }
    }
    g_ScriptVars[0] += 1;
    Actor_Clear();
}

/* func_801F7FFC */
MATCH static void Scene_ArmBuildQuad(Scena03Quad* quad) {
    MATRIX mat;
    VECTOR in;
    VECTOR out;
    s32    dx;
    s32    dy;
    u8     i;

    i  = 0;
    dx = (quad->length * rcos(quad->angle)) << 4;
    dy = (quad->length * rsin(quad->angle)) << 4;
    MATH_SetIdentity(&mat);
    RotMatrixY(quad->rotation_y, &mat);
    RotMatrixZ(quad->rotation_z, &mat);
    /* Retail applies the matrix once to the uninitialised vector before the loop. */
    ApplyMatrixLV(&mat, &in, &out);
    in.vz = 0;
    do {
        switch (i) {
            case 0:
                in.vx = 0;
                in.vy = 0;
                break;
            case 1:
                in.vx = dx;
                in.vy = dy;
                break;
            case 2:
                in.vx = dx;
                in.vy = 0;
                break;
            default:
                in.vx = dx;
                in.vy = -dy;
                break;
        }
        ApplyMatrixLV(&mat, &in, &out);
        quad->corner[i].vx = quad->pos.x + out.vx;
        quad->corner[i].vy = quad->pos.y + out.vy;
        quad->corner[i].vz = quad->pos.z + (out.vz << 8);
        i++;
    } while (i < 4);
}

/* func_801F8170 */
MATCH static void Scene_ArmDraw(s32* vertices) {
    MATRIX camera;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(&camera);
    Scene_ArmDrawTriangle(vertices, 0, 1, 2);
    Scene_ArmDrawTriangle(vertices, 0, 3, 2);
}

/* func_801F8200 */
MATCH static void Scene_ArmDrawTriangle(s32* vertices, s32 v0, s32 v1, s32 v2) {
    POLY_G3* prim;
    s32*     point_0;
    s32*     point_1;
    s32*     point_2;

    point_0 = (s32*)((u8*)vertices + (((u8)v0 << 4) + 0xC));
    point_1 = (s32*)((u8*)vertices + (((u8)v1 << 4) + 0xC));
    point_2 = (s32*)((u8*)vertices + (((u8)v2 << 4) + 0xC));
    prim    = GFX_BeginPolyG3(1);
    Camera_ProjectPoint(point_0, (DVECTOR*)&prim->x0);
    Camera_ProjectPoint(point_1, (DVECTOR*)&prim->x1);
    Camera_ProjectPoint(point_2, (DVECTOR*)&prim->x2);
    setRGB0(prim, 0x40, 0x40, 0x40);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
}

/* func_801F82E4 */
MATCH static void Scene_UpdateRayEmitter(void) {
    SYS_DISPATCH_TASK(g_SceneEmitterHandlers, mode, g_Self);
}

/* func_801F8328 */
MATCH void Scene_InitRayEmitter(void) {
    SELF(Actor)->timer = 96;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
}

/* func_801F8370 */
MATCH void Scene_StepRayEmitter(void) {
    SpawnedActor* actor;
    s32           actor_index;
    u8            remaining;

    if (SELF(Actor)->timer & 0x4) {
        actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
        if (actor_index != 0xFF) {
            actor               = &g_SpawnedActors[actor_index];
            actor->header.flags = ACTOR_FLAG_IN_USE;
            actor->type         = 0x24;
        }
    }
    remaining          = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = remaining;
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F842C */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801F844C */
MATCH static void Scene_UpdateRay(void) {
    SYS_DISPATCH_TASK(g_SceneRayHandlers, mode, g_Self);
}

/* func_801F8490 */
MATCH void Scene_RayStart(void) {
    Scena03Line* line;

    line              = SCENE_RAY_LINE;
    line->radius      = 0x600;
    line->start_scale = 0x100;
    line->end_scale   = 0x100;
    line->yaw         = RANDOM_MASK(0x700);
    line->pitch       = RANDOM_MASK(0xF00);
    line->color.b     = 255;
    line->color.g     = 255;
    line->color.r     = 255;
    if RANDOM_MASK (1) {
        line->color.r = 0;
    }
    if RANDOM_MASK (1) {
        line->color.b = 0;
    }
    SELF(Actor)->header.mode++;
}

/* func_801F853C */
MATCH void Scene_RayDraw(void) {
    Scena03Line* line;
    s16          value;

    line = SCENE_RAY_LINE;
    Scene_RayDrawLine(line);
    value             = line->start_scale - 0x10;
    line->start_scale = value;
    if (value < 0) {
        line->start_scale = 0;
    }
    if (line->start_scale < 0x80) {
        line->end_scale -= 0x10;
    }
    if (line->end_scale < 0) {
        line->start_scale = 0;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F85DC */
MATCH void Scene_RayClear(void) {
    Actor_Clear();
}

/* func_801F85FC */
MATCH static void Scene_UpdateDisc(void) {
    SYS_DISPATCH_TASK(g_SceneDiscHandlers, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "shared/Actor_TrackFocus.inc.c"

/* func_801F8710 */
MATCH void Scene_DiscGrow(void) {
    GFX_DrawShadedDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->timer, 0x80, 0);
    SELF(Actor)->timer += 15;
    if (SELF(Actor)->timer >= 61) {
        SELF(Actor)->timer = 255;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F87A4 */
MATCH void Scene_DiscPulse(void) {
    u8 count;

    GFX_DrawShadedDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, (SELF(Actor)->timer & 0x1) | 0x3C, 0x80, 0);
    if (SELF(Actor)->timer == 215) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
    }
    count              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = count;
    if (count == 0) {
        SELF(Actor)->timer = 60;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F885C */
MATCH void Area_ShrinkDisc(void) {
    GFX_DrawShadedDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->timer, 0x80, 0);
    SELF(Actor)->timer -= 1;
    if ((s8)SELF(Actor)->timer < 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F88DC */
MATCH void Scene_DiscClear(void) {
    Actor_Clear();
}

/* func_801F88FC */
MATCH static void Scene_RayDrawLine(Scena03Line* line) {
    VECTOR   point;
    VECTOR   direction;
    VECTOR   prev;
    MATRIX   camera;
    LINE_G2* prim;
    s16      scale;
    s8       i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    i = 0;
    setVector(&direction, (rsin(line->yaw) * rcos(line->pitch)) >> 8, (rsin(line->yaw) * rsin(line->pitch)) >> 8,
              rcos(line->yaw) << 4);
    Camera_SetMatrix(&camera);
    do {
        prim = GFX_CURSOR(LINE_G2);
        SetLineG2(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);

        scale = (line->radius * line->start_scale) >> 8;
        setVector(&point, g_Game.members[0].pos.x.fixed + ((scale * direction.vx) >> 8),
                  g_Game.members[0].pos.y.fixed + ((scale * direction.vy) >> 8),
                  g_Game.members[0].pos.z.fixed + (scale * direction.vz));
        Camera_ProjectPoint(&point.vx, (DVECTOR*)&prim->x0);
        setRGB0(prim, (line->start_scale * line->color.r) >> 8, (line->start_scale * line->color.g) >> 8,
                (line->start_scale * line->color.b) >> 8);

        scale = (line->radius * line->end_scale) >> 8;
        setVector(&point, g_Game.members[0].pos.x.fixed + ((scale * direction.vx) >> 8),
                  g_Game.members[0].pos.y.fixed + ((scale * direction.vy) >> 8),
                  g_Game.members[0].pos.z.fixed + (scale * direction.vz));
        Camera_ProjectPoint(&point.vx, (DVECTOR*)&prim->x1);
        setRGB1(prim, (line->end_scale * line->color.r) >> 8, (line->end_scale * line->color.g) >> 8,
                (line->end_scale * line->color.b) >> 8);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_G2));

        i++;
        prev         = direction;
        direction.vx = -prev.vy;
        direction.vy = prev.vx;
    } while (i < 4);
}

/* Shared code, placed here for link order. */
#include "shared/GFX_DrawShadedDisc.inc.c"

/* func_801F8DA8 */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801F8DE4 */
MATCH void Scene_InitWyndiaChapter(void) {
    SCENE_INIT_CHAPTER_FLAGS(g_Scenario3Flags[0]);
}

/* func_801F8E00 */
MATCH void Scene_ModeEnterArea(void) {
    if (g_GameAreaId == AREA_ID_WYNDIA_LOWER && !SYS_TestFlag(g_SceneFlags, 0x15)) {
        g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_UPPER) {
        Area_CellSetCode(0xC, 0x1C, 0);
        Area_CellSetCode(0xC, 0x1E, 0);
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE && !SYS_TestFlag(g_SceneFlags, 3)) {
        ((ScriptVars*)g_ScriptVars)->word = 0;
        g_AreaDrawFlags                   = 0;
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE_BASEMENT && !SYS_TestFlag(g_SceneFlags, 3)) {
        g_ScenarioState.timer             = 60;
        g_AreaCameraAngle.vx              = -0x344;
        ((ScriptVars*)g_ScriptVars)->word = 0;
        g_AreaCameraAngle.vy              = 0;
        g_AreaCameraAngle.vz              = 0x10E;
        Scene_SetupParty(0);
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_WORLD_MAP) {
        if (SYS_TestFlag(g_SceneFlags, 1) && !SYS_TestFlag(g_SceneFlags, 2)) {
            Game_SetScriptActive();
            Scene_RunScenario(0);
            ((ScriptVars*)g_ScriptVars)->word = 0;
            Area_ScrollAdvance(448);
            g_AreaCameraOffsetZ = 0x2BC;
            Area_ScrollStartRoute(1);
        }
        if (SYS_TestFlag(g_SceneFlags, 0x18) && !SYS_TestFlag(g_SceneFlags, 0x19)) {
            Game_SetScriptActive();
            g_AreaCameraAngle.vx = -0x2EC;
            g_AreaCameraAngle.vz = 0x376;
            Area_ScrollStartRoute(2);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
        }
    }
    if (g_GameAreaId == AREA_ID_GENMEL) {
        ((ScriptVars*)g_ScriptVars)->word = 0;
    }
    if (g_GameAreaId == AREA_ID_WYNDIAN_CATACOMBS && g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0xF)) {
        SYS_SetFlag(g_SceneFlags, 0xF);
        ((ScriptVars*)g_ScriptVars)->word = 0;
        Scene_SetupParty(0);
    }
    if (g_GameAreaId == AREA_ID_EYGNOCK_ROAD) {
        if (g_GameCellType == 0) {
            if (!SYS_TestFlag(g_SceneFlags, 0x16)) {
                Scene_SetupParty(3);
                SYS_SetFlag(g_SceneFlags, 0x16);
            } else if (g_GameLastCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x18)) {
                Game_SetScriptActive();
                SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                SND_BGMPlay(20, 0, BGM_CUE_SHAPE_DEFAULT);
                g_GameFlags |= 0x80;
                Scene_SetupParty(5);
                SYS_SetFlag(g_SceneFlags, 0x18);
                g_ScenarioState.step     = 5;
                g_ScenarioState.sub_step = 2;
            }
        }
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 0x17)) {
            Game_ScenarioDispatch(0);
            Scene_SetupParty(4);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
            SYS_SetFlag(g_SceneFlags, 0x17);
        }
    }
    if (g_GameAreaId == AREA_ID_MOUNT_BOUMORE_SECOND && !SYS_TestFlag(g_SceneFlags, 0x1E)) {
        Area_CellSetCode(0x19, 0x77, 0x50);
        Area_CellSetCode(0x19, 0x78, 0x50);
        Area_CellSetCode(0x19, 0x79, 0x50);
    }
    if (g_GameAreaId == AREA_ID_MOUNT_BOUMORE_FIRST && !SYS_TestFlag(g_SceneFlags, 0x1B)) {
        if (g_GameCellType == 2) {
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
        }
        if (g_GameCellType == 3) {
            Game_SetScriptActive();
            ((ScriptVars*)g_ScriptVars)->word = 0;
            g_AreaScrollTargetX               = 0x58000;
            g_AreaScrollTargetY               = 0xB8000;
            Scene_SetupParty(1);
            g_AreaDrawFlags = 0;
            SYS_SetFlag(g_SceneFlags, 0x1B);
            g_ScenarioState.timer    = 30;
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 6;
        }
    }
    g_ScenarioState.mode = 2;
}

/* func_801F92F4 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F9330 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801F9338 */
MATCH void Scene_RunMyrnegAwakening(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(0);
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 1;
            break;

        case 1: {
            u8 slot;

            if (g_ScriptVars[0] == 0x28) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x14;
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                }
                g_ScenarioState.sub_step = 2;
            }
            break;
        }

        case 2: {
            u8 slot;

            if (g_ScriptVars[0] == 0x29) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x14;
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                }
                g_ScenarioState.sub_step = 3;
            }
            break;
        }

        case 3: {
            u8 slot;

            if (g_ScriptVars[0] == 0x2A) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x14;
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                }
                g_ScenarioState.sub_step = 4;
            }
            break;
        }

        case 4:
            if (g_ScriptVars[0] == 0x32) {
                Char_AbilityAdd(ABILITY_ACCESSION, g_CharSlot[0], 0, 0);
                SYS_SetFlag(&g_SaveData.found_genes, 0);
                SYS_SetFlag(g_SceneFlags, 1);
                Game_RequestAreaChange(AREA_ID_WYNDIA_WORLD_MAP, TO_COORD(0x28), TO_COORD(0x35),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                g_GamePrevSelection      = 0x2F;
                g_GameRequestType        = GAME_NONE;
                g_ScenarioState.sub_step = 5;
            }
            break;

        case 5: {
            u8 slot;

            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x31A;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x360;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xF0;
            }
            g_ScenarioState.timer    = 32;
            g_ScenarioState.sub_step = 6;
            break;
        }

        case 6:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer -= 1;
            } else {
                g_ScenarioState.sub_step = 7;
            }
            break;

        case 7:
            if (g_ScriptVars[0] == 2) {
                SYS_SetFlag(g_SceneFlags, 2);
                g_GameFlags |= 0x80;
                Game_RequestAreaChange(AREA_ID_WYNDIA_CASTLE, TO_COORD(0x29), TO_COORD(0x27), FACING_DOWN);
                g_GameRequestType        = GAME_NONE;
                g_GameEntryMode          = UI_MODE_FADE_OUT;
                g_ScenarioState.step     = 3;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* func_801F97F8 */
MATCH void Scene_RunMyrnegEntry(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(1);
            g_ScriptVars[0]          = 0xA;
            g_ScenarioState.sub_step = 1;
            break;

        case 1:
            if (g_ScriptVars[0] == 0x28) {
                g_ScenarioState.step     = 1;
                g_ScenarioState.sub_step = 1;
            }
            break;
    }
}

/* func_801F9880 */
MATCH void Scene_RunCastlePrison(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SCENARIO_MESSAGE_WAIT(MSG_SCENA03_001, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Scene_SetupParty(0);
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 0x22) {
                break;
            }
            g_AreaDrawFlags = 0;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
            g_ScenarioState.timer    = 45;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (!TIMER_EXPIRED(g_ScenarioState.timer)) {
                break;
            }
            g_GameFlags &= ~0x80;
            Game_RequestAreaChange(AREA_ID_WYNDIA_CASTLE_BASEMENT, TO_COORD(35), TO_COORD(45), FACING_DOWN);
            g_GamePrevSelection      = 0x31;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            if (g_ScenarioState.timer == 0) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 5;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 5:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x80;
            }
            g_ScenarioState.sub_step = 50;
            break;
        case 50:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SND_BGMPlay(0x55, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 0x18) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 4);
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScriptVars[0] != 0x25) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 3);
            g_ScriptVars[1] = 0;
            Char_RebuildPartyStats();
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[1] != 0x15) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 5);
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (g_ScriptVars[0] != 0x2B) {
                break;
            }
            g_GameFlags |= 0x80;
            SYS_SetFlag(g_SceneFlags, 6);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 10:
            Game_SetScriptActive();
            Scene_SetupParty(5);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] != 0xF) {
                break;
            }
            Game_BattleStartEncounter(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 0x10);
            Game_BattleStartScripted(BATTLE_ENC_BALIO_SUNDER_RESCUE);
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] < 0x14) {
                break;
            }
            if (g_ScriptVars[0] == 0x14) {
                g_AreaCameraSpeed        = 0x20;
                g_ScenarioState.sub_step = 13;
                g_AreaScrollTargetX      = g_Game.members[1].pos.x.fixed;
                g_AreaScrollTargetY      = g_Game.members[1].pos.y.fixed;
            } else {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 20;
            }
            break;
        case 13:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_ScriptVars[0]          = 0x15;
            g_ScenarioState.sub_step = 14;
            break;
        case 14:
            if (g_ScriptVars[0] != 0x1D) {
                break;
            }
            SND_BGMPause(g_SaveData.snd_bgm_id);
            SND_XAStartStream(3, 1);
            g_ScenarioState.sub_step = 15;
            break;
        case 15:
            if ((u8)SND_XAIsIdle() == 0) {
                break;
            }
            SND_BGMPlay(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 16;
            g_ScriptVars[0]++;
            break;
        case 16:
            if (g_ScriptVars[0] != 0x1F) {
                break;
            }
            g_ScriptVars[0]          = 0x58;
            g_ScenarioState.sub_step = 26;
            break;
        case 20:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaScrollTargetX      = TO_COORD(94);
            g_AreaScrollTargetY      = TO_COORD(8);
            g_AreaCameraSpeed        = 0x20;
            g_ScenarioState.timer    = 120;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA03_050, 22);
            }
            break;
        case 22:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Char_RebuildPartyStats();
            g_ScriptVars[0]          = 0x51;
            g_ScenarioState.sub_step = 23;
            break;
        case 23:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.sub_step = 24;
            break;
        case 24:
            if (g_ScriptVars[0] != 0x55) {
                break;
            }
            SND_BGMPause(g_SaveData.snd_bgm_id);
            SND_XAStartStream(3, 1);
            g_ScenarioState.sub_step = 25;
            break;
        case 25:
            if ((u8)SND_XAIsIdle() == 0) {
                break;
            }
            SND_BGMPlay(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 26;
            g_ScriptVars[0]++;
            break;
        case 26:
            if (g_ScriptVars[0] != 0x58) {
                break;
            }
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            g_GameFlags &= ~0x80;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6CF0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
