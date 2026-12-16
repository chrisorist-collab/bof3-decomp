/* The battle start from the field: encounter turns, party scripts, placement and walk in. */
#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

static void Game_PlaceParty(s32 x, s32 y, u8 type);
static void Game_PlaceLeaderAtAnchor(s32 anchor_x, s32 anchor_y, s32 anchor_index);
static s32  Game_GatherSelectMember(u8 source_row);
static s32  Game_GatherAdvanceMember(void);

/* func_801BEDD0 */
MATCH void Game_BattleQueueEncounterTurns(void) {
    s32 index;
    u8* work;
    s32 count;

    index = 0;
    count = g_PartySize;
    if (count <= index) {
        return;
    }
    work = (u8*)g_Game.members + index * sizeof(PartyMember);
    do {
        SELF_SET(work);
        SELF(Actor)->param.value = Actor_GetTurnStep(s_BattleScrollFacings[g_Battle.scroll_dir]);
        work += sizeof(PartyMember);
        index += 1;
    } while (index < g_Game.party_size);
}

/* func_801BEE5C */
MATCH bool Game_BattleLoadPartyScripts(void) {
    s32          slot;
    s32          off;
    u8           count;
    s32          initial_count;
    s32          phase2_count;
    s32          index;
    s32          type;
    u8           sel;
    s32          scan;
    u16          flags;
    PartyMember* rec;
    u8*          phase2_rec;
    u8*          phase2_base;
    u8*          tbl;
    u8*          base;
    u16*         source;
    u16*         destination;
    s32          neg;
    /* FAKE: unused frame, 24 bytes. */
    FAKE_STACK_PADS(u8, 24);

    slot          = 0;
    initial_count = g_Game.party_size;
    if (initial_count <= 0) {
        goto phase2;
    }
    count = initial_count;
    scan  = 0;
scan_loop:
    if (g_PartyLeaderParam[scan] == 0) {
        slot++;
        scan += sizeof(PartyMember);
        if (slot < count) {
            goto scan_loop;
        }
    }
    if (slot >= g_Game.party_size) {
        goto phase2;
    }
    if (g_Game.party_size == 0) {
        return 0;
    }
    slot = 0;
    off  = 0;
    do {
        rec            = (PartyMember*)((u8*)g_Game.members + off);
        g_Game.current = rec;
        SELF_SET(rec);
        type  = rec->character_index;
        flags = g_SaveData.characters[type].status;
        if ((flags & 0x4000) != 0) {
            Script_Stage(rec->script_record, 0, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0xA00);
            SELF(Actor)->param.value = 0;
        } else {
            sel = rec->facing;
            if ((sel & BYTE_MASK) == s_BattleScrollFacings[g_Battle.scroll_dir]) {
                if (rec->param.vars != 0) {
                    Script_Stage(sel, 0, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0xA00);
                    SELF(Actor)->param.value = 0;
                }
            } else {
                rec->facing = (sel + rec->param.vars) & 0x7;
                Script_Stage(SELF(Actor)->direction, 0, MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0xA00);
            }
            Script_AnimStepLoop();
        }
        off += sizeof(PartyMember);
    } while (++slot < g_Game.party_size);
    return 0;
phase2:
    if ((g_Battle.outcome.options & BATTLE_OPT_SKIP_WALK_IN) != 0) {
        return 1;
    }
    phase2_count = g_Game.party_size;
    slot         = 0;
    if (phase2_count <= 0) {
        return 1;
    }
    tbl = (u8*)GAME_PALETTE_STAGE;
    neg = -0x40;
    off = 0;
    do {
        index       = 0;
        phase2_base = (u8*)g_Game.members + off;
        FAKE_BARRIER(); /* FAKE: preserves the retail register allocation. */
        phase2_rec  = phase2_base;
        g_GameState = (PartyMember*)phase2_rec;
        SELF_SET(phase2_rec);
        do {
            base               = (u8*)((phase2_rec[0x05] << 6) + (uptr)tbl);
            source             = (u16*)base;
            destination        = source + 0x60;
            destination[index] = source[index];
            index++;
        } while (index < 32);
        off += sizeof(PartyMember);
        Actor_SetSemiTransparent();
        SELF(Actor)->param.value    = 0;
        SELF(Actor)->tint.rgb.r     = neg;
        SELF(Actor)->tint.rgb.g     = neg;
        SELF(Actor)->tint.rgb.b     = neg;
        SELF(Actor)->tint.rgb.flags = 1;
        slot++;
    } while (slot < g_Game.party_size);
    return 1;
}

/* func_801BF11C */
MATCH bool Game_BattleWalkMembersIn(void) {
    PartyMember* work;
    s32          i;
    s32          j;
    u8           order;
    s32          clut_offset;
    u16*         dest;
    u8*          src;
    Actor*       actor;
    u16          color;
    s32          palette_offset;

    if (g_Battle.outcome.options & BATTLE_OPT_SKIP_WALK_IN) {
        return 1;
    }

    g_AreaEncounterPlacement.origin.x.fixed =
        g_AreaCamera.scroll_x.fixed + (s_CameraScrollDeltas[g_Battle.scroll_dir].x << 16);
    g_AreaEncounterPlacement.origin.y.fixed =
        g_AreaCamera.scroll_y.fixed + (s_CameraScrollDeltas[g_Battle.scroll_dir].y << 16);

    for (i = 0; i < g_Game.party_size; i++) {
        work           = &g_Game.members[i];
        g_Game.current = work;
        SELF_SET(work);
        if (SELF(Actor)->param.value == 0) {
            if (Area_StepFadeOut(8) & BYTE_MASK) {
                for (order = 0; order < PARTY_SLOT_COUNT; order++) {
                    if (g_PartyBattleOrder[order] == g_Game.current->chr.character_id) {
                        break;
                    }
                }
#ifdef AVOID_UB
                /* Retail assumes the character id is present in g_PartyBattleOrder; clamp the fallback index. */
                if (order >= PARTY_SLOT_COUNT) {
                    order = 0;
                }
#endif
                g_Game.current->status.field.flags.unsigned_value &= 0xFE;
                SELF(Actor)->draw_layer       = g_AreaDrawMode;
                SELF(Actor)->pos.x            = g_AreaEncounterPlacement.party[order].x;
                SELF(Actor)->pos.y            = g_AreaEncounterPlacement.party[order].y;
                COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
                SELF(Actor)->scale_flag       = 0;
                SELF(Actor)->param.value      = 1;
            }
        } else if (SELF(Actor)->param.value == 1) {
            if (Area_StepTintUp(8) & BYTE_MASK) {
                actor = SELF(Actor);
                for (j = 0; j < 32; j++) {
                    clut_offset    = actor->vars[2] << 6;
                    dest           = (u16*)(GAME_PALETTE_MIRROR + clut_offset);
                    src            = GAME_PALETTE_STAGE + clut_offset;
                    palette_offset = j << 1;
                    color          = ((u16*)(src + palette_offset))[0x60];
                    dest[j]        = color;
                }
                g_GfxPalettePending = 1;
                SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
                SELF(Actor)->param.value = 0;
                ACTOR_CLEAR_TINT();
                SELF(Actor)->tint.rgb.flags = 0;
                SELF(Actor)->param.value    = 2;
            }
        }
        Script_AnimStepLoop();
    }

    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Game.members[i].param.vars != 2) {
            return 0;
        }
    }

    return 1;
}

/* func_801BF448 */
MATCH void Game_BattlePlaceMembers(void) {
    s32    tab;
    s32    count;
    s32    rec_off;
    s32    i;
    s16    val;
    u8     key;
    u8*    rec;
    Actor* work;

    count = 0;
    if (count < g_Game.party_size) {
        tab     = 0;
        rec_off = 0;
        do {
            i           = 0;
            rec         = (u8*)g_Game.members + rec_off;
            g_GameState = (PartyMember*)rec;
            SELF_SET(rec);
            key = ((PartyMember*)rec)->chr.character_id;
            while (1) {
                if (g_PartyFieldOrder[i & BYTE_MASK] == key)
                    break;
                i += 1;
                if ((i & BYTE_MASK) >= 3U)
                    break;
            }
            SELF(Actor)->pos.x.fixed = ((FormationPos*)((u8*)g_AreaEncounterPlacement.party + tab))->x.fixed;
            val  = Area_HeightRead(SELF(Actor)->pos.x.fixed,
                                   SELF(Actor)->pos.y.fixed =
                                       ((FormationPos*)((u8*)g_AreaEncounterPlacement.party + tab))->y.fixed);
            work = SELF(Actor);
            work->param.value      = 0;
            COORD_INT(work->pos.z) = val;
            if ((g_SaveData.characters[g_GameState->character_index].status & STATUS_KO) != 0)
                Script_Select((g_Battle.scroll_dir + 0x1C));
            else
                Script_Select(g_Battle.scroll_dir);
            tab += 8;
            rec_off += sizeof(PartyMember);
        } while (++count < g_Game.party_size);
    }
}

/* func_801BF5A8 */
/* Places the current actor at its party slot of the formation, turned to the camera scroll. */
/* func_801BF5A8 */
MATCH static void Game_BattleSetEncounterSpot(s32 x, s32 y, s32 party_slot) {
    u8 base;

    if (g_PartySize == 2) {
        base = g_SaveData.party.formation + 1;
    } else if (g_PartySize == 3) {
        base = g_SaveData.party.formation + 4;
    } else {
        base = g_SaveData.party.formation;
    }
    if (s_CameraScrollDeltas[g_Battle.scroll_dir].x != 0) {
        Actor* actor = SELF(Actor);
        s32    slot  = party_slot & BYTE_MASK;
        s32    row   = (base * 3) + slot;

        actor->pos.x.fixed = x + g_FormationPartyOffsets[row].x * (s_CameraScrollDeltas[g_Battle.scroll_dir].x / 4);
        actor->pos.y.fixed = y + g_FormationPartyOffsets[row].y * (s_CameraScrollDeltas[g_Battle.scroll_dir].x / 4);
    } else {
        s32    slot  = party_slot & BYTE_MASK;
        s32    row   = (base * 3) + slot;
        Actor* actor = SELF(Actor);

        actor->pos.x.fixed = x - g_FormationPartyOffsets[row].y * (s_CameraScrollDeltas[g_Battle.scroll_dir].y / 4);
        actor->pos.y.fixed = y + g_FormationPartyOffsets[row].x * (s_CameraScrollDeltas[g_Battle.scroll_dir].y / 4);
    }
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
}

/* func_801BF78C */
MATCH bool Game_BattleIsPartyInPlace(void) {
    u8* work;
    s32 i;
    u8  j;

    if (g_Battle.outcome.options & BATTLE_OPT_SKIP_SPRITES) {
        return 1;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        work        = (u8*)g_Game.members + i * sizeof(PartyMember);
        g_GameState = (PartyMember*)work;
        SELF_SET(work);
        for (j = 0; j < BATTLE_PARTY_CHARACTERS_COUNT; j++) {
            if (g_PartyFieldOrder[j] == ((PartyMember*)work)->chr.character_id) {
                break;
            }
        }
        if (SELF(Actor)->param.value == 0 && (Script_AnimStepOnce() & BYTE_MASK) != 0) {
            SELF(Actor)->param.value = 1;
        }
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Game.members[i].param.vars != 1) {
            return 0;
        }
    }
    return 1;
}

/* func_801BF8E0 */
MATCH void Game_BattleScrollToLeader(void) {
    s32 count;
    s32 limit;
    s32 temp;
    s32 index;
    s32 src;
    s32 dest;
    /* FAKE: dx pinned to a0, retail's register for the x delta; pure-C best 81.82%. */
    FAKE_REG(s32, dx, "a0");
    s32  dy;
    s32  member_offset;
    s16  ret;
    s32  adx;
    s32* px;
    s32* py;
    s32  x;
    s32  y;

    index = 0;
    limit = g_Game.party_size;
    if (limit > 0) {
        count = limit;
        src   = 0;
        dest  = 0;
        do {
            index++;
            temp = ((FormationPos*)((u8*)g_AreaEncounterPlacement.party + src))->x.fixed;
            ((PartyMember*)((u8*)g_Game.members + dest))->pos.x.fixed = temp;
            temp = ((FormationPos*)((u8*)g_AreaEncounterPlacement.party + src))->y.fixed;
            ((PartyMember*)((u8*)g_Game.members + dest))->pos.y.fixed = temp;
            src += 2 * sizeof(s32);
            dest += sizeof(PartyMember);
        } while (index < count);
    }
    index = 0;
    limit = g_Game.party_size;
    if (limit > 0) {
        u8 key = g_PartyFieldOrder[0];
        src    = limit;
        dest   = 0;
    loop:
        if (key != (&g_Game.members[0].chr.character_id)[dest]) {
            index++;
            dest += sizeof(PartyMember);
            if (index < src) {
                goto loop;
            }
        }
    }
    if (!(g_Battle.outcome.options & BATTLE_OPT_KEEP_SCROLL)) {
        member_offset     = index * sizeof(PartyMember);
        px                = &g_AreaScrollTargetX;
        dx                = *px;
        x                 = *((s32*)((u8*)&g_Game.members[0].pos.x.fixed + member_offset));
        y                 = *((s32*)((u8*)&g_Game.members[0].pos.y.fixed + member_offset));
        g_AreaCameraSpeed = 0x20;
        dx -= x;
        *px = x;
        py  = &g_AreaScrollTargetY;
        adx = abs(dx);
        dy  = abs(*py - y);
        *py = *((s32*)((u8*)&g_Game.members[0].pos.y.fixed + member_offset));
        adx = MAX(adx, dy);
        {
            Coord sample_x = {g_AreaScrollTargetX};
            Coord sample_y = {g_AreaScrollTargetY};

            ret = Area_HeightSample(sample_x.fixed, sample_y.fixed) - g_AreaCameraHeight;
        }
        adx = (u32)adx >> 13;
        adx &= BYTE_MASK;
        if (adx != 0) {
            g_AreaCameraHeightDelta = ret / adx;
        } else {
            g_AreaCameraHeightDelta = 0;
        }
    }
}

/* func_801BFAC4 */
MATCH void Game_BattleRunPartyAnims(void) {
    u8* work;
    s32 i;

    i = 0;
    while (i < g_PartySize) {
        work        = (u8*)g_Game.members + i * sizeof(PartyMember);
        g_GameState = (PartyMember*)work;
        SELF_SET(work);
        Script_AnimStepLoop();
        i++;
    }
}

#define SCRATCH_WORDS ((s32*)&g_ScratchPad)

/* func_801BFB34 */
MATCH void Game_BattlePlaceFieldMembers(void) {
    PartyMember* member;
    s32          i;
    s32          j;
    u8           size;
    u8           count;
    s32          value;

    i = 0;
    while (i < g_PartySize) {
        SCRATCH_WORDS[i] = g_Game.members[i].pos.x.fixed;
        i++;
    }
    size = g_PartySize;
    i    = 0;
    if (size != 0) {
        do {
            count = size;
            for (j = 0; j < count; j++) {
                if (g_PartyBattleOrder[j] == g_Game.members[i].chr.character_id)
                    break;
            }
            g_Game.members[i].pos.x.fixed = SCRATCH_WORDS[j];
            i++;
            size = g_PartySize;
        } while (i < size);
    }
    i = 0;
    while (i < g_PartySize) {
        SCRATCH_WORDS[i] = g_Game.members[i].pos.y.fixed;
        i++;
    }
    size = g_PartySize;
    i    = 0;
    if (size != 0) {
        do {
            count = size;
            for (j = 0; j < count; j++) {
                if (g_PartyBattleOrder[j] == g_Game.members[i].chr.character_id)
                    break;
            }
            value = SCRATCH_WORDS[j];
            {
                Coord sample_x = {g_Game.members[i].pos.x.fixed};
                Coord sample_y = {value};

                g_Game.members[i].pos.y.fixed      = value;
                COORD_INT(g_Game.members[i].pos.z) = Area_HeightRead(sample_x.fixed, sample_y.fixed);
            }
            i++;
            size = g_PartySize;
        } while (i < size);
    }
    if (!(g_Battle.outcome.options & BATTLE_OPT_RUN_SCENE_PARTY)) {
        for (i = 0; i < g_PartySize; i++) {
            member      = &g_Game.members[i];
            g_GameState = member;
            SELF_SET(member);
            SELF(Actor)->direction        = s_BattleScrollFacings[g_Battle.scroll_dir];
            SELF(PartyMember)->draw_layer = 6;
            if (i != 0) {
                SELF(PartyMember)->fade.vars = 0;
                SELF(PartyMember)->pad_06    = SELF(PartyMember)->slot - 1;
            }
            Party_SetFieldFlagsByStatus();
            Script_Select(SELF(Actor)->direction);
        }
    } else {
        Scene_SetupParty(g_Game.battle_order);
        Party_RunFrame();
    }
}

/* func_801BFE34 */
MATCH void Game_BattleStartEncounter(s32 origin_x, s32 origin_y, s32 scroll_mode) {
    s32 offset;
    s32 type;
    s32 count;
    u8  mode;
    u8  key;
    u8* record;

    (void)HOOK_EVENT(HOOK_BATTLE_BEFORE, scroll_mode & BYTE_MASK);
    mode                = s_BattleEncounters[scroll_mode & BYTE_MASK].scroll_dir;
    g_EncounterOriginX  = origin_x;
    g_EncounterOriginY  = origin_y;
    g_Battle.scroll_dir = mode;
    count               = 0;
    if (count < g_Game.party_size) {
        offset = 0;
        do {
            type        = 0;
            record      = (u8*)g_Game.members + offset;
            g_GameState = (PartyMember*)record;
            SELF_SET(record);
            key = ((PartyMember*)record)->chr.character_id;
            while (1) {
                if (g_PartyBattleOrder[type & BYTE_MASK] == key)
                    break;
                type += 1;
                if ((type & BYTE_MASK) >= 3U)
                    break;
            }
            type &= BYTE_MASK;
            Game_BattleSetEncounterSpot(g_EncounterOriginX, g_EncounterOriginY, type);
            type <<= 3;
            ((FormationPos*)((u8*)g_AreaEncounterPlacement.party + type))->x.fixed = SELF(Actor)->pos.x.fixed;
            ((FormationPos*)((u8*)g_AreaEncounterPlacement.party + type))->y.fixed = SELF(Actor)->pos.y.fixed;
            SELF(Actor)->scale_flag                                                = 0;
            SELF(Actor)->direction = s_BattleScrollFacings[g_Battle.scroll_dir];
            Script_Request(SELF(Actor)->direction);
            offset += sizeof(PartyMember);
            count += 1;
        } while (count < g_Game.party_size);
    }
}

/* func_801BFF9C */
MATCH void Game_SpawnParty(u32 entry_x, u32 entry_y, u32 entry_facing) {
    Character* rec;
    u8         count;
    s32        i;
    s32        id;
    s32        off;
    s8*        flags;
    FAKE_REG(u8*, work, "s1"); /* FAKE: work pointer stays in s1. */
    u8* base;
    u8* order;
    u8* dest;
    u8* feed;
    u8* mask;
    FAKE_REG(uptr, addr, "v0"); /* FAKE: work base staged in v0. */
    u8  type;
    s32 koff; /* FAKE: retail scales the record index before the base add. */
    /* FAKE: retail holds the three arguments in s7/fp/s6. */
    s32 z;
    FAKE_REG(s32, c41, "v1"); /* FAKE: TO_COORD(65) materializes in v1. */
    s32 x;
    s32 y;

    x = entry_x;
    y = entry_y;
    z = entry_facing;
    g_GameFlags &= 0xEFFF;
    if (!(g_Game.walk_flags & AREA_WALK_MAP_LOADING) &&
        (((LOBU(g_GameRequestFlags) & 0x9) != 0) || (LOHU(g_GameAreaId) == AREA_ID_DESERT_OF_DEATH_MAP) ||
         (LOHU(g_GameAreaId) == AREA_ID_ADULT_CAMP) ||
         (((LOBU(g_GameRequestFlags) & 0x40) != 0) && (SYS_TestFlag(g_SaveData.scene_event_flags, 119U) == 0)))) {
        count = Party_CountOrder(PARTY_ORDER_FIELD);
        for (i = 0; i < count; i++) {
            g_SaveData.characters[g_CharSlot[g_PartyFieldOrder[i]]].status &= ~STATUS_CONFUSED;
        }
        for (i = 0; i < count; i++) {
            if (g_SaveData.characters[g_CharSlot[g_PartyFieldOrder[i]]].status & STATUS_POISONED) {
                g_Game.members[0].u.turn.command.target = 0xA;
                break;
            }
        }
        SELF_SET(g_BattlePartyBattlers);
        g_Game.party_size                              = 1;
        g_Game.members[0].slot                         = 0;
        g_BattlePartyBattlers[0].chr                   = g_SaveData.characters[0];
        g_Game.members[CHAR_INDEX_RYU].character_index = CHAR_INDEX_RYU;
        flags                                          = &g_PartyLeaderEntryFlags;
        *flags &= 0xFE;
        SELF(Actor)->scale_flag = 0;
        if (LOBU(g_GameRequestFlags) & 0x1) {
            if (g_SaveData.characters[CHAR_INDEX_RYU].character_id == CHAR_ID_RYU_YOUNG) {
                id = 0x52;
                goto set_mode;
            }
            if (g_SaveData.characters[CHAR_INDEX_RYU].character_id == CHAR_ID_RYU_PAJAMAS) {
                id = 0xCB;
                goto set_mode;
            }
            id = 0x27A;
            if (g_SaveData.characters[CHAR_INDEX_RYU].character_id == CHAR_ID_RYU_ADULT) {
            set_mode:
                Area_SceneSelectRecord(id);
            }
            SELF(Actor)->active_flags = 0;
            g_GameFlags |= 0x1000;
        } else if (LOBU(g_GameRequestFlags) & 0x8) {
            id = 0x1FD;
            if (g_Game.members[CHAR_INDEX_RYU].chr.character_id == CHAR_ID_RYU_YOUNG) {
                id = 0x47;
            }
            Area_SceneSelectRecord(id);
            SELF(Actor)->mirror       = 0;
            SELF(Actor)->active_flags = 0;
        } else if (LOBU(g_GameRequestFlags) & 0x40) {
            Party_MemberLoadSprite(g_Game.members[0].chr.character_id, 0);
        } else if (LOHU(g_GameAreaId) == AREA_ID_DESERT_OF_DEATH_MAP) {
            g_Game.members[0].rotation = 0;
            g_PartyLeaderSpeedWord     = 0;
        }
    } else {
        g_Game.party_size = Party_CountOrder(PARTY_ORDER_FIELD);
        if (!(g_Game.walk_flags & AREA_WALK_MAP_LOADING)) {
            Party_BattlersBuild(PARTY_ORDER_FIELD);
        } else {
            i = 0;
            if (i < g_Game.party_size) {
                addr  = (uptr)g_BattlePartyBattlers;
                base  = (u8*)g_SaveData.characters;
                order = base + 0x5F2;                                       /* party order field follows the records */
                mask  = (u8*)(addr + DECOMP_OFFSETOF(PartyMember, status)); /* row flag byte */
                work  = (u8*)addr;
                off   = 0;
                do {
                    SELF_SET(work);
                    *work |= 1;
                    *mask &= 0xFE;
                    SELF(Actor)->pos.x.fixed                  = 0;
                    SELF(Actor)->pos.y.fixed                  = 0;
                    SELF(Actor)->pos.z.fixed                  = 0;
                    feed                                      = g_BattlePartyCharacters;
                    type                                      = g_CharSlot[*order];
                    dest                                      = feed + off;
                    koff                                      = (type & BYTE_MASK) * PARTY_RECORD_STRIDE;
                    rec                                       = (Character*)(koff + (uptr)base);
                    (&g_Game.members[0].character_index)[off] = type;
                    *(Character*)dest                         = *rec;
                    if (!(SELF(Actor)->active_flags & 0x1)) {
                        Party_MemberLoadSprite(*order, i & BYTE_MASK);
                        FAKE_ORDER_FENCE(); /* FAKE: keeps order++ past the call. */
                        order++;
                    } else {
                        Party_MemberLoadSprite(*order, i & BYTE_MASK);
                        order++;
                        GFX_PaletteFreeFadeTarget(SELF(void));
                        SELF(Actor)->clut_select = (SELF(Actor)->vars[2] + 0x78);
                        GFX_PaletteLoad((SELF(Actor)->vars[2] << 6) + GAME_PALETTE_STAGE, 0);
                    }
                    mask += sizeof(PartyMember);
                    work += sizeof(PartyMember);
                    off += sizeof(PartyMember);
                    i++;
                } while (i < g_Game.party_size);
            }
        }
    }
    if (!(g_GameRequestFlags & AREA_LOAD_FLAG_FISHING)) {
        if (z & 0x80) {
            g_AreaScrollTargetX = x;
            g_AreaScrollTargetY = y;
            return;
        }
        if (!(g_Game.flags & 0x800)) {
            Game_PlaceParty(x, y, z & BYTE_MASK);
        } else {
            Game_PlaceLeaderAtAnchor(x, y, z & BYTE_MASK);
        }
        g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
        g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
        return;
    }
    c41                           = TO_COORD(65);
    g_Game.members[0].pos.x.fixed = TO_COORD(15);
    g_AreaScrollTargetX           = TO_COORD(15);
    g_Game.members[0].pos.y.fixed = c41;
    g_AreaScrollTargetY           = TO_COORD(60);
}

/* func_801C05AC */
MATCH void Game_UpdatePartyMembers(void) {
    PartyMember* member;
    s32          i;

    if (!(g_AreaWalkFlags & AREA_WALK_MAP_LOADING)) {
        Party_BattlersClearActive();
        if (g_GameRequestFlags & AREA_LOAD_FLAG_FISHING) {
            g_Game.members[0].header.mode = 9;
        } else {
            for (i = 0; i < g_PartySize; i++) {
                g_Game.members[i].draw_layer = 6;
            }
        }
        for (i = 0; i < g_PartySize; i++) {
            member = &g_Game.members[i];
            if (!((g_GameFlags >> i) & 0x1)) {
                g_GameState = member;
                SELF_SET(member);
                if (g_Game.members[i].slot == 0) {
                    Party_UpdateLeader();
                } else {
                    Party_UpdateFollower();
                }
            }
        }
    } else {
        for (i = 0; i < g_PartySize; i++) {
            g_Game.members[i].header.flags &= ~ACTOR_FLAG_HIDDEN;
        }
    }
    g_AreaWalkFlags &= 0xBFFF;
}

/* func_801C0758 */
MATCH static void Game_PlaceParty(s32 x, s32 y, u8 type) {
    s32  count;
    s32  index;
    s32  tab;
    s32* y_ptr;
    s32* x_ptr;
    s32  out_y;

    for (count = 0; count < (s32)g_PartySize; count++) {
        if (g_Game.members[count].speed == 0) {
            g_Game.members[count].pos.x.fixed = x;
            g_Game.members[count].pos.y.fixed = y;
        } else if ((g_Game.walk_flags & 0x4000) == 0) {
            g_Game.members[count].pos.x.fixed = x + g_PartyAnchorOffsets[type >> 1].x;
            g_Game.members[count].pos.y.fixed = y + g_PartyAnchorOffsets[type >> 1].y;
        } else {
            g_Game.members[count].pos.x.fixed = x - g_PartyAnchorOffsets[type >> 1].x;
            g_Game.members[count].pos.y.fixed = y - g_PartyAnchorOffsets[type >> 1].y;
        }
        g_Game.members[count].facing = type;
        COORD_INT(g_Game.members[count].pos.z) =
            Area_HeightRead(g_Game.members[count].pos.x.fixed, g_Game.members[count].pos.y.fixed);
        if (count != 0) {
            g_Game.members[count].header.flags |= 0x40;
        } else {
            g_Game.members[count].header.flags &= ~ACTOR_FLAG_HIDDEN;
        }
    }
}

/* func_801C090C */
MATCH static void Game_PlaceLeaderAtAnchor(s32 anchor_x, s32 anchor_y, s32 anchor_index) {
    u8   count;
    s32  x;
    s32  y;
    s32  i;
    s32  off;
    s32* x_ptr;
    s32* p;

    count = g_Game.party_size;
    if (count >= 2U) {
        x_ptr                         = &g_PartyLeaderX;
        x                             = anchor_x + g_PartyAnchorOffsets[(anchor_index & BYTE_MASK) >> 1].x * 2;
        *x_ptr                        = x;
        y                             = anchor_y + g_PartyAnchorOffsets[(anchor_index & BYTE_MASK) >> 1].y * 2;
        g_Game.members[0].pos.y.fixed = y;
        if (g_Game.members[0].speed != 0) {
            *x_ptr                        = x + g_PartyAnchorOffsets[(anchor_index & BYTE_MASK) >> 1].x;
            g_Game.members[0].pos.y.fixed = y + g_PartyAnchorOffsets[(anchor_index & BYTE_MASK) >> 1].y;
        }
        g_Game.members[0].facing = anchor_index;
        for (i = 1, off = sizeof(PartyMember); i < count; i++, off += sizeof(PartyMember)) {
            /* FAKE: allocation-steering copy into dead y. */
            y = off;
            if ((&g_Game.members[0].speed)[y] != 0) {
                p = &g_Game.members[0].pos.x.fixed;
                *p += g_PartyAnchorOffsets[(anchor_index & BYTE_MASK) >> 1].x;
                g_PartyLeaderY += g_PartyAnchorOffsets[(anchor_index & BYTE_MASK) >> 1].y;
                break;
            }
        }
    } else {
        g_Game.members[0].pos.x.fixed = anchor_x;
        g_Game.members[0].pos.y.fixed = anchor_y;
        g_Game.members[0].facing      = anchor_index;
    }
}

/* func_801C0A68 */
MATCH void Game_GatherUpdate(void) {
    if (g_Game.gather.active != 0) {
        g_GameGatherModeHandlers[g_Game.gather.mode]();
    }
}

/* func_801C0AB4 */
MATCH void Game_GatherStepFollow(void) {
    u8*  counter;
    u8*  count;
    u8   count_next;
    s32* pos;
    s32  index;
    u8   flag;

    counter = &g_PartyGatherMemberIndex;
    flag    = 0;
    if (*counter == 0) {
        g_Game.members[0].header.flags &= 0xBF;
        Party_BattlersClearState(CHAR_INDEX_RYU);
        count_next = *counter + 1;
        g_Game.members[0].status.field.flags.unsigned_value &= 0xFD;
        *counter = count_next;
        flag     = 1;
    } else {
        pos = &g_Game.members[0].pos.x.fixed;
        if (abs(*pos - g_PartyGatherOriginX) > 0xFFFF ||
            abs(g_Game.members[0].pos.y.fixed - g_PartyGatherOriginY) > 0xFFFF) {
            index = 1;
            if (index < g_Game.party_size) {
                count = counter;
                do {
                    PORT(if (index >= PARTY_SLOT_COUNT || *count >= 16) { break; })
                    if (((g_GameFlags >> *count) & 0x1) == 0) {
                        g_Game.members[index].header.flags &= 0xBF;
                        g_Game.members[index].header.mode  = 2;
                        g_Game.members[index].header.step  = 2;
                        g_Game.members[index].sub.sub_step = 0;
                        g_Game.members[index].pick.vars    = 0;
                        g_Game.members[index].status.field.flags.unsigned_value &= 0xFD;
                        g_AreaWalkFlags &= ~(BIT(*count));
                    }
                    index += 1;
                    *count += 1;
                } while (index < g_PartySize);
            }
            flag = 1;
        }
    }
    if ((flag != 0) && (g_PartyGatherMemberIndex == g_Game.party_size)) {
        Area_CellClearPalette(g_PartyGatherOriginCellX, g_PartyGatherOriginCellY);
        g_PartyGatherActive = 0;
        g_Game.walk_flags &= ~AREA_WALK_ACCEPT_LOCK;
    }
}

/* func_801C0CDC */
MATCH void Game_GatherStepByFacing(void) {
    u8  state;
    s32 mode;

    state = g_Game.members[g_Game.gather.member_index].facing;
    if (state == 5 || state == 3) {
        mode = 2;
    } else {
        mode = 3;
    }
    Game_GatherSelectMember(mode);
}

/* func_801C0D34 */
MATCH void Game_GatherStepMode4(void) {
    Game_GatherSelectMember(4);
}

/* func_801C0D54 */
MATCH void Game_GatherDropMember(void) {
    u8 arg;

    if (Game_GatherAdvanceMember() & BYTE_MASK) {
        arg = 0x3B;
        if (SELF(Actor)->direction == FACING_RIGHT)
            arg = 0x3A;
        Script_Request(arg);
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) + 0x7D0;
        Actor_ClearVelocity();
        SELF(Actor)->gravity     = -8;
        SELF(Actor)->header.mode = 2;
        SELF(Actor)->header.step = 3;
        SELF(Actor)->vars[0]     = 3;
        g_Game.current->status.field.flags.unsigned_value &= 0xFD;
    }
}

/* func_801C0E48 */
MATCH static s32 Game_GatherAdvanceMember(void) {
    u8  result;
    u8* record;
    u8  count;
    u8  next;
    u16 flags;
    u8* state;
    s32 slot;

    result = 0;
    if (g_PartyGatherMemberIndex == 0) {
        result = 1;
    } else {
        slot = g_PartyGatherMemberIndex - 1;
        if (g_Game.members[slot].header.mode == 1) {
            if (g_PartyGatherMemberIndex == 1) {
                flags           = g_AreaWalkFlags;
                g_AreaWalkFlags = flags & ~AREA_WALK_ENTRY_ACTIVE;
                result          = 1;
                if (g_Game.party_size == g_PartyGatherMemberIndex) {
                    g_PartyGatherActive = 0;
                    g_Game.walk_flags   = flags & ~(0x200 | AREA_WALK_ENTRY_ACTIVE);
                    return 0;
                }
            } else {
                result = 1;
            }
            g_AreaWalkFlags &= ~(BIT(g_PartyGatherMemberIndex));
        }
    }
    if (result) {
        state  = &g_PartyGatherMemberIndex;
        count  = *state;
        next   = count + 1;
        record = &((u8*)g_Game.members)[count * sizeof(PartyMember)];
        SELF_SET(record);
        g_Game.current = (PartyMember*)record;
        *state         = next;
        if (g_Game.party_size != 1) {
            if (next == g_Game.party_size) {
                g_AreaWalkFlags &= ~(AREA_WALK_ENTRY_ACTIVE | AREA_WALK_ACCEPT_LOCK);
                g_PartyGatherActive = 0;
                g_AreaWalkFlags &= ~(0x200 | AREA_WALK_ENTRY_ACTIVE | AREA_WALK_ACCEPT_LOCK);
            }
        }
    }
    return result;
}

/* Slot-selection cursor D_80146262, its capacity g_Game.party_size, the per-slot active bits g_Game.flags and the selection flag D_80146260. */

/* func_801C0F9C */
MATCH static s32 Game_GatherSelectMember(u8 source_row) {
    s32 i;
    s32 prev;

    if (g_Game.gather.member_index != 0) {
        if (((g_Game.flags >> g_Game.gather.member_index) & 0x1) == 0) {
            prev = g_Game.gather.member_index - 1;
            if (((g_Game.flags >> prev) & 0x1) != 0) {
                goto select_slot;
            }
            if (g_Game.members[prev].header.mode != 1) {
                return 0;
            }
        }
    }
check_prev:
#ifdef AVOID_UB
    /* Retail evaluates with member_index == 0; MIPS srav masks the shift count to 5 bits (-1 & 31 == 31). */
    if ((((u32)g_Game.flags >> ((u32)(g_Game.gather.member_index - 0x1) & 0x1Fu)) & 1) == 0) {
#else
    if (((g_Game.flags >> (g_Game.gather.member_index - 0x1)) & 1) == 0) {
#endif
        goto reload_slot;
    }
select_slot:
    i = g_Game.gather.member_index;
    if (i != 2) {
        goto scan_slot;
    }
    if (g_Game.members[0].header.mode != 1) {
        return 0;
    }
reload_slot:
    i = g_Game.gather.member_index;
scan_slot:
    if (i != 0) {
        if (((g_Game.flags >> i) & 0x1) == 0) {
            prev = i - 1;
            if (((g_Game.flags >> prev) & 0x1) != 0) {
                goto clear_bit;
            }
            if (g_Game.members[prev].header.mode != 1) {
                return 0;
            }
        }
    clear_bit:
        g_AreaWalkFlags &= ~BIT(g_Game.gather.member_index);
    }
    {
        u8* cursor = &g_Game.gather.member_index;

        if (((g_Game.flags >> *cursor) & 0x1) == 0) {
            g_Game.members[*cursor].header.flags &= ~ACTOR_FLAG_HIDDEN;
            g_Game.members[*cursor].header.mode  = g_GameGatherMemberStates[source_row].mode;
            g_Game.members[*cursor].header.step  = g_GameGatherMemberStates[source_row].step;
            g_Game.members[*cursor].sub.sub_step = g_GameGatherMemberStates[source_row].sub_step;
            g_Game.members[*cursor].pick.vars    = g_GameGatherMemberStates[source_row].vars;
            g_Game.members[*cursor].status.field.flags.unsigned_value &= 0xFD;
        }
        (*cursor)++;
        if (*cursor != g_Game.party_size) {
            return 1;
        }
        g_Game.gather.active = 0;
        g_Game.walk_flags &= ~AREA_WALK_ACCEPT_LOCK;
        return 2;
    }
}
