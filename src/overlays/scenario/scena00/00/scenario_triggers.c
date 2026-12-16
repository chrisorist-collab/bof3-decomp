/* scena00: scenario triggers. */
#include "scena00_00.h"

static void Scene_RockTrainCage(void);
static void Scene_ClearParty(void);
static void Scene_ActorIdleSlot0(void);

/* Advances the scena00 transition sequence, handling input, camera state and audio cues. */
/* func_801FB924 */
MATCH void Scene_RunCageEscape(void) {
    u16* counter;
    /* FAKE: keep the g_Game.members[0].unk_24 address for its masked load/store. */
    u8*  flags;
    /* FAKE: hold the party y base before the focus y store. */
    u32* base;

    if ((g_FrameCount & 0x1F) == 0) {
        g_ScriptVars[3] = RANDOM_MASK(0x7);
    }

    if (g_ScriptVars[2] < 0x14 && g_AreaCameraY == 0x5000) {
        g_AreaCameraY = 0x3000;
        g_AreaTileOriginY += 0x20;
        g_AreaScrollTargetCoordY.fixed += TO_COORD(32);
        base = &g_PartyPos.y.fixed;
        g_AreaFocus.y.fixed += TO_COORD(32);
        /* FAKE: barrier keeps the D_80147B28 load after the focus y store. */
        FAKE_BARRIER();
        g_PartyActor1Y += TO_COORD(32);
        base[0] += TO_COORD(32);
        Area_CellRefreshGrid();
    }

    switch (g_ScenarioState.sub_step) {
        case 0:
            counter = &g_ScenarioState.timer;
            if (TIMER_EXPIRED(*counter)) {
                g_ScriptVars[2] = 0x10;
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                *counter                 = 60;
                g_ScenarioState.sub_step = 3;
            }
            break;

        case 1:
        case 2:
            break;

        case 3: {
            u16* counter;

            counter = &g_ScenarioState.timer;
            if (*counter != 0) {
                (*counter)--;
            } else {
                g_ScriptVars[2]          = 0x11;
                g_ScenarioState.sub_step = 4;
                *counter                 = 900;
            }
            break;
        }

        case 4: {
            u16 buttons;

            counter = &g_ScenarioState.timer;
            buttons = g_PadStates[0].pressed;
            (*counter)--;
            if ((buttons & INPUT_DIRECTIONAL) != 0 || *counter == 0) {
                g_ScriptVars[1]      = 0;
                g_ScriptVarsReq.byte = 0;
                g_ScriptVars[2]      = 0x12;
                Scene_RockTrainCage();
                *counter                 = 900;
                g_ScenarioState.sub_step = 5;
            }
            break;
        }

        case 5: {
            u32  index;
            /* FAKE: keep the countdown address live only across its decrement/store. */
            u16* timer;

            if (g_PartyActors[2].angle.x != 0 || g_PartyActors[2].angle.y != 0) {
                g_PartyActors[2].angle.x = 0;
                g_PartyActors[2].angle.y = 0;
            }
            counter = &g_PadStates[0].pressed;
            if ((*counter & INPUT_DIRECTIONAL) != 0) {
                g_ScriptVarsReq.byte = 0;
                g_ScriptVars[1]++;
                Scene_RockTrainCage();
                index = *counter >> 12;
                if (g_SceneCagePadPairs[index].active != 0) {
                    SELF_SET((u8*)g_Actors);
                    g_Actors[0].direction = g_SceneCagePadPairs[index].direction;
                    Script_Request(g_Actors[0].direction);
                }
            } else {
                g_ScriptVarsReq.byte++;
                if (g_ScriptVarsReq.byte >= 21) {
                    g_ScriptVars[1]      = 0;
                    g_ScriptVarsReq.byte = 0;
                }
            }
            if (g_ScriptVars[1] >= 31) {
                g_ScriptVars[2]          = 0x13;
                g_ScenarioState.sub_step = 6;
                g_ScenarioState.timer    = 0;
            }
            timer = &g_ScenarioState.timer;
            if (TIMER_EXPIRED(*timer)) {
                g_ScriptVars[2]          = 0x13;
                g_ScenarioState.sub_step = 6;
            }
            break;
        }

        case 6: {
            s16* camera;
            /* FAKE: keep magnitude for the index and signed step. */
            s16  magnitude;
            s32* counter;

            g_ScratchPad.area_load_record = (s16*)(((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->route_points + 0x12);
            g_ScratchPad.area_load_record[0]             = RANDOM_MASK(0x7) - 3;
            g_ScratchPad.area_load_record[magnitude = 1] = RANDOM_MASK(0x7) - 3;
            camera                                       = g_ScratchPad.area_load_record;
            magnitude                                    = 0x40;
            counter                                      = &g_PartyActors[2].angle.x;
            counter[0]                                   = (camera[0] >= 0) ? 0x40 : -magnitude;
            counter[1]                                   = (camera[1] >= 0) ? 0x40 : -magnitude;
            if ((g_FrameCount & 0x3) == 0) {
                SELF_SET((u8*)g_Actors);
                g_Actors[0].direction = (g_Actors[0].direction + 1) & 0x3;
                Script_Request(g_Actors[0].direction);
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            if (g_ScriptVars[2] == 0x15) {
                counter[0]               = 0;
                counter[1]               = 0;
                g_ScenarioState.sub_step = 7;
            }
            break;
        }

        case 7:
            if (g_ScriptVars[2] == 0x17) {
                g_ScenarioState.sub_step = 8;
            }
            break;

        case 8:
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 9;
            break;

        case 9:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                flags           = &g_Game.members[0].active_flags;
                g_Game.flags &= ~(GAME_FLAG_SCROLL_LOCK | GAME_FLAG_MENU_LOCK);
                *flags &= 0xDF;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BEFORE_NUE, TO_COORD(87), TO_COORD(4), FACING_LEFT);
                Scene_RequestChapterAdvance();
            }
            break;
    }
}

/* Current selection id. */

/* Scratchpad camera pointer cell, re-read on every use. */

/* func_801FBE88 */
MATCH static void Scene_RockTrainCage(void) {
    u16* pad;

    pad                              = &g_PadStates[0].pressed;
    g_ScratchPad.area_load_record    = (s16*)(((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->route_points + 0x12);
    g_ScratchPad.area_load_record[0] = 0;
    if ((*pad & PADLright) != 0u) {
        g_ScratchPad.area_load_record[0] += 2;
        g_PartyActors[2].angle.x += 0x40;
    }
    if ((*pad & PADLleft) != 0u) {
        g_ScratchPad.area_load_record[0] -= 2;
        g_PartyActors[2].angle.x -= 0x40;
    }
    g_ScratchPad.area_load_record[1] = 0;
    if ((*pad & PADLdown) != 0u) {
        g_ScratchPad.area_load_record[1] += 2;
        g_PartyActors[2].angle.y += 0x40;
    }
    if ((*pad & PADLup) != 0u) {
        g_ScratchPad.area_load_record[1] -= 2;
        g_PartyActors[2].angle.y -= 0x40;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
}

/* func_801FC01C */
MATCH static void Scene_SeedShatterSamples(void) {
    SceneSample* rec;
    u8*          base;
    s8           i;
    s32          shift;
    s32          lifetime;
    s32          slot;

    base = g_PartyActors[2].script;
    i    = 0;
    if (*g_PartyActors[2].range_54.table > 0) {
        do {
            shift                                            = 0xB - RANDOM_MASK(3);
            slot                                             = i * sizeof(SceneEffectSlot);
            rec                                              = (SceneSample*)(i * sizeof(SceneSample) + (sptr)base);
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 0)  = rec->sample[0] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 0)  = rec->weight[0] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 1)  = rec->sample[1] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 1)  = rec->weight[1] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 2)  = rec->sample[2] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 2)  = rec->weight[2] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 3)  = rec->sample[3] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 3)  = rec->weight[0] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 4)  = rec->sample[4] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 4)  = rec->weight[1] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 5)  = rec->sample[5] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 5)  = rec->weight[2] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 6)  = rec->sample[6] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 6)  = rec->weight[0] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 7)  = rec->sample[7] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 7)  = rec->weight[1] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 8)  = rec->sample[8] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 8)  = rec->weight[2] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 9)  = rec->sample[9] << 16;
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 9)  = rec->weight[0] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 10) = TO_COORD(rec->sample[10]);
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 10) = rec->weight[1] << shift;
            SCENE_EFFECT_CELL(g_SceneEffect.accum, slot, 11) = TO_COORD(rec->sample[11]);
            SCENE_EFFECT_CELL(g_SceneEffect.delta, slot, 11) = rec->weight[2] << shift;

            lifetime                                              = RANDOM_MASK(7) + 1;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 0)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 1)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 2)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 3)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 4)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 5)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 6)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 7)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 8)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 9)  = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 10) = lifetime;
            SCENE_EFFECT_CELL(g_SceneEffect.life_delta, slot, 11) = lifetime;
            i++;
        } while (i < *g_PartyActors[2].range_54.table);
    }
}

typedef struct SceneLife {
    u8  pad_00[SCENE_SAMPLE_PAD_00_BYTES];
    u16 lifetime[SCENE_EFFECT_CELL_COUNT];
    s16 weight[SCENE_SAMPLE_WEIGHT_COUNT];
    u8  pad_20[SCENE_SAMPLE_PAD_20_BYTES];
} SceneLife;

/* func_801FC3A0 */
MATCH static void Scene_StepShatterSamples(void) {
    SceneSample* rec;
    SceneLife*   dest;
    u8*          src_base;
    u8*          dest_base;
    s8           i;

    src_base  = g_PartyActors[2].script;
    dest_base = g_PartyActors[0].script;
    i         = 0;
    if ((*g_PartyActors[2].range_54.table) > 0) {
        do {
            rec  = (SceneSample*)(i * sizeof(SceneSample) + ((sptr)src_base));
            dest = (SceneLife*)(i * sizeof(SceneLife) + ((sptr)dest_base));

            g_SceneEffect.accum[i].cell[0] += g_SceneEffect.delta[i].cell[0];
            rec->sample[0] = FIX_INT(g_SceneEffect.accum[i].cell[0]);
            g_SceneEffect.accum[i].cell[1] += g_SceneEffect.delta[i].cell[1];
            rec->sample[1] = FIX_INT(g_SceneEffect.accum[i].cell[1]);
            g_SceneEffect.accum[i].cell[2] += g_SceneEffect.delta[i].cell[2];
            rec->sample[2] = FIX_INT(g_SceneEffect.accum[i].cell[2]);
            g_SceneEffect.accum[i].cell[3] += g_SceneEffect.delta[i].cell[3];
            rec->sample[3] = FIX_INT(g_SceneEffect.accum[i].cell[3]);
            g_SceneEffect.accum[i].cell[4] += g_SceneEffect.delta[i].cell[4];
            rec->sample[4] = FIX_INT(g_SceneEffect.accum[i].cell[4]);
            g_SceneEffect.accum[i].cell[5] += g_SceneEffect.delta[i].cell[5];
            rec->sample[5] = FIX_INT(g_SceneEffect.accum[i].cell[5]);
            g_SceneEffect.accum[i].cell[6] += g_SceneEffect.delta[i].cell[6];
            rec->sample[6] = FIX_INT(g_SceneEffect.accum[i].cell[6]);
            g_SceneEffect.accum[i].cell[7] += g_SceneEffect.delta[i].cell[7];
            rec->sample[7] = FIX_INT(g_SceneEffect.accum[i].cell[7]);
            g_SceneEffect.accum[i].cell[8] += g_SceneEffect.delta[i].cell[8];
            rec->sample[8] = FIX_INT(g_SceneEffect.accum[i].cell[8]);
            g_SceneEffect.accum[i].cell[9] += g_SceneEffect.delta[i].cell[9];
            rec->sample[9] = FIX_INT(g_SceneEffect.accum[i].cell[9]);
            g_SceneEffect.accum[i].cell[10] += g_SceneEffect.delta[i].cell[10];
            rec->sample[10] = FIX_INT(g_SceneEffect.accum[i].cell[10]);
            g_SceneEffect.accum[i].cell[11] += g_SceneEffect.delta[i].cell[11];
            rec->sample[11] = FIX_INT(g_SceneEffect.accum[i].cell[11]);

            dest->lifetime[0] -= g_SceneEffect.life_delta[i].cell[0];
            dest->lifetime[1] -= g_SceneEffect.life_delta[i].cell[1];
            dest->lifetime[2] -= g_SceneEffect.life_delta[i].cell[2];
            dest->lifetime[3] -= g_SceneEffect.life_delta[i].cell[3];
            dest->lifetime[4] -= g_SceneEffect.life_delta[i].cell[4];
            dest->lifetime[5] -= g_SceneEffect.life_delta[i].cell[5];
            dest->lifetime[6] -= g_SceneEffect.life_delta[i].cell[6];
            dest->lifetime[7] -= g_SceneEffect.life_delta[i].cell[7];
            dest->lifetime[8] -= g_SceneEffect.life_delta[i].cell[8];
            dest->lifetime[9] -= g_SceneEffect.life_delta[i].cell[9];
            dest->lifetime[10] -= g_SceneEffect.life_delta[i].cell[10];
            dest->lifetime[11] -= g_SceneEffect.life_delta[i].cell[11];
            i++;
        } while (i < (*g_PartyActors[2].range_54.table));
    }
}

/* The scenario entity-handler table, indexed by byte 0x7A of the entity record. */
/* D_801FCA84 */
static SceneActorCallback s_SceneActorDispatch[SCENA00_ACTOR_DISPATCH_COUNT] = {
    (SceneActorCallback)Scene_ActorIdleSlot0,
};

/* D_801FCA88 */
PORT(const)
Callback g_Scenario00RunHandlers[SCENARIO_00_RUN_HANDLER_COUNT] = {
    Scene_ClearParty,
};

/* func_801FC7D0. Not Scene_DispatchActor.h: that body reads the global g_SceneActorDispatch, and this table is file-local. */
MATCH void Scene_DispatchActor(Actor* entity) {
    SceneActorCallback handler;
    u8                 index;

    index   = entity->callback_index;
    handler = s_SceneActorDispatch[index];
    handler(entity, g_SceneFlags);
}

/* func_801FC810 */
MATCH static void Scene_ActorIdleSlot0(void) {
}

/* Step trigger: entry_08 of the scenario, called by Area_IsStepBlocked with its handler_x (x >> 16 is compared with the column). */
/* func_801FC818 */
MATCH s8 Scene_TestStepTrigger(s32 x, s32 y) { /* func_801FC818 */
    if ((g_GameArea.area_id == AREA_ID_DAUNA_MINE_WORKER) && (FIX_INT(x) == 43) &&
        (SYS_TestFlag(g_SceneFlags, 6) != 0)) {
        g_ScenarioState.step     = 7;
        g_ScenarioState.sub_step = 0;
    }
    if (g_GameArea.area_id == AREA_ID_DAUNA_MINE_WHELP) {
        if (g_GameArea.cell_type == 0) {
            if (FIX_INT(x) == 20) {
                if (SYS_TestFlag(g_SceneFlags, 7) != 0) {
                    return 0;
                }
                Game_SetScriptActive();
                g_ScenarioState.step     = 6;
                g_ScenarioState.sub_step = 0;
                return 1;
            }
        }
    }
    return 0;
}

/* func_801FC8F4 */
MATCH s8 Scene_SkipMineTrigger(s32 x, s32 y) {
    return 0;
}

#include "overlays/scenario/shared/Scene_ClearParty.inc.c"
