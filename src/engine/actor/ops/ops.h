#ifndef OVERLAY_ACTOR_OPS_H
#define OVERLAY_ACTOR_OPS_H

#include "types.h"
#include "game/script.h"
#include "menu/gameui.h"

/* Opcodes 0x00 to 0x0F of the actor script: flow control. */
typedef enum ActorScriptFlow {
    ACTOR_SCRIPT_FLOW_JUMP             = 1, /* jump to the target; a labelled target seeks its label record */
    ACTOR_SCRIPT_FLOW_LOOP             = 2, /* args: [offset] [times]; jump back a counted number of times */
    ACTOR_SCRIPT_FLOW_CALL_AREA_SCRIPT = 3, /* args: [index]; call the area handler and take the task facing */
    ACTOR_SCRIPT_FLOW_IF_VAR_EQUALS =
        4, /* args: [value] [var] [then_lo] [then_hi] [else_lo] [else_hi]; branch on a script variable equal to the value */
    ACTOR_SCRIPT_FLOW_IF_VARS_EQUAL = 5, /* args: [var] [var] ...; branch when two script variables are equal */
    ACTOR_SCRIPT_FLOW_IF_VAR_LESS   = 6, /* args: [value] [var] ...; branch when the variable is below the value */
    ACTOR_SCRIPT_FLOW_IF_VARS_LESS  = 7, /* args: [var] [var] ...; branch when the first variable is below the second */
    ACTOR_SCRIPT_FLOW_IF_VAR_MASK   = 8, /* args: [mask] [var] ...; branch when the variable has any mask bit */
    ACTOR_SCRIPT_FLOW_IF_VARS_MASK =
        9, /* args: [var] [var] ...; branch when the first variable has any bit of the second */
    ACTOR_SCRIPT_FLOW_SKIP          = 10, /* skip the two-byte label record */
    ACTOR_SCRIPT_FLOW_END           = 11, /* end the script: cursor to the start */
    ACTOR_SCRIPT_FLOW_SHOW_BATTLERS = 12, /* args: [show]; show or hide the party battlers */
    ACTOR_SCRIPT_FLOW_SET_POSITION  = 13, /* args: [x] [x_half] [y] [y_half]; place the actor or the party */
    ACTOR_SCRIPT_FLOW_RUN_SCRIPT    = 14, /* args: [script] [flags] [route] ...; start an actor script */
    ACTOR_SCRIPT_FLOW_RUN_TALK_SCRIPT =
        15, /* args: [talk] [flags] [route] ...; start the script of the talk for the leading character */
} ActorScriptFlow;

/* Opcodes 0x60 to 0x66 of the actor script table. */
typedef enum ActorScriptFace {
    ACTOR_SCRIPT_FACE_SELECT_FACING  = 0x60, /* the script for the current facing */
    ACTOR_SCRIPT_FACE_SELECT_BASE_14 = 0x61, /* facing + bank base 0x14 */
    ACTOR_SCRIPT_FACE_SELECT_BASE_1C = 0x62, /* facing + bank base 0x1C */
    ACTOR_SCRIPT_FACE_SELECT_BASE_24 = 0x63, /* facing + bank base 0x24 */
    ACTOR_SCRIPT_FACE_SELECT_BASE_2C = 0x64, /* facing + bank base 0x2C */
    ACTOR_SCRIPT_FACE_AXIS_BASE_34   = 0x65, /* straighten to the axis facing, script base 0x34 + axis */
    ACTOR_SCRIPT_FACE_AXIS_BASE_10   = 0x66, /* straighten to the axis facing, script base 0x10 + axis */
} ActorScriptFace;

/* Opcodes 0x80 to 0x8C of the actor script table. */
typedef enum ActorScriptStage {
    ACTOR_SCRIPT_STAGE_SET_SCRIPT_ACTIVE   = 0x80, /* set GAME_FLAG_SCRIPT_ACTIVE */
    ACTOR_SCRIPT_STAGE_CLEAR_SCRIPT_ACTIVE = 0x81, /* clear GAME_FLAG_SCRIPT_ACTIVE */
    ACTOR_SCRIPT_STAGE_FADE_WHITE          = 0x82, /* set ACTOR_INTERACTION_FADE_WHITE on the cursor */
    ACTOR_SCRIPT_STAGE_FADE_BLACK          = 0x83, /* set ACTOR_INTERACTION_FADE_BLACK on the cursor */
    ACTOR_SCRIPT_STAGE_SET_TARGET_POS      = 0x84, /* args: [sel] [type]; set SCRATCH_WORK to a position */
    ACTOR_SCRIPT_STAGE_CAMERA_SCROLL       = 0x85, /* advance the camera scroll to the held cell, ramp height */
    ACTOR_SCRIPT_STAGE_SET_RECORD_INDEX    = 0x86, /* args: [index]; pick the actor/game record, halt cursor */
    ACTOR_SCRIPT_STAGE_TINT_DARK = 0x87, /* tint-darken handler for the actor type (g_ScriptTintDarkenStepHandlers) */
    ACTOR_SCRIPT_STAGE_TINT_LIGHT =
        0x88, /* tint-lighten handler for the actor type (g_ScriptTintLightenStepHandlers) */
    ACTOR_SCRIPT_STAGE_START_XA     = 0x89, /* args: [xa_id_u16]; SND_XAStartStream */
    ACTOR_SCRIPT_STAGE_SOUND_STUB   = 0x8A, /* args: [id_u16]; the empty sound stub SND_XAStreamNoop */
    ACTOR_SCRIPT_STAGE_WAIT_XA_IDLE = 0x8B, /* wait while the XA stream is not idle */
    ACTOR_SCRIPT_STAGE_SPAWN_AT     = 0x8C, /* args: [flag]; Actor_SpawnAt claims a slot at the actor */
} ActorScriptStage;

/* Opcodes 0x90 to 0x9F of the actor script: spawn a helper actor. */
typedef enum ActorScriptSpawn {
    ACTOR_SCRIPT_SPAWN_CLAIM_AT_SCREEN_FIRST =
        0x90, /* args: [dx] [dy]; Actor_ClaimSlot at the screen position; the opcode minus this is the helper type, 0 to 5 */
    ACTOR_SCRIPT_SPAWN_AT_ACTOR_FIRST =
        0x98, /* args: [dx] [dy]; Actor_SpawnAt at the actor; the opcode minus this is the helper type, 0 to 5 */
    ACTOR_SCRIPT_SPAWN_WAIT_ALIVE = 0x9F, /* hold the cursor while the spawned actor is in use */
} ActorScriptSpawn;

/* Opcodes 0xB0 to 0xBE of the actor script: sound. */
typedef enum ActorScriptSound {
    ACTOR_SCRIPT_SOUND_PLAY_SE           = 0xB0, /* args: [id]; SND_SEPlay */
    ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_1    = 0xB1, /* args: [id]; SND_SEPlay of id | 0x100 */
    ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_2    = 0xB2, /* args: [id]; SND_SEPlay of id | 0x200 */
    ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_3    = 0xB3, /* args: [id]; SND_SEPlay of id | 0x300 */
    ACTOR_SCRIPT_SOUND_PLAY_BGM          = 0xB4, /* args: [id]; SND_BGMPlay */
    ACTOR_SCRIPT_SOUND_FADE_OUT_BGM      = 0xB5, /* args: [id]; SND_BGMFadeOut */
    ACTOR_SCRIPT_SOUND_PLAY_SEQUENCE     = 0xB8, /* args: [a] [b] [c]; SND_SeqPlay */
    ACTOR_SCRIPT_SOUND_STOP_SEQUENCE     = 0xB9, /* args: [a] [b]; SND_SeqStop */
    ACTOR_SCRIPT_SOUND_FADE_IN_SEQUENCE  = 0xBA, /* args: [a] [b] [c] [d]; SND_SeqFadeIn */
    ACTOR_SCRIPT_SOUND_START_DECRESCENDO = 0xBB, /* args: [a] [b] [c] [d]; SND_StartDecrescendo */
    ACTOR_SCRIPT_SOUND_QUEUE_SE_VOLUME   = 0xBC, /* args: [se_u16] [a] [b]; SND_SEQueueVolume */
    ACTOR_SCRIPT_SOUND_PLAY_CUE          = 0xBD, /* args: [cue_u16] [index]; Actor_PlayCueByDistance */
    ACTOR_SCRIPT_SOUND_START_BGM         = 0xBE, /* args: [id]; SND_BGMStart */
} ActorScriptSound;

/* Opcodes 0xC0 to 0xCE of the actor script: palette fade, scale, tint, turning. */
typedef enum ActorScriptAppearance {
    ACTOR_SCRIPT_APPEARANCE_START_PALETTE_FADE =
        0xC0, /* args: [r] [g] [b] [steps]; claim a palette fade for the actor */
    ACTOR_SCRIPT_APPEARANCE_ADD_PALETTE_FADE   = 0xC1, /* args: [r] [g] [b]; raise the fade offset */
    ACTOR_SCRIPT_APPEARANCE_SUB_PALETTE_FADE   = 0xC2, /* args: [r] [g] [b]; lower the fade offset */
    ACTOR_SCRIPT_APPEARANCE_ADD_SCALE          = 0xC3, /* args: [mode] [x_hi] [x_lo] [y_hi] [y_lo]; grow the scale */
    ACTOR_SCRIPT_APPEARANCE_SUB_SCALE          = 0xC4, /* args: [mode] [x_hi] [x_lo] [y_hi] [y_lo]; shrink the scale */
    ACTOR_SCRIPT_APPEARANCE_SET_TRANSPARENCY   = 0xC5, /* args: [flags]; semi-transparent bit and blend mode */
    ACTOR_SCRIPT_APPEARANCE_ADD_TINT           = 0xC6, /* args: [r] [g] [b]; raise the tint */
    ACTOR_SCRIPT_APPEARANCE_ADD_SCALE_AND_MOVE = 0xC7, /* args: scale x y, position x y z; grow and shift together */
    ACTOR_SCRIPT_APPEARANCE_TURN_TO =
        0xC8, /* args: [facing] [dir]; turn one step toward the facing, repeat until reached */
    ACTOR_SCRIPT_APPEARANCE_SET_UNK_2B = 0xC9, /* args: [value]; store in the actor record */
    ACTOR_SCRIPT_APPEARANCE_SET_UNK_94 = 0xCA, /* args: [value]; store in the current actor */
    ACTOR_SCRIPT_APPEARANCE_SELECT_SCENE_SCRIPT =
        0xCB, /* args: [scene_hi] [scene_lo] [script] [flag]; select a scene record and its script */
    ACTOR_SCRIPT_APPEARANCE_WAIT_UNTIL_MOVE_ENDS = 0xCC, /* hold the cursor while the interaction is moving */
    ACTOR_SCRIPT_APPEARANCE_FREE_PALETTE_FADE    = 0xCD, /* release the actor palette fade */
    ACTOR_SCRIPT_APPEARANCE_TURN_TO_PARTY        = 0xCE, /* turn one step toward the party leader facing the actor */
} ActorScriptAppearance;

/* Opcodes 0xD0 to 0xDF of the actor script: camera, waits, cell palette. */
typedef enum ActorScriptWait {
    ACTOR_SCRIPT_WAIT_SNAP_PARTY_TO_SCROLL = 0xD0, /* put the party at the scroll target */
    ACTOR_SCRIPT_WAIT_PLAY_CUE_ON_SCRIPT =
        0xD1, /* args: [cue_hi] [cue_lo] [pc] [index]; play a cue when the script reaches the record */
    ACTOR_SCRIPT_WAIT_TOGGLE_ROUTE_STEP    = 0xD2, /* toggle the route-step option bit */
    ACTOR_SCRIPT_WAIT_TOGGLE_NO_TARGET     = 0xD3, /* toggle the no-target option bit */
    ACTOR_SCRIPT_WAIT_SET_PARTY_SLOT_MOVE  = 0xD4, /* args: three position deltas and a step count; move a party slot */
    ACTOR_SCRIPT_WAIT_WAIT_PARTY_SLOT_MOVE = 0xD5, /* hold while the party slot is moving */
    ACTOR_SCRIPT_WAIT_TOGGLE_PARTY_SLOT    = 0xD6, /* toggle a party slot flag */
    ACTOR_SCRIPT_WAIT_SET_UNK_06           = 0xD7, /* args: [value]; store in the interaction state */
    ACTOR_SCRIPT_WAIT_UNLOCK_SCROLL        = 0xD8, /* clear the scroll lock */
    ACTOR_SCRIPT_WAIT_WAIT_MESSAGE         = 0xD9, /* hold while a message request runs */
    ACTOR_SCRIPT_WAIT_WAIT_WINDOW_EFFECT   = 0xDA, /* hold while the window effect is busy */
    ACTOR_SCRIPT_WAIT_MOVE_AND_SET_CELL_PALETTE =
        0xDB,                                    /* apply the velocity, follow the height, then set the cell palette */
    ACTOR_SCRIPT_WAIT_SET_CELL_PALETTE   = 0xDC, /* set the palette of the actor cell */
    ACTOR_SCRIPT_WAIT_CLEAR_CELL_PALETTE = 0xDD, /* clear the palette of the actor cell */
    ACTOR_SCRIPT_WAIT_CALL_AREA_SCRIPT   = 0xDE, /* args: [index]; call the area handler */
    ACTOR_SCRIPT_WAIT_WAIT_BATTLE        = 0xDF, /* hold while a battle request runs */
} ActorScriptWait;

/* Opcodes 0xE0 to 0xEF of the actor script: start and end scripts, actor flags. */
typedef enum ActorScriptControl {
    ACTOR_SCRIPT_CONTROL_START_FACING_PARTY =
        0xE0, /* args: [wait]; script of the facing opposite the leader, mark the interaction moving */
    ACTOR_SCRIPT_CONTROL_START_SELECTED = 0xE1, /* args: [script] [wait]; select the actor script and mark it pending */
    ACTOR_SCRIPT_CONTROL_SET_WAIT       = 0xE2, /* args: [wait_hi] [wait_lo]; set the interaction wait */
    ACTOR_SCRIPT_CONTROL_START_DIRECTION = 0xE3, /* args: [wait]; start with the current direction */
    ACTOR_SCRIPT_CONTROL_RELEASE_ROUTE   = 0xE4, /* release the route lock and the wait on the stream */
    ACTOR_SCRIPT_CONTROL_END_SCRIPT      = 0xE5, /* end the script and restore the actor mode */
    ACTOR_SCRIPT_CONTROL_CLEAR_ACTOR     = 0xE6, /* clear the actor header flags */
    ACTOR_SCRIPT_CONTROL_SELECT_ROUTE    = 0xE7, /* args: [route]; select the scene route and stop moving */
    ACTOR_SCRIPT_CONTROL_SET_UNK_04      = 0xE8, /* args: [value]; store in the interaction state */
    ACTOR_SCRIPT_CONTROL_RUN_ACTOR       = 0xE9, /* args: seven bytes; run the actor along its route, hold until done */
    ACTOR_SCRIPT_CONTROL_SET_TINT        = 0xEA, /* args: [r] [g] [b] [steps]; fade or set the actor tint */
    ACTOR_SCRIPT_CONTROL_TOGGLE_HIDDEN   = 0xEB, /* toggle the hidden flag */
    ACTOR_SCRIPT_CONTROL_TOGGLE_NO_SCRIPT_START = 0xEC, /* toggle the no-script-start option */
    ACTOR_SCRIPT_CONTROL_TOGGLE_ROUTE_LOCK      = 0xED, /* toggle the route-lock option */
    ACTOR_SCRIPT_CONTROL_TOGGLE_WAIT_STREAM     = 0xEE, /* toggle the wait-stream option */
    ACTOR_SCRIPT_CONTROL_MARK_MOVING            = 0xEF, /* mark the interaction moving */
} ActorScriptControl;

/* Opcodes 0xF0 to 0xFF of the actor script table. */
typedef enum ActorScriptMotion {
    ACTOR_SCRIPT_MOTION_CLEAR_SCRIPT_ACTIVE = 0xF0, /* clear GAME_FLAG_SCRIPT_ACTIVE */
    ACTOR_SCRIPT_MOTION_SET_SCRIPT_ACTIVE   = 0xF1, /* set GAME_FLAG_SCRIPT_ACTIVE */
    ACTOR_SCRIPT_MOTION_MOVE_SCRIPT         = 0xF2, /* args: [script_id] [steps]; start the move script */
    ACTOR_SCRIPT_MOTION_MOVE_SCRIPT_RAMP_Z  = 0xF3, /* args: [script_id] [steps] [z]; also ramp vz to z */
    ACTOR_SCRIPT_MOTION_SET_Z_VELOCITY      = 0xF4, /* args: [z] [steps]; vz to target, stop vx and vy */
    ACTOR_SCRIPT_MOTION_STOP_MOVING         = 0xF5, /* clear GAME_CURSOR_FLAG_MOVING */
    ACTOR_SCRIPT_MOTION_SET_SCENARIO_STATE  = 0xF6, /* args: [value] -> g_ScenarioState.step */
    ACTOR_SCRIPT_MOTION_WALK_TO             = 0xF7, /* args: [x] [y] [steps]; step to the cell, z follows */
    ACTOR_SCRIPT_MOTION_SET_ACTOR_MODE      = 0xF8, /* args: [mode]; Area_SetActorMode stores mode and walk fields */
    ACTOR_SCRIPT_MOTION_WAIT_WALK_ROUTE     = 0xF9, /* args: [a] [b]; step the walk, wait while it runs */
    ACTOR_SCRIPT_MOTION_SET_Z_POSITION      = 0xFA, /* args: [id] [keep] [z]; set z, stop the z move */
    ACTOR_SCRIPT_MOTION_SET_CELL_PALETTE    = 0xFB, /* Area_CellSetPalette at the cell; cue 1.3 when set */
    ACTOR_SCRIPT_MOTION_CLEAR_CELL_PALETTE  = 0xFC, /* Area_CellClearPalette at the cell; cue 1.3, cleared */
    ACTOR_SCRIPT_MOTION_WAIT_SCRIPT_READY   = 0xFD, /* wait while the script stream reports not ready */
    ACTOR_SCRIPT_MOTION_PLAY_CUE_ON_SCRIPT  = 0xFE, /* args: [cue] [pc]; play 0x200|cue when record changed */
    ACTOR_SCRIPT_MOTION_WAIT                = 0xFF, /* hold the cursor at this record */
} ActorScriptMotion;

/* The page of a sound effect id: the page opcodes 0xB1 to 0xB3 add it to the id. */
#define SCRIPT_SE_PAGE(page)         ((page) << 8)

/* The flags operand of the run script opcodes 0x0E and 0x0F. */
#define ACTOR_SCRIPT_RUN_STEP_MOVE   0x1 /* the actor moves in steps */
#define ACTOR_SCRIPT_RUN_BEGIN       0x2 /* start the script at a route row: one more operand follows */

/* The operand at offset N after the opcode of the script at STATE->cursor in the stream BASE; a 16-bit operand is big-endian. */
#define SCRIPT_ARG8(base, state, n)  ((base + (state)->cursor)[n])
#define SCRIPT_ARG16(base, state, n) (SCRIPT_ARG8(base, state, n) << 8 | SCRIPT_ARG8(base, state, (n) + 1))

/* func_801A8F94 */
u8   Script_OpsUpdateFlow(ScriptState* state, ScriptStream base, s32 seed);
/* func_801A96E4 */
void Script_OpsRunSound(ScriptState* state, ScriptStream base);
/* func_801A9944 */
u8   Script_OpsRunControl(ScriptState* sub, ScriptStream target, u8 value);
/* func_801A9DE8 */
u8   Script_OpsRunMotion(ScriptState* state, ScriptStream table, u8 value);
/* func_801AA470 */
u8   Script_OpsRunWait(ScriptState* state, ScriptStream base, u8 value);
/* func_801AAB00 */
u8   Script_OpsRunAppearance(ScriptState* sub, ScriptStream stream, u8 value);
/* func_801AB458 */
u8   Script_OpsRunStage(ScriptState* state, ScriptStream table, u8 value);
/* func_801AB8B0 */
s32  Script_OpsRunSpawn(ScriptState* state, ScriptStream table, s32 value);
/* func_801ABA24 */
u8   Script_OpsRunFace(ScriptState* sub, ScriptStream target, u8 value);

#endif
