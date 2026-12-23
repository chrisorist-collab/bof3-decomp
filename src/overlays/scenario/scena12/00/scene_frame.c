#include "scena12_00.h"
#include "menu/save_data.h"

/* scena12: scene modes. */

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

static void Scene_BoostCounterDraw(void);
static void Scene_DrawBeamLine(s32* pos_a, s32* pos_b, u8 shade);

/* func_801F71B8 */
MATCH void Scene_RunActorStep(void) {
    SYS_DISPATCH_TASK(g_SceneActorStepHandlers, step, g_Self);
}

enum {
    BOOST_RATE_SHIFT  = 15,
    BOOST_FRAME_SHIFT = 8,
    BOOST_FRAME_MASK  = 0x7F00,
    BOOST_FAST_FRAMES = 30,
    BOOST_SLOW_FRAMES = 40,
    BOOST_LIMIT       = 200,
    BOOST_TARGET      = 100,
    BOOST_TOLERANCE   = 2,
};

/* func_801F71FC */
MATCH void Scene_BoostCounterInit(void) {
    Actor* actor;

    g_SceneBoostCounter = (RANDOM_MASK(1)) << BOOST_RATE_SHIFT;
    actor               = SELF(Actor);
    actor->header.step  = actor->header.step + 1;
}

#define SCENA12_STEP_COUNTER()                                                            \
    {                                                                                     \
        s32    bits;                                                                      \
        u16    value;                                                                     \
        u32    high;                                                                      \
        u32    count;                                                                     \
        Actor* actor;                                                                     \
                                                                                          \
        if (*g_ScriptVars == 1) {                                                         \
            Actor_Clear();                                                                \
            return;                                                                       \
        }                                                                                 \
        high = g_SceneBoostCounter >> BOOST_RATE_SHIFT;                                   \
        if ((u32)(g_SceneBoostCounter & BYTE_MASK) >= BOOST_LIMIT) {                      \
            actor = SELF(Actor);                                                          \
            actor->header.step += 1;                                                      \
            return;                                                                       \
        }                                                                                 \
        count = ((u32)(g_SceneBoostCounter & BOOST_FRAME_MASK) >> BOOST_FRAME_SHIFT) + 1; \
        value = g_SceneBoostCounter;                                                      \
        if (((high & BYTE_MASK) == 0 && count >= BOOST_FAST_FRAMES) ||                    \
            ((high & BYTE_MASK) != 0 && count >= BOOST_SLOW_FRAMES)) {                    \
            count = 0;                                                                    \
            value += 1;                                                                   \
            if (SYS_TestFlag(g_SceneFlags, 0x14) != 0) {                                  \
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 10));                                 \
            }                                                                             \
        }                                                                                 \
        bits = high << BOOST_RATE_SHIFT;                                                  \
        bits |= count << BOOST_FRAME_SHIFT;                                               \
        g_SceneBoostCounter = (value & BYTE_MASK) | bits;                                 \
    }

/* func_801F7240 */
MATCH void Scene_StepCounter(void) {
    SCENA12_STEP_COUNTER();
}

/* The statements of Scene_StartScript and Scene_StartBoostScript, byte-identical twins: unless a message is pending, the entry state is 4 or scene flag 0x2E is set, queue script step 5 with g_ScenarioState.step = 0x19, raise the script-active flag and clear the work. */
#define SCENA12_START_SCRIPT()                                                                               \
    if (g_GameRequest != GAME_REQUEST_MESSAGE && g_GameMode != 4 && SYS_TestFlag(g_SceneFlags, 0x2E) == 0) { \
        g_ScenarioState.sub_step = 0x19;                                                                     \
        g_ScenarioState.step     = 5;                                                                        \
        g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;                                                              \
        Actor_Clear();                                                                                       \
    }

/* func_801F7348 */
MATCH void Scene_StartScript(void) {
    SCENA12_START_SCRIPT();
}

/* func_801F73CC */
MATCH void Scene_RunCounterStep(void) {
    SYS_DISPATCH_TASK(g_SceneCounterStepHandlers, step, g_Self);
}

/* func_801F7410 */
MATCH void Scene_StepBoostCounter(void) {
    SCENA12_STEP_COUNTER();
}

/* func_801F7518 */
MATCH void Scene_StartBoostScript(void) {
    SCENA12_START_SCRIPT();
}

/* func_801F759C */
MATCH void Scene_BoostCounterRun(void) {
    Scene_BoostCounterDraw();
    if ((g_GameRequest != GAME_REQUEST_MESSAGE) && (g_GameMode != GAME_MODE_MESSAGE)) {
        Actor_Clear();
    }
}

/* func_801F75EC */
MATCH static void Scene_BoostCounterDraw(void) {
    char*       buffer;
    const char* fmt;
    u8          value;

    buffer = (char*)g_UITextFormatBuffer;
    Menu_DrawHeaderBar(138, 30, 45, 20, 1u);
    value = g_SceneBoostCounter & BYTE_MASK;
    fmt   = g_SceneCounterFormat;
    TEXT_Format(buffer, fmt, value);
    UI_TextDrawASCII(149, 34, UI_TEXT_NORMAL, buffer);
}

/* Shared code, placed here for link order. */
#include "shared/Menu_DrawHeaderBar.inc.c"

/* func_801F7BA8 */
#include "overlays/scenario/shared/Scene_UpdateActorMode.inc.c"

/* func_801F7BEC */
MATCH void Scene_BeamStart(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->screen_x    = 0;
    actor->header.mode = actor->header.mode + 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 21));
}

/* Places the task on an orbit round the focus point by its angle; at frame 330 it plays a sound and moves on. */
/* func_801F7C24 */
MATCH void Scene_BeamUpdate(void) {
    VECTOR from;
    VECTOR to;
    s32    cos;

    setVector(&from, -0x6000, -0x12000, 1 << 24);
    cos                      = rcos(SELF(Actor)->angle.z);
    to.vx                    = (from.vx * cos - from.vy * rsin(SELF(Actor)->angle.z)) >> 12;
    cos                      = rsin(SELF(Actor)->angle.z);
    to.vy                    = (from.vx * cos + from.vy * rcos(SELF(Actor)->angle.z)) >> 12;
    to.vz                    = from.vz;
    SELF(Actor)->pos.x.fixed = g_PartyActors[1].pos.x.fixed + to.vx;
    SELF(Actor)->pos.y.fixed = g_PartyActors[1].pos.y.fixed + to.vy;
    SELF(Actor)->pos.z.fixed = g_PartyActors[1].pos.z.fixed + to.vz;
    SELF(Actor)->vel.x       = g_PartyActors[1].pos.x.fixed + to.vx - ((s16)SELF(Actor)->screen_x << 15);
    SELF(Actor)->vel.y       = g_PartyActors[1].pos.y.fixed + to.vy;
    SELF(Actor)->vel.z       = g_PartyActors[1].pos.z.fixed + to.vz;
    Scene_DrawBeamLine(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x, 0x40);
    SELF(Actor)->screen_x += 1;
    if ((s16)SELF(Actor)->screen_x == 330) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 22));
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F7E14 */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801F7E34 */
MATCH static void Scene_DrawBeamLine(s32* pos_a, s32* pos_b, u8 shade) {
    LINE_F2* prim;
    DVECTOR  xy;
    MATRIX   matrix;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(&matrix);
    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(pos_a, &xy);
    setXY0(prim, (u16)xy.vx, (u16)xy.vy);
    Camera_ProjectPoint(pos_b, &xy);
    prim->x1 = (u16)xy.vx;
    prim->y1 = (u16)xy.vy;
    setRGB0(prim, shade, shade, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801F7F28 */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameHandlers, g_ScenarioMode);
}

/* func_801F7F64 */
MATCH void Scene_ModeStart(void) {
    g_ScenarioMode = 1;
}

/* func_801F7F78 */
MATCH void Scene_ModeEnterArea(void) {
    u8 slot;

    if (g_GameArea.area_id == AREA_ID_LEGENDARY_MARINER_HUT) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 2:
                g_AreaDrawFlags = 0;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_STEEL_BEACH_MAP) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = 0;
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_ALL();
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_PARCH) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_ZIG_BOAT) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                Area_ScrollAdvance(0x498);
                g_AreaCameraRefreshCount = 2;
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                g_GameFlags |= 0x16;
                break;
            case 3:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BOAT_FROM_JUNK_TOWN) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = 0;
                g_GameFlags |= 0x16;
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
        if (SYS_TestFlag(g_SceneFlags, 0x24) && !SYS_TestFlag(g_SceneFlags, 0x26) && g_GameArea.cell_type == 2) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x19;
            g_ScenarioState.step     = 5;
        }
        switch (g_ScriptVars[2]) {
            case 0:
            case 1:
            case 2:
            case 4:
                break;
            case 3:
                g_GameFlags |= 0xE;
                switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                    case 7:
                        break;
                    case 8:
                        Game_ScenarioDispatch(1);
                        Scene_RunScenario(3);
                        break;
                    case 13:
                        Game_ScenarioDispatch(0);
                        Scene_RunScenario(3);
                        break;
                    case 16:
                        Game_ScenarioDispatch(2);
                        Scene_RunScenario(3);
                        break;
                    case 17:
                        Game_ScenarioDispatch(4);
                        Scene_RunScenario(9);
                        break;
                    case 18:
                        break;
                }
                break;
            case 10:
                slot = Actor_FindFreeSpawned();
                if (slot != GAME_NONE) {
                    SpawnedActor* spawned = &g_SpawnedActors[slot];

                    spawned->header.flags = ACTOR_FLAG_IN_USE;
                    spawned->type         = 0x77;
                    spawned->header.mode  = 1;
                }
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP_AMMONITE) {
        if (!SYS_TestFlag(g_SceneFlags, 0x2F) && g_Game.members[0].pos.x.fixed < 0x300000) {
            SYS_SetFlag(g_SceneFlags, 0x2F);
            Game_SetScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 9;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP_EARLY) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 10:
                slot = Actor_FindFreeSpawned();
                if (slot != GAME_NONE) {
                    SpawnedActor* spawned = &g_SpawnedActors[slot];

                    spawned->header.flags = ACTOR_FLAG_IN_USE;
                    spawned->type         = 0x77;
                    spawned->header.mode  = 1;
                }
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP_BOOST_COUNTER) {
        switch (g_ScriptVars[2]) {
            case 0:
            case 3:
                break;
            case 1:
                Game_ScenarioDispatch(3);
                break;
            case 2:
                Area_ScrollAdvance(0x200);
                g_AreaCameraRefreshCount = 2;
                break;
            case 10:
                slot = Actor_FindFreeSpawned();
                if (slot != GAME_NONE) {
                    SpawnedActor* spawned = &g_SpawnedActors[slot];

                    spawned->header.flags = ACTOR_FLAG_IN_USE;
                    spawned->type         = 0x77;
                    spawned->header.mode  = 1;
                }
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x28)) {
                    slot                        = Actor_FindFreeSpawned();
                    g_ScratchPad.cells.bytes[0] = slot;
                    if ((slot & BYTE_MASK) != GAME_NONE) {
                        g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x76;
                    }
                }
                break;
            case 2:
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x79;
                }
                SND_BGMRequest(0x8F);
                while (!EMI_IsReady()) {
                    SYS_ThreadWait(1);
                }
                SND_BGMPlay(0x8F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                break;
            case 3:
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                Area_ScrollAdvance(0x290);
                g_AreaCameraRefreshCount = 2;
                break;
            case 4:
                Area_ScrollAdvance(0x100);
                g_AreaCameraRefreshCount = 2;
                break;
            case 5:
                Game_ScenarioDispatch(2);
                Game_ScenarioDispatch(3);
                Scene_RunScenario(8);
                break;
            case 6:
                g_AreaDrawFlags             = AREA_DRAW_ALL_FLAGS;
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x7B;
                }
                break;
            case 7:
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x7B;
                }
                break;
            case 8:
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x7C;
                }
                break;
            case 9:
                SND_BGMRequest(0x8B);
                while (!EMI_IsReady()) {
                    SYS_ThreadWait(1);
                }
                SND_BGMPlay(0x8B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_WYNDIA_WORLD_MAP || g_GameArea.area_id == AREA_ID_MOMO_TOWER_WORLD_MAP ||
        g_GameArea.area_id == AREA_ID_RHAPALA_WORLD_MAP || g_GameArea.area_id == AREA_ID_YRAAL_WORLD_MAP ||
        g_GameArea.area_id == AREA_ID_DAUNA_WORLD_MAP) {
        SCRIPT_VARS_CLEAR_ALL();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 0;
    }
    g_ScenarioMode = 2;
}

/* func_801F886C */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F88A8 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801F88B0 */
MATCH void Scene_RunShipTalk(void) {
    u8* state;
    u8* script;

    state = &g_ScenarioState.sub_step;
    switch (*state) {
        case 0xA:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0x32;
                *state          = 0xB;
            }
            return;
        case 0xB:
            script = &g_ScriptVars[1];
            if (*script == 0xA) {
                *script = 0;
                Game_ClearScriptActive();
                *state               = 0;
                g_ScenarioState.step = 0;
            }
            return;
    }
}

/* func_801F894C */
MATCH void Scene_RunBeachPrompt(void) {
    switch (g_ScenarioState.sub_step) {
        case 51:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;

        case 50:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA12_006, 51);
            break;

        case 60:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA12_007, 51);
            break;
    }
}

/* func_801F89FC */
MATCH void Scene_ModeIdleSlot3(void) {
}

/* func_801F8A04 */
MATCH void Scene_RunShipBoarding(void) {
    u8   row;
    u16  column;
    u16* line;
    u16  value;
    u32  gray;
    u8*  state;
    u32  alpha;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[0]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD(5), TO_COORD(93), AREA_ENTRY_MAP_LOADING);
            break;
        case 1:
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_GameFlags |= 0x16;
            SYS_SetFlag(g_SceneFlags, 0x16);
            SYS_SetFlag(g_SceneFlags, 0);
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA12_011, 11);
            break;
        case 11:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 20:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0] = 1;
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            g_ScriptVars[2]          = 2;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 22;
            SYS_SetFlag(g_SceneFlags, 0x17);
            Game_RequestAreaChange(AREA_ID_LEGENDARY_MARINER_HUT, TO_COORD(68), TO_COORD_HALF(8),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 22:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SCENARIO_MESSAGE_WAIT(MSG_SCENA12_017, 23);
            break;
        case 23:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            for (row = 0; row < 32; row++) {
                column = 0;
                line   = g_AreaPaletteCopy[0] + row * 256;
                for (; column < 256; column++) {
                    value        = line[column];
                    alpha        = value & 0x8000;
                    gray         = (u32)((value & 0x1F) + ((value >> 5) & 0x1F) + ((value >> 10) & 0x1F)) / 3;
                    line[column] = gray | (alpha | (gray << 10) | (gray << 5));
                }
            }
            g_GfxPalettePending      = 1;
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScriptVars[0]          = 1;
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 24;
            break;
        case 24:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            g_ScriptVars[2]          = 0;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 25;
            SYS_SetFlag(g_SceneFlags, 0x18);
            Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD(30), TO_COORD(93),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            SND_BGMPlay(0x8F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        case 25:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
            g_ScenarioState.sub_step = 26;
            break;
        case 26:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0] = 0;
            g_AreaDrawFlags = 0;
            g_GameFlags ^= 0x16;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA12_017, 27);
            break;
        case 27:
            state = &g_GameRequest;
            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            *state                   = GAME_REQUEST_SHOP;
            g_ScenarioState.sub_step = 28;
            break;
        case 28:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScenarioState.sub_step = 29;
            SYS_SetFlag(g_SceneFlags, 0x19);
            Char_RebuildPartyStats();
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    SYS_SetFlag(g_SceneFlags, 0x1A);
                    break;
                case 8:
                    SYS_SetFlag(g_SceneFlags, 0x1B);
                    break;
                case 9:
                    SYS_SetFlag(g_SceneFlags, 0x1C);
                    break;
                case 10:
                    SYS_SetFlag(g_SceneFlags, 0x1D);
                    break;
                case 13:
                    SYS_SetFlag(g_SceneFlags, 0x1E);
                    break;
                case 14:
                    SYS_SetFlag(g_SceneFlags, 0x1F);
                    break;
                case 15:
                    SYS_SetFlag(g_SceneFlags, 0x20);
                    break;
                case 16:
                    SYS_SetFlag(g_SceneFlags, 0x21);
                    break;
                case 17:
                    SYS_SetFlag(g_SceneFlags, 0x22);
                    break;
                case 18:
                    SYS_SetFlag(g_SceneFlags, 0x23);
                    break;
            }
            Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD(61), TO_COORD_HALF(43),
                                   AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            break;
        case 30:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            if ((s8)D_8014865F != 1) {
                break;
            }
            g_ScenarioState.sub_step = 39;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    SYS_SetFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 8:
                    SYS_SetFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 9:
                    SYS_SetFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 10:
                    SYS_SetFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 13:
                    SYS_SetFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 14:
                    SYS_SetFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 15:
                    SYS_SetFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 16:
                    SYS_SetFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 17:
                    SYS_SetFlag(g_SceneFlags, 0x22);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x23);
                    break;
                case 18:
                    SYS_SetFlag(g_SceneFlags, 0x23);
                    SYS_ClearFlag(g_SceneFlags, 0x1A);
                    SYS_ClearFlag(g_SceneFlags, 0x1B);
                    SYS_ClearFlag(g_SceneFlags, 0x1C);
                    SYS_ClearFlag(g_SceneFlags, 0x1D);
                    SYS_ClearFlag(g_SceneFlags, 0x1E);
                    SYS_ClearFlag(g_SceneFlags, 0x1F);
                    SYS_ClearFlag(g_SceneFlags, 0x20);
                    SYS_ClearFlag(g_SceneFlags, 0x21);
                    SYS_ClearFlag(g_SceneFlags, 0x22);
                    break;
            }
            Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD(61), TO_COORD_HALF(43),
                                   AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            break;
        case 29:
        case 39:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* The step sequence of one scena12 scenario state. */
/* func_801F9680 */
MATCH void Scene_RunBoostGame(void) {
    u8* state;
    u8  slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA12_002, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SCRIPT_VARS_CLEAR_ALL();
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 2:
            state = &g_GameRequest;
            if (*state != GAME_REQUEST_MESSAGE) {
                slot = Actor_FindFreeSpawned();
                if (slot != 0xFF) {
                    SpawnedActor* actor = &g_SpawnedActors[slot];
                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x77;
                    actor->header.mode  = 2;
                }
                UI_MessageStartArea(MSG_SCENA12_013);
                *state = GAME_REQUEST_MESSAGE;
            }
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x14);
            g_ScriptVars[0] = 10;
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 10;
            g_ScriptVars[3] = 0;
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 5:
            g_GameFlags |= 0x20;
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            g_ScenarioState.sub_step = 7;
            g_ScriptVars[2]          = 2;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP_BOOST_COUNTER, TO_COORD(4), TO_COORD(1),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            break;
        case 7:
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] != 10) {
                break;
            }
            g_ScriptVars[0]          = 0;
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 9;
            SYS_SetFlag(g_SceneFlags, 0x24);
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP_BOOST_COUNTER, TO_COORD(12), TO_COORD(89),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            break;
        case 9:
            if (g_ScriptVars[0] != 10) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x25);
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 10;
            g_ScriptVars[3] = 0;
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            slot = Actor_FindFreeSpawned();
            if (slot != 0xFF) {
                SpawnedActor* actor = &g_SpawnedActors[slot];
                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x77;
                actor->header.mode  = 0;
            }
            break;
        case 20:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0] = 1;
            if ((g_SceneBoostCounter & BYTE_MASK) >= BOOST_TARGET - BOOST_TOLERANCE &&
                (g_SceneBoostCounter & BYTE_MASK) <= BOOST_TARGET + BOOST_TOLERANCE) {
                Scene_SetupParty(9);
                SYS_SetFlag(g_SceneFlags, 0x16);
                g_ScenarioState.sub_step = 40;
            } else {
                Scene_SetupParty(6);
                g_ScenarioState.sub_step = 21;
            }
            break;
        case 21:
            if (g_ScriptVars[0] != 0x23) {
                break;
            }
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 1;
            g_ScenarioState.sub_step = 22;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP_BOOST_COUNTER, TO_COORD(12), TO_COORD(89),
                                   AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            break;
        case 22:
            if (g_ScriptVars[0] != 10) {
                break;
            }
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 10;
            g_ScriptVars[3] = 0;
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x29);
            SYS_ClearFlag(g_SceneFlags, 0x14);
            slot = Actor_FindFreeSpawned();
            if (slot != 0xFF) {
                SpawnedActor* actor = &g_SpawnedActors[slot];
                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x77;
                actor->header.mode  = 0;
            }
            break;
        case 25:
            g_ScenarioState.sub_step = 26;
            switch (g_GameArea.area_id) {
                case AREA_ID_BOAT_AFTER_BLACK_SHIP:
                    Scene_SetupParty(4);
                    break;
                case AREA_ID_BLACK_SHIP_EARLY:
                    Scene_SetupParty(2);
                    break;
                case AREA_ID_BLACK_SHIP_BOOST_COUNTER:
                    Scene_SetupParty(8);
                    break;
            }
            break;
        case 26:
            if (g_ScriptVars[0] != 0x28) {
                break;
            }
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 1;
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 22;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP_BOOST_COUNTER, TO_COORD(12), TO_COORD(89),
                                   AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            break;
        case 27:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA12_019, 28);
            break;
        case 28:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 40:
            if (g_ScriptVars[0] != 0x14) {
                break;
            }
            g_ScriptVars[0]          = 0;
            g_ScriptVars[2]          = 3;
            g_ScenarioState.sub_step = 41;
            SYS_SetFlag(g_SceneFlags, 0x26);
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 17:
                    g_ScriptVars[1] = 0;
                    Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD(6), TO_COORD(92),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                    break;
                case 8:
                    g_ScriptVars[1] = 0;
                    Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD(6), TO_COORD(92),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                    break;
                case 13:
                    g_ScriptVars[1] = 1;
                    Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD(6), TO_COORD(92),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                    break;
                case 16:
                    g_ScriptVars[1] = 2;
                    Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD(6), TO_COORD(92),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                    break;
            }
            break;
        case 41:
            if (g_ScriptVars[0] != 10) {
                break;
            }
            g_ScenarioState.sub_step = 42;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[2]          = 0;
            SYS_SetFlag(g_SceneFlags, 0x27);
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 8:
                    Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD_HALF(49), TO_COORD_HALF(38),
                                           AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                    break;
                case 17:
                    Game_RequestAreaChange(AREA_ID_BOAT_AFTER_BLACK_SHIP, TO_COORD_HALF(49), TO_COORD_HALF(38), 0x88);
                    break;
            }
            break;
        case 42:
            g_ScriptVars[1] = 0;
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 43;
            break;
        case 43:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
            g_ScenarioState.sub_step = 44;
            break;
        case 44:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.sub_step = 45;
            g_ScriptVars[0]          = 0;
            g_AreaDrawFlags          = 0;
            g_GameFlags ^= 0xE;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    Game_ScenarioDispatch(1);
                    Game_ScenarioDispatch(0);
                    Scene_RunScenario(6);
                    break;
                case 8:
                    Game_ScenarioDispatch(1);
                    Scene_RunScenario(7);
                    break;
                case 9:
                    Game_ScenarioDispatch(1);
                    Scene_RunScenario(6);
                    break;
                case 10:
                    Game_ScenarioDispatch(1);
                    Game_ScenarioDispatch(4);
                    Scene_RunScenario(6);
                    break;
                case 13:
                    Game_ScenarioDispatch(0);
                    Scene_RunScenario(7);
                    break;
                case 14:
                    Game_ScenarioDispatch(0);
                    Scene_RunScenario(6);
                    break;
                case 15:
                    Game_ScenarioDispatch(0);
                    Game_ScenarioDispatch(4);
                    Scene_RunScenario(6);
                    break;
                case 17:
                    Game_ScenarioDispatch(4);
                    Scene_RunScenario(7);
                    break;
                case 18:
                    Game_ScenarioDispatch(4);
                    Scene_RunScenario(6);
                    break;
            }
            break;
        case 45:
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 6;
            break;
    }
}

/* Word 1 of the overlay's secondary-state handler run: the step sequence of primary state 6. */
/* func_801F9F0C */
MATCH void Scene_RunShipLaunch(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[2]          = 1;
            g_ScriptVars[1]          = 0;
            g_ScenarioState.sub_step = 1;
            g_GameFlags ^= 0x20;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x68000, 0x598000, AREA_ENTRY_MAP_LOADING);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 1:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 2;
            break;
        case 2: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 5) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x28);
            *progress                = 0;
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 3;
            SYS_SetFlag(g_SceneFlags, 0x15);
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, 0x238000, 0x310000, FACING_DOWN_LEFT);
            g_GamePrevSelection = GAME_NONE;
            break;
        }
        case 3:
            g_AreaSceneMode             = 1;
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if ((g_ScratchPad.cells.bytes[0] & BYTE_MASK) == 0xFF) {
                break;
            }
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x370;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 4;
            g_ScenarioState.sub_step                                    = 4;
            g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            break;
        case 4: {
            u8* record_index = &g_ScriptVars[3];
            if (g_SpawnedActors[*record_index].header.flags != 0) {
                break;
            }
            *record_index            = 0;
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 5;
            break;
        }
        case 5: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 5) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 2;
            g_ScriptVars[1]          = 1;
            g_ScenarioState.sub_step = 6;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x68000, 0x598000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            g_GamePrevSelection = 0x8F;
            break;
        }
        case 6: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 0xA) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 3;
            g_ScriptVars[1]          = 2;
            g_ScenarioState.sub_step = 7;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x100000, 0x490000, AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 7:
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 8;
            break;
        case 8: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 2) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 4;
            g_ScriptVars[1]          = 3;
            g_ScenarioState.sub_step = 9;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x3C0000, 0x2F0000, AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 9:
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 0xA;
            break;
        case 10: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 4;
            g_ScriptVars[1]          = 4;
            g_ScenarioState.sub_step = 0xB;
            g_GamePrevSelection      = GAME_NONE;
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x68000, 0x88000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 11: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[1]          = 5;
            g_ScenarioState.sub_step = 0xC;
            g_ScriptVars[2]          = 0;
            g_GamePrevSelection      = GAME_NONE;
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x78000, 0x1F0000, AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 12: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 2) {
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
            *progress                = 0;
            g_ScriptVars[2]          = 4;
            g_ScriptVars[1]          = 6;
            g_ScenarioState.sub_step = 0xD;
            g_GamePrevSelection      = GAME_NONE;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x120000, 0x340000, 0x89);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 13:
            Area_ScrollStartRoute(3);
            g_ScenarioState.sub_step = 0xE;
            break;
        case 14: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 3) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[1]          = 7;
            g_ScenarioState.sub_step = 0xF;
            g_ScriptVars[2]          = 0;
            g_GamePrevSelection      = GAME_NONE;
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x1D8000, 0x98000, 0x8A);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 15: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[1]          = 8;
            g_ScenarioState.sub_step = 0x10;
            g_ScriptVars[2]          = 0;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x40000, 0x3E0000, 0x8B);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 16: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                break;
            }
            *progress                = 0;
            g_ScenarioState.sub_step = 0x11;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[1]          = 0;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0xA0000, 0x5A0000, 0x8C);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 17: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 5;
            g_ScriptVars[1]          = 9;
            g_ScenarioState.sub_step = 0x12;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x120000, 0x400000, 0x8D);
            g_GamePrevSelection = 0x90;
            break;
        }
        case 18: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 3) {
                break;
            }
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if ((g_ScratchPad.cells.bytes[0] & BYTE_MASK) == 0xFF) {
                break;
            }
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x7A;
            *progress                                                 = 4;
            g_ScenarioState.sub_step                                  = 0x13;
            break;
        }
        case 19:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            SND_SeqFadeOut(0, 1, 4, 0x1E);
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 0x14;
            break;
        case 20:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            g_ScriptVars[2]          = 6;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScenarioState.sub_step = 0x16;
            SYS_SetFlag(g_SceneFlags, 0x29);
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x120000, 0x400000, 0x8E);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 22:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 7;
            g_ScriptVars[3] = 0;
            g_GameFlags |= 0x20;
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6F08[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* scena12: scenario triggers. */

/* Word 1 of the overlay's secondary-state handler run: the step sequence of primary state 7. */
/* func_801FA7DC */
MATCH void Scene_RunShipDeck(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x158000, 0xB0000, 0x8F);
            g_GamePrevSelection = GAME_NONE;
            return;
        case 1:
            if (g_ScriptVars[0] != 2) {
                return;
            }
            g_GameFlags |= 0x80;
            SYS_SetFlag(g_SceneFlags, 0x2A);
            g_ScriptVars[2] = 7;
            Game_ClearScriptActive();
            break;
        case 5:
            UI_MessageStartArea(MSG_SCENA12_011);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 6;
            return;
        case 6:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                return;
            }
            Game_ClearScriptActive();
            g_ScriptVars[2] = 7;
            break;
        case 10:
            Game_SetScriptActive();
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            Scene_SetupParty(0x10);
            g_ScenarioState.sub_step = 0xB;
            return;
        case 11: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                return;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 8;
            g_ScenarioState.sub_step = 0xC;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0xA0000, 0x570000, 0x91);
            return;
        }
        case 12: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 4) {
                return;
            }
            *progress                = 5;
            g_ScenarioState.sub_step = 0xD;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
            SND_BGMPlay(0x8F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            return;
        }
        case 13: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 0x14) {
                return;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 0xE;
            SYS_SetFlag(g_SceneFlags, 0x2B);
            g_GamePrevSelection = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x120000, 0x70000, 0x92);
            g_GamePrevSelection = 0x8F;
            return;
        }
        case 14:
            Area_ScrollStartRoute(4);
            g_ScenarioState.sub_step = 0xF;
            return;
        case 15: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                return;
            }
            *progress                = 0;
            g_ScenarioState.sub_step = 0x10;
            g_ScriptVars[2]          = 0;
            g_GamePrevSelection      = GAME_NONE;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0xC0000, 0x590000, 0x93);
            g_GamePrevSelection = 0x8F;
            return;
        }
        case 16:
            if (g_ScriptVars[0] != 5) {
                return;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 0x11;
            return;
        case 17:
            if (WINDOW_EFFECT_BUSY()) {
                return;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x12;
            return;
        case 18:
            UI_MessageStartArea(MSG_SCENA12_023);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x13;
            return;
        case 19: {
            u8* armed = &g_GameRequest;
            if (*armed == 2) {
                return;
            }
            *armed                   = 6;
            g_ScenarioState.sub_step = 0x14;
            return;
        }
        case 20:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                return;
            }
            g_ScenarioState.sub_step = 0x1D;
            g_GameFlags ^= 0x80;
            SND_SeqStop(0, 0);
            SND_SeqStop(0, 1);
            SYS_SetFlag(g_SceneFlags, 0x2C);
            Char_RebuildPartyStats();
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    SYS_SetFlag(g_SceneFlags, 0x32);
                    break;
                case 8:
                    SYS_SetFlag(g_SceneFlags, 0x33);
                    break;
                case 9:
                    SYS_SetFlag(g_SceneFlags, 0x34);
                    break;
                case 10:
                    SYS_SetFlag(g_SceneFlags, 0x35);
                    break;
                case 13:
                    SYS_SetFlag(g_SceneFlags, 0x36);
                    break;
                case 14:
                    SYS_SetFlag(g_SceneFlags, 0x37);
                    break;
                case 15:
                    SYS_SetFlag(g_SceneFlags, 0x38);
                    break;
                case 16:
                    SYS_SetFlag(g_SceneFlags, 0x39);
                    break;
                case 17:
                    SYS_SetFlag(g_SceneFlags, 0x3A);
                    break;
                case 18:
                    SYS_SetFlag(g_SceneFlags, 0x3B);
                    break;
            }
            g_ScriptVars[2] = 9;
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0x370000, 0x3F8000, 0x94);
            g_GamePrevSelection = 0x8B;
            return;
        case 29:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x1E;
            return;
        case 30: {
            u8* progress = &g_ScriptVars[0];
            if (*progress != 1) {
                return;
            }
            Area_CellSetCode(0x38, 0x47, 0xC0);
            Area_CellSetCode(0x38, 0x48, 0xC0);
            Area_CellSetCode(0x39, 0x47, 0xA1);
            Area_CellSetCode(0x39, 0x48, 0xA1);
            Area_CellSetCode(0x37, 0x3F, 0xC0);
            Area_CellSetCode(0x37, 0x40, 0xC0);
            Area_CellSetCode(0x1F, 0x15, 0xA1);
            Area_CellSetCode(0x1F, 0x16, 0xA1);
            Area_CellSetCode(0x1C, 3, 0xC0);
            Area_CellSetCode(0x1D, 3, 0xC0);
            g_GameFlags ^= 0x28;
            Game_ClearScriptActive();
            *progress       = 0;
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            break;
        }
        default:
            return;
    }
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 0;
}

/* Scene 12 area entry: picks the join message by cell and character, and sets the party flag. */
/* func_801FAE04 */
MATCH void Scene_RunShipCabins(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            switch (g_GameArea.cell_type) {
                case 2:
                    switch (g_Game.members[0].chr.character_id) {
                        case CHAR_ID_GARR:
                        case CHAR_ID_REI:
                        case CHAR_ID_PECO:
                        case CHAR_ID_RYU_ADULT:
                            UI_MessageStartArea(0x19);
                            g_GameRequest            = GAME_REQUEST_MESSAGE;
                            g_ScenarioState.sub_step = 1;
                            break;
                        case CHAR_ID_TEEPO:
                            break;
                        case CHAR_ID_MOMO:
                        case CHAR_ID_NINA_ADULT:
                            UI_MessageStartArea(0x1A);
                            g_GameRequest            = GAME_REQUEST_MESSAGE;
                            g_ScenarioState.sub_step = 0xA;
                            break;
                    }
                    break;
                case 3:
                    switch (g_Game.members[0].chr.character_id) {
                        case CHAR_ID_GARR:
                        case CHAR_ID_REI:
                        case CHAR_ID_PECO:
                        case CHAR_ID_RYU_ADULT:
                            UI_MessageStartArea(0x18);
                            g_GameRequest            = GAME_REQUEST_MESSAGE;
                            g_ScenarioState.sub_step = 0xA;
                            break;
                        case CHAR_ID_TEEPO:
                            break;
                        case CHAR_ID_MOMO:
                        case CHAR_ID_NINA_ADULT:
                            UI_MessageStartArea(0x19);
                            g_GameRequest            = GAME_REQUEST_MESSAGE;
                            g_ScenarioState.sub_step = 1;
                            break;
                    }
                    break;
            }
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScriptVars[0] == 0xA) {
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 2;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                Char_RebuildPartyStats();
                SND_SeqFadeOut(0, 1, 4, 0x1E);
                break;
            }
            if (g_ScriptVars[0] != 5) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 2:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                if (SND_XAIsIdle() & BYTE_MASK) {
                    g_ScenarioState.sub_step = 4;
                }
            }
            break;
        case 4:
            UI_ModeSet(UI_MODE_LONG_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SND_BGMPlay(0x8B, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 20:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_AreaDrawFlags = 0;
            if ((s8)D_8014865F != 1) {
                break;
            }
            g_ScenarioState.sub_step = 0x15;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 7:
                    SYS_SetFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 8:
                    SYS_SetFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 9:
                    SYS_SetFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 10:
                    SYS_SetFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 11:
                case 12:
                    break;
                case 13:
                    SYS_SetFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 14:
                    SYS_SetFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 15:
                    SYS_SetFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 16:
                    SYS_SetFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 17:
                    SYS_SetFlag(g_SceneFlags, 0x3A);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3B);
                    break;
                case 18:
                    SYS_SetFlag(g_SceneFlags, 0x3B);
                    SYS_ClearFlag(g_SceneFlags, 0x32);
                    SYS_ClearFlag(g_SceneFlags, 0x33);
                    SYS_ClearFlag(g_SceneFlags, 0x34);
                    SYS_ClearFlag(g_SceneFlags, 0x35);
                    SYS_ClearFlag(g_SceneFlags, 0x36);
                    SYS_ClearFlag(g_SceneFlags, 0x37);
                    SYS_ClearFlag(g_SceneFlags, 0x38);
                    SYS_ClearFlag(g_SceneFlags, 0x39);
                    SYS_ClearFlag(g_SceneFlags, 0x3A);
                    break;
            }
            Game_RequestAreaChange(AREA_ID_BLACK_SHIP, 0xC8000, 0xA8000, 0x95);
            break;
        case 21:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 30: {
            u8* state = &g_GameRequest;

            if (*state != 0) {
                break;
            }
            g_ScriptVars[0] = 1;
            UI_MessageStartArea(0x20);
            *state                   = 2;
            g_ScenarioState.sub_step = 0x1F;
            break;
        }
        case 31:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScriptVars[0]          = 2;
            g_ScenarioState.sub_step = 0x20;
            break;
        case 32: {
            u8* vars = g_ScriptVars;

            if (vars[0] != 3) {
                break;
            }
            Game_ClearScriptActive();
            vars[0]                  = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        }
    }
}

/* The party's walk to the Wyndia balcony, the bridge scene and the world-map return. */
/* func_801FB864 */
MATCH void Scene_RunAmmonite(void) {
    u8 slot;
    u8 i;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_Game.members[2].u.field.mode.unsigned_value != 3) {
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                SYS_SetFlag(g_SceneFlags, 0x30);
                Game_ClearScriptActive();
                g_ScriptVars[0] = 0;
                goto step_zero;
            }
            break;
        case 2:
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            goto reset_state;
        case 10:
            SND_SeqStop(0, 0);
            SND_BGMPlay(0xA4, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Scene_SetupParty(1);
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] == 2) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x32E;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x8A;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x28;
                    g_ScenarioState.sub_step                                    = 0xC;
                }
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 6) {
                Scene_SetupParty(2);
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x28;
                    g_ScenarioState.sub_step                                    = 0xD;
                    g_ScriptVar3                                                = g_ScratchPad.cells.bytes[0];
                }
            }
            break;
        case 13:
            if (g_SpawnedActors[g_ScriptVar3].header.flags == 0 && g_AreaCameraMoving == 0) {
                g_ScriptVars[0]          = 7;
                g_ScenarioState.sub_step = 0xE;
            }
            break;
        case 14:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_GARR) {
                    UI_MessageStartArea(5);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_NINA_ADULT) {
                    UI_MessageStartArea(4);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_MOMO) {
                    UI_MessageStartArea(3);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_REI) {
                    UI_MessageStartArea(2);
                }
            }
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVars[0]          = 0xA;
                g_ScenarioState.sub_step = 0x10;
            }
            break;
        case 16:
            g_ScenarioState.sub_step = 0x11;
            g_GameFlags |= 8;
            break;
        case 17:
            if (g_ScriptVars[0] == 0xE && g_AreaCameraMoving == 0) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x82;
                }
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x83;
                }
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x84;
                }
                g_ScenarioState.sub_step = 0x12;
            }
            break;
        case 18:
            if (g_ScriptVar1 != 0xFF) {
                if (g_PadStates[0].held == (PADLup | PADLright) || g_PadStates[0].held == (PADLright | PADLdown) ||
                    g_PadStates[0].held == PADLright) {
                    if (g_AreaCameraMoving == 0) {
                        Scene_SetupParty(7);
                        Area_ScrollStartRoute(3);
                        g_ScenarioState.sub_step = 0x12;
                    }
                } else if (g_ScriptVar2 != 0x80) {
                    g_ScriptVar2             = 0;
                    g_ScenarioState.sub_step = 0x12;
                } else {
                    g_ScenarioState.sub_step = 0x13;
                }
            }
            break;
        case 20:
            if (g_AreaCameraMoving == 0) {
                Scene_SetupParty(4);
                Area_ScrollStartRoute(4);
                g_ScenarioState.sub_step = 0x15;
            }
            break;
        case 21:
            if (g_ScriptVars[0] == 0x18) {
                g_ScenarioState.sub_step = 0x16;
                SYS_SetFlag(g_SceneFlags, 2);
                Game_BattleStartEncounter(0x348000, 0x258000, 0x26);
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 0x19) {
                g_ScenarioState.sub_step = 0x17;
                Game_BattleStartScripted(BATTLE_ENC_AMMONITE);
            }
            break;
        case 30:
            if (g_AreaCameraMoving == 0) {
                Scene_SetupParty(3);
                g_ScenarioState.sub_step = 0x1F;
            }
            break;
        case 31:
            if (g_ScriptVars[0] == 1) {
                Game_BattleStartEncounter(g_Game.members[2].pos.x.fixed + 0x30000, 0x258000, 0x26);
                Game_BattleStartScripted(BATTLE_ENC_AMMONITE);
                g_ScenarioState.sub_step = 0x20;
            }
            break;
        case 32:
            if (g_ScriptVars[0] == 5) {
                SYS_SetFlag(g_SceneFlags, 0x2D);
                g_GameFlags ^= 8;
                Game_ClearScriptActive();
            } else {
                break;
            }
        reset_state:
            g_ScriptVar1 = 0;
            g_ScriptVar2 = 0;
            g_ScriptVar3 = 0;
        step_zero:
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 33:
            g_ScriptVars[0] = 0;
            Area_ScrollStartRoute(2);
            SYS_SetFlag(g_SceneFlags, 0x2D);
            g_ScenarioState.sub_step = 0x22;
            break;
        case 34:
            if (g_ScriptVars[0] == 1) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x35A;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                    g_ScenarioState.sub_step                                    = 0x2B;
                }
            }
            break;
        case 43:
            if (g_ScriptVars[0] == 2) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x2C;
            }
            break;
        case 44:
            if (g_ScriptVars[0] == 3) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x2B0;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                    g_ScenarioState.sub_step                                    = 0x2D;
                }
            }
            break;
        case 45:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x2E;
            }
            break;
        case 46:
            UI_MessageStartArea(0xB);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x2F;
            break;
        case 47:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVar2             = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
                SYS_SetFlag(g_SceneFlags, 0x3F);
                Scene_RequestChapterAdvance();
                Game_RequestAreaChange(AREA_ID_KOMBINAT_ARRIVAL, 0x500000, 0x1E0000, FACING_DOWN_RIGHT);
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FC5B4 */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801FC5BC */
MATCH void Scene_ActorIdleSlot1(void) {
}

/* func_801FC5C4 */
MATCH void Scene_ActorIdleSlot2(void) {
}

/* func_801FC5CC */
MATCH void Scene_ActorIdleSlot3(void) {
}

/* func_801FC5D4 */
MATCH void Scene_ActorIdleSlot4(void) {
}

/* func_801FC5DC */
MATCH void Scene_ActorIdleSlot5(void) {
}

/* func_801FC5E4 */
MATCH void Scene_BeginShipEvent(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 1;
}

/* func_801FC630 */
MATCH void Scene_ActorIdleSlot7(void) {
}

/* func_801FC638 */
MATCH void Scene_ActorIdleSlot8(void) {
}

/* func_801FC640 */
MATCH void Scene_BeginShipBoarding(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x14;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 4;
}

/* func_801FC690 */
MATCH void Scene_CheckBoostCount(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x14;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 5;
}

/* func_801FC6E0 */
MATCH void Scene_ShowBoostCounter(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 2;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 5;
}

/* func_801FC738 */
MATCH void Scene_BeginCabinRest(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 8;
}

/* func_801FC784 */
MATCH void Scene_BeginCabinTalk(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x1e;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 8;
}

/* func_801FC7D4 */
MATCH void Scene_BeginShipTalk(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0xA;
    g_ScenarioState.step     = 1;
}

/* func_801FC80C */
MATCH s8 Scene_Scenario12TestArriveTrigger(s32 y, s32 unused) {
    if ((g_GameArea.area_id == AREA_ID_STEEL_BEACH_MAP) && (SYS_TestFlag(g_SceneFlags, 0) != 0)) {
        if (y <= TO_COORD(22)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x3C;
            g_ScenarioState.step     = 2;
            return 1;
        }
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}

/* Starts the scene script for the trigger cell at (x, y) in the current area; returns 1 when one starts. */
/* func_801FC890 */
MATCH s8 Scene_Scenario12TestStepTrigger(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP_AMMONITE) {
        if (!SYS_TestFlag(g_SceneFlags, 1)) {
            if ((u32)(x - TO_COORD_HALF(31)) <= TO_COORD(1) && (u32)(y - TO_COORD_HALF(36)) <= TO_COORD_HALF(2)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0xA;
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.step     = 9;
                Area_CellSetCode(0x2D, 0x29, 0x70);
                Area_CellSetCode(0x2D, 0x2A, 0x70);
                Area_CellSetCode(0x2E, 0x29, 0x70);
                Area_CellSetCode(0x2E, 0x2A, 0x70);
                SYS_SetFlag(g_SceneFlags, 1);
                return 1;
            }
        } else if (g_Game.members[0].pos.z.fixed <= TO_COORD(0x200) && (u32)(x - TO_COORD(46)) <= TO_COORD_HALF(1) &&
                   (u32)(y - TO_COORD(41)) <= TO_COORD(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x21;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.step     = 9;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BOAT_AFTER_BLACK_SHIP) {
        if (!SYS_TestFlag(g_SceneFlags, 0x19) && (u32)(x - TO_COORD(51)) <= TO_COORD_HALF(1) &&
            (u32)(y - TO_COORD(41)) <= COORD_HALF) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0xA;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 4;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP_BOOST_COUNTER && SYS_TestFlag(g_SceneFlags, 0x25) &&
        !SYS_TestFlag(g_SceneFlags, 0x26) && x > TO_COORD(27) && (u32)(FIX_INT(y) - 7) < 5) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 5;
        g_ScenarioState.sub_step = 0x1B;
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_BLACK_SHIP && !SYS_TestFlag(g_SceneFlags, 0x2B)) {
        if ((u32)(x - TO_COORD(28)) <= TO_COORD_HALF(1) && (u32)(y - TO_COORD_HALF(3)) <= TO_COORD(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 7;
            return 1;
        }
        if ((u32)(x - TO_COORD(57)) <= TO_COORD_HALF(1) && (u32)(y - TO_COORD(71)) <= TO_COORD_HALF(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 7;
            return 1;
        }
        if ((u32)(x - TO_COORD_HALF(54)) <= COORD_HALF && (u32)(y - TO_COORD(63)) <= COORD_HALF) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0xA;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 7;
            return 1;
        }
    }
    return 0;
}

/* func_801FCC54 */
MATCH s8 Scene_Scenario12TestCellTrigger(s32 x, s32 y) {
    SCENE_PROBE_POSITION(g_SceneTriggerCells, 4, g_SceneTriggerHandlers);
}

/* func_801FCCBC */
MATCH s32 Scene_CheckBoostConsole(void) {
    Game_SetScriptActive();
    g_ScriptVars[0] = 0;
    g_ScriptVars[1] = 0;
    g_ScriptVars[2] = 0;
    g_ScriptVars[3] = 0;
    if (g_Game.members[0].chr.character_id != CHAR_ID_MOMO) {
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 5;
        return 1;
    }
    g_ScenarioState.sub_step = 5;
    g_ScenarioState.step     = 5;
    return 1;
}

/* func_801FCD38 */
MATCH static s32 Scene_PlayBuzzSE(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
    return -1;
}

/* func_801FCD58 */
MATCH s32 Scene_ToggleShipSwitch(void) {
    if (SYS_TestFlag(g_SceneFlags, 42) == 0) {
        Game_SetScriptActive();
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 7;
        Area_CellSetPalette(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        return 1;
    }
    return -1;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinAdultNinaMomo.inc.c"

#include "overlays/scenario/shared/Scene_JoinAdultNina.inc.c"

#include "overlays/scenario/shared/Scene_JoinMomo.inc.c"

/* func_801FCEB4 */
MATCH void Scene_JoinAdultNinaMomoSlot3(void) {
    SCENE_JOIN_ADULT_NINA_AND_MOMO();
}

/* func_801FCF00 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinMomoWithGarr.inc.c"

/* func_801FCF44 */
MATCH void Scene_JoinMomoSlot5(void) {
    SCENE_JOIN_MOMO();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinMomoPeco.inc.c"

#include "overlays/scenario/shared/Scene_JoinReiGarr.inc.c"

/* func_801FD064 */
MATCH void Party_JoinGarrMomo(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_MOMO, CHAR_ID_GARR, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_GARR);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
}

#include "overlays/scenario/shared/Scene_RemoveRei.inc.c"

#include "overlays/scenario/shared/Scene_RemoveGarr.inc.c"

#include "overlays/scenario/shared/Scene_RemovePeco.inc.c"

#include "overlays/scenario/shared/Scene_RemoveMomo.inc.c"

#include "overlays/scenario/shared/Scene_RemoveAdultNina.inc.c"
