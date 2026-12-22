/* The leader switch: run, gather, spin and end, and the menu request. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* func_801B1AE8 */
MATCH void Game_LeaderSwitchUpdate(void) {
    g_GameLeaderSwitchStepHandlers[SELF(Actor)->header.step]();
}

/* func_801B1B2C */
MATCH static s32 Game_LeaderSwitchTestSpot(s32 x, s32 y, s32 probe_type, s32 flags) {
    s16    value;
    s32    mode;
    s32    px;
    s32    py;
    s32    distance;
    u8     saved;
    Actor* work;

    px          = x;
    py          = y;
    mode        = flags;
    value       = Area_HeightRead(x, y);
    work        = SELF(Actor);
    saved       = work->timer;
    work->timer = 0U;
    if (Game_TestPlacement(px, py, mode & BYTE_MASK, value) & BYTE_MASK) {
        return 0;
    }
    distance = COORD_INT(g_Game.members[0].pos.z) - value;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance < 65) {
        SP_REF(s32, 0x8)   = px;
        SP_REF(s32, 0xC)   = py;
        SP_REF(s16, 0x2)   = Area_HeightRead(px, py);
        SELF(Actor)->timer = saved;
        return 1;
    }
    return 0;
}

/* func_801B1C18 */
MATCH static s32 Game_LeaderSwitchTestPath(s32 x, s32 y, s32 mode) {
    s16 value;
    s32 i;
    s32 px;
    s32 py;
    s32 span_x;
    s32 span_y;
    s8  dir_x;
    s8  dir_y;

    span_x = abs(x - g_Game.members[0].pos.x.fixed) >> 15;
    span_y = abs(y - g_Game.members[0].pos.y.fixed) >> 15;
    if (FIX_INT(x) > COORD_INT(g_Game.members[0].pos.x)) {
        dir_x = 1;
    } else {
        dir_x = -(FIX_INT(x) < COORD_INT(g_Game.members[0].pos.x));
    }
    if (FIX_INT(y) > COORD_INT(g_Game.members[0].pos.y)) {
        dir_y = 1;
    } else {
        dir_y = -(FIX_INT(y) < COORD_INT(g_Game.members[0].pos.y));
    }
    for (i = 0; i <= span_x; i++) {
        /* The tracked height cell is the s16 at +0xA of the pair base; both probes read it through the pair they walk, hence the two offsets. */
        px    = g_Game.members[0].pos.x.fixed + dir_x * (i << 15);
        value = Area_HeightRead(px, y);
        if (abs(COORD_INT(g_Game.members[0].pos.z) - value) >= 0x41) {
            return 0;
        }
        if (Game_TestPlacement(px, y, mode & BYTE_MASK, value) & BYTE_MASK) {
            return 0;
        }
    }
    for (i = 0; i <= span_y; i++) {
        py    = g_Game.members[0].pos.y.fixed + dir_y * (i << 15);
        value = Area_HeightRead(x, py);
        if (abs(COORD_INT(g_Game.members[0].pos.z) - value) >= 0x41) {
            return 0;
        }
        if (Game_TestPlacement(x, py, mode & BYTE_MASK, value) & BYTE_MASK) {
            return 0;
        }
    }
    return 1;
}

/* Gathers the party for a leader swap: each member takes its formation spot or the leader's, then the swap advances while one is moving. */
/* func_801B1E24 */
MATCH void Game_LeaderSwitchGather(void) {
    /* FAKE: retail frame reserves 8 bytes no statement uses. */
    FAKE_STACK_PADS(u8, 8);
    PartyMember* leader;
    PartyMember* member;
    s32          i;
    s8           slot;
    u8           count;
    u8           facing;
    s32          ok;
    s32          placed;
    s32          index;

    count  = g_PartySize;
    facing = g_Game.members[0].facing;
    i      = 0;
    if (count != 0) {
        leader = &g_Game.members[0];
        do {
            member = &leader[i];
            SELF_SET(member);
            slot = i - 1;
            if (slot < 0) {
                slot = count - 1;
            }
            if (!(leader->status.field.flags.unsigned_value & 1) && slot != 0) {
                index = (slot - 1) * 2 + facing * 4;
                ok    = Game_LeaderSwitchTestSpot(
                    leader->pos.x.fixed +
                        SEAM_EXPR(s_EntityPlacementOffsets[index] << 15, s_EntityPlacementOffsets[index] * 32768),
                    leader->pos.y.fixed + SEAM_EXPR(s_EntityPlacementOffsets[index + 1] << 15,
                                                    s_EntityPlacementOffsets[index + 1] * 32768),
                    facing, member->speed);
                placed = (ok & BYTE_MASK)
                             ? Game_LeaderSwitchTestPath(SPAD(0u)->cells.words[2], SPAD(0u)->cells.words[3],
                                                         SELF(PartyMember)->speed)
                             : 0;
                if ((ok & BYTE_MASK) && (placed & BYTE_MASK)) {
                    goto found;
                }
                if (!(Game_LeaderSwitchTestSpot(g_Game.members[0].pos.x.fixed, g_PartyLeaderY, facing,
                                                SELF(PartyMember)->speed) &
                      BYTE_MASK)) {
                    goto next;
                }
            } else if (!(Game_LeaderSwitchTestSpot(leader->pos.x.fixed, leader->pos.y.fixed, facing, member->speed) &
                         BYTE_MASK)) {
                goto next;
            }
        found:
            if (i != 0) {
                Party_BattlersClearState(i & BYTE_MASK);
                SELF(PartyMember)->header.mode = 3;
                Actor_SetSemiTransparent();
                SELF(PartyMember)->tint.rgb.flags = 1;
            }
        next:
            count = g_PartySize;
            i++;
        } while (i < count);
    }
    SELF_SET(g_Game.members);
    for (i = 1; i < g_PartySize; i++) {
        if (g_Game.members[i].header.mode == 3) {
            SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
            return;
        }
    }
    SELF(PartyMember)->header.step = 4;
}

/* func_801B207C */
/* Step 1: turns the leader one facing per frame while the timer rises and darkens the mode 3 members; advances when arg.count is 4. */
/* func_801B207C */
MATCH void Game_LeaderSwitchSpinDarken(void) {
    Actor* work;
    s32    limit;
    s32    awake; /* FAKE: constant local orders the loop-invariant hoist (owner-approved dummy). */
    u8     frames;
    u8     i;

    SELF(Actor)->timer += 1;
    SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
    Script_Select(SELF(Actor)->direction);
    frames = SELF(Actor)->timer;
    for (i = 1; i < g_PartySize; i++) {
        work = (Actor*)((u8*)g_Game.members + i * sizeof(PartyMember));
        SELF_SET(work);
        awake = 3;
        limit = -(frames << 5);
        if (work->header.mode == awake && limit < (s8)work->tint.rgb.r) {
            work->tint.rgb.r        = limit;
            SELF(Actor)->tint.rgb.g = SELF(Actor)->tint.rgb.r;
            SELF(Actor)->tint.rgb.b = SELF(Actor)->tint.rgb.r;
        }
    }
    SELF_SET(g_Game.members);
    if (g_Game.members[0].arg.count == 4) {
        ((PartyMember*)g_Game.members)[0].header.step += 1;
    }
}

/* func_801B21E8 */
MATCH void Game_LeaderSwitchPlaceMembers(void) {
    PartyMember* member;
    s32          i;
    s32          ok;
    s32          placed;
    s32          index;
    s32          dx;
    s32          dy;
    s16          rise;
    u8           divisor;
    u8           saved;
    Character*   src;

    saved = g_GameState->status.field.flags.unsigned_value;
    if (g_Game.members[1].header.mode == 3) {
        Party_BattlersSwapRows(0, 1, 1);
        if (g_PartySize == 3 && g_Game.members[2].header.mode == 3) {
            Party_BattlersSwapRows(1, 2, 1);
        }
    } else if (g_PartySize == 3 && g_Game.members[2].header.mode == 3) {
        Party_BattlersSwapRows(0, 2, 1);
    }
    for (i = 0; i < g_PartySize; i++) {
        if (g_Game.members[i].header.mode == 3) {
            member = &g_Game.members[i];
            SELF_SET(member);
            g_GameState = member;
            Party_MemberLoadSprite(member->chr.character_id, i & BYTE_MASK);
            g_GameState->status.field.flags.unsigned_value = saved;
            if (g_GameState->status.field.flags.unsigned_value & 1) {
                SELF(PartyMember)->draw_layer = 4;
            }
            /* FAKE: the loop weight on the record copy puts g_GameState in v0 ahead of the character id. */
            do {
                src = g_SaveData.characters;
                src += g_CharSlot[g_GameState->chr.character_id];
                g_GameState->chr = *src;
            } while (0);
            g_GameState->character_index = g_CharSlot[g_GameState->chr.character_id];
            g_PartyFieldOrder[i]         = g_GameState->chr.character_id;
            if (i != 0) {
                Actor_SetSemiTransparent();
                SELF(PartyMember)->header.flags &= 0xBF;
                SELF(PartyMember)->tint.rgb.flags = 1;
                SELF(PartyMember)->facing         = g_Game.members[0].facing ^ 4;
            }
            if (!(g_Game.members[0].status.field.flags.unsigned_value & 1)) {
                if (i != 0) {
                    index = (i - 1) * 2 + SELF(PartyMember)->facing * 4;
                    ok    = Game_LeaderSwitchTestSpot(
                        g_Game.members[0].pos.x.fixed +
                            SEAM_EXPR(s_EntityPlacementOffsets[index] << 15, s_EntityPlacementOffsets[index] * 32768),
                        g_Game.members[0].pos.y.fixed + SEAM_EXPR(s_EntityPlacementOffsets[index + 1] << 15,
                                                                  s_EntityPlacementOffsets[index + 1] * 32768),
                        SELF(PartyMember)->facing, SELF(PartyMember)->speed);
                    placed = (ok & BYTE_MASK)
                                 ? Game_LeaderSwitchTestPath(g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3],
                                                             SELF(PartyMember)->speed)
                                 : 0;
                    if ((ok & BYTE_MASK) && (placed & BYTE_MASK)) {
                        goto found;
                    }
                    Game_LeaderSwitchTestSpot(g_Game.members[0].pos.x.fixed, g_PartyLeaderY, SELF(PartyMember)->facing,
                                              SELF(PartyMember)->speed);
                } else {
                    Game_LeaderSwitchTestSpot(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed,
                                              SELF(PartyMember)->facing, SELF(PartyMember)->speed);
                }
            } else {
                Game_LeaderSwitchTestSpot(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed,
                                          SELF(PartyMember)->facing, SELF(PartyMember)->speed);
            }
        found:
            SELF(PartyMember)->pos.x.fixed = g_ScratchPad.cells.words[2];
            SELF(PartyMember)->pos.y.fixed = g_ScratchPad.cells.words[3];
            COORD_INT(SELF(PartyMember)->pos.z) =
                Area_HeightRead(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed);
            Script_Select(SELF(PartyMember)->facing);
        }
    }
    SELF_SET(g_Game.members);
    g_GameState                    = g_Game.members;
    g_AreaCameraSpeed              = 0x20;
    dx                             = abs(g_AreaScrollTargetCoordX.fixed - g_Game.members[0].pos.x.fixed);
    dy                             = abs(g_AreaScrollTargetCoordY.fixed - g_Game.members[0].pos.y.fixed);
    g_AreaScrollTargetCoordX.fixed = g_Game.members[0].pos.x.fixed;
    g_AreaScrollTargetCoordY.fixed = g_Game.members[0].pos.y.fixed;
    if (dx < dy) {
        dx = dy;
    }
    rise = COORD_INT(g_Game.members[0].pos.z);
    rise -= g_AreaCameraHeight;
    divisor = dx >> 13;
    if (divisor != 0) {
        g_AreaCameraHeightDelta = rise / divisor;
    } else {
        g_AreaCameraHeightDelta = 0;
    }
    SELF(PartyMember)->arg.count = 4;
    SELF(PartyMember)->header.step++;
}

/* func_801B26E0 */
/* Step 3: turns the leader one facing per frame while the timer falls and restores the mode 3 members; advances when arg.count is 0. */
/* func_801B26E0 */
MATCH void Game_LeaderSwitchSpinRestore(void) {
    u8 i;
    u8 level;

    SELF(Actor)->timer -= 1;
    SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
    Script_Select(SELF(Actor)->direction);
    i     = 1;
    level = SELF(Actor)->timer;
    if (i < g_PartySize) {
        do {
            SELF_SET(&g_Game.members[i]);
            if (SELF(Actor)->header.mode == 3) {
                SELF(Actor)->tint.rgb.r = -(level << 5);
                SELF(Actor)->tint.rgb.g = SELF(Actor)->tint.rgb.r;
                SELF(Actor)->tint.rgb.b = SELF(Actor)->tint.rgb.r;
            }
            i++;
        } while (i < g_PartySize);
    }
    g_GameState = g_Game.members;
    SELF_SET(g_Game.members);
    if (g_Game.members[0].arg.count == 0) {
        for (i = 1; i < g_PartySize; i++) {
            SELF_SET(&g_Game.members[i]);
            if (SELF(Actor)->header.mode == 3) {
                GFX_PaletteLoad(GAME_PALETTE_STAGE + (SELF(Actor)->vars[2] << 6), 0);
                SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
                ACTOR_CLEAR_TINT();
                SELF(Actor)->tint.rgb.flags = 0;
                SELF(Actor)->timer          = 0;
                Actor_ClearVelocity();
                SELF(Actor)->args[0] = 0;
                SELF(Actor)->args[1] = 0;
                SELF(Actor)->gravity = 0;
            }
        }
        SELF_SET(g_Game.members);
        g_Game.members[0].header.step += 1;
    }
}

/* func_801B2950 */
MATCH void Game_LeaderSwitchEnd(void) {
    if (g_AreaCameraMoving == 0) {
        g_AreaWalkFlags &= ~AREA_WALK_LEADER_SWITCH_ACTIVE;
        Area_ScrollAdvance(COORD_INT(SELF(Actor)->pos.z));
        SELF(Actor)->header.mode = 1;
        ACTOR_CLEAR_STEP();
    }
}

/* func_801B29BC */
MATCH void Game_MenuRun(void) {
    g_GameMenuRunStepHandlers[SELF(Actor)->header.step]();
}

/* func_801B2A00 */
MATCH void Game_MenuRequest(void) {
    SELF(Actor)->header.step = GAME_MENU_RUN_STEP_WAIT_CLOSE;
    g_GameRequest            = GAME_REQUEST_MENU;
}

/* func_801B2A20 */
MATCH void Game_MenuWaitClose(void) {
    if (g_GameRequest != GAME_REQUEST_MENU) {
        g_AreaWalkFlags &= ~AREA_WALK_MENU_ACTIVE;
        SELF(Actor)->header.mode = 1;
        ACTOR_CLEAR_STEP();
    }
}

/* func_801B2A70 */
MATCH void Game_BattleGatherUpdate(void) {
    g_GameBattleGatherStepHandlers[SELF(Actor)->header.step]();
}

/* func_801B2AB4 */
MATCH void Game_BattleGatherStart(void) {
    s32 index;
    u8  state;

    if (BATTLE_IS_RANDOM()) {
        Party_RollPreemptiveBattle();
    } else {
        index = 1;
        if (index < g_Game.party_size) {
            state = 5;
            do {
                Party_BattlersClearState(index & BYTE_MASK);
                g_Game.members[index].header.mode = state;
                index++;
            } while (index < g_Game.party_size);
        }
        SELF(Actor)->param.value = 0xFF;
    }
    SELF(Actor)->header.step = GAME_BATTLE_GATHER_STEP_WAIT;
}

/* func_801B2B6C */
MATCH void Game_BattleGatherWait(void) {
    u8 actor_index;

    actor_index = SELF(Actor)->param.value;
    if (actor_index != GAME_NONE) {
        if (g_SpawnedActors[actor_index].header.flags == 0) {
            SELF(Actor)->param.value = 0xFF;
        }
    } else if ((g_Game.party_size < 2) ||
               ((g_Game.members[1].header.mode == 5) &&
                ((g_Game.party_size != 3) || (g_Game.members[2].header.mode == g_Game.members[1].header.mode)))) {
        SELF(Actor)->param.value = 0;
        g_GameRequest            = GAME_REQUEST_BATTLE;
        g_AreaWalkFlags &= ~AREA_WALK_TRANSITION;
    }
}

/* func_801B2C38 */
MATCH void Game_PersonalActionUpdate(void) {
    if (g_Game.input != 0) {
        g_Game.current->u.field.mode.unsigned_value = 0U;
    } else {
        g_PersonalActionHandlers[g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK]();
    }
    if (g_Game.current->u.field.mode.unsigned_value == 0) {
        Script_Request(SELF(Actor)->direction);
        SELF(Actor)->timer = 0;
        Party_BattlersClearState(CHAR_INDEX_RYU);
        SELF(Actor)->header.mode = 1;
        SELF(Actor)->param.value = 0;
        Party_LeaderIdle();
    }
}
