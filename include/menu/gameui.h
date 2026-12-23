#ifndef MENU_GAMEUI_H
#define MENU_GAMEUI_H

#include "types.h"
#include "gfx/prim.h"
#include "game/game.h"
#include "common/geometry.h"
#include "match/match.h"
#include "sys/task.h"
#include "menu/message_ids.h"

/* The text, panel and cue handlers share this state block. */
typedef struct MenuState {
    Vec2U16 text;            /* 0x00 */
    Vec2U16 origin;          /* 0x04 */
    u8      step_id;         /* 0x08 */
    u8      panel_index;     /* 0x09 */
    s8      last_row;        /* 0x0A */
    s8      selection_index; /* 0x0B */
    s16     cue_counter;     /* 0x0C */
    s16     cue_timer;       /* 0x0E */
} MenuState;

ASSERT_OFFSET(MenuState, text, 0x00);
ASSERT_OFFSET(MenuState, origin, 0x04);
ASSERT_OFFSET(MenuState, step_id, 0x08);
ASSERT_OFFSET(MenuState, panel_index, 0x09);
ASSERT_OFFSET(MenuState, last_row, 0x0A);
ASSERT_OFFSET(MenuState, selection_index, 0x0B);
ASSERT_OFFSET(MenuState, cue_counter, 0x0C);
ASSERT_OFFSET(MenuState, cue_timer, 0x0E);
ASSERT_SIZE(MenuState, 0x10);

/* The front-end step record behind g_UIMessageState: UI_MessagePhaseEnd walks the timer,
 * phase, cursor and flag fields; the other units read only its first byte. */
#define MESSAGE_STATE_PAD_2C_BYTES  2
#define MESSAGE_CHOICE_ROW_COUNT    8
#define UI_TEXT_CURSOR_PAD_07_BYTES 3
#define MESSAGE_OFFSET_FLEX_COUNT   1
#define UI_MESSAGE_TIMER_BYTES      2
#define BGM_SELECTION_SLOT_BYTES    246
#define BGM_SELECTION_SEQ_BYTES     245

typedef struct MessageState {
    u8        state;                                  /* 0x00 */
    u8        step;                                   /* 0x01 */
    u8        choice_mode;                            /* 0x02 */
    u8        choice_step;                            /* 0x03 */
    u16       flags;                                  /* 0x04 */
    u8        count;                                  /* 0x06 */
    u8        return_count;                           /* 0x07 */
    u16       request;                                /* 0x08 */
    u16       choice_timer;                           /* 0x0A */
    u8*       entry;                                  /* 0x0C */
    u8*       cursor;                                 /* 0x10 */
    u8*       return_cursor;                          /* 0x14 */
    u8        phase;                                  /* 0x18 */
    u8        index;                                  /* 0x19 */
    s8        dx;                                     /* 0x1A */
    s8        dy;                                     /* 0x1B */
    MenuState window;                                 /* 0x1C - aliases g_UIMessageWindow */
    u8        pad_2C[MESSAGE_STATE_PAD_2C_BYTES];     /* 0x2C */
    u8        panel_placement;                        /* 0x2E - aliases g_UIPanelPlacement */
    u8        choice_row_y[MESSAGE_CHOICE_ROW_COUNT]; /* 0x2F - aliases D_801490CF (choice panel row Y coordinates) */
    u8        pad_37;                                 /* 0x37 */
} MessageState;

ASSERT_OFFSET(MessageState, state, 0x00);
ASSERT_OFFSET(MessageState, step, 0x01);
ASSERT_OFFSET(MessageState, choice_mode, 0x02);
ASSERT_OFFSET(MessageState, choice_step, 0x03);
ASSERT_OFFSET(MessageState, flags, 0x04);
ASSERT_OFFSET(MessageState, count, 0x06);
ASSERT_OFFSET(MessageState, return_count, 0x07);
ASSERT_OFFSET(MessageState, request, 0x08);
ASSERT_OFFSET(MessageState, choice_timer, 0x0A);
ASSERT_PSX_OFFSET(MessageState, entry, 0x0C);
ASSERT_PSX_OFFSET(MessageState, cursor, 0x10);
ASSERT_PSX_OFFSET(MessageState, return_cursor, 0x14);
ASSERT_PSX_OFFSET(MessageState, phase, 0x18);
ASSERT_PSX_OFFSET(MessageState, index, 0x19);
ASSERT_PSX_OFFSET(MessageState, dx, 0x1A);
ASSERT_PSX_OFFSET(MessageState, dy, 0x1B);
ASSERT_PSX_OFFSET(MessageState, window, 0x1C);
ASSERT_PSX_OFFSET(MessageState, panel_placement, 0x2E);
ASSERT_PSX_OFFSET(MessageState, choice_row_y, 0x2F);
ASSERT_PSX_SIZE(MessageState, 0x38);

/* The text cursor state block (flush before g_UITextFormatBuffer). */
typedef struct UITextCursorState {
    u16 x;            /* 0x00 - D_80145ACA */
    u16 y;            /* 0x02 - D_80145ACC */
    u16 line_start_x; /* 0x04 - D_80145ACE */
    u8  style;        /* 0x06 - D_80145AD0 */
    u8  pad_07[UI_TEXT_CURSOR_PAD_07_BYTES];
} UITextCursorState;

ASSERT_SIZE(UITextCursorState, 0x0A);

/* retail addresses */

/* The menu header bar every screen draws at the top: geometry in pixels, y at its resting row. */
#define MENU_HEADER_X           20
#define MENU_HEADER_Y           18
#define MENU_HEADER_WIDTH       280
#define MENU_HEADER_HEIGHT      19
#define MENU_HEADER_SHORT_WIDTH 72

/* Draw the menu header bar at its resting row in the player's window style. */
#define MENU_DRAW_HEADER()                                                                                 \
    Menu_DrawHeaderBar(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_WindowStyle)

/* Where the shop and save screens put their prompt line, the Zenny window and the save slot list. */
#define MENU_PROMPT_X       28
#define MENU_PROMPT_Y       22
#define MENU_ZENNY_WINDOW_X 98
#define MENU_ZENNY_WINDOW_Y 40
#define SAVE_SLOTS_X        32
#define SAVE_SLOTS_Y        48

/* The rows of the equip stat window, top to bottom. */
typedef enum EquipStatRow {
    EQUIP_STAT_ROW_POWER   = 0,
    EQUIP_STAT_ROW_DEFENSE = 1,
    EQUIP_STAT_ROW_AGILITY = 2,
} EquipStatRow;

/* A message table (the wiki calls this a message bank): u16 byte offsets from the table start, then the records. */
typedef struct MessageTable {
    u16 offsets[MESSAGE_OFFSET_FLEX_COUNT];
} MessageTable;

ASSERT_SIZE(MessageTable, 0x2);

#define AREA_MESSAGE_TABLE            MEM_PTR(MessageTable, PSX_ARENA_TEXT)
#define MESSAGE_TABLE_TEXT(table, id) ((u8*)(table) + (table)->offsets[id])

/* The most bytes of a text record UI_TextDraw draws. */
#define TEXT_LENGTH_MAX               0xFF

/* Sizes of the framed windows the menu overlays draw with UI_WindowDraw. */
#define MENU_CHARACTER_WINDOW_WIDTH   125
#define MENU_CHARACTER_WINDOW_HEIGHT  48
#define MENU_EQUIP_STAT_WINDOW_WIDTH  108
#define MENU_EQUIP_STAT_WINDOW_HEIGHT 48
#define MENU_EQUIP_STAT_ROWS          3  /* power, defense and agility */
#define MENU_EQUIP_STAT_INSET         3  /* window offset from the panel origin */
#define MENU_EQUIP_STAT_VALUE_X       44 /* stat value column, from the panel origin */
#define MENU_EQUIP_STAT_VALUE_Y       8  /* first stat value row */
#define MENU_EQUIP_STAT_LABEL_X       5
#define MENU_EQUIP_STAT_LABEL_Y       6
#define MENU_EQUIP_STAT_ROW_HEIGHT    15
#define MENU_EQUIP_STAT_PORTRAIT_X    70
#define MENU_EQUIP_STAT_PORTRAIT_Y    2
#define MENU_EQUIP_STAT_LABEL_SIZE    6 /* bytes per label of g_MenuEquipStatLabels */
#define MENU_ZENNY_WINDOW_WIDTH       101
#define MENU_ZENNY_WINDOW_HEIGHT      16
#define MENU_PLAY_TIME_WINDOW_WIDTH   85
#define MENU_PLAY_TIME_WINDOW_HEIGHT  16
#define MENU_INVENTORY_WINDOW_WIDTH   153
#define MENU_INVENTORY_WINDOW_HEIGHT  154
#define MENU_INVENTORY_TOP_HEIGHT     20
#define MENU_INVENTORY_BOTTOM_HEIGHT  8
#define MENU_STAT_WINDOW_WIDTH        148
#define MENU_STAT_WINDOW_HEIGHT       45
#define MENU_SAVE_SLOT_WINDOW_WIDTH   200
#define MENU_SAVE_SLOT_WINDOW_HEIGHT  48
#define MENU_FORMATION_WINDOW_WIDTH   69
#define MENU_FORMATION_WINDOW_HEIGHT  48
#define MENU_EXPERIENCE_WINDOW_WIDTH  101
#define MENU_EXPERIENCE_WINDOW_HEIGHT 37
#define MENU_EXPERIENCE_NEXT_X        0x26 /* caption column of the NEXT value */
#define MENU_EXPERIENCE_EXP_X         0x2C /* caption column of the EXP value */
#define MENU_EXPERIENCE_CAPTION_Y     7
#define MENU_EXPERIENCE_VALUE_X       0x15
#define MENU_EXPERIENCE_VALUE_Y       0x1A

/* The requested message id: 0xFFFF means no message. */
#define MESSAGE_NONE                  0xFFFF
#define MESSAGE_REQUEST_CLEAR()       (g_UIMessageState.request = MESSAGE_NONE)

/* The player's menu choice at 0x801490C7 (MenuState.selection_index): zero while no answer is selected, nonzero once the player picks one. */
/* An alias byte of g_UIMessageWindow.selection_index: the area overlays read it as a plain byte, and the member access changes their code. */
/* D_801490C7 */
FAKE_ALIAS_DECL(s8 g_UIMessageChoice);
#define MENU_SELECTION_IDLE()  (g_UIMessageChoice == 0)
#define MENU_SELECTION_ARMED() (g_UIMessageChoice != 0)

/* The window effect has finished (idle) or is still running (busy): thread 2's state word. */
#define WINDOW_EFFECT_IDLE()   (g_SysThreads[2].state == 0)
#define WINDOW_EFFECT_BUSY()   (g_SysThreads[2].state != 0)

/* A countdown timer expires when the decrement reaches zero. */
#define TIMER_EXPIRED(timer)   (--(timer) == 0)
/* EMI_ArchiveLoadFamily packs the loaded archive's index (low 7 bits) with the family-0 (PL) marker bit; readers mask the index off. */
#define EMI_LOADED_INDEX_MASK  0x7F
#define EMI_LOADED_PL          0x80

/* The window and frontend system: a state machine (game state, window state,
 * substate, timer and the fade/phase words below) drives text boxes, choices
 * and transitions. The game, shop, start-menu and scenario overlays read these
 * words; the shared calls resolve resources, decode pad input and queue cues.
 * Format: @source: wiki:data/text. */

/* The work-list draw flags in g_AreaDrawFlags: the draw pass sorts the work table by its key, then walks the records the set bits ask for. */
typedef enum AreaDrawFlags {
    AREA_DRAW_SORTED_RECORDS          = 1 << 0,
    AREA_DRAW_NEGATIVE_DEPTH          = 1 << 1,
    AREA_DRAW_CELL_LAYERS             = 1 << 2,
    AREA_DRAW_APPEND_ACTOR_PRIMITIVES = 1 << 3,
    AREA_DRAW_APPEND_AREA_PRIMITIVES  = 1 << 4,
    AREA_DRAW_ALL_FLAGS               = AREA_DRAW_SORTED_RECORDS | AREA_DRAW_NEGATIVE_DEPTH | AREA_DRAW_CELL_LAYERS |
        AREA_DRAW_APPEND_ACTOR_PRIMITIVES | AREA_DRAW_APPEND_AREA_PRIMITIVES,
} AreaDrawFlags;

/* The frontend channel word g_UIWindowChannel: the window script machine, the selection passes and the shop/start overlays share it. */
typedef enum FrontendFlags {
    FRONTEND_FLAG_TIMER_ACTIVE    = 1 << 0,
    FRONTEND_FLAG_CONFIRM         = 1 << 1,
    FRONTEND_FLAG_SELECTION       = 1 << 2,
    FRONTEND_FLAG_REQUEST_PENDING = 1 << 3,
    FRONTEND_FLAG_NO_INPUT_WAIT   = 1 << 4,
    FRONTEND_FLAG_ADVANCE_REQUEST = 1 << 6,
    FRONTEND_FLAG_MODE_LATCH      = 1 << 7,
    FRONTEND_FLAG_FORCE_STEP      = 1 << 8,
} FrontendFlags;

/* The request code that field code writes to g_GameRequest. */
typedef enum GameRequest {
    GAME_REQUEST_IDLE         = 0,
    GAME_REQUEST_MENU         = 1, /* state 3 */
    GAME_REQUEST_MESSAGE      = 2, /* state 4, the message window wait */
    GAME_REQUEST_BATTLE       = 3, /* state 5 */
    GAME_REQUEST_CAMERA_LOOK  = 4, /* state 6, Game_CameraLookUpdate: free camera orbit */
    GAME_REQUEST_AREA_CHANGE  = 5, /* state 1 */
    GAME_REQUEST_SHOP         = 6, /* state 7 */
    GAME_REQUEST_ABILITY_MENU = 7, /* state 9; scena06 writes it */
    GAME_REQUEST_SHISU = 8, /* state 10; scena11 Scene_ParchPart1Run writes it (script var 0 at 7, and its step 11) */
    GAME_REQUEST_SCENE_CAMERA = 9, /* state 11 */
} GameRequest;

/* Open the area message `id` and park the game on its window until it closes. */
#define MESSAGE_START_WAIT(id)           \
    UI_MessageStartArea(id);             \
    g_GameRequest = GAME_REQUEST_MESSAGE

/* The rows of g_MasterMenuStepHandlers, the steps of the master menu g_MenuMasterStep selects; each is named for its handler. */
typedef enum MasterStep {
    MASTER_STEP_START      = 0, /* Master_Start */
    MASTER_STEP_GREETING   = 1, /* Master_UpdateGreeting */
    MASTER_STEP_OFFER      = 2, /* Master_UpdateOffer */
    MASTER_STEP_ENROLL     = 3, /* Master_UpdateEnroll */
    MASTER_STEP_QUIT       = 4, /* Master_UpdateQuit */
    MASTER_STEP_LESSON     = 5, /* Master_UpdateLesson */
    MASTER_STEP_APPLY_MODE = 6, /* Menu_ApplyMasterMode */
} MasterStep;

/* The rows of g_GameModeHandlers, the full-screen modes Game_UpdateMain runs. */

/* The main state machine index, a GameMode value. */
/* D_80143B90 */
FAKE_ALIAS_DECL(u16 g_GameMode);
/* The request code, a GameRequest value. */
/* D_80143BB0 */
FAKE_ALIAS_DECL(u8 g_GameRequest);
/* D_80143F02, a copy of the current AreaLoad.flags (AreaLoadFlags). A unit
 * that reads it as volatile (etc/game/00) defines FAKE_DECL_GAME_REQUEST_FLAGS_VOLATILE
 * before its first include. */
#ifdef FAKE_DECL_GAME_REQUEST_FLAGS_VOLATILE
/* D_80143F02 */
FAKE_ALIAS_DECL(volatile u8 g_GameRequestFlags);
#else
FAKE_ALIAS_DECL(u8 g_GameRequestFlags);
#endif

/* Not volatile: the qualifier changes the generated order in the scena00 drawer. */
/* D_80143C40 */
FAKE_ALIAS_DECL(u16 g_UIWindowEffectBusy);

/* The screen effects UI_ModeSet starts, by index into g_UIModeLocals. */
typedef enum UIMode {
    UI_MODE_FADE_OUT         = 0,
    UI_MODE_FADE_IN          = 1,
    UI_MODE_FAST_FADE_OUT    = 2,
    UI_MODE_FAST_FADE_IN     = 3,
    UI_MODE_SLOW_FADE_OUT    = 4,
    UI_MODE_SLOW_FADE_IN     = 5,
    UI_MODE_LAYER_FADE_OUT   = 6,
    UI_MODE_LAYER_FADE_IN    = 7,
    UI_MODE_WHITE_OUT        = 8,
    UI_MODE_WHITE_IN         = 9,
    UI_MODE_ZOOM_OUT         = 10,
    UI_MODE_ZOOM_IN          = 11,
    UI_MODE_BLACK_HOLD       = 12,
    UI_MODE_LONG_FADE_OUT    = 13,
    UI_MODE_LONG_FADE_IN     = 14,
    UI_MODE_LONG_WHITE_OUT   = 15,
    UI_MODE_LONG_WHITE_IN    = 16,
    UI_MODE_LONG_ZOOM_OUT    = 17,
    UI_MODE_CAMERA_ZOOM_OUT  = 18,
    UI_MODE_SLOWEST_FADE_OUT = 19,
    UI_MODE_SPIN_OUT         = 20,
} UIMode;

/* D_80143C90 */
FAKE_ALIAS_DECL(u16 g_UIModeLocal);
/* D_80143F1E */
FAKE_ALIAS_DECL(u8 g_GameEntryMode);
/* D_80145024 */
/* D_80145024 */
FAKE_ALIAS_DECL(u8 g_EmiLoadedCharacterIndex);
FAKE_ALIAS_DECL(u8 g_SaveGameFlags);
/* D_80145A54 */
extern u16 g_GfxTransferDestParams[GFX_TRANSFER_PARAM_COUNT];
FAKE_ALIAS_DECL(u16 g_GfxTransferDestY);

/* D_80145ACA */
extern u16 g_UITextCursorX;
/* D_80145ACC */
extern u16 g_UITextCursorY;
/* D_80145ACE */
extern u16 g_UITextLineStartX;
/* D_80145AD0 */
extern u8  g_UITextCursorStyle;
FAKE_ALIAS_DECL(u8 g_SaveFormatSlotDigit);
FAKE_ALIAS_DECL(u16 g_CameraOrbitAngleY);
/* D_80148210 */
extern ScriptState* g_ScriptState;
/* D_8014832C */
extern u8           g_AreaDrawActorCount;
/* D_8014832D */
extern u8           g_AreaGridActorCount;
/* D_8014832E */
extern u8           g_AreaDrawFlags;
FAKE_ALIAS_DECL(u8 g_ShopSubPanelState);
FAKE_ALIAS_DECL(u8 g_MenuCommandPanelId);
FAKE_ALIAS_DECL(u8 g_MenuCommandPanelMode);
FAKE_ALIAS_DECL(u8 g_ShopSkillPanelId);
FAKE_ALIAS_DECL(u8 g_ShopSkillPanelMode);
FAKE_ALIAS_DECL(u16 g_ShopSkillPanelX);
FAKE_ALIAS_DECL(u16 g_ShopSkillPanelY);
FAKE_ALIAS_DECL(u8 g_ShopSkillPanelMember);
FAKE_ALIAS_DECL(u8 g_ShopSkillPanelMark);
FAKE_ALIAS_DECL(u8 g_ShopSkillPanelFlags);
/* D_801483C3 */
FAKE_ALIAS_DECL(volatile u8 g_BattleMessageState);
FAKE_ALIAS_DECL(u16 g_MenuListPanelX);
FAKE_ALIAS_DECL(u16 g_MenuListPanelY);
FAKE_ALIAS_DECL(u8 g_ShopSkillListFirst);
FAKE_ALIAS_DECL(u8 g_ShopSkillListScroll);
/* The SPU has 24 voices; the sound system has 7 SEP/VAB slots. */
#define SND_VOICE_COUNT 24
#define SND_SLOT_COUNT  7

/* D_80148FB0 */
extern s8           g_SndVABIds[SND_SLOT_COUNT];
/* D_80148FC8 */
extern s8           g_SndVoiceVolume[SND_VOICE_COUNT];
/* D_80148FE0 */
extern u8           g_SndVoiceFadeCounters[SND_VOICE_COUNT];
/* D_80148FF8 */
extern u8           g_SndVoiceTargetVolume[SND_VOICE_COUNT];
/* D_801490A0 */
extern MessageState g_UIMessageState;
/* D_801490A2 */
FAKE_ALIAS_DECL(u8 g_UIMessageChoiceMode);
/* Shared selection counter read by etc/game/00 and etc/shop/00. */
/* D_801490A4 */
FAKE_ALIAS_DECL(volatile u16 g_UIWindowChannel);
/* D_801490A6 */
FAKE_ALIAS_DECL(u8 g_UIMessageStateTimer[UI_MESSAGE_TIMER_BYTES]);

/* D_801490A8 */
FAKE_ALIAS_DECL(u16 g_UIMessageRequest);
/* D_801490AA */
FAKE_ALIAS_DECL(u16 g_UIMessageChoiceTimer);
/* D_801490BA and D_801490BB use scalar loads for the cursor animation. */
FAKE_ALIAS_DECL(s8 g_UIChoiceBobOffset);
FAKE_ALIAS_DECL(u8 g_UIChoiceBlinkOffset);
FAKE_ALIAS_DECL(u8 g_UIMessageChoiceRowY[MESSAGE_CHOICE_ROW_COUNT]);
/* Per-character battle effect screen offsets (s8 x, y) indexed by character_id. */
/* D_80181D98 */
extern const Offset2S8 g_BattlePartyEffectOffsets[CHAR_ID_SLOT_COUNT];
/* 0x80181EBA / 0x80181EBB: the sep_slot and sequence bytes of g_BGMTracks. Only the sites that share one
 * `id * 4` between calls or walk a byte offset keep them; typing those moves their bytes. */
/* D_80181EBA */
FAKE_ALIAS_DECL(u8 g_SelectionSepSlots[BGM_SELECTION_SLOT_BYTES]);
/* D_80181EBB */
FAKE_ALIAS_DECL(const u8 g_SelectionSequences[BGM_SELECTION_SEQ_BYTES]);

/* Resource and pad-input helpers the overlays call: resolve a resource id to
 * its data pointer, look up a group choice's resource id, and decode the
 * repeatable buttons of an input mask.  The resource id is taken whole: the
 * retail callee shifts the incoming $a0 logically (srl $v0,$a0,12 at
 * 0x801502D8) and masks it itself (andi $a0,$a0,0x3FFF at 0x801502E4), and
 * the eight callers pass a 32-bit word. */
/* Game-front dispatchers: mode, layout bank, and cue entry points. */

/* Overlay panel-update handlers registered in g_UIPanels[1, 3..8]. */
/* func_800B0180 */
void Battle_UpdateChoicePanelMode(void);
/* func_800B2088 */
void Battle_UpdatePanelMode(void);
/* func_80199558 */
void UI_PanelUpdateMode(void);
/* func_801D2F9C */
void Menu_UpdateShisuTask(void);
/* func_801E27BC */
void Shop_UpdatePanelMode(void);
/* func_801E8D14 */
void Menu_UpdateStartPanel(void);
/* func_801E9074 */
void Battle_UpdatePanel(void);
/* func_801EFD98 */
void Battle_UpdateLevelUpPanelMode(void);

#endif
