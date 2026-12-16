/* The cell walk and fall start, the floor damage and the confusion tick. */
#include "engine/game/00/game_00.h"

#define PARTY_POISON_PAD_WORDS 4

/* func_801C2AAC */
/* Starts the cell walk step when the actor stands on a cell of code 0xD0. */
/* func_801C2AAC */
MATCH s32 Party_StartCellWalk(void) {
    GAME_ARM_WORK_ON_CELL_HIT(0xD0, PARTY_MOVE_STEP_CELL_WALK);
}

/* func_801C2B4C */
/* Starts the fall step when the actor stands on a cell of code 0xA4. */
/* func_801C2B4C */
MATCH s32 Party_StartFallThrough(void) {
    GAME_ARM_WORK_ON_CELL_HIT(0xA4, PARTY_MOVE_STEP_FALL_THROUGH);
}

/* func_801C2BEC */
/* Applies and flashes the floor damage of the damage cell under the party member, unless bit 0x400 of the game flags is set. */
/* func_801C2BEC */
MATCH void Party_FloorDamageUpdate(void) {
    u16               flags;
    FloorDamageColors table;
    u8                index;

    flags = g_Game.flags;

    table = g_PartyFloorDamageColors;
    if (flags & 0x400) {
        index = GAME_NONE;
    } else {
        if (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->voice_flags.scene_flag,
                              0x80, 0) &
            BYTE_MASK) {
            index = PARTY_FLOOR_DAMAGE_HP_LIGHT;
        } else if (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, 0x81, 0) &
                   BYTE_MASK) {
            index = PARTY_FLOOR_DAMAGE_HP_MEDIUM;
        } else if (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, 0x82, 0) &
                   BYTE_MASK) {
            index = PARTY_FLOOR_DAMAGE_HP_HEAVY;
        } else if (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, 0x83, 0) &
                   BYTE_MASK) {
            index = PARTY_FLOOR_DAMAGE_HP_SEVERE;
        } else if (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, 0x84, 0) &
                   BYTE_MASK) {
            index = PARTY_FLOOR_DAMAGE_POISON;
        } else if (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, 0x85, 0) &
                   BYTE_MASK) {
            index = PARTY_FLOOR_DAMAGE_CONFUSION;
        } else if (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, 0x86, 0) &
                   BYTE_MASK) {
            index = PARTY_FLOOR_DAMAGE_AP_LIGHT;
        } else if (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                     SELF(Actor)->voice_flags.scene_flag, 0x87, 0) &
                   BYTE_MASK) {
            index = PARTY_FLOOR_DAMAGE_AP_MEDIUM;
        } else {
            index = (Game_TestMapCells(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                       SELF(Actor)->voice_flags.scene_flag, 0x88, 0) &
                     BYTE_MASK)
                        ? PARTY_FLOOR_DAMAGE_AP_HEAVY
                        : GAME_NONE;
        }
    }
    if (index != GAME_NONE) {
        Party_FloorDamageApply(index);
        Party_FlashDamage(table.colors[index]);
    }
}

/* func_801C2E34 */
/* Takes the HP and AP of a floor damage from the active party member and starts its poison or confusion. */
/* func_801C2E34 */
MATCH void Party_FloorDamageApply(u8 damage_index) {
    FloorDamages table;
    FloorDamage* damage;
    s32          record_index1;
    s32          record_index2;
    s32          record_index3;
    u8           status;

    table  = g_PartyFloorDamages;
    damage = &table.damages[damage_index];
    Char_HPLose(damage->hp_loss, g_Game.current->chr.character_id);
    Char_APSpend(damage->ap_loss, g_Game.current->chr.character_id);
    if (damage->status & STATUS_POISONED) {
        g_Game.current->u.field.flags = 0x0A;
    }
    if (damage->status & STATUS_CONFUSED) {
        g_Game.current->u.field.countdown = 0x28;
    }
    record_index1 = g_GameState->character_index;
    if ((u32)(g_SaveData.characters[record_index1].stats.max_hp >> 2) >= g_SaveData.characters[record_index1].hp) {
        g_SaveData.characters[record_index1].status |= STATUS_LOW_HP;
        g_GameState->chr.status |= STATUS_LOW_HP;
    }
    status        = damage->status;
    record_index2 = g_GameState->character_index;
    g_SaveData.characters[record_index2].status |= status;
    if ((u8)Char_CountEquipped(g_GameState->character_index, EQUIP_GROUP_ACCESSORY, ACCESSORY_BALANCE_RING) != 0) {
        record_index3 = g_GameState->character_index;
        g_SaveData.characters[record_index3].status &= ~STATUS_CONFUSED;
        g_GameState->u.field.countdown = 0;
    }
}

/* 8-byte record copied to the stack; read back as halfwords. */
/* func_801C308C */
/* Floods the field actor's palette row with a damage colour, plays the common sound effect 8 and sets bit 3 of the member's field flags. */
/* func_801C308C */
MATCH void Party_FlashDamage(s32 color_index) {
    PaletteColors   seed;
    volatile Actor* work;
    s32             index;
    s32             off;
    u32             base_dest;
    u32             page;
    u32             row;
    u32             addr_dest;
    u8              sel;

    seed      = g_PartyDamageColors;
    index     = 1;
    work      = SELF(Actor);
    /* CLUT block base as a literal keeps the lui+ori codegen. */
    base_dest = AREA_PALETTE_WORK;
    do {
        off = index << 1;
        sel = work->clut_select;
        index += 1;
        page                                   = (sel >> 3) << 9;
        addr_dest                              = page + base_dest;
        row                                    = (sel & 0x7) << 6;
        *MEM_PTR(u16, off + (row + addr_dest)) = seed.colors[color_index & BYTE_MASK];
    } while (index < 32);
    g_GfxPalettePending = 1;
    /* FAKE: hold cue arg after store. */
    FAKE_ORDER_FENCE();
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 8));
    g_Game.current->status.field.flags.unsigned_value |= 8;
}

/* Literal addresses keep the lui+ori codegen the original binary uses for these blocks. */
#define CLUT_BLOCK_SRC 0x80033800u

/* func_801C3154 */
MATCH void Party_RestoreFlashPalette(void) {
    volatile Actor* work;
    u32             base_dest;
    u32             base_src;
    u32             page;
    u32             row;
    u32             addr_dest;
    s32             index;
    s32             off;
    u8              sel;

    if ((g_Game.current->status.field.flags.unsigned_value & 0x8) != 0) {
        index     = 1;
        work      = SELF(Actor);
        base_dest = AREA_PALETTE_WORK;
        base_src  = CLUT_BLOCK_SRC;
        do {
            off = index << 1;
            sel = work->clut_select;
            index += 1;
            page                                   = (sel >> 3) << 9;
            addr_dest                              = page + base_dest;
            row                                    = (sel & 0x7) << 6;
            *MEM_PTR(u16, off + (row + addr_dest)) = *MEM_PTR(const u16, off + (row + (page + base_src)));
        } while (index < 32);
        g_GfxPalettePending = 1;
        g_Game.current->status.field.flags.unsigned_value &= 0xF7u;
    }
}

/* func_801C3204 */
MATCH void Party_SetFieldFlagsByStatus(void) {
    u8 index;

    index = g_Game.current->character_index;
    if (g_SaveData.characters[index].status & STATUS_POISONED) {
        g_Game.current->u.field.flags = 0x0A;
    }
    index = g_Game.current->character_index;
    if (g_SaveData.characters[index].status & STATUS_CONFUSED) {
        g_Game.current->u.field.countdown = 0x28;
    }
}

/* K&R call forwards a0 untouched as the mode argument. */

/* func_801C329C */
MATCH void Party_TickPoison(void) {
    s32           index;
    Actor*        actor;
    s32           found;
    u8            total;
    u8            id;
    u8            sel;
    SpawnedActor* record;
    u16           value30;
    u8            slot;
    u32           scratch[PARTY_POISON_PAD_WORDS];
    u32*          scratch_ptr;

    scratch_ptr = scratch;
    found       = 0;
    total       = Party_CountOrder(PARTY_ORDER_FIELD);
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        index = 0;
        if ((s16)total > 0) {
            do {
                sel = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][index]];
                if (g_SaveData.characters[sel].status & STATUS_POISONED) {
                    found = 1;
                }
                index++;
            } while (index < (s16)total);
        }
    } else {
        if (g_SaveData.characters[g_Game.current->character_index].status & STATUS_POISONED) {
            found = 1;
        }
    }
    if ((found & BYTE_MASK) != 0) {
        g_Game.current->u.field.flags--;
        found = 0;
        if (g_Game.current->u.field.flags == 0) {
            g_Game.current->u.field.flags = 0x0A;
            Party_FlashDamage(PARTY_DAMAGE_COLOR_PURPLE);
            if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
                index = 0;
                if ((s16)total > 0) {
                    do {
                        id  = g_SaveData.party.order[PARTY_ORDER_FIELD][index];
                        sel = g_CharSlot[id];
                        if ((g_SaveData.characters[sel].status & STATUS_POISONED) &&
                            ((Char_HPLose(1, id) & HALF_MASK) != 0)) {
                            found = 1;
                        }
                        index++;
                    } while (index < (s16)total);
                }
            } else {
                if ((Char_HPLose(1, g_Game.current->chr.character_id) & HALF_MASK) != 0) {
                    found = 1;
                }
            }
        }
        if ((found & BYTE_MASK) != 0) {
            slot = Actor_FindFreeSpawned() & BYTE_MASK;
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags     = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type             = 0x41;
                g_SpawnedActors[slot].direction        = SELF(Actor)->direction;
                COORD_INT(g_SpawnedActors[slot].pos.x) = SELF(Actor)->screen_x;
                value30                                = SELF(Actor)->screen_y;
                g_SpawnedActors[slot].clut_select      = 0;
                g_SpawnedActors[slot].area_slot        = 1;
                record                                 = g_SpawnedActors;
                actor                                  = SELF(Actor);
                COORD_INT(record[slot].pos.y)          = value30;
                g_SpawnedActors[slot].link             = actor->vars[2];
            }
        }
    }
}

/* func_801C3598 */
/* Counts down the confusion of the active character and clears it at zero. */
/* func_801C3598 */
MATCH void Party_TickConfusion(void) {
    u8 index;

    index = g_Game.current->character_index;
    if (g_SaveData.characters[index].status & STATUS_CONFUSED) {
        g_Game.current->u.field.countdown--;
        if (g_Game.current->u.field.countdown == 0) {
            index = g_Game.current->character_index;
            g_SaveData.characters[index].status &= ~STATUS_CONFUSED;
        }
    }
}

/* func_801C364C */
/* Starts the floor damage step with a damage row unless a cell under the actor has the wanted code. */
/* func_801C364C */
MATCH static s32 Party_StartFloorDamage(s32 wanted_code, s32 damage_index, s32 find_facing) {
    s32 i;
    s32 route;
    s32 result;
    s32 enabled;

    if (Area_CellTestCorners(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->voice_flags.scene_flag,
                             wanted_code & BYTE_MASK, 0) &
        BYTE_MASK) {
        return 0;
    }
    enabled = find_facing & BYTE_MASK;
    /* FAKE: holds the loop init after the gate mask. */
    FAKE_ORDER_FENCE();
    i = 0;
    if (enabled) {
        for (;;) {
            route  = ((SELF(Actor)->direction ^ 0x4) + i) & 0x7;
            result = Game_TestPlacement(SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[route].x * 2,
                                        SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[route].y * 2, 0,
                                        COORD_INT(SELF(Actor)->pos.z)) &
                     BYTE_MASK;
            /* FAKE: holds the increment after the probe call. */
            FAKE_ORDER_FENCE();
            i++;
            if (!result) {
                break;
            }
            if (i >= 8) {
                break;
            }
        }
        SELF(Actor)->direction = route ^ 0x4;
    }
    SELF(Actor)->header.mode = 2;
    SELF(Actor)->header.step = PARTY_MOVE_STEP_FLOOR_DAMAGE;
    SELF(Actor)->vars[0]     = 0;
    SELF(Actor)->vars[1]     = 0;
    SELF(Actor)->param.value = damage_index;
    return 1;
}

/* func_801C3790 */
MATCH bool Party_TestFloorDamageHeavy(s32 mode_byte) {
    if ((g_Game.flags & 0x400) == 0) {
        return (Party_StartFloorDamage(0x89, PARTY_FLOOR_DAMAGE_HP_HEAVY, mode_byte & BYTE_MASK) & BYTE_MASK) != 0;
    }
    return 0;
}

/* func_801C37DC */
MATCH bool Party_TestFloorDamageMedium(s32 mode_byte) {
    if ((g_Game.flags & 0x400) == 0) {
        return (Party_StartFloorDamage(0x8A, 1, mode_byte & BYTE_MASK) & BYTE_MASK) != 0;
    }
    return 0;
}

/* func_801C3828 */
MATCH void Party_RegenHPByEquipment(void) {
    if (Char_CountEquipped(g_Game.current->character_index, EQUIP_GROUP_ACCESSORY, ACCESSORY_CUPIDS_LYRE) & BYTE_MASK) {
        Char_HPAdd(1, g_Game.current->chr.character_id);
    }
    if (Char_CountEquipped(g_Game.current->character_index, EQUIP_GROUP_ACCESSORY, ACCESSORY_IVORY_CHARM) & BYTE_MASK) {
        Char_HPAdd(1, g_Game.current->chr.character_id);
    }
    if (Char_CountEquipped(g_Game.current->character_index, EQUIP_GROUP_ARMOR, ARMOR_LIFE_ARMOR) & BYTE_MASK) {
        Char_HPAdd(1, g_Game.current->chr.character_id);
    }
}
