/* Rebuilds the party rows from the trigger-box walk bounds, keeping each member's facing and walk flag in step. */
/* func_801F41D8 (area117), func_801F4CD0 (area118), func_801F3628 (area169), func_801F3868 (area171) */
#define AREA_TRIGGER_WALK_SYNC_COMMON(find_box, enter_box, read_type)                \
    PartyMember* saved;                                                              \
    PartyMember* record;                                                             \
    u32          index;                                                              \
    s32          i;                                                                  \
    u8           bounds;                                                             \
    u8           type;                                                               \
    g_GameFlags &= 0xDFFF;                                                           \
    saved = SELF(PartyMember);                                                       \
    i     = 0;                                                                       \
    if (g_PartySize != 0) {                                                          \
        do {                                                                         \
            index       = i & BYTE_MASK;                                             \
            record      = &g_Game.members[index];                                    \
            g_GameState = record;                                                    \
            SELF_SET(record);                                                        \
            if ((bounds = find_box((u8)index)) == 0xFF) {                            \
                if (((saved->param.vars >> index) & 1) != 0) {                       \
                    saved->param.vars &= ~BIT(index);                                \
                    g_AreaWalkFlags &= ~BIT(index);                                  \
                }                                                                    \
                goto next_record;                                                    \
            }                                                                        \
            if (((saved->param.vars >> index) & 1) == 0) {                           \
                if ((((g_GameFlags | g_AreaWalkFlags) >> index) & 1) != 0) {         \
                    goto next_record;                                                \
                }                                                                    \
                enter_box;                                                           \
                Script_Request(SELF(PartyMember)->facing);                           \
                goto next_record;                                                    \
            }                                                                        \
            if (SELF(PartyMember)->arg.count == 0) {                                 \
                Area_SetWalkVelocity();                                              \
                if (index == 0) {                                                    \
                    Area_ScrollUpdateWalk();                                         \
                }                                                                    \
            } else {                                                                 \
                read_type;                                                           \
                if (SELF(PartyMember)->facing != type) {                             \
                    SELF(PartyMember)->facing    = type;                             \
                    SELF(PartyMember)->vars[0]   = -SELF(PartyMember)->vars[0];      \
                    SELF(PartyMember)->vars[1]   = -SELF(PartyMember)->vars[1];      \
                    SELF(PartyMember)->vars[2]   = -SELF(PartyMember)->vars[2];      \
                    SELF(PartyMember)->arg.count = 8 - SELF(PartyMember)->arg.count; \
                }                                                                    \
            }                                                                        \
            Actor_MovementUpdate();                                                  \
            SELF(PartyMember)->arg.count--;                                          \
            Script_AnimStepLoop();                                                   \
            g_GameFlags |= 0x2000;                                                   \
        next_record:                                                                 \
            i++;                                                                     \
        } while ((u32)(i & BYTE_MASK) < g_PartySize);                                \
    }                                                                                \
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {                                 \
        g_GameFlags &= 0xDFFF;                                                       \
    }                                                                                \
    SELF_SET(saved)

#define AREA_TRIGGER_WALK_SYNC_FLAGGED_BODY(find_box, dir_expr, alt_dir_expr, flag_expr)                      \
    AREA_TRIGGER_WALK_SYNC_COMMON(                                                                            \
        find_box, g_GameState->u.field.counter.unsigned_value = 2; SELF(PartyMember)->arg.count = 0;          \
        saved->param.vars |= BIT(index); g_AreaWalkFlags |= BIT(index); SELF(PartyMember)->facing = dir_expr; \
        if (SYS_TestFlag(g_SaveData.scene_event_flags, flag_expr) != 0) { SELF(PartyMember)->facing ^= 4; },  \
        type = alt_dir_expr;                                                                                  \
        if (SYS_TestFlag(g_SaveData.scene_event_flags, flag_expr) != 0) { type ^= 4; })

#define AREA_TRIGGER_WALK_SYNC_FLAGGED(find_box, boxes, dirs, flags)                                                \
    AREA_TRIGGER_WALK_SYNC_FLAGGED_BODY(find_box, (dirs)[bounds * 6], (boxes)[bounds * 6 + 4], (flags)[bounds * 6])

#define AREA_TRIGGER_WALK_SYNC_FLAGGED_BOX(find_box, boxes)                                       \
    AREA_TRIGGER_WALK_SYNC_FLAGGED_BODY(find_box, (boxes)[bounds].facing, (boxes)[bounds].facing, \
                                        (boxes)[bounds].flag_id)

#define AREA_TRIGGER_WALK_SYNC_DIRECT(find_box, boxes)                                                               \
    AREA_TRIGGER_WALK_SYNC_COMMON(find_box, saved->param.vars |= BIT(index); g_AreaWalkFlags |= BIT(index);          \
                                  g_GameState->u.field.counter.unsigned_value = 2; SELF(PartyMember)->arg.count = 0; \
                                  SELF(PartyMember)->facing = (boxes)[bounds].facing, type = (boxes)[bounds].facing)
