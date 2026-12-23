/* The target range: who can be targeted, the range steps, the palette copies and the camera. */
#include "battle_15.h"
#include "hooks/viewport.h"

/* Makes the battler the current target, snapshots its stats and changes its stat multiplier
 * stat_index by the ability power unless the roll fails; restores the target and tells whether
 * the change landed. */
/* func_800AED5C */
MATCH u8 Battle_TryStatChange(s32 stat_index, u32 battler_index) {
    u8*         target;
    BattleTurn* saved_record;
    u8          saved_target;
    u32         index;
    s32         is_player;

    target    = &g_Battle.target;
    index     = battler_index & BYTE_MASK;
    is_player = BATTLER_IS_PLAYER(index);
    /* FAKE: block boundary keeps the target record relative to the target base; pure C best 83 rows. */
    FAKE_ORDER_FENCE();
    saved_target = *target;
    saved_record = g_Battle.target_record;
    if (is_player) {
        g_Battle.target        = battler_index;
        g_Battle.target_record = &g_Game.members[index].u.turn;
        g_BattleCalcStats[0]   = g_Game.members[index].chr.stats;
    } else {
        s32    enemy;
        Stats* stats;

        g_Battle.target_record = &ENEMY_COMBATANT(index).turn;
        enemy                  = index - BATTLE_PARTY_CHARACTERS_COUNT;
        stats                  = &g_BattleEnemyBattlers[enemy].stats;
        g_Battle.target        = battler_index;
        g_BattleCalcStats[0]   = *stats;
    }
    if (Battle_AddAbilityStat(stat_index & BYTE_MASK) != 0) {
        g_Battle.target        = saved_target;
        g_Battle.target_record = saved_record;
        return 0;
    }
    g_Battle.target        = saved_target;
    g_Battle.target_record = saved_record;
    return 1;
}

/* Tries the stat change of variant effect_mode on the target and queues a 0x48 effect for the
 * current task with that variant, or variant 8 when the change misses. */
/* func_800AEEC8 */
MATCH void Battle_QueueModeEffect(s32 effect_mode, u8 target_slot) {
    u8 mode;
    u8 stat_index;
    u8 slot;
    mode = effect_mode;
    slot = target_slot;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        stat_index = g_BattleStatChangeStats[effect_mode & 3];
        slot       = target_slot + 3;
    } else {
        stat_index = g_BattleStatChangeStats[effect_mode & 3];
    }
    if ((u8)Battle_TryStatChange(stat_index, slot) == 0) {
        mode = 8;
    }
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x48);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].pick.vars    = mode;
    g_BattleEffects[slot].arg.count    = 1;
    g_BattleEffects[slot].timer        = 0;
}

/* Party scripts depend on facing. Only enemy scripts receive the payload. */
/* func_800AEF98 */
MATCH void Battle_SelectActiveBattlerScript(s32 step, s32 payload) {
    PartyMember* work;
    void*        saved;
    u32          type;

    work  = g_BattleEffectBattler;
    saved = SELF(void);
    type  = g_Battle.active_battler;
    SELF_SET(work);
    if (type < 3u) {
        u32 facing = work->facing;

        Script_Select(step + facing);
    } else {
        Battle_RequestScriptAsEnemyActor(type, payload & BYTE_MASK);
    }
    SELF_SET(saved);
}

/* func_800AF014 */
MATCH static void Battle_DrawScreenGradient(void) {
    POLY_G4* prim;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    if (g_BattleEffectBattler->facing & 0x1) {
        setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT() - 1, 0, HOOK_VIEWPORT_LEFT(), 239,
               HOOK_VIEWPORT_RIGHT() - 1, 239);
    } else {
        prim->x2 = HOOK_VIEWPORT_RIGHT() - 1;
        prim->y1 = 0;
        setXY0(prim, HOOK_VIEWPORT_RIGHT() - 1, 0);
        prim->x3 = HOOK_VIEWPORT_LEFT();
        prim->x1 = HOOK_VIEWPORT_LEFT();
        prim->y3 = 239;
        prim->y2 = 239;
    }
    prim->r3 = 32;
    prim->r0 = 32;
    prim->g3 = 32;
    prim->g0 = 32;
    prim->b3 = 32;
    prim->b0 = 32;
    prim->r2 = GFX_COLOR_NEUTRAL;
    prim->r1 = GFX_COLOR_NEUTRAL;
    prim->g2 = GFX_COLOR_NEUTRAL;
    prim->g1 = GFX_COLOR_NEUTRAL;
    prim->b2 = GFX_COLOR_NEUTRAL;
    prim->b1 = GFX_COLOR_NEUTRAL;
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}

/* Depth-sorts and links `count` primitives of `size` bytes into the battle cell at `(pos_x, pos_y)` with layer bias `seed`, or rolls back `g_GfxPrimCursor` when out of cell or arena bounds. */
/* func_800AF0F8 */
MATCH void Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed) {
    u8*    cursor;
    u8*    next;
    P_TAG* packet;
    u8*    address;
    u8*    limit;
    u32    addend;
    u32    adjust;
    u32    stride;
    u32    claim;
    u32    entry;
    u32    best;
    u32    cell;
    u32    total;
    u32    buffer;
    s32    tile_x;
    s32    tile_y;
    u32    frac_x;

    tile_x = FIX_INT(pos_x) - g_AreaTileOriginX;
    frac_x = pos_x & HALF_MASK;
    /* FAKE: keeps tile_x ahead of tile_y without raising its ref count above seed; pure C best 4 rows. */
    FAKE_BARRIER();
    tile_y = FIX_INT(pos_y) - g_AreaTileOriginY;
    if (frac_x) {
        tile_y += 1;
    }
    cell = tile_x;
    cell += tile_y;
    addend = seed & BYTE_MASK;
    if (pos_y & HALF_MASK) {
        adjust = addend + 1;
        total  = cell + adjust;
    } else {
        total = cell + addend;
    }
    if ((u32)total >= 0x38) {
        g_GfxPrimCursor -= size * count;
    } else {
        stride = size & BYTE_MASK;
        cursor = g_GfxPrimCursor;
        buffer = g_GfxBufferIndex;
        limit  = MEM_PTR(u8, buffer * 0x9000 + PRIM_ARENA_BASE);
        next   = cursor + stride;
        if (next < limit) {
            for (claim = 0; claim < (count & BYTE_MASK); claim++) {
                best = 0;
                for (entry = 0; entry < (count & BYTE_MASK); entry++) {
                    if (values[best] < values[entry]) {
                        best = entry;
                    }
                }
                if (values[best] != 0) {
                    values[best] = 0;
                    address      = base + best * (size & BYTE_MASK);
                    packet       = g_AreaCellPacketLists[total][buffer + 4].tail;
                    setaddr(packet, address);
                    g_AreaCellPacketLists[total][buffer + 4].tail = (P_TAG*)address;
                }
            }
        } else {
            g_GfxPrimCursor -= count * stride;
        }
    }
}

/* func_800AF2B4 */
MATCH void Battle_MoveRangeToward(BattleRange* target, s32 step) {
    BattleRange* work;
    BattleRange* store;
    s16          out[BATTLE_SVECTOR_HALFWORD_COUNT];
    s32          vec[BATTLE_RANGE_VECTOR_WORDS];
    s32          amount;

    work   = SELF(BattleRange);
    vec[0] = (target->range_x - work->range_x) >> 9;
    vec[1] = (target->range_y - work->range_y) >> 9;
    vec[2] = ((s16)target->z_span - (s16)work->z_span) >> 1;
    VectorNormalS((VECTOR*)vec, (SVECTOR*)out);
    amount = (s16)step;
    store  = SELF(BattleRange);
    store->range_x += (out[0] * amount) >> 3;
    store->range_y += (out[1] * amount) >> 3;
    store->z_span += (out[2] * amount) >> 11;
}

/* func_800AF3A0 */
MATCH void Battle_StepRangeToward(VECTOR pos, s16 step) {
    BattleRange* work;
    BattleRange* store;
    SVECTOR      normal;
    s32          vec[BATTLE_AXIS_COUNT];

    work   = SELF(BattleRange);
    vec[0] = (work->range_x >> 9) - AREA_CELL_ORIGIN;
    vec[1] = (work->range_y >> 9) - AREA_CELL_ORIGIN;
    vec[2] = ((s16)work->z_span) >> 1;
    pos.vx -= vec[0];
    pos.vy -= vec[1];
    pos.vz -= vec[2];
    VectorNormalS(&pos, &normal);

    store = SELF(BattleRange);
    store->range_x += ((normal.vx * step) >> 3);
    store->range_y += ((normal.vy * step) >> 3);
    store->z_span += ((normal.vz * step) >> 11);
}

/* func_800AF4A0 */
MATCH s32 Battle_StepRangeTowardOffset(BattleRange* target, s32 step, s32 angle_offset) {
    BattleRange* work;
    s32          angle;

    work  = SELF(BattleRange);
    angle = (ratan2(target->range_y - work->range_y, target->range_x - work->range_x) + angle_offset) & ANGLE_MASK;
    SELF(BattleRange)->range_x += FIXED_MUL(rcos(angle), step);
    SELF(BattleRange)->range_y += FIXED_MUL(rsin(angle), step);
    return angle;
}

/* func_800AF550 */
MATCH static s32 Battle_RangeStepToward(s32 target_x, s32 target_y, s32 step, s32 angle_offset) {
    BattleRange* work;
    s32          angle;

    work  = SELF(BattleRange);
    angle = ratan2(target_y - work->range_y, target_x - work->range_x) + angle_offset;
    angle &= ANGLE_MASK;
    /* The scratchpad cell is re-read for each step: the GTE calls can replace
     * the work pointer, so retail reloads it per access. */
    SELF(BattleRange)->range_x += FIXED_MUL(rcos(angle), step);
    SELF(BattleRange)->range_y += FIXED_MUL(rsin(angle), step);
    return angle;
}

/* func_800AF5FC */
MATCH s32 Battle_IsInRangeDepth(BattleRange* target, u32 extent) {
    BattleRange* work;
    u32          half_value;
    u32          span;
    u32          first;
    u32          second;

    work       = SELF(BattleRange);
    span       = (work->z_span + (extent >> 9)) - target->z_span;
    half_value = extent >> 1;
    first      = work->range_x + half_value - target->range_x;
    second     = work->range_y + half_value - target->range_y;
    if (extent >= first && extent >= second && (extent >> 8) >= (span & HALF_MASK)) {
        return 1;
    }
    return 0;
}

/* func_800AF66C */
MATCH u32 Battle_IsInRange(BattleRange* range, u32 extent) {
    u32          half_value;
    BattleRange* work;
    u32          first;
    u32          second;

    half_value = extent >> 1;
    work       = SELF(BattleRange);
    first      = work->range_x + half_value - range->range_x;
    second     = work->range_y + half_value - range->range_y;
    if (extent >= first && extent >= second)
        return 1;
    return 0;
}

/* func_800AF6B8 */
MATCH u32 Battle_IsPointInRangeDepth(u32 axis_34_bound, u32 axis_38_bound, s32 packed_span, u32 extent) {
    BattleRange* work;
    u32          half_value;
    u32          span;
    u32          first;
    u32          second;

    work       = SELF(BattleRange);
    span       = (work->z_span + (extent >> 9)) - (packed_span >> 16);
    half_value = extent >> 1;
    first      = work->range_x + half_value - axis_34_bound;
    second     = work->range_y + half_value - axis_38_bound;
    if (extent >= first && extent >= second && (extent >> 8) >= (span & HALF_MASK)) {
        return 1;
    }
    return 0;
}

/* func_800AF720 */
MATCH u32 Battle_IsPointInRange(u32 start, u32 end, u32 value) {
    BattleRange* work;
    u32          half_value;
    u32          first;
    u32          second;

    half_value = value >> 1;
    work       = SELF(BattleRange);
    first      = work->range_x + half_value - start;
    second     = work->range_y + half_value - end;
    if (value >= first && value >= second) {
        return 1;
    }
    return 0;
}

/* func_800AF764 */
MATCH void Battle_ProjectRange(void) {
    SVECTOR      vec;
    s32          flags[BATTLE_GTE_FLAG_COUNT];
    TILE_1*      prim;
    BattleRange* work;
    BattleRange* store;

    work   = SELF(BattleRange);
    vec.vx = (work->range_x >> 9) - AREA_CELL_ORIGIN;
    prim   = GFX_CURSOR(TILE_1);
    vec.vy = (work->range_y >> 9) - AREA_CELL_ORIGIN;
    vec.vz = -((s16)work->z_span / 2);
    SetTile1(prim);
    RotTransPers(&vec, (s32*)&prim->x0, &flags[0], &flags[1]);
    store           = SELF(BattleRange);
    store->screen_x = prim->x0;
    store->screen_y = prim->y0;
}

/* func_800AF814 */
MATCH void Battle_FadePoisonedBattler(u32 battler_index) {
    u8  index;
    u32 record_offset;

    index = battler_index & BYTE_MASK;
    if (Battle_SlotIsBlocked(index) & BYTE_MASK) {
        return;
    }
    if (index < 3) {
        record_offset = index * sizeof(PartyMember);
        if (!HAS_STATUS(g_Game.members[index], STATUS_POISONED)) {
            return;
        }
        GFX_PaletteAllocFade(&g_Game.members[index], -6, -0xA, 0, 0);
    } else {
        record_offset = (index - 3) * sizeof(EnemyBattler);
        if ((ENEMY_COMBATANT(index).status & STATUS_POISONED) == 0) {
            return;
        }
        GFX_PaletteAllocFade(&ENEMY_COMBATANT(index), -6, -0xA, 0, 0);
    }
}

/* func_800AF8F0 */
MATCH void Battle_SetCellPaletteStp(PartyMember* member) {
    PaletteOwner* record = PALETTE_OWNER(member);
    u8            index;
    u32           quotient;
    u32           remainder;
    u8            base;
    u32           product;
    u32           dividend;
    u32           divisor;
    u32           i;
    u8*           clut;

    index     = record->palette_type;
    dividend  = record->saved_byte;
    divisor   = s_BattleCellRowDivisor[index];
    quotient  = dividend / divisor;
    remainder = dividend % divisor;
    base      = quotient;
    product   = s_BattleCellRowScale[index] * remainder;
    if (record->flags & 0x4) {
        base = quotient + 0x10;
    }
    for (i = 1; i < (s_BattleCellRowCount[record->palette_type] << 4); i++) {
        clut = (u8*)g_GraphicsPaletteDest + ((base & BYTE_MASK) << 9);
        *(u16*)(clut + ((product & BYTE_MASK) + i) * 2) |= PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
}

/* func_800AF9D4 */
MATCH static void Battle_ClearCellPaletteStp(PaletteOwner* record) {
    u8  index;
    u32 quotient;
    u32 remainder;
    u8  base;
    u32 product;
    u32 dividend;
    u32 divisor;
    u32 i;
    u8* clut;

    index     = record->palette_type;
    dividend  = record->saved_byte;
    divisor   = s_BattleCellRowDivisor[index];
    quotient  = dividend / divisor;
    remainder = dividend % divisor;
    base      = quotient;
    product   = s_BattleCellRowScale[index] * remainder;
    if (record->flags & 0x4) {
        base = quotient + 0x10;
    }
    for (i = 1; i < (s_BattleCellRowCount[record->palette_type] << 4); i++) {
        clut = (u8*)g_GraphicsPaletteDest + ((base & BYTE_MASK) << 9);
        *(u16*)(clut + ((product & BYTE_MASK) + i) * 2) &= ~PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
}

/* func_800AFAB8 */
MATCH void Battle_ClearCellPaletteEntry(void* owner) {
    PaletteOwner* record = PALETTE_OWNER(owner);
    u8            slot;
    /* FAKE: retail keeps the frame index in v1. */
    FAKE_REG(u32, index, "v1");
    /* FAKE: retail keeps the divisor in v0. */
    FAKE_REG(u32, divisor, "v0");
    /* FAKE: retail keeps the quotient in a3. */
    FAKE_REG(u32, quotient, "a3");
    u8            flags;
    u8            scale;
    u32           remainder;
    u32           row;
    s32           product;
    volatile u16* clut;

    slot      = record->palette_type;
    index     = record->saved_byte;
    divisor   = s_BattleCellRowDivisor[slot];
    quotient  = index / divisor;
    remainder = index % divisor;
    flags     = record->flags;
    scale     = s_BattleCellRowScale[slot];
    product   = scale * remainder;
    row       = quotient;
    if (flags & 0x4) {
        row = quotient + 0x10;
    }
    clut                               = g_GraphicsPaletteDest + ((row & BYTE_MASK) << 8);
    clut[(product & BYTE_MASK) + 0x1F] = 0;
    g_GfxPalettePending                = 1;
}

/* func_800AFB48 */
MATCH u32 Battle_CopyCellPalette(PartyMember* battler) {
    u8  index;
    u32 quotient;
    u32 remainder;
    u8  base;
    u32 product;
    u32 dividend;
    u32 divisor;
    u32 i;
    u8* clut;

    index     = battler->palette_8bit;
    dividend  = battler->clut_select;
    divisor   = s_BattleCellRowDivisor[index];
    quotient  = dividend / divisor;
    remainder = dividend % divisor;
    base      = quotient;
    product   = s_BattleCellRowScale[index] * remainder;
    if (battler->active_flags & 0x4) {
        base = quotient + 0x10;
    }
    for (i = 0; i < (s_BattleCellRowCount[battler->palette_8bit] << 4); i++) {
        clut                                          = (u8*)g_GraphicsPaletteDest + ((base & BYTE_MASK) << 9);
        g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][i] = *(u16*)(clut + ((product & BYTE_MASK) + i) * 2);
    }
    g_GfxPalettePending = 1;
    return (s_BattleCellRowDivisor[battler->palette_8bit] * 2) & 0xFE;
}

/* func_800AFC54 */
MATCH void Battle_CopyPalette(void) {
    u32        i;
    u16*       dest;
    const u16* src;

    i    = 0u;
    dest = g_AreaPaletteCopy[2];
    src  = g_AreaPaletteArena[2];
    do {
        *dest++ = *src++;
        i++;
    } while (i < 256u);
    g_GfxPalettePending = 1u;
}

/* publishes the active battler's work record for the pending-action update: local battlers (type under 3)
 * take their 0x140-byte record and queue the two effect bytes; enemy battlers queue the base halfword, or hand the
 * record's byte (doubled, tagged 0x600) to the selection-voice step.
 */
/* func_800AFC98 */
MATCH void Battle_PlayActiveBattlerSE(s32 effect_0, s32 effect_1) {
    u32 type;

    u8  sel;
    s32 test;
    u16 other;

    type  = g_Battle.active_battler;
    sel   = effect_0;
    other = effect_1;
    if (type < 3u) {
        g_GameState = &g_Game.members[type];
        test        = sel & BYTE_MASK;
        if (test != 0) {
            Battle_PlayEffectSE((effect_0 + 1) & BYTE_MASK);
        }
        if ((u8)other != 0u) {
            Battle_PlayEffectSE((u8)other);
        }
    } else if (BATTLE_IS_SCRIPTED()) {
        Battle_PlayEnemySE(*ENEMY_COMBATANT(type).sound_ids);
    } else {
        SND_SEQueueSelection((ENEMY_COMBATANT(type).type * 2u) | 0x600u);
    }
}

/* Averages the x, y and vertical span of the living battlers (the enemies in
 * the enemy-side mask, otherwise the three party slots) into the camera work
 * record. */
/* func_800AFD9C */
MATCH void Battle_CenterCamera(void) {
    s32          i;
    s32          count;
    s32          sum_x;
    s32          sum_y;
    s32          sum_span;
    u8           flags;
    PartyMember* work;

    count    = 0;
    sum_span = 0;
    sum_y    = 0;
    sum_x    = 0;
    flags    = g_Battle.target_selector;
    if ((flags & BATTLE_TARGET_BOTH_SIDES) != BATTLE_TARGET_BOTH_SIDES) {
        if (flags & BATTLE_TARGET_ENEMY_SIDE) {
            for (i = 0; i < ENCOUNTER_ENEMY_COUNT; i++) {
                if (Battle_SlotIsBlocked((i + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK) == 0) {
                    count++;
                    sum_x += g_BattleEnemyBattlers[i].pos.x.fixed >> 9;
                    sum_y += g_BattleEnemyBattlers[i].pos.y.fixed >> 9;
                    sum_span += COORD_INT(g_BattleEnemyBattlers[i].pos.z);
                }
            }
        } else {
            for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                if (Battle_SlotIsBlocked(i & BYTE_MASK) == 0) {
                    count++;
                    sum_x += g_Game.members[i].pos.x.fixed >> 9;
                    sum_y += g_Game.members[i].pos.y.fixed >> 9;
                    sum_span += COORD_INT(g_Game.members[i].pos.z);
                }
            }
        }
        work                   = SELF(PartyMember);
        work->pos.x.fixed      = Seam_SafeDiv(sum_x, count) << 9;
        work->pos.y.fixed      = Seam_SafeDiv(sum_y, count) << 9;
        COORD_INT(work->pos.z) = Seam_SafeDiv(sum_span, count);
    }
}

/* func_800AFF98 */
MATCH u8 Battle_SelectStepRule(void) {
    BATTLE_BATTLER_STEP_RULE(g_BattleDragonStepRules, g_BattlePlayerStepRules, (&ENCOUNTER_ENEMIES[0].script_args[2]));
}

/* D_800B6C28 */
u8 s_BattleCellRowCount[BATTLE_CELL_PALETTE_TYPE_COUNT]   = {0x01, 0x10, 0x02, 0x04, 0x08, 0x00, 0x00, 0x00};
/* D_800B6C30 */
u8 s_BattleCellRowDivisor[BATTLE_CELL_PALETTE_TYPE_COUNT] = {0x10, 0x01, 0x08, 0x04, 0x02, 0x00, 0x00, 0x00};
/* D_800B6C38 */
u8 s_BattleCellRowScale[BATTLE_CELL_PALETTE_TYPE_COUNT]   = {0x10, 0x00, 0x20, 0x40, 0x80, 0x00, 0x00, 0x00};
/* D_800B6C40 */
u8 g_BattlePlayerStepRules[BATTLE_PLAYER_STEP_RULE_COUNT] = {0x0D, 0x26, 0x19, 0x0A, 0x0A, 0x04,
                                                             0x23, 0x12, 0x0B, 0x0A, 0x20, 0x00};
/* D_800B6C4C */
u8 g_BattleDragonStepRules[BATTLE_DRAGON_STEP_RULE_COUNT] = {0x21, 0x16, 0x10, 0x2A, 0x12, 0x16, 0x21, 0x12, 0x12, 0x21,
                                                             0x00, 0x08, 0x10, 0x2A, 0x11, 0x0D, 0x0D, 0x11, 0x11, 0x00,
                                                             0x00, 0x0F, 0x0F, 0x0C, 0x0C, 0x00, 0x00, 0x00};
