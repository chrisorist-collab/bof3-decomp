/* area067: one source file; the bytes show no boundary inside this image. */
#include "area067_14.h"
#include "platform/seams.h"

#define AREA067_POS_COUNT     3
#define AREA067_SCRATCH_BYTES 32
#define AREA067_VALUES_COUNT  6

static void Area_RippleDrawRays(AreaRippleQuad* quad);
static void Area_RippleDrawRings(AreaRippleQuad* quad);
static void Area_DropsDraw(void);
static void Area_RippleDrawCurtain(AreaRippleQuad* quad);
static void Area_DropLaunch(s16* row);
static void Area_RippleDrawDisc(AreaRippleQuad* quad);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

static void Area_ClearEffectRows(void);

/* Anchor the message banner between the first two actor rows and start message 0x14. */
/* func_801F2C48 */
MATCH static void Area_RippleStart(void) {
    AreaRippleQuad* quad;
    s32             pos[AREA067_POS_COUNT];
    DVECTOR         screen;
    u8              scratch[AREA067_SCRATCH_BYTES];

    quad                          = (AreaRippleQuad*)&SELF(Actor)->vel.x;
    g_AreaMaekyssGorgeRippleCellX = TO_COORD(28);
    g_AreaMaekyssGorgeRippleCellY = TO_COORD(24);
    Camera_SetMatrix(scratch);

    pos[0] = g_Actors[0].pos.x.fixed;
    pos[1] = g_Actors[0].pos.y.fixed;
    pos[2] = g_Actors[0].pos.z.fixed;
    Camera_ProjectPoint(pos, &screen);
    quad->x = screen.vx;
    quad->y = screen.vy;

    pos[0] = g_Actors[1].pos.x.fixed;
    pos[1] = g_Actors[1].pos.y.fixed;
    pos[2] = g_Actors[1].pos.z.fixed;
    Camera_ProjectPoint(pos, &screen);
    quad->x += screen.vx;
    quad->y += screen.vy;
    quad->radius = 0;
    quad->height = 0;
    quad->x      = (s16)quad->x >> 1;
    quad->y      = (s16)quad->y >> 1;

    MESSAGE_START_WAIT(MSG_AREA067_020);
    SELF(Actor)->timer = 50;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
}

/* Raises the ripple's vertical span, grows its radius and counts the step down. */
/* func_801F2DA0 */
MATCH static void Area_RippleSpin(void) {
    AreaRippleQuad* quad;
    u8              count;

    quad = (AreaRippleQuad*)&SELF(Actor)->vel.x;
    if (SELF(Actor)->timer >= 26) {
        quad->radius += 2;
    } else {
        quad->radius -= 2;
    }
    quad->height += 0x40;
    Area_RippleDrawRays(quad);
    ACTOR_COUNT_DOWN(SELF(Actor), count, timer);
    if (count == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2E48 */
MATCH static void Area_RipplePause(void) {
    Pos2* vy = (Pos2*)&SELF(Actor)->vel.y;

    SELF(Actor)->timer = 90;
    /* FAKE: retail clears vy as two halfword stores. */
    vy->vx             = 0;
    vy->vy             = 0;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
}

/* func_801F2E98 */
MATCH static void Area_RippleOpen(void) {
    Actor*          actor;
    AreaRippleQuad* quad;
    u16             value;

    actor        = SELF(Actor);
    /* The quad a mode draws lives in the task's velocity words. */
    quad         = (AreaRippleQuad*)&actor->vel.x;
    value        = quad->radius + 1;
    quad->radius = value;
    if ((s16)value > 0x40) {
        quad->radius = 0x40;
    }
    quad->height += 0x40;
    Area_RippleDrawRings(quad);
    if (--SELF(Actor)->timer == 0) {
        Area_ClearEffectRows();
        quad->angle        = 0;
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2F5C */
MATCH static void Area_RipplePour(void) {
    AreaRippleQuad* quad;
    s16*            row;
    u8              timer;

    quad               = (AreaRippleQuad*)&SELF(Actor)->vel.x;
    timer              = SELF(Actor)->timer + 1;
    SELF(Actor)->timer = timer;
    quad->height += 64;
    quad->angle += 2;
    if (timer == 15) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
    }
    Area_RippleDrawRings(quad);
    Area_DropsDraw();
    Area_RippleDrawCurtain(quad);
    if ((g_FrameCount & 1) != 0) {
        row = Area_FindFreeEffectRow();
        if (row != NULL) {
            Area_DropLaunch(row);
        }
    }
    if ((s16)quad->angle >= 0x101) {
        SELF(Actor)->timer = 7;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F3048 */
MATCH static void Area_RippleClose(void) {
    AreaRippleQuad* quad;
    u8              timer;

    quad = (AreaRippleQuad*)&SELF(Actor)->vel.x;
    Area_RippleDrawCurtain(quad);
    quad->radius -= 8;
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        g_ScriptVars[0]    = 0x31;
        quad->radius       = 2;
        quad->height       = 0;
        SELF(Actor)->timer = 15;
        SELF(Actor)->header.mode++;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* func_801F30EC */
MATCH static void Area_RippleLift(void) {
    AreaRippleQuad* quad;
    u8              timer;

    quad = (AreaRippleQuad*)&SELF(Actor)->vel.x;
    Area_RippleDrawCurtain(quad);
    quad->height += 2;
    quad->y -= quad->height;
    Area_RippleDrawCurtain(quad);
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F318C */
MATCH static void Area_RippleEnd(void) {
    u16* channel = (u16*)&g_UIMessageState.flags;
    u16  bits    = *channel;

    g_ScriptVars[0] = 0x32;
    *channel        = bits | 0x2;
    Actor_Clear();
}

/* Draws the eight rays of a ripple from its centre. */
/* func_801F31C8 */
MATCH static void Area_RippleDrawRays(AreaRippleQuad* quad) {
    LINE_G2* prim;
    u8       i;
    u16      angle;

    GFX_SET_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(DR_MODE));
    i = 0;
    do {
        angle = quad->height + (i << 9);
        prim  = GFX_CURSOR(LINE_G2);
        SetLineG2(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, quad->x, quad->y);
        prim->x1      = quad->x + ((quad->radius * rcos(angle)) >> ((i & 1) + 12));
        LOH(prim->y1) = quad->y + ((quad->radius * rsin(angle)) >> ((i & 1) + 12));
        PSX_SET_NEUTRAL_RGB(prim);
        setRGB1(prim, 0, 0, 0);
        Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(LINE_G2));
        i++;
    } while (i < 8);
    Area_RippleDrawDisc(quad);
    GFX_SET_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(DR_MODE));
}

/* func_801F3394 */
MATCH static void Area_RippleDrawDisc(AreaRippleQuad* quad) {
    TILE_1* tile;
    s32     radius2;
    s32     half;
    s16     i;
    s16     r;

    GFX_SET_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(DR_MODE));

    r = quad->radius >> 2;
    i = -r;
    if (r >= i) {
        radius2 = r * r;
        do {
            half = SquareRoot0(radius2 - i * i);
            tile = GFX_CURSOR(TILE_1);
            SetTile1(tile);
            PSX_SET_SEMI_TRANSPARENT(tile);
            tile->x0            = quad->x + half;
            /* kept: the tile's y0 at 0xA; the field store schedules into the cell call's delay slot. */
            SEAM_TILE1_Y0(tile) = quad->y + i;
            setRGB0(tile, 0x40, 0x40, 0x40);
            Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(TILE_1));
            tile++;
            *tile               = tile[-1];
            /* kept: the second tile's x0 at 0x8; the field store schedules into the cell call's delay slot. */
            SEAM_TILE1_X0(tile) = quad->x - half;
            Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(TILE_1));
            i++;
        } while (i <= r);
    }
    GFX_SET_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(DR_MODE));
}

/* Draws the ripple as eight rings of sixteen shaded quads between two draw-mode packets. */
/* func_801F358C */
MATCH static void Area_RippleDrawRings(AreaRippleQuad* quad) {
    POLY_G4* prim;
    s16      ring;
    s16      next;
    u16      angle;
    u16      next_angle;
    u8       i;
    u8       j;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 0x380, 0x100), NULL);
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(DR_MODE));
    i = 0;
    do {
        ring       = (quad->radius * i) / 8;
        next       = (quad->radius * (i + 1)) / 8;
        angle      = quad->height - i * 0x80;
        next_angle = quad->height - (i + 1) * 0x80;
        j          = 0;
        do {
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setXY2(prim, quad->x + FIXED_MUL(ring, rcos(angle)), quad->y + ((ring * rsin(angle)) >> 13),
                   quad->x + FIXED_MUL(next, rcos(next_angle)), quad->y + ((next * rsin(next_angle)) >> 13));
            angle += 0x100;
            prim->x2 = quad->x + FIXED_MUL(ring, rcos(angle));
            prim->y2 = quad->y + ((ring * rsin(angle)) >> 13);
            next_angle += 0x100;
            prim->x3      = quad->x + FIXED_MUL(next, rcos(next_angle));
            /* A halfword store, not a member: the cell loads stay behind it. */
            LOH(prim->y3) = quad->y + ((next * rsin(next_angle)) >> 13);
            setRGB0(prim, 0, 0, 0);
            setRGB1(prim, 0, 0, 0);
            setRGB2(prim, 0x40, 0x40, 0x40);
            setRGB3(prim, 0x40, 0x40, 0x40);
            Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(POLY_G4));
            j++;
        } while (j < 16);
        i++;
    } while (i < 8);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100), NULL);
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(DR_MODE));
}

/* Draws the grey two-pixel bar at row[0] from row[1] - row[2] to row[1] + row[2], clamped to row[4]..row[5]. */
/* func_801F38A0 */
MATCH static void Area_DropDraw(s16* row) {
    POLY_F4* prim;
    s16      top;
    s16      bottom;

    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    SetSemiTrans(prim, 0);
    top      = (u16)row[1] - (u16)row[2];
    prim->y0 = prim->y1 = top;
    if (top < row[4]) {
        prim->y0 = prim->y1 = row[4];
    }
    bottom   = (u16)row[1] + (u16)row[2];
    prim->y2 = prim->y3 = bottom;
    if (bottom > (s16)row[5]) {
        prim->y2 = prim->y3 = row[5];
    }
    prim->x0 = prim->x2 = (u16)row[0];
    /* Halfword stores, not members: the cell loads stay behind them. */
    LOH(prim->x1) = LOH(prim->x3) = (u16)row[0] + 2;
    PSX_SET_NEUTRAL_RGB(prim);
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(POLY_F4));
}

typedef struct AreaDropRow {
    s16 values[AREA067_VALUES_COUNT];
    s16 active;
} AreaDropRow;

ASSERT_OFFSET(AreaDropRow, active, 0x0C);
ASSERT_SIZE(AreaDropRow, 0x0E);

/* func_801F39AC */
MATCH static void Area_ClearEffectRows(void) {
    s32          index;
    AreaDropRow* cell;

    cell  = AREA_WORK_AS(AreaDropRow);
    index = 0;
    do {
        cell->active = 0;
        index += 1;
        cell += 1;
    } while ((index & BYTE_MASK) < 0x80U);
}

/* func_801F39D8 */
MATCH static void Area_DropsDraw(void) {
    s16* row;
    u8   i;

    row = AREA_WORK_AS(s16);
    for (i = 0; i < 128; i++) {
        if (row[6] != 0) {
            Area_DropDraw(row);
            row[1] -= row[3];
            row[3] += row[6] & 1;
            row[2] += 1;
            if (--row[6] == 0) {
                Area_DropLaunch(row);
            }
        }
        row += 7;
    }
}

/* Finds the first row of the 14-byte work table whose halfword at +0xC is zero. */
/* func_801F3A9C */
MATCH s16* Area_FindFreeEffectRow(void) {
    s16* row;
    u8   i;

    row = AREA_WORK_AS(s16);
    for (i = 0; i < 128; i++) {
        if (row[6] == 0) {
            return row;
        }
        row += 7;
    }
    return NULL;
}

/* func_801F3AD8 */
MATCH static void Area_RippleDrawCurtain(AreaRippleQuad* quad) {
    POLY_G4* prim;
    u8       color;
    s16      shade;
    u16      angle;
    u8       i;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100), NULL);
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(DR_MODE));
    shade = quad->angle;
    angle = 0;
    for (i = 0; i < 8; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, prim->x1 = quad->x + FIXED_MUL(quad->radius, rcos(angle)), 0);
        prim->y1 = quad->y + ((quad->radius * rsin(angle)) >> 13);
        color    = shade;
        if (shade >= 0x100) {
            color = 0xFF;
        }
        if (shade < 0) {
            color = 0;
        }
        setRGB0(prim, color, color, color);
        setRGB1(prim, color, color, color);
        if (i < 2) {
            shade += 4;
        } else {
            shade -= 4;
        }
        angle += 0x100;
        prim->x2 = prim->x3 = quad->x + FIXED_MUL(quad->radius, rcos(angle));
        prim->y2            = 0;
        prim->y3            = quad->y + ((quad->radius * rsin(angle)) >> 13);
        color               = shade;
        if (shade >= 0x100) {
            color = 0xFF;
        }
        if (shade < 0) {
            color = 0;
        }
        setRGB2(prim, color, color, color);
        setRGB3(prim, color, color, color);
        Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(POLY_G4));
    }
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100), NULL);
    Area_CellAddPrim(g_AreaMaekyssGorgeRippleCellX, g_AreaMaekyssGorgeRippleCellY, 4, sizeof(DR_MODE));
}

/* func_801F3D54 */
MATCH static void Area_DropLaunch(s16* row) {
    AreaRippleQuad* quad;
    u16             angle;
    s16             radius;
    s16             y;

    quad   = (AreaRippleQuad*)&SELF(Actor)->vel.x;
    angle  = RANDOM_MASK(0xFC0);
    radius = RANDOM_MASK(0x38);
    row[0] = quad->x + FIXED_MUL(radius, rcos(angle));
    y      = quad->y + ((radius * rsin(angle)) >> 13);
    row[4] = 0;
    row[2] = 0;
    row[3] = 0;
    row[6] = 0x20;
    row[1] = y;
    row[5] = y;
}

/* func_801F3E04 */
MATCH void Area_AnswerPickMessageScript(void) {
    s8 sel;

    sel                      = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaMaekyssGorgePickMessages[sel];
    if (sel >= 0) {
        if (sel >= 5) {
            if (sel == 5) {
                g_ScriptVars[0] = 6;
            }
        }
    }
}

/* func_801F3E50 */
MATCH void UI_MessageAnswerSet(void) {
    g_UIMessageState.request = g_AreaMaekyssGorgeAnswerMessages[g_UIMessageChoice];
}

/* func_801F3E7C */
MATCH void Area_AnswerGorgeScript5(void) {
    s8 sel;

    sel                      = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaMaekyssGorgePromptMessages[sel];
    if (sel < 2) {
        if (sel >= 0) {
            g_ScriptVars[0] = 5;
        }
    }
}

/* func_801F3EC4 */
MATCH void Area_PinActorDrawLayer(void) {
    Actor* actor;

    actor               = SELF(Actor);
    actor->active_flags = actor->active_flags | 0x10;
}

/* func_801F3EE4 */
MATCH void Area_Actor0StepRight(void) {
    *(s32*)g_ActorPosBytes += 0x800;
}

/* func_801F3F00 */
MATCH void Area_SpawnType2DAtFocus(void) {
    SpawnedActor* actor;
    s32           slot;

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        actor               = &g_SpawnedActors[slot];
        actor->header.flags = ACTOR_FLAG_IN_USE;
        actor->type         = 0x2D;
        actor->pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        actor->pos.y.fixed  = SELF(Actor)->pos.y.fixed;
    }
}

/* func_801F3F80 */
MATCH void Area_SpawnPartySlot0Actor(void) {
    u8  index;
    s32 y;
    s32 x;
    u8  selection;
    s32 result;

    SELF_SET(&g_Game.members[0]);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][0];
    y         = g_Game.members[0].pos.y.fixed;
    x         = g_Game.members[0].pos.x.fixed;
    selection = g_AreaMaekyssGorgeType3MemberSpawns[index];
    result    = Actor_SpawnAt(3, 0, selection, x, y, g_Game.members[0].pos.z.fixed);
    if ((u8)result != GAME_NONE) {
        SELF(Actor)->param.value = result;
    }
}

/* func_801F400C */
MATCH void Area_SpawnPartySlot1Actor(void) {
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    SELF_SET(&g_Game.members[1]);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][1];
    y         = g_Game.members[1].screen_y.signed_value;
    x         = g_Game.members[1].screen_x.signed_value;
    selection = g_AreaMaekyssGorgeType3MemberSpawns[index];
    result    = Actor_SpawnAt(3, 0, selection, x, y, g_Game.members[1].pos.z.fixed);
    if ((u8)result != GAME_NONE) {
        SELF(Actor)->param.value = result;
    }
}

/* func_801F4098 */
MATCH void Area_SpawnPartySlot2Actor(void) {
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    SELF_SET(&g_Game.members[2]);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][2];
    y         = g_Game.members[2].screen_y.signed_value;
    x         = g_Game.members[2].screen_x.signed_value;
    selection = g_AreaMaekyssGorgeType3MemberSpawns[index];
    result    = Actor_SpawnAt(3, 0, selection, x, y, g_Game.members[2].pos.z.fixed);
    if ((u8)result != GAME_NONE) {
        SELF(Actor)->param.value = result;
    }
}

/* Area_ClaimPartySlot0Type3 */
/* Area_ClaimPartySlot0Type3 */
/* func_801F4124 */
MATCH void Area_ClaimPartySlot0Type3(void) {
    Area_ClaimPartyActor(0, g_AreaMaekyssGorgeType3MemberSpawns, 3);
}

/* Area_ClaimPartySlot1Type3 */
/* Area_ClaimPartySlot1Type3 */
/* func_801F41A4 */
MATCH void Area_ClaimPartySlot1Type3(void) {
    Area_ClaimPartyActor(1, g_AreaMaekyssGorgeType3MemberSpawns, 3);
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F4224 */
MATCH void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, g_AreaMaekyssGorgeType3MemberSpawns, 3);
}

/* Area_ClaimPartySlot0Type1 */
/* Area_ClaimPartySlot0Type1 */
/* func_801F42A4 */
MATCH void Area_ClaimPartySlot0Type1(void) {
    Area_ClaimPartyActor(0, g_AreaMaekyssGorgeType1MemberClaims, 1);
}

/* Area_ClaimPartySlot1Type1 */
/* Area_ClaimPartySlot1Type1 */
/* func_801F4324 */
MATCH void Area_ClaimPartySlot1Type1(void) {
    Area_ClaimPartyActor(1, g_AreaMaekyssGorgeType1MemberClaims, 1);
}

/* Area_ClaimPartySlot2Type1 */
/* Area_ClaimPartySlot2Type1 */
/* func_801F43A4 */
MATCH void Area_ClaimPartySlot2Type1(void) {
    Area_ClaimPartyActor(2, g_AreaMaekyssGorgeType1MemberClaims, 1);
}

/* func_801F4424 */
MATCH void Area_Actor0StepLeft(void) {
    *(s32*)g_ActorPosBytes -= 0x800;
}

/* func_801F4440 */
MATCH void Area_Actor1StepRight(void) {
    s32* slot;

    slot  = &g_ActorSlot1Pos.x.fixed;
    *slot = *slot + 0x800;
}

/* func_801F445C */
MATCH void Area_Actor1StepLeft(void) {
    s32* slot;

    slot  = &g_ActorSlot1Pos.x.fixed;
    *slot = *slot - 0x800;
}

/* func_801F4478 */
MATCH void Area_StopSequence(void) {
    SND_SeqStop(0, 1);
}

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
/* func_801F449C */
MATCH void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, g_AreaMaekyssGorgeType4MemberClaims, 4);
}

/* func_801F451C */
MATCH void Area_GorgeInteractPeco(void) {
    if (g_Game.members[0].chr.character_id == CHAR_ID_PECO) {
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        Game_SetScriptActive();
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.step     = 4;
        g_ScenarioState.sub_step = 0;
    } else {
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    }
}

/* func_801F45BC */
MATCH void Area_GorgeClearCellCode(void) {
    Area_CellSetCode(37, 11, 0);
}

/* func_801F45E4 */
MATCH static void Area_StartGeneFoundEvent(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 1;
}

/* D_801F4624 */
PORT(const)
Callback g_AreaModeHandlers[AREA067_MODE_HANDLERS_COUNT] = {
    Area_RippleStart, Area_RippleSpin,  Area_RipplePause, Area_RippleOpen,
    Area_RipplePour,  Area_RippleClose, Area_RippleLift,  Area_RippleEnd,
};
