/* scena05: scene modes. */
#include "scena05_00.h"
#include "menu/save_data.h"

#include "shared/Actor_SeedPartySlot.inc.c"

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

static void Scene_DrawAuraRing(s32 x, s32 y, s32 z, u16 angle);

/* func_801F743C */
MATCH void Scene_InitAuraRing(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->vel.x       = 0;
    actor->header.mode = actor->header.mode + 1;
}

/* Hint: a3 is lhu of the low half of vx (0x0C), while 0x0C is also read as a word; the same field needs two widths. */
/* func_801F745C */
MATCH void Scene_ExpandAuraRing(void) {
    Actor* work;

    work = SELF(Actor);
    Scene_DrawAuraRing(work->pos.x.fixed, work->pos.y.fixed, work->pos.z.fixed, work->vel.x);
    SELF(Actor)->vel.x += 16;
    if (SELF(Actor)->vel.x > 1280) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F74CC */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801F74EC */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_UpdateActorMode.inc.c"

/* func_801F7530 */
MATCH void Scene_InitRingEmitter(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->vel.x       = 4096;
    actor->header.mode = actor->header.mode + 1;
}

/* func_801F7554 */
MATCH void Scene_StepRingEmitter(void) {
    SpawnedActor* spawned;
    Actor*        actor;
    u8            slot;

    if ((SELF(Actor)->vel.x & 0xF) == 0) {
        slot = Actor_FindFreeSpawned();
        if (slot != GAME_NONE) {
            spawned               = &g_SpawnedActors[slot];
            spawned->header.flags = ACTOR_FLAG_IN_USE;
            spawned->type         = 0x26;
            actor                 = SELF(Actor);
            spawned->pos.x.fixed  = actor->pos.x.fixed;
            spawned->pos.y.fixed  = actor->pos.y.fixed;
            spawned->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, actor->pos.y.fixed));
        }
    }
    actor = SELF(Actor);
    actor->vel.x -= 1;
    if (actor->vel.x == 0) {
        actor->header.mode += 1;
    }
}

/* func_801F7640 */
MATCH void Scene_ClearRingEmitter(void) {
    Actor_Clear();
}

/* scales a unit-circle term to the ring radius */
static inline s32 Scene_RingRadius(s32 unit) {
    return unit * 3;
}

/* draws a ring of 16 shaded quads about (x, y, z), its rim and inner edge set by angle */
/* func_801F7660 */
MATCH static void Scene_DrawAuraRing(s32 x, s32 y, s32 z, u16 angle) {
    u16      radial;
    u16      next_radial;
    u8       segment;
    s32      point[VEC3_AXIS_COUNT];
    MATRIX   matrix;
    s16      step;
    s16      inner_step;
    u32      difference;
    u16      step_limit;
    u16      inner_angle;
    u16      outer_angle;
    u32      step_low;
    u32      inner_color;
    u32      outer_color;
    POLY_G4* prim;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI,
                               GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & 0xFFFF);
    Camera_SetMatrix(&matrix);

    outer_color = 0x80;
    step_limit  = angle;
    step_low    = step_limit & HALF_MASK;
    if (step_low > 0x400) {
        difference  = 0x500 - step_low;
        outer_color = (difference + (difference >> 31)) >> 1;
        step_limit  = 0x400;
    }
    step        = angle - 0x100;
    inner_step  = step;
    inner_color = 0;
    if (step < 0) {
        inner_color = (u32)(-step + ((u32)-step >> 31)) >> 1;
        inner_step  = 0;
    }
    outer_angle = step_limit & HALF_MASK;
    inner_angle = inner_step & HALF_MASK;
    radial      = 0;
    next_radial = 0x100;
    segment     = 0;
    do {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);

        point[0] = x + (FIXED_MUL(rsin(outer_angle), Scene_RingRadius(rcos(radial))) * 16);
        point[1] = y + (FIXED_MUL(rsin(outer_angle), Scene_RingRadius(rsin(radial))) * 16);
        point[2] = z + (rcos(outer_angle) * 0x3000);
        Camera_ProjectPoint(point, (DVECTOR*)&prim->x0);
        setRGB0(prim, outer_color, outer_color, outer_color);

        point[0] = x + (FIXED_MUL(rsin(inner_angle), Scene_RingRadius(rcos(radial))) * 16);
        point[1] = y + (FIXED_MUL(rsin(inner_angle), Scene_RingRadius(rsin(radial))) * 16);
        point[2] = z + (rcos(inner_angle) * 0x3000);
        Camera_ProjectPoint(point, (DVECTOR*)&prim->x1);
        setRGB1(prim, inner_color, inner_color, inner_color);

        point[0] = x + (FIXED_MUL(rsin(outer_angle), Scene_RingRadius(rcos(next_radial))) * 16);
        point[1] = y + (FIXED_MUL(rsin(outer_angle), Scene_RingRadius(rsin(next_radial))) * 16);
        point[2] = z + (rcos(outer_angle) * 0x3000);
        Camera_ProjectPoint(point, (DVECTOR*)&prim->x2);
        setRGB2(prim, outer_color, outer_color, outer_color);

        point[0] = x + (FIXED_MUL(rsin(inner_angle), Scene_RingRadius(rcos(next_radial))) * 16);
        point[1] = y + (FIXED_MUL(rsin(inner_angle), Scene_RingRadius(rsin(next_radial))) * 16);
        radial += 0x100;
        next_radial += 0x100;
        segment++;
        point[2] = z + (rcos(inner_angle) * 0x3000);
        Camera_ProjectPoint(point, (DVECTOR*)&prim->x3);
        setRGB3(prim, inner_color, inner_color, inner_color);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    } while (segment < 16);
}

/* func_801F7A78 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801F7AB4 */
MATCH void Scene_InitContestChapter(void) {
    g_ScenarioMode = 1;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F7AC8 */
MATCH void Scene_ModeEnterArea(void) {
    if (g_GameArea.area_id == AREA_ID_WYNDIA_WORLD_MAP) {
        if (SYS_TestFlag(g_SceneFlags, 0x32)) {
            if (!SYS_TestFlag(g_SceneFlags, 0x3E)) {
                SYS_SetFlag(g_SceneFlags, 0x3E);
                Scene_RequestChapterAdvance();
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_PLANT) {
        if (SYS_TestFlag(g_SceneFlags, 9) && !SYS_TestFlag(g_SceneFlags, 0xA)) {
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 0;
            SCRIPT_VARS_CLEAR_ALL();
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 2:
                    Game_ScenarioDispatch(3);
                    Scene_RunScenario(5);
                    Scene_SetupParty(4);
                    break;
                case 6:
                    Game_ScenarioDispatch(3);
                    Scene_RunScenario(6);
                    Scene_SetupParty(4);
                    break;
                case 1:
                    Scene_SetupParty(4);
                    break;
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_DUMP) {
        if (!SYS_TestFlag(g_SceneFlags, 9)) {
            switch (g_ScriptVars[2]) {
                case 0:
                    break;
                case 1:
                    if (!SYS_TestFlag(g_SceneFlags, 3)) {
                        g_ScriptVars[0] = 0;
                    }
                    break;
                case 2:
                    break;
                case 3:
                    Game_ScenarioDispatch(0);
                    SCRIPT_VARS_CLEAR_ALL();
                    break;
                case 4:
                    g_ScriptVars[0] = 0;
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x26);
                    break;
                case 5:
                    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                    break;
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_MOMO_TOWER_WORLD_MAP) {
        if (!SYS_TestFlag(g_SceneFlags, 0xC)) {
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            SCRIPT_VARS_CLEAR_ALL();
        } else if (!SYS_TestFlag(g_SceneFlags, 0xD)) {
            g_ScenarioState.step     = 9;
            g_ScenarioState.sub_step = 0;
            SCRIPT_VARS_CLEAR_ALL();
        }
    }
    if (g_GameArea.area_id == AREA_ID_CAFE) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 1)) {
                    g_ScenarioState.step     = 1;
                    g_ScenarioState.sub_step = 2;
                }
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_EYGNOCK_ROAD) {
        if (g_ScriptVars[2] == 0) {
            if (!SYS_TestFlag(g_SceneFlags, 0x10)) {
                SND_BGMRequest(1);
                while (!EMI_IsReady()) {
                    SYS_ThreadWait(1);
                }
                SCRIPT_VARS_CLEAR_ALL();
                g_ScenarioState.step     = 9;
                g_ScenarioState.sub_step = 0;
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_CONTEST_OUTER) {
        switch (g_ScriptVars[2]) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 0x18)) {
                    SND_BGMRequest(0x4A);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                    SND_BGMPlay(0x4B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                    g_ScenarioState.step     = 0xA;
                    g_ScenarioState.sub_step = 0;
                    SCRIPT_VARS_CLEAR_ALL();
                    g_SaveData.characters[CHAR_ID_PECO].party_flags &= 0xFE;
                    g_SaveData.characters[CHAR_ID_MOMO].party_flags |= PARTY_FLAG_JOINED;
                }
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x14)) {
                    g_ScenarioState.step     = 0xA;
                    g_ScenarioState.sub_step = 4;
                    SCRIPT_VARS_CLEAR_ALL();
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                }
                break;
            case 2:
                if (!SYS_TestFlag(g_SceneFlags, 0x18)) {
                    SND_BGMRequest(0x4A);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                    SND_BGMPlay(0x4B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                    g_ScenarioState.step     = 0xA;
                    g_ScenarioState.sub_step = 0;
                    SCRIPT_VARS_CLEAR_ALL();
                    Scene_RunScenario(5);
                    Scene_SetupParty(0);
                }
                break;
            case 3:
                if (!SYS_TestFlag(g_SceneFlags, 0x18)) {
                    SND_BGMRequest(0x4A);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                    SND_BGMPlay(0x4B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                    g_ScenarioState.step     = 0xA;
                    g_ScenarioState.sub_step = 0;
                    SCRIPT_VARS_CLEAR_ALL();
                    Scene_RunScenario(6);
                    Scene_SetupParty(0);
                }
                break;
            case 4:
                if (!SYS_TestFlag(g_SceneFlags, 0x14)) {
                    Game_ScenarioDispatch(2);
                    g_ScenarioState.step     = 0xA;
                    g_ScenarioState.sub_step = 4;
                    SCRIPT_VARS_CLEAR_ALL();
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                    Scene_RunScenario(7);
                    g_SaveData.characters[CHAR_ID_MOMO].party_flags &= 0xFE;
                    g_SaveData.characters[CHAR_ID_PECO].party_flags |= PARTY_FLAG_JOINED;
                    Scene_SetupParty(4);
                }
                break;
            case 5:
                Game_ScenarioDispatch(2);
                g_ScenarioState.step     = 0xD;
                g_ScenarioState.sub_step = 6;
                SCRIPT_VARS_CLEAR_ALL();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                Scene_RunScenario(7);
                g_SaveData.characters[CHAR_ID_MOMO].party_flags &= 0xFE;
                g_SaveData.characters[CHAR_ID_PECO].party_flags |= PARTY_FLAG_JOINED;
                Scene_SetupParty(0xF);
                break;
            case 6:
                Game_ScenarioDispatch(3);
                g_ScenarioState.step     = 0xD;
                g_ScenarioState.sub_step = 6;
                SCRIPT_VARS_CLEAR_ALL();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                Scene_RunScenario(5);
                g_SaveData.characters[CHAR_ID_PECO].party_flags &= 0xFE;
                g_SaveData.characters[CHAR_ID_MOMO].party_flags |= PARTY_FLAG_JOINED;
                Scene_SetupParty(0x10);
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_CONTEST_FIRST_FIGHT) {
        u8* script_phase = &g_ScriptVars[2];

        if (*script_phase == 0) {
            if (!SYS_TestFlag(g_SceneFlags, 0x1D)) {
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                *script_phase   = 0;
                g_ScriptVars[3] = 0;
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_CONTEST_GARR_FIGHT) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x2F)) {
                    SND_BGMRequest(0x66);
                    while (!EMI_IsReady()) {
                        SYS_ThreadWait(1);
                    }
                }
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_CONTEST_EMITAI_FIGHT) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 1:
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                *script_phase   = 0;
                g_ScriptVars[3] = 0;
                break;
            case 2:
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                *script_phase   = 0;
                g_ScriptVars[3] = 0;
                Game_BattleStartEncounter(TO_COORD(0xC9), TO_COORD(0xE), 0x15);
                break;
        }
    }
    g_ScenarioState.mode = 2;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F83EC */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F8428 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801F8430 */
MATCH void Scene_RunCafeVisit(void) {
    u8* step;

    step = &g_ScenarioState.sub_step;
    switch (*step) {
        case 0:
            MESSAGE_START_WAIT(MSG_SCENA05_005);
            *step = 1;
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2] = 1;
                *step           = 2;
                SYS_SetFlag(g_SceneFlags, 0);
                Game_RequestAreaChange(AREA_ID_CAFE, 0x1D0000, 0x1E0000, AREA_ENTRY_MAP_LOADING);
            }
            break;
        case 2:
            if (*g_ScriptVars == 0x2D) {
                SYS_SetFlag(g_SceneFlags, 1);
                Game_ClearScriptActive();
                g_ScriptVars[1]      = 0;
                g_ScriptVars[2]      = 0;
                g_ScriptVars[3]      = 0;
                *step                = 0;
                g_ScenarioState.step = 0;
            }
            break;
    }
}

/* func_801F8554 */
MATCH void Scene_ModeIdleSlot2(void) {
}

/* func_801F855C */
MATCH void Scene_ModeIdleSlot3(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C38[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
