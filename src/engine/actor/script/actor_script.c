/* The actor script run: copy, switch, stage, select, request, seek and the animation steps. */
#include "engine/slus/slus.h"

/* Selects the stream record `record_index` through Actor_SelectSprite, copies `size` bytes from the work-area cursor to the staging buffer advanced by size * the work-area byte at +0x05, then leaves the cursor at the copy end. */
/* func_8014D54C */
MATCH void Script_CopyRecord(u32 record_index, u8* staging, u32 size) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    u8* dest;
    s32 count;
    s32 copy_size;
    s32 i;

    Actor_SelectSprite(record_index & BYTE_MASK);
    count     = size & HALF_MASK;
    copy_size = count * SELF(Actor)->vars[2];
    dest      = staging + copy_size;
    i         = 0;
    if (count != 0) {
        do {
            dest[i] = SELF(Actor)->script[i];
            i++;
        } while (i < count);
    }
    SELF(Actor)->script = dest;
}

/* Copies the `value`-selected area-script record into `dest` through Script_CopyRecord and re-arms the staged entry: the staged position at 0x58 is reused two entries back when the staged index (0x4B) already equals `value`, otherwise `value` becomes the index and the position restarts at zero. */
/* func_8014D5F0 */
MATCH void Script_Switch(u8 value, u8* dest, s32 size) {
    s32 current;

    Script_CopyRecord(value, dest, (u16)size);
    if (SELF(Actor)->script_record == value) {
        current = SELF(Actor)->script_pc - 2;
    } else {
        SELF(Actor)->script_record = value;
        current                    = 0;
    }
    Script_Seek(current);
}

/* Stages the selected area-script record: Script_CopyRecord copies it to staging, the scratchpad work byte at 0x4B takes the staged index, then Script_Seek re-arms the staged position from the staged index. */
/* func_8014D664 */
MATCH void Script_Stage(s32 script_index, s32 position, u8* staging, s32 size) {
    Script_CopyRecord((u8)script_index, staging, (u16)size);
    SELF(Actor)->script_record = script_index;
    Script_Seek(position);
}

/* Forwards the script_index byte to Script_Begin with a zero extra operand. */
/* func_8014D6B8 */
MATCH void Script_Select(u8 script_index) {
    Script_Begin(script_index, 0);
}

/* Selects the stream entry for `selector`: a selector with bit 7 set picks the entry from the current hint's mode row, otherwise it is kept as the entry index. */
/* func_8014D6DC */
MATCH void Script_Begin(s32 script_index, s32 position) {
    u8(*modes)[3];
    u8*                table;
    const ScriptEntry* entry;
    u8                 flags;
    u8                 selector;
    u16                code;
    u8                 hint;

    selector = script_index;
    code     = position;
    if (script_index & 0x80) {
        if (!(SELF(Actor)->active_flags & 0x2)) {
            modes                = (u8(*)[3])g_PartyArchiveMembers;
            hint                 = g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK;
            SELF(Actor)->angle.x = modes[hint][SELF(Actor)->script_section];
            SELF(Actor)->angle.y = SELF(Actor)->sheet_row;
            SELF(Actor)->active_flags ^= 3;
        }
        entry = g_CharScriptLists[SELF(Actor)->angle.x];
        entry = (const ScriptEntry*)((sptr)entry + (script_index & 0x7F) * 4);
        Area_SceneSelectRecord(entry->scene_id);
        SELF(Actor)->script_record = entry->script_record;
        SELF(Actor)->mirror        = entry->mirror;
    } else {
        flags = SELF(Actor)->active_flags;
        if (flags & 0x2) {
            flags &= 0xFC;
            Party_MemberLoadSprite((u8)SELF(Actor)->angle.x, (SELF(Actor)->angle.y / 80) & BYTE_MASK);
            SELF(Actor)->active_flags = SELF(Actor)->active_flags | flags;
        }
        SELF(Actor)->script_record = selector;
    }
    if (SELF(Actor)->active_flags & 0x1) {
        Actor_SelectSprite(SELF(Actor)->script_record);
    } else {
        table = MEM_PTR(u8, g_Scripts);
        table += (&((AreaScripts*)table)->dir_size)[SELF(Actor)->script_section];
        SELF(Actor)->script = table + (&((AreaScriptSection*)table)->slot_size)[SELF(Actor)->script_record];
    }
    Script_Seek(code);
}

/* Reports 1 when the staged area-script record index (work+0x4B) already equals script_index; otherwise requests the record switch through Script_Select and reports 0. */
/* func_8014D8D4 */
MATCH u32 Script_Request(u8 script_index) {
    if (SELF(Actor)->script_record == script_index) {
        return 1;
    }
    Script_Select(script_index);
    return 0;
}

/* Copies entry byte 1 to work offset 0x49, advances the entry base by 2, then derives the paired-table pointer and processes the next entry. */
/* func_8014D910 */
MATCH void Script_Seek(u16 position) {
    Actor* current_work;
    Actor* first_work;
    u8*    entries;

    first_work                    = SELF(Actor);
    entries                       = first_work->script;
    first_work->script_step_count = entries[1];
    current_work                  = SELF(Actor);
    current_work->script          = current_work->script + 2;
    current_work->script_pc       = position;
    current_work->range_54.table  = (u8*)((u16*)current_work->script + current_work->script_step_count);
    Script_AnimStageStep();
}

/* func_8014D978 */
MATCH u8 Script_AnimStepLoop(void) {
    Actor* first_work;
    Actor* work;
    u8*    entry;
    u16    index;
    u8     result;

    first_work = SELF(Actor);
    result     = 0;
    if (--first_work->anim_delay == 0) {
        work  = SELF(Actor);
        index = work->script_pc;
        if ((index >> 1) == work->script_step_count) {
            work->script_pc = 0;
            result          = 1;
        } else {
            entry = work->script + index;
            if (entry[0] >= 0x80U) {
                work->script_pc = (entry[1] * 2);
                result          = 1;
            }
        }
        Script_AnimStageStep();
    }
    return result;
}

/* Plays the sprite animation backwards. */
/* func_8014DA24 */
MATCH u8 Script_AnimStepReverse(void) {
    u8  result;
    u8  count;
    u8  selected;
    u16 index;
    u16 prev;

    result                  = 0;
    count                   = SELF(Actor)->anim_delay - 1;
    SELF(Actor)->anim_delay = count;
    if ((count & BYTE_MASK) == 0) {
        if (SELF(Actor)->script_pc == 0) {
            SELF(Actor)->script_pc = SELF(Actor)->script_step_count * 2;
            result                 = 1;
        }

        index                   = SELF(Actor)->script_pc;
        prev                    = index - 1;
        SELF(Actor)->script_pc  = prev;
        selected                = *(u8*)(SELF(Actor)->script + prev);
        index                   = index - 2;
        SELF(Actor)->script_pc  = index;
        SELF(Actor)->anim_delay = *(u8*)(SELF(Actor)->script + index);

        SELF(Actor)->frame_cells = *(u16*)(SELF(Actor)->range_54.table + selected * 2);
    }
    return result;
}

/* func_8014DAEC */
MATCH u8 Script_AnimStepOnce(void) {
    u8  result;
    u8  count;
    u16 index;

    result                  = 0;
    count                   = SELF(Actor)->anim_delay - 1;
    SELF(Actor)->anim_delay = count;
    if ((count & BYTE_MASK) == 0) {
        index = SELF(Actor)->script_pc;
        if ((index >> 1) == SELF(Actor)->script_step_count) {
            SELF(Actor)->anim_delay = 1;
            return 1;
        }
        if (*(u8*)(SELF(Actor)->script + index) >= 0x80) {
            SELF(Actor)->script_pc = *(u8*)(SELF(Actor)->script + index + 1) << 1;
            result                 = 1;
        }
        Script_AnimStageStep();
    }
    return result;
}

/* Stages the next two-byte step of the sprite animation stream: the delay byte to +0x4A, the frame byte through the frame table at +0x54 to +0x5A, then the position (+0x58) moves on by 2. */
/* func_8014DB98 */
MATCH void Script_AnimStageStep(void) {
    u16    index;
    u16    next_index;
    Actor* current_work;
    Actor* first_work;
    u8*    entries;
    u8*    table;
    u8     selected;

    first_work = SELF(Actor);
#ifdef AVOID_UB
    /* Retail runs Script_AnimStepLoop on g_Game.indicator (D_8014626C), which has no sprite script; on PS1 reading address 0 is harmless. */
    if (first_work->script == NULL || first_work->range_54.table == NULL) {
        return;
    }
#endif
    first_work->anim_delay    = *(u8*)(first_work->script + first_work->script_pc);
    current_work              = SELF(Actor);
    index                     = current_work->script_pc;
    entries                   = current_work->script;
    next_index                = index + 1;
    current_work->script_pc   = next_index;
    selected                  = *(entries + (next_index & HALF_MASK));
    table                     = current_work->range_54.table;
    current_work->script_pc   = index + 2;
    current_work->frame_cells = *(u16*)(table + selected * 2);
}
