/* The value popup digits, the shatter start and run, and the task mode run. */
#include "engine/game/00/game_00.h"

static void Actor_DrawValueDigits(s16 x, s16 y, u8 unused, u8 palette);

/* func_8019F2CC */
MATCH void Actor_ValuePopupRun(void) {
    g_ActorValuePopupModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019F310 */
MATCH void Actor_ValuePopupStart(void) {
    u8 alt;

    alt                            = g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP;
    COORD_FRAC(SELF(Actor)->pos.y) = 0;
    if (alt) {
        COORD_INT(SELF(Actor)->pos.y) = -0xA;
    } else {
        COORD_INT(SELF(Actor)->pos.y) = -0x14;
    }
    SELF(Actor)->vel.y      = TO_COORD(2);
    SELF(Actor)->draw_layer = 3;
    SELF(Actor)->timer      = 6;
    SELF(Actor)->header.mode++;
}

/* func_8019F384 */
MATCH void Actor_ValuePopupHold(void) {
    s32 offset;

    SELF(Actor)->timer -= 1;
    offset = SELF(Actor)->param.party_index * sizeof(PartyMember);
    Actor_DrawValueDigits(
        *(s16*)(((u8*)&g_Game.members[0].screen_x) + offset),
        (s16)(*(u16*)(((u8*)&g_Game.members[0].screen_y) + offset) + (u16)COORD_INT(SELF(Actor)->pos.y)),
        SELF(Actor)->vars[3], SELF(Actor)->clut_select);
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_8019F430 */
MATCH void Actor_ValuePopupFall(void) {
    s32    height_offset;
    s32    step;
    Actor* record;
    Actor* slot;
    Actor* work;

    record = SELF(Actor);
    step   = record->vel.y + 0x14000;
    record->pos.y.fixed += step;
    record->vel.y = step;
    if (COORD_INT(record->pos.y) >= 0) {
        record->timer     = 6;
        work              = SELF(Actor);
        record->vel.y     = (s32)-record->vel.y;
        work->header.mode = (u8)(work->header.mode + 1);
    }
    slot          = SELF(Actor);
    height_offset = slot->param.party_index * sizeof(PartyMember);
    Actor_DrawValueDigits(
        *(s16*)((u8*)((u8*)&g_Game.members[0].screen_x) + height_offset),
        (s16)(*(u16*)((u8*)((u8*)&g_Game.members[0].screen_y) + height_offset) + (u16)COORD_INT(slot->pos.y)),
        slot->vars[3], slot->clut_select);
}

/* func_8019F4F8 */
MATCH void Actor_ValuePopupBounce(void) {
    u8  timer;
    s32 step;
    s32 active;
    s32 route_offset;

    timer = SELF(Actor)->timer;
    if (timer != 0) {
        timer--;
        SELF(Actor)->timer = timer;
        step               = SELF(Actor)->vel.y + 0x14000;
        active             = (s32)(g_FrameCount & 0x1u);
        SELF(Actor)->pos.y.fixed += step;
        SELF(Actor)->vel.y = step;
        if (active != 0) {
            route_offset = (s32)SELF(Actor)->param.party_index * sizeof(PartyMember);
            Actor_DrawValueDigits(
                *(s16*)(((u8*)&g_Game.members[0].screen_x) + route_offset),
                (s16)(*(u16*)(((u8*)&g_Game.members[0].screen_y) + route_offset) + (u16)COORD_INT(SELF(Actor)->pos.y)),
                SELF(Actor)->vars[3], SELF(Actor)->clut_select);
        }
    } else {
        Actor_Clear();
    }
}

/* Draws the formatted work-record byte as 8x8 digit sprites starting at (x, y). */
/* func_8019F5B8 */
MATCH static void Actor_DrawValueDigits(s16 x, s16 y, u8 unused, u8 palette) {
    SPRT* sprt;
    s32   index;
    s32   next;
    u8    ch;

    index = 0;
    TEXT_Format(g_UITextFormatBuffer, g_ActorValueDigitsFormat, SELF(Actor)->vars[3]);
    GFX_ADD_LAYER_DRAW_MODE(SELF(Actor)->draw_layer,
                            getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    do {
        ch = g_UITextFormatBuffer[index & BYTE_MASK];
        if (ch != ' ') {
            g_UITextFormatBuffer[index & BYTE_MASK] = ch - '0';
            sprt                                    = GFX_CURSOR(SPRT);
            setClut(sprt, palette * 16, STAGE_PALETTE_Y);
            PSX_SET_NEUTRAL_RGB(sprt);
            setXY0(sprt, x, y);
            setUV0(sprt, g_UITextFormatBuffer[index & BYTE_MASK] * 8 - 80, 208);
            setWH(sprt, 8, 8);
            SetSprt(sprt);
            GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(SPRT));
        }
        x += 8;
        next  = index + 1;
        index = next;
    } while (g_UITextFormatBuffer[next & BYTE_MASK] != STRING_END);
}

/* func_8019F75C */
/* Copies the actor's model, builds its shards and starts the dust with a 16-frame timer. */
/* func_8019F75C */
MATCH void Actor_ShatterStart(void) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    u8* dest;
    s32 index;
    s32 limit;

    dest  = MEM_PTR(u8, BATTLE_SCRIPT_TABLE);
    limit = *SELF(Actor)->range_54.table * 0x28;
    index = 0;
    if (limit > 0) {
        do {
            *dest = *SELF(Actor)->script;
            SELF(Actor)->script += 1;
            index += 1;
            dest += 1;
        } while (index < limit);
    }
    SELF(Actor)->script = MEM_PTR(u8, BATTLE_SCRIPT_TABLE);
    Actor_ShatterBuildShards();
    Actor_ShatterStartDust();
    SELF(Actor)->timer = 16;
}

/* func_8019F818 */
/* Spins the shards and runs the dust of a broken actor. */
/* func_8019F818 */
MATCH void Actor_ShatterRun(Actor* actor) {
    Actor_ShatterSpinShards();
    Actor_ShatterRunDust();
}

/* The battle slot byte views are volatile so the selection loop keeps the per-byte symbol addressing instead of a strength-reduced pointer. */

/* func_8019F840 */
MATCH void Actor_ResumePartyFromLift(void) {
    s32 i;
    s32 offset;
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    if (!(g_Game.walk_flags & AREA_WALK_LEADER_SWITCH_ACTIVE)) {
        if (LOHU(g_GameArea.area_id) == AREA_ID_PLANT) {
            func_801F2DCC();
        } else if (LOHU(g_GameArea.area_id) == AREA_ID_HIDDEN_FACTORY_ENTRANCE) {
            func_801F41D8();
        } else if (LOHU(g_GameArea.area_id) == AREA_ID_HIDDEN_FACTORY_ROOMS) {
            Area_FactoryTriggerWalkSync();
        } else if (LOHU(g_GameArea.area_id) == AREA_ID_MYRIA_STATION_HEAL) {
            func_801F3628();
        } else if (LOHU(g_GameArea.area_id) == AREA_ID_MYRIA_STATION_PLANT_ROOM) {
            Area_TriggerWalkSync();
        }
        if ((s16)g_Game.party_size > 0) {
            i      = 0;
            offset = 0;
            do {
                if ((SELF(Actor)->param.value >> i) & 0x1) {
                    g_PartyLeaderMode[offset] = 1;
                    if (i != 0) {
                        g_PartyLeaderStep[offset] = 1;
                    } else {
                        g_PartyLeaderStep[offset] = 2;
                    }
                    g_PartyLeaderSubStep[offset] = 0;
                    g_PartyLeaderPick[offset]    = 0;
                }
                i++;
                offset = i * sizeof(PartyMember);
            } while (i < g_PartySize);
        }
    }
}

/* func_8019F98C */
MATCH void Actor_DispatchTaskMode(void) {
    g_TaskModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019F9D0 */
MATCH void Actor_SelectModeFromParam(void) {
    SELF(Actor)->header.mode = SELF(Actor)->param.value;
    ACTOR_CLEAR_STEP();
    SELF(Actor)->vars[0] = 0;
    SELF(Actor)->vars[1] = 0;
    SELF(Actor)->timer   = 0;
}
