/* magic102: one source file; the bytes show no boundary inside this image. */
#include "magic102_03.h"
#include "platform/platform.h"
#include "hooks/viewport.h"

#include "overlays/bmagic/shared/BMagic_UpdateStepHandlers.inc.c"

#define BMAGIC_MAGIC102_PAD_02_BYTES    4
#define BMAGIC_MAGIC102_THRESHOLD_COUNT 2
#define BMAGIC_MAGIC102_PAD_00_BYTES    8

/* func_801F0ADC */
static s32 BMagic_QuakeSampleWave(s32 x, s32 y);

/* The effect's start: the caster's facing picks the target cell. */
/* func_801EEC80 */
MATCH void BMagic_QuakeStart(void) {
    ScenePart* part;
    ScenePart* end;
    u16*       run;
    s32        i;
    s32        j;
    u16        cell;
    s32        offset;

    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            g_BMagicQuakeFacing = g_BattleActiveActor->facing ^ 2;
        } else {
            g_BMagicQuakeFacing = g_BattleActiveActor->facing;
        }
    } else {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            g_BMagicQuakeFacing = g_BattleActiveActor->facing;
        } else {
            g_BMagicQuakeFacing = g_BattleActiveActor->facing ^ 2;
        }
    }
    offset                         = g_BMagicQuakeFacing * 2;
    g_BMagicQuakeOriginX           = COORD_INT(g_AreaScrollTargetCoordX) + g_BMagicQuakeOriginOffsets[offset];
    g_BMagicQuakeOriginY           = COORD_INT(g_AreaScrollTargetCoordY) + g_BMagicQuakeOriginOffsets[offset + 1];
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (g_Game.members[i].header.flags) {
            g_BMagicQuakePartyHeightOffsets[i] =
                COORD_INT(g_Game.members[i].pos.z) -
                Area_HeightSample(g_BattleEffects[i].pos.x.fixed, g_BattleEffects[i].pos.y.fixed);
        }
    }
    for (i = 0; i < 8; i++) {
        if (!(Battle_SlotIsBlocked((u8)(i + 3)) & BYTE_MASK)) {
            g_BMagicQuakeEnemyHeightOffsets[i] =
                COORD_INT(g_BattleEnemyBattlers[i].pos.z) -
                Area_HeightSample(g_BattleEffects[i + 3].pos.x.fixed, g_BattleEffects[i + 3].pos.y.fixed);
            g_BMagicQuakeEnemyFloorZ[i] = COORD_INT(g_BattleEnemyBattlers[i].pos.z);
        }
    }
    for (i = 0; i < ACTOR_COUNT; i++) {
        if (g_Actors[i].header.flags) {
            g_BMagicQuakeActorHeightOffsets[i] =
                COORD_INT(g_Actors[i].pos.z) - Area_HeightSample(g_Actors[i].pos.x.fixed, g_Actors[i].pos.y.fixed);
        }
    }
    for (i = 0; i < PARTY_ACTOR_COUNT; i++) {
        if (g_PartyActors[i].header.flags) {
            g_BMagicQuakePartyActorHeightOffsets[i] =
                COORD_INT(g_PartyActors[i].pos.z) -
                Area_HeightSample(g_PartyActors[i].pos.x.fixed, g_PartyActors[i].pos.y.fixed);
        }
    }
    for (i = 0; i < ACTOR_SLOT_COUNT; i++) {
        if (g_SpawnedActors[i].header.flags && g_SpawnedActors[i].type == 0x17) {
            g_BMagicQuakeSpawnedHeightOffsets[i] =
                COORD_INT(g_SpawnedActors[i].pos.z) -
                Area_HeightSample(g_SpawnedActors[i].pos.x.fixed, g_SpawnedActors[i].pos.y.fixed);
        }
    }
    for (i = 0; i < AREA_CELL_GRID_ROWS; i++) {
        for (j = 0; j < AREA_CELL_GRID_COLS; j++) {
            cell = g_AreaCellGrid[i][j];
            if (cell == 0) {
                continue;
            }
            part = (ScenePart*)(AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4 + cell * 4);
            run  = (u16*)part - 1;
            end  = (ScenePart*)((u8*)part + (*run * 4 - 4));
            while (part != end) {
                if (PART_COMMAND(part->raw) == 0x00) {
                    part->raw = PART_COMMAND_SET(part->raw, 0x28);
                }
                if (PART_COMMAND(part->raw) == 0x21) {
                    part->raw = PART_COMMAND_SET(part->raw, 0x29);
                }
                if (PART_COMMAND(part->raw) == 0x22) {
                    part->raw = PART_COMMAND_SET(part->raw, 0x2A);
                }
                if (PART_COMMAND(part->raw) == 0x27) {
                    part->raw = PART_COMMAND_SET(part->raw, 0x2B);
                }
                part += part->head.count;
            }
        }
    }
    for (i = 0; i < 17; i++) {
        for (j = 14; j >= 0; j--) {
            g_BMagicQuakeWaveHeight[i][j] = 0;
        }
    }
    switch (g_Battle.encounter) {
        case BATTLE_ENC_GAZER:
        case BATTLE_ENC_GAIST:
        case BATTLE_ENC_SAMPLE_9:
        case BATTLE_ENC_DRAGON_LORD:
            g_BMagicQuakeClampEnemyFloor = 1;
            break;
        default:
            g_BMagicQuakeClampEnemyFloor = 0;
            break;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->header.mode += 1;
}

/* Counts this effect's steps; at the tick limit it re-arms the counter. */
/* func_801EF218 */
MATCH void BMagic_QuakeRumble(void) {
    PartyMember* work;
    u8           tick;

    work            = SELF(PartyMember);
    tick            = work->arg.count + EFFECT_TICK_INCREMENT;
    work->arg.count = tick;
    if (tick >= EFFECT_TICK_LIMIT) {
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.mode += 1;
    }
    g_AreaCameraOffsetY      = (((g_FrameCount & 0x1) * 2) - 1) * (SELF(PartyMember)->arg.count >> 1);
    g_AreaCameraRefreshCount = 2;
}

/* Rolls a sine wave over the ground. */
/* func_801EF2B8 */
MATCH void BMagic_QuakeHeave(void) {
    s32 i;
    s32 j;
    s32 rise;
    s32 fall;

    for (i = 0; i < 16; i++) {
        rise = (rsin(((SELF(PartyMember)->arg.count << 7) + (i << 8)) & ANGLE_MASK) >> 8) -
               (rsin((((SELF(PartyMember)->arg.count - 1) * 128) + (i << 8)) & ANGLE_MASK) >> 8);
        fall = (rsin(((SELF(PartyMember)->arg.count << 7) + ((i + 1) << 8)) & ANGLE_MASK) >> 8) -
               (rsin((((SELF(PartyMember)->arg.count - 1) * 128) + ((i + 1) << 8)) & ANGLE_MASK) >> 8);
        if (i == 0) {
            rise = 0;
        }
        if (i == 15) {
            fall = 0;
        }
        for (j = 0; j < 14; j++) {
            if (g_BMagicQuakeFacing & 1) {
                if (g_BMagicQuakeOriginY + j < 0 || g_BMagicQuakeOriginY + j >= g_AreaMapBundle.height ||
                    g_BMagicQuakeOriginX + i < 0 || g_BMagicQuakeOriginX + i >= MAP_BUNDLE_WIDTH) {
                    continue;
                }
                MAP_CELL_CORNER(g_BMagicQuakeOriginY + j, g_BMagicQuakeOriginX + i, 0) +=
                    rise / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j];
                MAP_CELL_CORNER(g_BMagicQuakeOriginY + j, g_BMagicQuakeOriginX + i, 2) +=
                    rise / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j + 1];
                MAP_CELL_CORNER(g_BMagicQuakeOriginY + j, g_BMagicQuakeOriginX + i, 1) +=
                    fall / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j];
                MAP_CELL_CORNER(g_BMagicQuakeOriginY + j, g_BMagicQuakeOriginX + i, 3) +=
                    fall / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j + 1];
            } else {
                if (g_BMagicQuakeOriginY + i < 0 || g_BMagicQuakeOriginY + i >= g_AreaMapBundle.height ||
                    g_BMagicQuakeOriginX + j < 0 || g_BMagicQuakeOriginX + j >= MAP_BUNDLE_WIDTH) {
                    continue;
                }
                MAP_CELL_CORNER(g_BMagicQuakeOriginY + i, g_BMagicQuakeOriginX + j, 0) +=
                    rise / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j];
                MAP_CELL_CORNER(g_BMagicQuakeOriginY + i, g_BMagicQuakeOriginX + j, 1) +=
                    rise / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j + 1];
                MAP_CELL_CORNER(g_BMagicQuakeOriginY + i, g_BMagicQuakeOriginX + j, 2) +=
                    fall / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j];
                MAP_CELL_CORNER(g_BMagicQuakeOriginY + i, g_BMagicQuakeOriginX + j, 3) +=
                    fall / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j + 1];
            }
            g_BMagicQuakePrevWaveHeight[i][j] = g_BMagicQuakeWaveHeight[i][j];
            g_BMagicQuakeWaveHeight[i][j] += rise / g_BMagicQuakeRiseDivisors[g_BMagicQuakeFacing >> 1][j];
        }
    }
    if (g_Battle.target_selector & BATTLE_TARGET_PARTY_SIDE) {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if (g_Game.members[i].header.flags) {
                COORD_INT(g_Game.members[i].pos.z) =
                    g_BMagicQuakePartyHeightOffsets[i] +
                    Area_HeightSample(g_BattleEffects[i].pos.x.fixed, g_BattleEffects[i].pos.y.fixed);
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (!(Battle_SlotIsBlocked((u8)(i + 3)) & BYTE_MASK)) {
                if (g_BMagicQuakeClampEnemyFloor &&
                    g_BMagicQuakeEnemyFloorZ[i] >
                        Area_HeightSample(g_BattleEffects[i + 3].pos.x.fixed, g_BattleEffects[i + 3].pos.y.fixed)) {
                    COORD_INT(g_BattleEnemyBattlers[i].pos.z) = g_BMagicQuakeEnemyFloorZ[i];
                } else {
                    COORD_INT(g_BattleEnemyBattlers[i].pos.z) =
                        g_BMagicQuakeEnemyHeightOffsets[i] +
                        Area_HeightSample(g_BattleEffects[i + 3].pos.x.fixed, g_BattleEffects[i + 3].pos.y.fixed);
                }
            }
        }
    }
    for (i = 0; i < ACTOR_COUNT; i++) {
        if (g_Actors[i].header.flags) {
            COORD_INT(g_Actors[i].pos.z) = g_BMagicQuakeActorHeightOffsets[i] +
                                           Area_HeightSample(g_Actors[i].pos.x.fixed, g_Actors[i].pos.y.fixed);
        }
    }
    for (i = 0; i < PARTY_ACTOR_COUNT; i++) {
        if (g_PartyActors[i].header.flags) {
            COORD_INT(g_PartyActors[i].pos.z) =
                g_BMagicQuakePartyActorHeightOffsets[i] +
                Area_HeightSample(g_PartyActors[i].pos.x.fixed, g_PartyActors[i].pos.y.fixed);
        }
    }
    for (i = 0; i < ACTOR_SLOT_COUNT; i++) {
        if (g_SpawnedActors[i].header.flags && g_SpawnedActors[i].type == 0x17) {
            COORD_INT(g_SpawnedActors[i].pos.z) =
                g_BMagicQuakeSpawnedHeightOffsets[i] +
                Area_HeightSample(g_SpawnedActors[i].pos.x.fixed, g_SpawnedActors[i].pos.y.fixed);
        }
    }
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = (((g_FrameCount & 1) * 2) - 1) * 8;
    SELF(PartyMember)->arg.count++;
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 14; j++) {
            if (g_BMagicQuakeWaveHeight[i][j] != 0) {
                return;
            }
        }
    }
    if (SELF(PartyMember)->arg.count >= 0x5B) {
        SELF(PartyMember)->header.mode++;
    }
}

/* The effect's end: the cells around the target get back the commands the start replaced with 0x28..0x2B. */
/* func_801EFD7C */
MATCH void BMagic_QuakeEnd(void) {
    ScenePart* part;
    ScenePart* end;
    u16*       run;
    s32        i;
    s32        j;
    u16        cell;

    for (i = 0; i < AREA_CELL_GRID_ROWS; i++) {
        for (j = 0; j < AREA_CELL_GRID_COLS; j++) {
            cell = g_AreaCellGrid[i][j];
            if (cell == 0) {
                continue;
            }
            part = (ScenePart*)(AREA_MAP_BYTES + g_AreaMapBundle.cell_record_offset * 4 + cell * 4);
            run  = (u16*)part - 1;
            end  = (ScenePart*)((u8*)part + (*run * 4 - 4));
            while (part != end) {
                if (PART_COMMAND(part->raw) == 0x28) {
                    part->raw = PART_COMMAND_SET(part->raw, 0x00);
                }
                if (PART_COMMAND(part->raw) == 0x29) {
                    part->raw = PART_COMMAND_SET(part->raw, 0x21);
                }
                if (PART_COMMAND(part->raw) == 0x2A) {
                    part->raw = PART_COMMAND_SET(part->raw, 0x22);
                }
                if (PART_COMMAND(part->raw) == 0x2B) {
                    part->raw = PART_COMMAND_SET(part->raw, 0x27);
                }

                part += part->head.count;
            }
        }
    }
    g_AreaCameraOffsetY = 0;
    Battle_MarkDamaged(g_Battle.target_selector);
    g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
    Effect_Reset();
    g_AreaCameraRefreshCount = 2;
}

/* Draws the textured quads of the five-record parts at parts like the resident Area_DrawPartQuads. */
/* func_801EFEFC */
MATCH void BMagic_QuakeDrawTile(ScenePart* parts, s32 shift_x, s32 shift_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT] PORT(= {0});
    ScenePart* p;
    POLY_FT4*  prim;
    s32        i;
    s32        n;
    u32        mask;
    u8         ot;

    if ((Area_TestCondition(parts->head.id) << 24) == 0) {
        return;
    }
    shift_x = (shift_x - 0x80) * 128;
    shift_y = (shift_y - 0x80) * 128;
    BMagic_QuakeSampleWave(shift_x - 0x80, shift_y);
    for (n = 1; n != parts->head.count; n += 5) {
        setVector(&verts[0], shift_x + parts[n].vertex.x * 2, shift_y + parts[n].vertex.y * 2,
                  BMagic_QuakeSampleWave(verts[0].vx, verts[0].vy) + parts[n].raw);
        gte_ldv0(&verts[0]);
        gte_rtps();
        p    = &parts[n];
        prim = GFX_CURSOR(POLY_FT4);
        gte_stsxy2(&prim->x0);
        if (DECOMP_WS_PART_VISIBLE_X(prim->x0, 0x63, 0x207U) && (u16)(prim->y0 + 0x95) < 0x1C1U) {
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            for (i = 1; i < 4; i++) {
                verts[i].vx = shift_x + p[i].vertex.x * 2;
                verts[i].vy = shift_y + p[i].vertex.y * 2;
                verts[i].vz = BMagic_QuakeSampleWave(verts[i].vx, verts[i].vy) + p[i].raw;
            }
            gte_ldv3c(&verts[1]);
            Area_ApplyTileToQuad(parts[n + 4].raw, prim, 1);
            gte_rtpt();
            if (parts[n + 4].raw & 0x4000) {
                /* Per-arm: keeps the constant's load inside the loop. */
                mask = 1 << 30;
                ot   = 4;
                if (parts[n + 4].raw & mask) {
                    ot = 7;
                }
            } else {
                mask = 1 << 30;
                ot   = 6;
                if (!(parts[n + 4].raw & mask)) {
                    ot = g_AreaDrawMode;
                }
            }
            GFX_AddPrim(ot, sizeof(POLY_FT4));
            gte_stsxy3(&prim->x1, &prim->x2, &prim->x3);
        }
    }
}

/* Draws one Gouraud-shaded quadrangle per eight-word part in the list at parts. */
/* func_801F016C */
MATCH void Effect_DrawShadedQuads(ScenePart* parts, s32 shift_x, s32 shift_y) {
    SVECTOR    verts[QUAD_VERTEX_COUNT];
    s32        flag;
    s32        p;
    ScenePart* rec;
    POLY_G4*   prim;
    s32        n;
    s32        i;
    s32        mode;

    if ((Area_TestCondition(parts->head.id) << 24) == 0) {
        return;
    }
    shift_x = (shift_x - 0x80) * 128;
    shift_y = (shift_y - 0x80) * 128;
    BMagic_QuakeSampleWave(shift_x - 0x80, shift_y);
    n = 1;
    if (parts->head.count != 1) {
        rec = &parts[1];
        do {
            mode = getTPage(TPAGE_DEPTH_8BIT, rec[4].color.tpage, 320, 256);
            /* Written out: GFX_AddDitheredDrawMode moves the g_AreaDrawMode load. */
            GFX_ADD_DITHERED_DRAW_MODE(g_AreaDrawMode, mode);
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            for (i = 0; i < 4; i++, rec++, n++) {
                verts[i].vx = shift_x + parts[n].vertex.x * 2;
                verts[i].vy = shift_y + parts[n].vertex.y * 2;
                verts[i].vz = BMagic_QuakeSampleWave(verts[i].vx, verts[i].vy) + parts[n].raw;
            }
            RotTransPers4(&verts[1], &verts[2], &verts[3], &verts[0], (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          (s32*)&prim->x0, &p, &flag);
            SetSemiTrans(prim, (rec[0].raw >> 31));
            setRGB0(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB1(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB2(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            setRGB3(prim, (rec[0].raw >> 16), (rec[0].raw >> 8), rec[0].raw);
            rec++;
            n += 4;
            GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_G4));
        } while (n != parts->head.count);
    }
    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(g_AreaDrawMode, mode);
}

/* func_801F0488 */
MATCH void BMagic_QuakeMapCellDrawSpinQuads(ScenePart* part_list, s32 x, s32 y) {
    SVECTOR   pos;
    SVECTOR   rot;
    SVECTOR   part_rotation;
    SVECTOR   uv[QUAD_VERTEX_COUNT];
    MATRIX    matrix;
    s32       flag;
    s32       p;
    POLY_FT4* prim;
    s32       scale;
    s32       part_word_offset;
    s32       vertex_index;
    u32       packed_uv;
    u32       shifted_uv;
    u32*      part_words;
    SVECTOR*  vertex;
    s32       coordinate;
    s32       signed_coordinate;

    if ((Area_TestCondition(part_list[0].head.id) << 24) == 0) {
        return;
    }
    setVector(&pos, ((x - 0x80) * 128) + part_list[1].vertex.x * 2, ((y - 0x80) * 128) + part_list[1].vertex.y * 2,
              BMagic_QuakeSampleWave(pos.vx, pos.vy) + part_list[1].raw);
    setVector(&rot, (part_list[2].raw >> 0x14 & 0x3FF) * (scale = (g_FrameCount & 0xFFF) * 4),
              (part_list[2].raw >> 0xA & 0x3FF) * scale, (part_list[2].raw & 0x3FF) * scale);
    for (part_word_offset = 3; part_word_offset != (part_list[0].head.count); part_word_offset += 6) {
        PushMatrix();
        setVector(&part_rotation, (rot.vx + (((part_list[part_word_offset].raw) >> 0x12) & 0xFFC)) & ANGLE_MASK,
                  (rot.vy + (((part_list[part_word_offset].raw) >> 8) & 0xFFC)) & ANGLE_MASK,
                  (rot.vz + (((part_list[part_word_offset].raw) & 0x3FF) * 4)) & ANGLE_MASK);
        RotTransMatrix(&pos, matrix, &flag);
        Camera_SetModelMatrix(&part_rotation, &matrix);
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        part_words = ((u32*)part_list) + part_word_offset;
        for (vertex_index = 0; vertex_index < 4; vertex_index++) {
            vertex     = &uv[vertex_index];
            packed_uv  = part_words[1 + vertex_index];
            coordinate = (packed_uv >> 0x14);
            vertex->vx = coordinate;
            if (coordinate & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vx        = signed_coordinate;
            }
            packed_uv  = part_words[1 + vertex_index];
            shifted_uv = packed_uv >> 0xA;
            coordinate = (shifted_uv & 0x3FF);
            vertex->vy = coordinate;
            if (shifted_uv & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vy        = signed_coordinate;
            }
            packed_uv  = part_words[1 + vertex_index];
            coordinate = (packed_uv & 0x3FF);
            vertex->vz = coordinate;
            if (packed_uv & 0x200) {
                signed_coordinate = coordinate | (~0x3FF);
                vertex->vz        = signed_coordinate;
            }
        }

        RotTransPers4(&uv[1], &uv[2], &uv[3], &uv[0], (s32*)(&prim->x1), (s32*)(&prim->x2), (s32*)(&prim->x3),
                      (s32*)(&prim->x0), &p, &flag);
        Area_ApplyTileToQuad(part_list[part_word_offset + 5].raw, prim, 1);
        GFX_AddPrim(g_AreaDrawMode, sizeof(*prim));
        PopMatrix();
    }
}

typedef struct GroundSpriteRecord {
    s16 condition; /* 0x00 */
    u8  pad_02[BMAGIC_MAGIC102_PAD_02_BYTES];
    s8  dy;                                          /* 0x06 */
    s8  dx;                                          /* 0x07 */
    u8  period;                                      /* 0x08 */
    u8  frame_count;                                 /* 0x09 */
    u8  thresholds[BMAGIC_MAGIC102_THRESHOLD_COUNT]; /* 0x0A */
} GroundSpriteRecord;

ASSERT_OFFSET(GroundSpriteRecord, dy, 0x06);
ASSERT_OFFSET(GroundSpriteRecord, dx, 0x07);
ASSERT_SIZE(GroundSpriteRecord, 0x0C);

typedef struct GroundSpriteFrame {
    u8 pad_00[BMAGIC_MAGIC102_PAD_00_BYTES];

    union {
        u32 raw;

        struct {
            s8 x_offset;
            s8 width;
            s8 y_offset;
            s8 height;
        } parts;
    } box; /* 0x08 */

    u32 tile; /* 0x0C */
} GroundSpriteFrame;

ASSERT_OFFSET(GroundSpriteFrame, box, 0x08);
ASSERT_OFFSET(GroundSpriteFrame, tile, 0x0C);
ASSERT_SIZE(GroundSpriteFrame, 0x10);

/* Draws one sprite of a scene record as an FT4 primitive, like the resident Area_SceneDrawSprite, but the sprite stands on the ground. */
/* func_801F0778 */
MATCH void BMagic_QuakeDrawGroundSprite(u8* record, s32 origin_x, s32 origin_y) {
    POLY_FT4*          prim;
    GroundSpriteFrame* frame;
    s32                z;
    s32                i;
    s32                n;
    s32                x;
    s32                y;
    s32                depth;
    s32                flag;

    if ((Area_TestCondition(((GroundSpriteRecord*)record)->condition) << 24) == 0) {
        return;
    }
    setVector(g_ScratchPadVectors, ((origin_x - 0x80) * 128) + ((GroundSpriteRecord*)record)->dx * 2,
              ((origin_y - 0x80) * 128) + ((GroundSpriteRecord*)record)->dy * 2,
              -Area_HeightSample((g_ScratchPadVectors->vx + AREA_CELL_ORIGIN) << 9,
                                 (g_ScratchPadVectors->vy + AREA_CELL_ORIGIN) << 9) /
                  2);
    z = RotTransPers(g_ScratchPadVectors, (s32*)SPAD_SCREEN_U16, &depth, &flag);
    if (DECOMP_WS_SCENE_CULL_X(SPAD_SCREEN_U16[0])) {
        return;
    }
    if (((u32)(SPAD_SCREEN_U16[1] + 0x96) & HALF_MASK) >= 0x1C3) {
        return;
    }
    i = 0;
    if (z == 0) {
        return;
    }
    n = g_FrameCount % record[8];
    while (1) {
        if (n < record[0xA + i]) {
            break;
        }
        i++;
    }
    prim = GFX_CURSOR(POLY_FT4);
    n    = (u32)(record[9] + 5) >> 2;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    /* FAKE: integer address arithmetic keeps the retail add order and reuses the index register. */
    frame    = (GroundSpriteFrame*)((i << 3) + ((n << 2) + (sptr)record));
    x        = SPAD_SCREEN_U16[0] - frame->box.parts.x_offset * 1125 / z;
    prim->x0 = prim->x2 = x;
    x += (s8)(frame->box.raw >> 8) * 1125 / z;
    prim->x1 = prim->x3 = x;
    y                   = SPAD_SCREEN_U16[1] - frame->box.parts.y_offset * 1125 / z;
    prim->y0 = prim->y1 = y;
    y += frame->box.parts.height * 1125 / z;
    prim->y2 = prim->y3 = y;
    Area_ApplyTileToQuad(frame->tile, prim, 1);
    GFX_AddPrim(g_AreaDrawMode, sizeof(POLY_FT4));
}

/* The ground height under world point (x, y), read from the g_BMagicQuakePrevWaveHeight height grid. */
/* func_801F0ADC */
MATCH static s32 BMagic_QuakeSampleWave(s32 x, s32 y) {
    s32 col;
    s32 row;
    /* FAKE: retail reserves 8 unused frame bytes. */
    FAKE_STACK_PADS(u8, 8);

    if (g_BMagicQuakeFacing & 1) {
        col = ((y + 0x4000) >> 6) - g_BMagicQuakeOriginY * 2;
        row = ((x + 0x4000) >> 6) - g_BMagicQuakeOriginX * 2;
    } else {
        col = ((x + 0x4000) >> 6) - g_BMagicQuakeOriginX * 2;
        row = ((y + 0x4000) >> 6) - g_BMagicQuakeOriginY * 2;
    }
    if (((u32)col >= 0x1C) | ((u32)row >= 0x20)) {
        return 0;
    }
    if (((col | row) & 1) == 0) {
        return -((g_BMagicQuakePrevWaveHeight[(row >> 1) + 1][col >> 1] +
                  g_BMagicQuakePrevWaveHeight[row >> 1][(col >> 1) + 1])
                 << 19) >>
               16;
    } else if ((col & 1) && !(row & 1)) {
        return -((g_BMagicQuakePrevWaveHeight[(row >> 1) + 1][(col >> 1) + 1] +
                  g_BMagicQuakePrevWaveHeight[row >> 1][(col >> 1) + 1])
                 << 19) >>
               16;
    } else if (!(col & 1) && (row & 1)) {
        return -((g_BMagicQuakePrevWaveHeight[(row >> 1) + 1][(col >> 1) + 1] +
                  g_BMagicQuakePrevWaveHeight[(row >> 1) + 1][col >> 1])
                 << 19) >>
               16;
    } else {
        return -(g_BMagicQuakePrevWaveHeight[(row >> 1) + 1][(col >> 1) + 1] << 20) >> 16;
    }
}
