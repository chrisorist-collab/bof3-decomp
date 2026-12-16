#ifndef SYS_ACTOR_H
#define SYS_ACTOR_H

/* The field actor table at 0x80146888: 30 rows of 0x98 bytes, one per map
 * object or interaction slot in the current area. Every overlay reads the same
 * rows: the area overlays walk them to place objects and run their scripts, the
 * communication minigame indexes them as tasks, the scenario overlays dispatch
 * their callbacks, and the fishing code steps the stamina gauge of the pond
 * rows. The scratchpad work cell at 0x1F800044 points into the table and the
 * pointer cell g_CurrentActor publishes the current row.
 *
 * The community map names the table the fish pond array
 * (tasks/names-ram/ram-map.tsv); the readers reject that: only emi/world00/
 * area030/04 reads it as a pond, every other overlay reads the same rows as map
 * objects, tasks or scenario entities.
 *
 * Retail loads one offset at several widths and signs (a signed byte at +0x5D is
 * `lb`, an unsigned one `lbu`). A member keeps the width its most frequent
 * reader uses; a unit whose bytes need the other width casts the member and
 * carries a FAKE comment. */

#include "common/callback.h"
#include "match/match.h"
#include "platform/mem.h"
#include "common/geometry.h"
#include "common/color.h"
#include "types.h"
#include "sys/task.h"

/* The record's size, its stride in the table and the table's row count. */
#define ACTOR_SIZE            sizeof(Actor)
#define ACTOR_COUNT           30
#define ACTOR_ACTION_NONE     0x7F
#define ACTOR_VAR_COUNT       4
#define ACTOR_ARG_COUNT       2

/* Ask whether a work row is live: the update walks only rows with the in-use bit set. */
#define ACTOR_IN_USE(actor)   (((actor).header.flags & ACTOR_FLAG_IN_USE) != 0)

/* Set the scratchpad actor's mode: the byte SYS_DISPATCH_TASK dispatches on. */
#define ACTOR_SET_MODE(value) (SELF(TaskHeader)->mode = (value))

/* Run the scratchpad actor's handler for its mode, the first or the second of two. A statement macro: the
 * inline form does not match. Use it as the first statement of a function body. */
#define ACTOR_RUN_MODE_HANDLER(first, second) \
    Callback table[2] = {first, second};      \
    table[SELF(TaskHeader)->mode]()

/* Clear the actor's step: the current mode starts again at step 0. */
#define ACTOR_CLEAR_STEP() (SELF(TaskHeader)->step = 0)

/* Count the `field` of a task record down by one and keep the new value in `remaining`; the caller tests it. */
#define ACTOR_COUNT_DOWN(task, remaining, field) \
    (remaining)   = (task)->field - 1;           \
    (task)->field = (remaining)

/* Clear the actor's three tint bytes: the row draws untinted. A bare statement
 * macro: use it as a whole statement, never under an unbraced `if`. */
#define ACTOR_CLEAR_TINT()       \
    SELF(Actor)->tint.rgb.r = 0; \
    SELF(Actor)->tint.rgb.g = 0; \
    SELF(Actor)->tint.rgb.b = 0

/* `flags` bits. Bit 0 marks a row the update walks; bit 1 skips queuing the row's palette pair; bit 3 marks selection
 * voices queued on the row (@source: write:SND_SEQueueSelection@0x8015D71C, read:Area_AddActor@0x8014D4E0); bit 4 takes
 * the advance-stream tail after the step deltas; bit 5 makes the row's primitives semi-transparent; bit 6 hides the row
 * from the draw, walkability and entity-lookup paths; bit 7 marks a row culled outside the window. */
typedef enum ActorFlags {
    ACTOR_FLAG_IN_USE             = 1 << 0,
    ACTOR_FLAG_SKIP_PALETTE_STAGE = 1 << 1,
    ACTOR_FLAG_SELECTION_EFFECT   = 1 << 3,
    ACTOR_FLAG_STEP_MOVE          = 1 << 4,
    ACTOR_FLAG_SEMI_TRANSPARENT   = 1 << 5,
    ACTOR_FLAG_HIDDEN             = 1 << 6,
    ACTOR_FLAG_OFFSCREEN          = 1 << 7,
} ActorFlags;

/* `active_flags` bit 6 marks a row whose fields are set and usable. */
typedef enum ActorActiveFlags {
    ACTOR_ACTIVE_READY = 1 << 6,
} ActorActiveFlags;

/* `interaction_flags` bits. Bit 0 runs the area interaction handler; bits 1 and 2 select
 * the white and black fade handlers; bit 3 marks a path or movement step in
 * progress (set when a move starts, cleared on arrival); bit 4 starts the
 * map/message request; bit 5 dispatches the scenario record; bit 6 marks an actor
 * script running, which pauses the animation steps. */
typedef enum ActorInteractionFlags {
    ACTOR_INTERACTION_PENDING        = 1 << 0,
    ACTOR_INTERACTION_FADE_WHITE     = 1 << 1,
    ACTOR_INTERACTION_FADE_BLACK     = 1 << 2,
    ACTOR_INTERACTION_MOVING         = 1 << 3,
    ACTOR_INTERACTION_SCRIPT_REQUEST = 1 << 4,
    ACTOR_INTERACTION_SCRIPT_PENDING = 1 << 5,
    ACTOR_INTERACTION_SCRIPT_RUNNING = 1 << 6,
} ActorInteractionFlags;

/* `header.mode` of a field actor row, the index of g_ActorModeHandlers. A wander, flee, chase or route mode
 * that must turn sets mode TURN and keeps the old mode in Actor.vars[0]; END_SCRIPT and the route wait
 * restore it. */
typedef enum ActorMode {
    ACTOR_MODE_WANDER,         /* walks in short legs and turns at random */
    ACTOR_MODE_FLEE,           /* walks away from the leader while it is inside the actor's box */
    ACTOR_MODE_CHASE,          /* walks toward the leader while it is inside the actor's box */
    ACTOR_MODE_WANDER_HOME,    /* wanders without leaving its box around the spawn position */
    ACTOR_MODE_ROUTE,          /* runs a route script row of the area */
    ACTOR_MODE_ROUTE_WAIT,     /* counts down the wait a route script set */
    ACTOR_MODE_REQUEST_SCRIPT, /* raises the script request bit every frame */
    ACTOR_MODE_ATTACH,         /* follows the position of another actor */
    ACTOR_MODE_FADE_WHITE,     /* runs the fade to white */
    ACTOR_MODE_FADE_BLACK,     /* runs the fade to black */
    ACTOR_MODE_TURN,           /* turns toward target_direction one facing at a time */
    ACTOR_MODE_COUNT
} ActorMode;

/* `header.step` of a field actor row, the index of g_ActorPaceStepHandlers: when a move may start. */
typedef enum ActorPace {
    ACTOR_PACE_FREE,
    ACTOR_PACE_FREE_1,
    ACTOR_PACE_FREE_2,
    ACTOR_PACE_FREE_3,
    ACTOR_PACE_PARTY_STEP,        /* one move per change of bit 0 of the party step count */
    ACTOR_PACE_PARTY_STEP_DOUBLE, /* two moves per change of bit 0 */
    ACTOR_PACE_PARTY_STEP_BIT1,   /* one move per change of bit 1 */
    ACTOR_PACE_COUNT
} ActorPace;

/* `option_flags`, the spawn record's option byte. Bit 0 hides the row at spawn; bit 1
 * keeps its own route instead of the opposite facing; bit 2 drops the script
 * arm; bit 3 skips re-applying the route; bit 5 skips the animation-stream
 * advance; bit 6 is toggled by the route-step script opcode; bit 7 skips the walkability/target test and entity lookup. */
typedef enum ActorOptionFlags {
    ACTOR_OPT_HIDDEN_ON_SPAWN = 1 << 0,
    ACTOR_OPT_KEEP_FACING     = 1 << 1,
    ACTOR_OPT_NO_SCRIPT_START = 1 << 2,
    ACTOR_OPT_ROUTE_LOCKED    = 1 << 3,
    ACTOR_OPT_WAIT_STREAM     = 1 << 5,
    ACTOR_OPT_ROUTE_STEP      = 1 << 6,
    ACTOR_OPT_NO_TARGET       = 1 << 7,
} ActorOptionFlags;

/* The word at +0x54: the range table pointer, or the same word copied as an integer. */
typedef union ActorRange {
    s8*  table;
    s32* words;
    uptr raw;
} ActorRange;

ASSERT_PSX_SIZE(ActorRange, 0x04);

/* The word at +0x70: the scene flag-table byte alone, or the whole word. The word
 * packs voice numbers above the byte (SND_SEQueueSelection ORs them in,
 * Area_SceneSelectRecord masks and loads it); area code clears it or passes it
 * whole as the range mode of Game_FindPartyMemberAt. */
typedef union ActorVoiceFlags {
    u32 raw;
    u8  scene_flag;
} ActorVoiceFlags;

ASSERT_SIZE(ActorVoiceFlags, 0x04);

/* The role tail at +0x8C. Area code that tests the player's distance reads the half extents
 * of the box (Actor_IsAheadInHomeBox, Actor_PickFleeFacing, Actor_PickChaseFacing); the pond fish rows keep the
 * stamina gauge there (area030/04 func_801E026C), the maximum first. */
typedef union ActorTail {
    struct {
        s16 half_width;
        s16 half_height;
    } bounds;

    struct {
        u16 stamina_max;
        s16 stamina;
    } fishing;
} ActorTail;

ASSERT_SIZE(ActorTail, 0x04);

typedef union ActorRole {
    u8 value;
    u8 cloud_layer; /* the world-map cloud layer; two less is its texture row */
    u8 actor_slot;  /* the g_SpawnedActors row a helper actor was spawned in */
    u8 party_index; /* the party row the actor follows */
    u8 scene_id;    /* the scene record Area_SceneSelectRecord selects */
    u8 facing;
    u8 scene_event_flag;
    u8 turn_delta;
} ActorRole;

ASSERT_SIZE(ActorRole, 1);

#define ACTOR_PAD_96_BYTES           0x02
#define ACTOR_POOL_BYTES             0x1430
#define FISHING_SELECTION_SLOT_COUNT 34
#define PARTY_ACTOR_SPAN_HALVES      228

typedef struct Actor {
    TaskHeader header; /* 0x00 */
    /* The scratch of the routine that owns the actor; each routine uses it for its own purpose. */
    u8         vars[ACTOR_VAR_COUNT]; /* 0x03 */
    u8         option_flags;          /* 0x07 - ActorOptionFlags */
    u8         direction; /* 0x08 - the 1-based direction the actor faces; walk and draw scripts index by it */
    u8         timer;     /* 0x09 - counted up or down by the area step handlers */
    u8         counter;   /* 0x0A */
    ActorRole  param;     /* 0x0B */
    Vec3S32    vel;       /* 0x0C added to x, y and z each step; z is the signed vertical speed */
    /* The two arguments the spawner gives the routine that owns the actor, beside the scratch cells vars[4] (commu00: the party actor to sit on and the offset row). */
    s32        args[ACTOR_ARG_COUNT]; /* 0x18 */
    s32        gravity;               /* 0x20 added to vz each step */
    u8         active_flags;          /* 0x24 - ActorActiveFlags; bit 0x40 marks a usable row */
    u8         sheet_page;            /* 0x25 - sprite: texture page of the sheet (Party_MemberLoadSprite) */
    u8         sheet_row;             /* 0x26 - sprite: sheet row in the page; Party_MemberRemove stores other values */
    u8         clut_select;           /* 0x27 - sprite: CLUT selector (Area_BuildClut); battle number actors keep the
                                *        value they draw here */
    u8         palette_8bit;          /* 0x28 - sprite: palette type, nonzero draws 8-bit (Area_BuildClut) */
    u8         draw_layer;            /* 0x29 - the ordering-table layer GFX_AddPrim files its primitives in */
    u8         mirror;                /* 0x2A - sprite: mirror flag, 0 or 1 (Area_DrawObjectSprite) */
    u8 rotation; /* 0x2B - sprite: row of g_SpriteCellRotations that Area_AddGridActor reads (3 entries per row) */
    u16 script_section; /* 0x2C - the section of g_Scripts the actor's script_record is looked up in; AreaActorDef.script_section is copied here */
    u16 screen_x;       /* 0x2E - HUD banner and marker screen x */
    s16 screen_y;       /* 0x30 - HUD banner and marker screen y */
    s16 sort_key; /* 0x32 - signed: every matched user loads it with lh; the draw sort key the sprite draw builds (depth row in the high byte, a position byte below it) */
    WorldPos    pos;   /* 0x34; z integer is ground height */
    SpriteScale scale; /* 0x40 16.16; 0x10000 is full size */
    u8 scale_flag; /* 0x48 - nonzero draws the sprite scaled: Area_DrawObjectSprite adds draw mode bit 4 and clips by scale; commu00 calls it the reset flag */
    u8              script_step_count; /* 0x49 */
    u8              anim_delay;        /* 0x4A - sprite animation: ticks left in the step; fishing prompt rows hold
                                *        the prompt column here */
    u8              script_record;     /* 0x4B - the script-table record index */
    void*           sprite_section;    /* 0x4C - pointer to sprite/palette section or linked actor */
    u8*             script;            /* 0x50 - sprite animation: the step list, (delay, frame) byte pairs
                                *        (Script_Seek, Script_AnimStageStep); the fishing record keeps its item
                                *        pointer here */
    ActorRange      range_54;          /* 0x54 - range record; +2 range, +3 bit 0x10 */
    u16             script_pc;         /* 0x58 - sprite animation: byte position in the step list at script */
    u16             frame_cells;       /* 0x5A - sprite animation: offset of the current frame's cells in the table at
                                *        range_54 (Area_DrawObjectSprite) */
    ActorTint       tint;              /* 0x5C */
    s32             screen_depth;      /* 0x60 - RotTransPers depth / focus track result */
    Angle3          angle;             /* 0x64 */
    ActorVoiceFlags voice_flags;       /* 0x70 - see ActorVoiceFlags */
    u8              interaction_flags; /* 0x74 - ActorInteractionFlags */
    u8              timer_75;          /* 0x75 */
    u8              script_count;      /* 0x76 */
    u8              script_index;      /* 0x77 */
    u8              move_mode;         /* 0x78 - commu00 names this variant_state, area008 its
                                *        state_78 */
    u8              target_direction;  /* 0x79 */
    u8              callback_index;    /* 0x7A - index of the scenario callback table; 0xFF is none */
    u8        move_timer; /* 0x7B - walk-burst frames left (actor_wander); counts down, at 0 the next move is picked */
    u16       message_id; /* 0x7C - 16-bit signal; commu00 calls it the label id */
    u16       script_cursor; /* 0x7E */
    s32       walk_dest_x;   /* 0x80 - x the walk ends at */
    s32       walk_dest_y;   /* 0x84 - y the walk ends at */
    u32       best_dist_sq;  /* 0x88 */
    ActorTail ext;           /* 0x8C - see ActorTail */
    u16       roll_90;       /* 0x90 */
    u8        fish_row;      /* 0x92 - the pond row a fish swims in, 0-3; the
                                *        y limits are 62 - fish_row * 12
                                *        (area030/04 func_801DE5EC, func_801E03F8) */
    u8 fade_slot; /* 0x93 - the palette fade slot GFX_PaletteAllocFade returned for the actor's script tint and fade ops */
    u8 action_index; /* 0x94 - bits 0-6: row of the area action table the actor runs, 0x7F none; bit 7: the action ran once */
    u8 selector_context;           /* 0x95 */
    u8 pad_96[ACTOR_PAD_96_BYTES]; /* 0x96-0x97 */
} Actor;

ASSERT_OFFSET(Actor, header, 0x00);
ASSERT_OFFSET(Actor, direction, 0x08);
ASSERT_OFFSET(Actor, param, 0x0B);
ASSERT_OFFSET(Actor, vel, 0x0C);
ASSERT_OFFSET(Actor, args, 0x18);
ASSERT_OFFSET(Actor, gravity, 0x20);
ASSERT_OFFSET(Actor, active_flags, 0x24);
ASSERT_OFFSET(Actor, pos, 0x34);
ASSERT_PSX_OFFSET(Actor, range_54, 0x54);
ASSERT_PSX_OFFSET(Actor, tint, 0x5C);
ASSERT_PSX_OFFSET(Actor, angle, 0x64);
ASSERT_PSX_OFFSET(Actor, voice_flags, 0x70);
ASSERT_PSX_OFFSET(Actor, interaction_flags, 0x74);
ASSERT_PSX_OFFSET(Actor, script_index, 0x77);
ASSERT_PSX_OFFSET(Actor, callback_index, 0x7A);
ASSERT_PSX_OFFSET(Actor, message_id, 0x7C);
ASSERT_PSX_OFFSET(Actor, walk_dest_x, 0x80);
ASSERT_PSX_OFFSET(Actor, walk_dest_y, 0x84);
ASSERT_PSX_OFFSET(Actor, best_dist_sq, 0x88);
ASSERT_PSX_OFFSET(Actor, ext, 0x8C);
ASSERT_PSX_OFFSET(Actor, fish_row, 0x92);
ASSERT_PSX_SIZE(Actor, 0x98);

/* The shared 0x74-byte actor prefix used by Actor and ScrollActor. */
typedef struct ActorBase {
    TaskHeader      header;                /* 0x00 */
    u8              vars[ACTOR_VAR_COUNT]; /* 0x03 */
    u8              option_flags;          /* 0x07 */
    u8              direction;             /* 0x08 */
    u8              timer;                 /* 0x09 */
    u8              counter;               /* 0x0A */
    ActorRole       param;                 /* 0x0B */
    Vec3S32         vel;                   /* 0x0C */
    s32             args[ACTOR_ARG_COUNT]; /* 0x18 */
    s32             gravity;               /* 0x20 */
    u8              active_flags;          /* 0x24 */
    u8              sheet_page;            /* 0x25 */
    u8              sheet_row;             /* 0x26 */
    u8              clut_select;           /* 0x27 */
    u8              palette_8bit;          /* 0x28 */
    u8              draw_layer;            /* 0x29 */
    u8              mirror;                /* 0x2A */
    u8              rotation;              /* 0x2B */
    u16             script_section;        /* 0x2C */
    u16             screen_x;              /* 0x2E */
    s16             screen_y;              /* 0x30 */
    s16             sort_key;              /* 0x32 */
    WorldPos        pos;                   /* 0x34 */
    SpriteScale     scale;                 /* 0x40 */
    u8              scale_flag;            /* 0x48 */
    u8              script_step_count;     /* 0x49 */
    u8              anim_delay;            /* 0x4A */
    u8              script_record;         /* 0x4B */
    void*           sprite_section;        /* 0x4C */
    u8*             script;                /* 0x50 */
    ActorRange      range_54;              /* 0x54 */
    u16             script_pc;             /* 0x58 */
    u16             frame_cells;           /* 0x5A */
    ActorTint       tint;                  /* 0x5C */
    s32             screen_depth;          /* 0x60 */
    Angle3          angle;                 /* 0x64 */
    ActorVoiceFlags voice_flags;           /* 0x70 */
} ActorBase;

ASSERT_OFFSET(ActorBase, direction, 0x08);
ASSERT_OFFSET(ActorBase, vel, 0x0C);
ASSERT_OFFSET(ActorBase, pos, 0x34);
ASSERT_PSX_OFFSET(ActorBase, tint, 0x5C);
ASSERT_PSX_OFFSET(ActorBase, voice_flags, 0x70);
ASSERT_PSX_SIZE(ActorBase, 0x74);
DECOMP_STATIC_ASSERT(ActorBase_script_parity, DECOMP_OFFSETOF(ActorBase, script) == DECOMP_OFFSETOF(Actor, script));
DECOMP_STATIC_ASSERT(ActorBase_tint_parity, DECOMP_OFFSETOF(ActorBase, tint) == DECOMP_OFFSETOF(Actor, tint));
DECOMP_STATIC_ASSERT(ActorBase_angle_parity, DECOMP_OFFSETOF(ActorBase, angle) == DECOMP_OFFSETOF(Actor, angle));
DECOMP_STATIC_ASSERT(ActorBase_voice_flags_parity,
                     DECOMP_OFFSETOF(ActorBase, voice_flags) == DECOMP_OFFSETOF(Actor, voice_flags));

/* The scroll script's 0x80-byte actor record (D_80143F48, ends flush before g_SpawnedActors):
 * the shared 0x74-byte ActorBase prefix plus an embedded ScriptState at +0x74, without Actor's 0x80..0x97 walk tail. */
typedef struct ScrollActor {
    ActorBase   base;         /* 0x00; base.pos aliases g_PartyPos */
    ScriptState script_state; /* 0x74 */
} ScrollActor;

ASSERT_OFFSET(ScrollActor, base, 0x00);
ASSERT_PSX_OFFSET(ScrollActor, script_state, 0x74);
ASSERT_PSX_SIZE(ScrollActor, 0x80);

/* D_80143F48: the actor the area scroll script runs on (Actor_ScrollScriptStep). */
extern ScrollActor g_ScrollActor;

/* A party slot's turn ramp: each frame Actor_TurnRampStep and Area_StepActorWalk add the steps to Actor.angle until the counts run out. */
typedef struct ActorTurnRamp {
    u8     flags;     /* 0x00 - bit 0 set: Actor_StartSlopeTurnRamp leaves the ramp alone */
    s8     frames_xy; /* 0x01 */
    s8     frames_z;  /* 0x02 */
    u8     unk_03;    /* 0x03 */
    Angle3 delta;     /* 0x04 */
} ActorTurnRamp;

ASSERT_OFFSET(ActorTurnRamp, delta, 0x04);
ASSERT_SIZE(ActorTurnRamp, 0x10);

/* The four party slots and the entry a non-party actor uses. */
#define ACTOR_TURN_RAMP_COUNT 5

/* D_80146884 */
extern Actor* g_CurrentActor; /* 0x80146884 */
#define PARTY_ACTOR_COUNT 4
/* D_80146888 */
extern Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];

/* Stride-matched view of Actor.args[1] used by fishing selection loops. */
typedef struct FishingSelectionState {
    s32 state; /* 0x00 */
    u8  pad[sizeof(Actor) - 0x04];
} FishingSelectionState;

ASSERT_PSX_SIZE(FishingSelectionState, 0x98);

/* The four party rows that follow the 30 field actor rows in g_Actors; scripts and overlays index them by party slot. */
/* D_80147A58 */
FAKE_ALIAS_DECL(Actor g_PartyActors[PARTY_ACTOR_COUNT]);
FAKE_ALIAS_DECL(u8 D_80146889[ACTOR_POOL_BYTES]);
FAKE_ALIAS_DECL(FishingSelectionState D_801468A4[FISHING_SELECTION_SLOT_COUNT]);
FAKE_ALIAS_DECL(u8 D_801468BC[ACTOR_POOL_BYTES]);
FAKE_ALIAS_DECL(u8 D_801468E4[ACTOR_POOL_BYTES]);
FAKE_ALIAS_DECL(Actor D_80146920);
FAKE_ALIAS_DECL(WorldPos D_80146954);
FAKE_ALIAS_DECL(s16 D_80147B26[PARTY_ACTOR_SPAN_HALVES]);
FAKE_ALIAS_DECL(u32 D_80147B28);
FAKE_ALIAS_DECL(u32 D_80147B5C);

/* D_80147CB8 */
extern ActorTurnRamp g_ActorTurnRamps[ACTOR_TURN_RAMP_COUNT];

#endif
