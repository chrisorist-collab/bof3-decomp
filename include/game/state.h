#ifndef GAME_STATE_H
#define GAME_STATE_H

/* The live party and game state (D_80145E90): the three party member work records (shared by field
 * and battle code), the party-gather state, the game and walk flags, and the indicator base point. */

#include "common/fixed.h"
#include "match/match.h"
#include "common/geometry.h"
#include "game/character.h"
#include "platform/mem.h"
#include "sys/actor.h"
#include "sys/task.h"
#include "types.h"

/* The action a battler has queued: whom it targets, what type it is (examine 0, attack 1, defend 2, ability 4, item 5) and the ability or item id. */
typedef enum BattleCommandType {
    BATTLE_COMMAND_EXAMINE = 0,
    BATTLE_COMMAND_ATTACK  = 1,
    BATTLE_COMMAND_DEFEND  = 2,
    BATTLE_COMMAND_ESCAPE  = 3,
    BATTLE_COMMAND_ABILITY = 4,
    BATTLE_COMMAND_ITEM    = 5,
} BattleCommandType;

typedef struct BattleCommandSlot {
    u8  target;
    u8  type;
    u16 id;
} BattleCommandSlot;

ASSERT_SIZE(BattleCommandSlot, 0x04);

/* The byte at +0x03 of a battle task (a party member or an effect slot): the sub-step it counts through, or the battler it acts on. */
typedef union BattleTaskSubStep {
    u8 sub_step;
    u8 battler;
    u8 vars; /* neither: the routine's own use */
} BattleTaskSubStep;

ASSERT_SIZE(BattleTaskSubStep, 1);

/* The byte at +0x04 of a battle task: the variant a spawner picked (an index into the effect's draw tables), or the battler it acts on. */
typedef union BattleTaskSelector {
    u8 variant;
    u8 battler;
    u8 vars; /* neither: the routine's own use */
} BattleTaskSelector;

ASSERT_SIZE(BattleTaskSelector, 1);

typedef union BattlerParam {
    u8 vars; /* the byte of a task that is not an effect counter; each routine uses it for its own purpose */
    u8 timer; /* an effect's counter: the effect routines count it up or down and test it against a limit, zero or a flag bit */
} BattlerParam;

ASSERT_SIZE(BattlerParam, 1);

/* A flag word of a battle work record. The overlays test and set bits through
 * `value`; the ones that race the other overlay's tasks read `volatile_value`. */
typedef union BattlerFlags {
    u32          value;
    volatile u32 volatile_value;
} BattlerFlags;

ASSERT_SIZE(BattlerFlags, 0x4);

/* One battler's turn: the command it queued, the HP and AP the hit deals, the target state bits and counter, and the damage and action flag words. */
typedef struct BattleTurn {
    BattleCommandSlot command;
    s16               hp_change; /* signed HP delta shown on the hit; negative heals */
    s16               ap_change; /* signed AP delta, as hp_change */
    u8                target_flags;
    u8                counter;
    u8                choice; /* the menu choice stored with the command */
    u8                saved_script_record;
    BattlerFlags      damage_flags; /* BattlerDamageFlags */
    BattlerFlags      action_flags; /* BattlerActionFlags */
} BattleTurn;

ASSERT_OFFSET(BattleTurn, hp_change, 0x04);
ASSERT_OFFSET(BattleTurn, target_flags, 0x08);
ASSERT_OFFSET(BattleTurn, damage_flags, 0x0C);
ASSERT_OFFSET(BattleTurn, action_flags, 0x10);
ASSERT_SIZE(BattleTurn, 0x14);

/* A screen coordinate cell: battle/battle/03 and the field overlays read it
 * unsigned, battle/battle/15 reads it signed because the panels slide to
 * negative screen positions (Actor names +0x2E/+0x30 screen_x and
 * screen_y). */
typedef union ScreenCoord {
    u16 value;
    s16 signed_value;
} ScreenCoord;

ASSERT_SIZE(ScreenCoord, 0x2);

typedef enum PartyMemberFlags {
    PARTY_MEMBER_FLAG_OCCUPIED     = 1 << 0,
    PARTY_MEMBER_FLAG_HANDLER_BUSY = 1 << 6,
} PartyMemberFlags;

/* A one-byte counter that field code reads signed or unsigned. */
typedef union PanelCounter {
    s8 value;
    u8 unsigned_value;
} PanelCounter;

ASSERT_SIZE(PanelCounter, 0x1);

/* The field's view of the 0x14 bytes where a battle row keeps its queued turn. */
#define FIELD_MODE_PAD_02_BYTES       2
#define FIELD_MODE_PAD_10_BYTES       2
#define FIELD_ENTRY_GATE_PAD_02_BYTES 6
#define BATTLER_PAD_68_BYTES          8
#define BATTLER_PAD_71_BYTES          3
#define PARTY_MEMBER_PAD_13A_BYTES    2
#define PARTY_MEMBER_PAD_13E_BYTES    2
#define GAME_STATE_PAD_3CE_BYTES      2
#define PARTY_MEMBER_SPAN_BYTES       960
#define PARTY_MEMBER_RGB_COUNT        3
#define PARTY_MEMBER_AP_SPAN_HALVES   480

typedef struct FieldMode {
    u8           flags;     /* 0x00 bit 0x80 restores the saved word */
    u8           countdown; /* 0x01 frame countdown, reloaded with 0x28 or 0x0A */
    u8           pad_02[FIELD_MODE_PAD_02_BYTES];
    PanelCounter counter; /* 0x04 panel step counter */
    u8           pad_05;
    u8           type;          /* 0x06 record type */
    u8           wait;          /* 0x07 shared wait countdown */
    u16          value;         /* 0x08 copied into the record's 0x7C */
    u16          slide_counter; /* 0x0A lowered by 2 per step (func_801F3B9C) */
    PsxAddress   index;         /* 0x0C script cursor passed to the selector */
    u8           pad_10[FIELD_MODE_PAD_10_BYTES];
    PanelCounter step; /* 0x12 */
    PanelCounter mode; /* 0x13 panel mode */
} FieldMode;

ASSERT_OFFSET(FieldMode, counter, 0x04);
ASSERT_OFFSET(FieldMode, value, 0x08);
ASSERT_GUEST_OFFSET(FieldMode, index, 0x0C);
ASSERT_GUEST_OFFSET(FieldMode, pad_10, 0x10);
ASSERT_GUEST_OFFSET(FieldMode, step, 0x12);
ASSERT_GUEST_OFFSET(FieldMode, mode, 0x13);
ASSERT_GUEST_SIZE(FieldMode, 0x14);

/* The field's view of the eight cells after the turn: the flags that gate the entry check and the entity slot. */
typedef struct FieldEntryGate {
    PanelCounter flags; /* 0x00 bit 0x01/0x08 gate the entry check */
    u8           slot;  /* 0x01 entity slot index */
    u8           pad_02[FIELD_ENTRY_GATE_PAD_02_BYTES];
} FieldEntryGate;

ASSERT_SIZE(FieldEntryGate, 0x08);

/* The byte at +0x07: the palette fade slot the task allocated, or the routine's own use. */
typedef union PartyMemberFade {
    u8 slot;
    u8 vars; /* neither: the routine's own use */
} PartyMemberFade;

ASSERT_SIZE(PartyMemberFade, 1);

/* The byte at +0x09: the effect's count, counted up or down and scaled into colors; a few routines keep a row, a sprite or a tint in it. */
typedef union PartyMemberArg {
    u8 count;
    u8 vars;
} PartyMemberArg;

ASSERT_SIZE(PartyMemberArg, 1);

#define BATTLER_VAR_COUNT             6
#define BATTLER_STAT_MULTIPLIER_COUNT 8

/* The shared 0x74-byte visual and task prefix of PartyMember, EnemyBattler and BattleEffect. */
typedef struct Battler {
    TaskHeader          header; /* 0x00 */
    BattleTaskSubStep   sub;    /* +0x03 */
    BattleTaskSelector  pick;   /* +0x04 */
    u8                  slot;   /* +0x05 */
    u8                  pad_06;
    PartyMemberFade     fade;   /* +0x07 */
    u8                  facing; /* +0x08 */
    PartyMemberArg      arg;    /* +0x09 */
    u8                  timer;  /* +0x0A */
    BattlerParam        param;  /* +0x0B */
    s32                 vars[BATTLER_VAR_COUNT];
    u8                  active_flags;
    u8                  sheet_page;
    u8                  sheet_row;
    u8                  clut_select;
    u8                  palette_8bit;
    s8                  draw_layer;
    s8                  mirror;
    s8                  rotation;
    ScreenCoord         script_section;
    ScreenCoord         screen_x;
    ScreenCoord         screen_y;
    u16                 depth;
    WorldPos            pos;
    SpriteScale         scale;
    u8                  scale_flag;
    u8                  script_step_count;
    u8                  anim_delay;
    u8                  script_record;
    struct PartyMember* linked;
    u8*                 script;
    s8*                 range_54;
    u16                 script_pc;
    u16                 frame_cells;
    ActorTint           tint;
    s32                 rotation_angle;
    s32                 angle_x;
    u8                  pad_68[BATTLER_PAD_68_BYTES];
    u8                  speed;
    u8                  pad_71[BATTLER_PAD_71_BYTES];
} Battler;

ASSERT_PSX_SIZE(Battler, 0x74);
DECOMP_STATIC_ASSERT(Battler_script_parity, DECOMP_OFFSETOF(Battler, script) == DECOMP_OFFSETOF(Actor, script));
DECOMP_STATIC_ASSERT(Battler_tint_parity, DECOMP_OFFSETOF(Battler, tint) == DECOMP_OFFSETOF(Actor, tint));
DECOMP_STATIC_ASSERT(Battler_angle_x_parity, DECOMP_OFFSETOF(Battler, angle_x) == DECOMP_OFFSETOF(Actor, angle));
DECOMP_STATIC_ASSERT(Battler_speed_parity, DECOMP_OFFSETOF(Battler, speed) == DECOMP_OFFSETOF(Actor, voice_flags));

/* One party member's live work record: the task header, a copy of the member's Character and the state the field and the battle keep in it. */
typedef struct PartyMember {
    TaskHeader         header; /* 0x00 */
    BattleTaskSubStep  sub;    /* +0x03 */
    BattleTaskSelector pick;   /* +0x04 */
    u8                 slot;   /* +0x05 battler slot; func_801DC044 passes it to Battle_CureStatus */
    u8                 pad_06;
    PartyMemberFade    fade;   /* +0x07 */
    u8                 facing; /* +0x08 the direction the battler faces */
    PartyMemberArg     arg;    /* +0x09 */
    u8                 timer;  /* +0x0A frame counter */
    BattlerParam       param;
    s32                vars
        [BATTLER_VAR_COUNT]; /* +0x0C the cells of the routine that owns the task; each routine uses them for its own purpose */
    u8                  active_flags;
    u8                  sheet_page;
    u8                  sheet_row;
    u8                  clut_select;
    u8                  palette_8bit;
    s8                  draw_layer;     /* +0x29 the byte both overlays read */
    s8                  mirror;         /* +0x2A the byte both overlays read */
    s8                  rotation;       /* +0x2B the byte both overlays read */
    ScreenCoord         script_section; /* +0x2C the halfword both overlays read */
    ScreenCoord         screen_x;       /* +0x2E the field overlays read it signed */
    ScreenCoord         screen_y;       /* +0x30 the field overlays read it signed */
    u16                 depth;          /* +0x32 depth halfword; func_800AB910 calls it off_z */
    WorldPos            pos;
    SpriteScale         scale;             /* +0x40 16.16, 0x10000 at setup */
    u8                  scale_flag;        /* +0x48 battle/battle/03's cell; battle/battle/15 leaves it padded */
    u8                  script_step_count; /* +0x49 */
    u8                  anim_delay;        /* +0x4A */
    u8                  script_record;     /* +0x4B */
    struct PartyMember* linked;      /* +0x4C a linked battle task; magic078 hands its phase to it through param */
    u8*                 script;      /* +0x50 */
    s8*                 range_54;    /* +0x54 */
    u16                 script_pc;   /* +0x58 */
    u16                 frame_cells; /* +0x5A */
    ActorTint           tint;
    s32 rotation_angle; /* +0x60 the cell Area_AddGridActor stores the rotation in; bmagic effects read its low halfword */
    s32       angle_x; /* +0x64 the offset magic109 sweeps between -0x7F and 0x80 in steps of 8 */
    u8        pad_68[BATTLER_PAD_68_BYTES];
    u8        speed;
    u8        pad_71[BATTLER_PAD_71_BYTES];
    /* +0x74..+0x117 is a Character copy: func_801DD08C copies a 0xA4-byte character record to this offset. */
    Character chr;

    /* +0x118 battle keeps the action the player has queued and its outcome; the field reuses the bytes as counters */
    union {
        BattleTurn turn;
        FieldMode  field;
    } u;

    /* +0x12C battle clears all eight cells when the battler falls; the field names two of them */
    union {
        u8             stat_multipliers[BATTLER_STAT_MULTIPLIER_COUNT];
        FieldEntryGate field;
    } status;

    u16 saved_script_pc;
    u8  charge_counter;
    u8  status_counter;
    u8  focus_counter; /* +0x138 the Focus counter, 0..2; Battle_CalcDamage spends it as a power bonus */
    u8  meditation_counter;
    u8  pad_13A[PARTY_MEMBER_PAD_13A_BYTES];
    u8  character_index; /* +0x13C the Character slot this battler was built from */
    u8  palette_fade;    /* the palette fade index; @source: write:func_801AAB00@0x801AAB00 */
    u8  pad_13E[PARTY_MEMBER_PAD_13E_BYTES];
} PartyMember;

ASSERT_OFFSET(PartyMember, slot, 0x05);
ASSERT_OFFSET(PartyMember, facing, 0x08);
ASSERT_OFFSET(PartyMember, arg, 0x09);
ASSERT_OFFSET(PartyMember, timer, 0x0A);
ASSERT_OFFSET(PartyMember, param, 0x0B);
ASSERT_OFFSET(PartyMember, vars, 0x0C);
ASSERT_OFFSET(PartyMember, draw_layer, 0x29);
ASSERT_OFFSET(PartyMember, script_section, 0x2C);
ASSERT_OFFSET(PartyMember, depth, 0x32);
ASSERT_OFFSET(PartyMember, pos, 0x34);
ASSERT_PSX_OFFSET(PartyMember, tint, 0x5C);
ASSERT_PSX_OFFSET(PartyMember, rotation_angle, 0x60);
ASSERT_PSX_OFFSET(PartyMember, speed, 0x70);
ASSERT_PSX_OFFSET(PartyMember, chr, 0x74);
ASSERT_PSX_OFFSET(PartyMember, u, 0x118);
ASSERT_PSX_OFFSET(PartyMember, status, 0x12C);
ASSERT_PSX_OFFSET(PartyMember, focus_counter, 0x138);
ASSERT_PSX_OFFSET(PartyMember, pad_13A, 0x13A);
ASSERT_PSX_OFFSET(PartyMember, character_index, 0x13C);
ASSERT_PSX_SIZE(PartyMember, 0x140);
DECOMP_STATIC_ASSERT(PartyMember_script_parity, DECOMP_OFFSETOF(PartyMember, script) == DECOMP_OFFSETOF(Actor, script));
DECOMP_STATIC_ASSERT(PartyMember_tint_parity, DECOMP_OFFSETOF(PartyMember, tint) == DECOMP_OFFSETOF(Actor, tint));
DECOMP_STATIC_ASSERT(PartyMember_angle_x_parity,
                     DECOMP_OFFSETOF(PartyMember, angle_x) == DECOMP_OFFSETOF(Actor, angle));
DECOMP_STATIC_ASSERT(PartyMember_speed_parity,
                     DECOMP_OFFSETOF(PartyMember, speed) == DECOMP_OFFSETOF(Actor, voice_flags));
DECOMP_STATIC_ASSERT(PartyMember_chr_parity,
                     DECOMP_OFFSETOF(PartyMember, chr) == DECOMP_OFFSETOF(Actor, interaction_flags));

/* The four bytes at +0x08 as one word; the bmagic tests mask it. */
#define PARTY_MEMBER_WORD_08(battler) (*(u32*)&(battler)->facing)

/* The party-gather state (GameState +0x3D0): active flag, handler mode index (g_GameGatherModeHandlers),
 * member cursor and 16.16 gather origin. */
typedef struct PartyGatherState {
    /* 0x00 */ u8    active;
    /* 0x01 */ u8    mode;
    /* 0x02 */ u8    member_index;
    /* 0x03 */ u8    pad_03;
    /* 0x04 */ Coord origin_x;
    /* 0x08 */ Coord origin_y;
} PartyGatherState;

ASSERT_OFFSET(PartyGatherState, mode, 0x01);
ASSERT_OFFSET(PartyGatherState, member_index, 0x02);
ASSERT_OFFSET(PartyGatherState, origin_x, 0x04);
ASSERT_OFFSET(PartyGatherState, origin_y, 0x08);
ASSERT_SIZE(PartyGatherState, 0x0C);

/* The game's party state (D_80145E90): the three party members, the one the running mode points at, the party
 * size and order, the game and walk flags, the party-gather state and the indicator base position. */
typedef struct GameState {
    /* 0x000 */ PartyMember  members[PARTY_SLOT_COUNT];
    /* 0x3C0 */ PartyMember* current; /* field and battle code point it at one of members */
    /* 0x3C4 */ u8           party_size;
    /* 0x3C5 */ u8           battle_order;    /* party order command list applied when play resumes */
    /* 0x3C6 */ u8           action_cooldown; /* D_80146256 */
    /* 0x3C7 */ u8           pad_3C7;
    /* 0x3C8 */ u16          flags;
    /* 0x3CA */ u16          walk_flags;
    /* 0x3CC */ u16 input; /* field pad state: g_PadStates[0].held, directions swapped while the lead is confused */
    /* 0x3CE */ u8  pad_3CE[GAME_STATE_PAD_3CE_BYTES];
    /* 0x3D0 */ PartyGatherState gather;
    /* 0x3DC */ ActorBase indicator; /* D_8014626C: view-mode / indicator actor (0x74 bytes, flush before g_Battle) */
} GameState;

ASSERT_PSX_OFFSET(GameState, current, 0x3C0);
ASSERT_PSX_OFFSET(GameState, party_size, 0x3C4);
ASSERT_PSX_OFFSET(GameState, battle_order, 0x3C5);
ASSERT_PSX_OFFSET(GameState, action_cooldown, 0x3C6);
ASSERT_PSX_OFFSET(GameState, flags, 0x3C8);
ASSERT_PSX_OFFSET(GameState, walk_flags, 0x3CA);
ASSERT_PSX_OFFSET(GameState, input, 0x3CC);
ASSERT_PSX_OFFSET(GameState, gather, 0x3D0);
ASSERT_PSX_OFFSET(GameState, indicator, 0x3DC);
ASSERT_PSX_SIZE(GameState, 0x450);

/* D_80145E90 */
extern GameState g_Game;

/* Stride-matched view of PartyMember.u.turn.damage_flags for player damage/status flags. */
typedef struct BattlePlayerDamageStatus {
    volatile u32 flags;
    volatile u32 flags_04;
    u8           pad_08[sizeof(PartyMember) - 0x08];
} BattlePlayerDamageStatus;

ASSERT_PSX_SIZE(BattlePlayerDamageStatus, 0x140);

/* FAKE: the members of g_Game as globals of their own. A function that touches one of them beside other globals
 * matches only when the compiler sees a separate symbol for it, and some sites read it through another width. */
FAKE_ALIAS_DECL(PartyMember g_BattlePartyBattlers[PARTY_SLOT_COUNT]);
FAKE_ALIAS_DECL(PartyMember* g_GameState);
FAKE_ALIAS_DECL(u8 g_PartySize);
FAKE_ALIAS_DECL(u16 g_GameFlags);
FAKE_ALIAS_DECL(u16 g_AreaWalkFlags);
FAKE_ALIAS_DECL(u8 g_PartyLeaderMode[PARTY_MEMBER_SPAN_BYTES]);
FAKE_ALIAS_DECL(u8 g_PartyLeaderStep[PARTY_MEMBER_SPAN_BYTES]);
FAKE_ALIAS_DECL(u8 g_PartyLeaderSubStep[PARTY_MEMBER_SPAN_BYTES]);
FAKE_ALIAS_DECL(u8 g_PartyLeaderPick[PARTY_MEMBER_SPAN_BYTES]);
FAKE_ALIAS_DECL(u8 g_PartyLeaderParam[PARTY_MEMBER_SPAN_BYTES]);
FAKE_ALIAS_DECL(u8 g_PartyLeaderTint[PARTY_MEMBER_RGB_COUNT]);
FAKE_ALIAS_DECL(u16 g_PartyLeaderAP[PARTY_MEMBER_AP_SPAN_HALVES]);
FAKE_ALIAS_DECL(volatile BattlePlayerDamageStatus g_BattlePlayerDamageStatus[PARTY_SLOT_COUNT]);
FAKE_ALIAS_DECL(u16 g_EncounterStepThreshold);
FAKE_ALIAS_DECL(u16 g_PartyFollower1Height);

#endif
