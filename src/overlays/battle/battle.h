#ifndef BATTLE_FAMILY_H
#define BATTLE_FAMILY_H

#include "game.h"
#include "battle/functions.h"
#include "scenario/effect.h"

#define BATTLE_PANEL_BYTE_CELLS_SIZE         0x1E
#define BATTLE_PANEL_BYTE_CELLS_PAD_00_BYTES 0x12
#define BATTLE_PANEL_BYTE_CELLS_PAD_13_BYTES 1
#define BATTLE_PANEL_BYTE_CELLS_PAD_15_BYTES 0x09
#define BATTLE_PANEL_TASK_PAD_0E_BYTES       4
#define BATTLE_PANEL_TASK_PAD_16_BYTES       6
#define BATTLE_ACTION_SELECTION_COUNT        232
#define BATTLE_ITEM_SELECTION_CATEGORY_COUNT 4
#define BATTLE_AI_ACTION_SLOT_BYTES          36
#define BATTLE_VOICE_LINE_COUNT              983
#define BATTLE_MESSAGE_SLOT_PAD_02_BYTES     2
#define BATTLE_MESSAGE_QUEUE_COUNT           16
#define BATTLE_GENE_AP_COST_SLOTS            1
#define BATTLE_ACTION_NAME_COUNT             12
#define BATTLE_ACTION_NAME_LENGTH            13
#define BATTLE_SELECTION_COUNT               151

/* Corners where enemy status panels anchor, indexed by g_Battle.scroll_dir. */
typedef enum BattleScrollCorner {
    BATTLE_SCROLL_TOP_RIGHT    = 0,
    BATTLE_SCROLL_TOP_LEFT     = 1,
    BATTLE_SCROLL_BOTTOM_LEFT  = 2,
    BATTLE_SCROLL_BOTTOM_RIGHT = 3,
    BATTLE_SCROLL_DIR_COUNT    = 4,
} BattleScrollCorner;

/* The two bevels of each window frame Battle_DrawFrameBevel draws, top then bottom. The frame's window tile is two
 * pixels wider than its bevel (D_801EAE50). */
typedef enum BattleBevel {
    BATTLE_BEVEL_0_TOP = 0, /* no caller in the image; window tiles 0 and 2 are 105 wide */
    BATTLE_BEVEL_0_BOTTOM,
    BATTLE_BEVEL_ENEMY_TOP, /* the enemy panel and the enemy name panel, window tile 8 */
    BATTLE_BEVEL_ENEMY_BOTTOM,
    BATTLE_BEVEL_SMALL_TOP, /* Battle_DrawSmallPanelFrame, window tile 6 */
    BATTLE_BEVEL_SMALL_BOTTOM,
    BATTLE_BEVEL_EVENT_TOP, /* Battle_DrawEventPanelFrame, window tile 10 */
    BATTLE_BEVEL_EVENT_BOTTOM,
    BATTLE_BEVEL_MESSAGE_TOP, /* Battle_DrawMessagePanelFrame, window tile 3 */
    BATTLE_BEVEL_MESSAGE_BOTTOM,
    BATTLE_BEVEL_LABEL_TOP, /* the panels of D_801EAEE8, window tile 5 */
    BATTLE_BEVEL_LABEL_BOTTOM,
    BATTLE_BEVEL_PARTY_1_TOP, /* the party panel for one member, window tile 14; each member adds a frame */
    BATTLE_BEVEL_PARTY_1_BOTTOM,
    BATTLE_BEVEL_PARTY_2_TOP,
    BATTLE_BEVEL_PARTY_2_BOTTOM,
    BATTLE_BEVEL_PARTY_3_TOP,
    BATTLE_BEVEL_PARTY_3_BOTTOM,
    BATTLE_BEVEL_COUNT,
} BattleBevel;

/* func_801D9AB4 */
void Battle_DrawFrameBevel(s16 x, s16 y, s32 bevel_index, s32 shade);
/* func_801DA5A8 */
void Battle_DrawPanelLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b);
/* func_801DE9A8 */
void Battle_SetTextPartyName(u32 party_slot);

/* One entry of the panel-owner table at 0x801ED9B0: the owner index, a second byte, and the panel id. */
typedef struct PanelOwner {
    u8  owner_index;
    u8  pad_01;
    u16 panel_id;
} PanelOwner;

ASSERT_OFFSET(PanelOwner, owner_index, 0x00);
ASSERT_OFFSET(PanelOwner, panel_id, 0x02);
ASSERT_SIZE(PanelOwner, 0x04);

/* One entry of the selection table g_BattleSelections: the id battle/battle/03 tests
 * against 0xFFFF and battle/battle/15 reads, and the handler. 8 bytes. */
typedef struct BattleSelection {
    u16      id;
    u16      pad_02;
    Callback callback;
} BattleSelection;

ASSERT_OFFSET(BattleSelection, id, 0x00);
ASSERT_PSX_OFFSET(BattleSelection, callback, 0x04);
ASSERT_PSX_SIZE(BattleSelection, 0x08);

/* The byte view of a battle panel task's +0x12 and +0x14 cells. battle/battle/15
 * reads those cells as bytes (Battle_DrawCommandList, Battle_DrawGeneList) and as
 * halfwords, so the cells keep two views. This view starts at the panel
 * task's base, so a unit that holds the panel pointer reads the bytes
 * through it. */
typedef struct BattlePanelByteCells {
    u8 pad_00[BATTLE_PANEL_BYTE_CELLS_PAD_00_BYTES];
    u8 scale; /* +0x12 the box drawer's scale */
    u8 pad_13[BATTLE_PANEL_BYTE_CELLS_PAD_13_BYTES];
    u8 rows; /* +0x14 the rows the drawer draws */
    u8 pad_15[BATTLE_PANEL_BYTE_CELLS_PAD_15_BYTES];
} BattlePanelByteCells;

ASSERT_OFFSET(BattlePanelByteCells, scale, 0x12);
ASSERT_OFFSET(BattlePanelByteCells, rows, 0x14);
ASSERT_SIZE(BattlePanelByteCells, BATTLE_PANEL_BYTE_CELLS_SIZE);

/* The battle panel task at 0x80148648 (g_UIPanelCurrent).
 *
 * Both battle overlays read that one root through their own BattlePanelTask
 * declaration, and the shared MenuPanelTask in include/menu/panel.h holds the
 * same record. The battle reading names the cells the battle panel code uses;
 * the other overlays read the same bytes through MenuPanelTask.
 *
 * battle/battle/15 reads the first 0x0C bytes only, and reads the x and y cells
 * signed, because the panel slides to negative screen positions. */
typedef struct BattlePanelTask {
    u8                   active;    /* +0x00 non-zero while the panel task is active */
    u8                   panel;     /* +0x01 panel slot / type index */
    u8                   mode;      /* +0x02 panel update mode */
    u8                   state;     /* +0x03 short-menu state word */
    ScreenCoord          x;         /* +0x04 the panel x; battle/battle/15 reads it signed */
    ScreenCoord          y;         /* +0x06 the panel y; battle/battle/15 reads it signed */
    u8                   w;         /* +0x08 the frame width in tiles, as MenuPanelGauge.w */
    u8                   h;         /* +0x09 the frame height in tiles, as MenuPanelGauge.h */
    BattlePanelSelection selection; /* +0x0A the selected battler slot (MenuPanelGauge.slot), or the slide mode */
    u8                   hp_bar;    /* +0x0B the HP bar length: enemy value * 0x37 / divisor, floored at 1 */
    u8                   ap_bar;    /* +0x0C the AP bar length, as MenuPanelGauge.ap_bar */
    u8                   cursor;    /* +0x0D cleared on panel entry; MenuPanelTask.flags */
    u8                   pad_0E[BATTLE_PANEL_TASK_PAD_0E_BYTES]; /* +0x0E .. +0x11 */
    s16                  row_base; /* +0x12 the panel list's first row (Battle_DrawCommandList) */
    u16                  hp;       /* +0x14 copied from EnemyBattler.hp; the HP bar's numerator */
    u8                   pad_16[BATTLE_PANEL_TASK_PAD_16_BYTES]; /* +0x16 .. +0x1B */
    u16                  max_hp; /* +0x1C copied from EnemyBattler.stats.max_hp; the HP bar's divisor */
} BattlePanelTask;

ASSERT_OFFSET(BattlePanelTask, state, 0x03);
ASSERT_OFFSET(BattlePanelTask, x, 0x04);
ASSERT_OFFSET(BattlePanelTask, y, 0x06);
ASSERT_OFFSET(BattlePanelTask, selection, 0x0A);
ASSERT_OFFSET(BattlePanelTask, row_base, 0x12);
ASSERT_OFFSET(BattlePanelTask, hp, 0x14);
ASSERT_OFFSET(BattlePanelTask, max_hp, 0x1C);
ASSERT_SIZE(BattlePanelTask, 0x1E);

/* Reloads g_UIPanelCurrent on every use, like the panel functions do. */
#define BATTLE_PANEL_TASK ((BattlePanelTask*)g_UIPanelCurrent)

/* The battle system as the two battle overlays implement it. A battle keeps a
 * 0x140-byte work record per party member and a 0x118-byte enemy record
 * (PartyMember, EnemyBattler in records.h); both carry the action block,
 * the HP/AP change cells and the status word the result screens read.
 *
 * Turn order is a ranking pass: func_801DAAE4 scores each active battler from
 * its agility, its action mode and the level-priority multiplier table at
 * 0x801EAF3C (enemy scores also add a random value), then sorts the
 * BattleRank rows at 0x801EB550 high to low. Each battler runs its step
 * handler from g_BattlePartyModeHandlers (party) or its record's handler (enemy); actions are
 * queued in the 48 slots at 0x801EC330 and dispatched by Battle_UpdateEffects
 * (0x801E5824) through the handler table at 0x801D0CC0.
 *
 * One hit is Battle_CalcDamage (0x801DC044): the attacker's element or the
 * weapon's, weapon-vs-enemy-type doubling, status reactions, the eight random
 * percentages at 0x801D0C7C and a +/-9999 clamp. Battle_ApplyDamage (0x801DBB78)
 * stores the result and the HP/AP change.
 *
 * Readers: emi/battle/battle/03 and emi/battle/battle/15; the game overlay fills
 * the candidate table at 0x801463DC before a wild encounter. Evidence:
 * @source: wiki:data/battle#where-the-records-are. */

/* Camera scroll step per direction: func_8009B488, func_8009B700, func_8009B794
 * and Battle_JumpAttackAscend add one entry to the x/y phase scroll words, indexed by
 * g_Battle.scroll_dir. */
typedef Step2 BattleScrollDelta;

ASSERT_SIZE(BattleScrollDelta, 0x02);

extern BattleScrollDelta g_BattleScrollDeltas[BATTLE_SCROLL_DIR_COUNT];
/* D_800B6510 */
extern u8                g_BattleActionSelection[BATTLE_ACTION_SELECTION_COUNT];
/* D_800B65F8 */
extern PORT(const) BattleSelection g_BattleSelections[BATTLE_SELECTION_COUNT];
/* D_800B6AB0: the selection indices of an item action, by its category and then its id. */
extern u8* g_BattleItemSelectionRows[BATTLE_ITEM_SELECTION_CATEGORY_COUNT];

/* 2-bit action choices packed four per byte in g_BattleAIActionSlots. */
typedef enum BattleAIAction {
    BATTLE_AI_ACTION_ATTACK  = 0,
    BATTLE_AI_ACTION_DEFEND  = 1,
    BATTLE_AI_ACTION_ESCAPE  = 2,
    BATTLE_AI_ACTION_ABILITY = 3,
} BattleAIAction;

extern u8 g_BattleAIActionSlots[BATTLE_AI_ACTION_SLOT_BYTES];

/* One voice line of a g_BattleVoiceLists list: the stream, started as stream + 0x1000, and the id it answers. */
typedef struct BattleVoiceLine {
    u16 stream;
    u16 id;
} BattleVoiceLine;

ASSERT_SIZE(BattleVoiceLine, 0x4);

#define BATTLE_VOICE_LIST_COUNT 230
extern BattleVoiceLine  s_BattleVoiceLines[BATTLE_VOICE_LINE_COUNT];
extern BattleVoiceLine* g_BattleVoiceLists[BATTLE_VOICE_LIST_COUNT];
/* One-field views of the same records: the party records (stride 0x140) and the
 * enemy records (stride 0x118), each anchored at the field the retail symbol
 * names. */

/* One 8-byte message of the 16-message ring at g_BattleMessages; g_BattleMessageWriteIndex is the next message to fill. */
typedef struct BattleMessageSlot {
    u8  flags;       /* 0x00 bit 0 waits for a button, bit 1 counts record_type down */
    u8  record_type; /* 0x01 the record type, or the wait countdown while bit 1 of flags is set */
    u8  pad_02[BATTLE_MESSAGE_SLOT_PAD_02_BYTES]; /* 0x02 */
    u8* text;                                     /* 0x04 the message text */
} BattleMessageSlot;

ASSERT_OFFSET(BattleMessageSlot, flags, 0x00);
ASSERT_OFFSET(BattleMessageSlot, record_type, 0x01);
ASSERT_PSX_OFFSET(BattleMessageSlot, text, 0x04);
ASSERT_PSX_SIZE(BattleMessageSlot, 0x08);

extern BattleMessageSlot g_BattleMessages[BATTLE_MESSAGE_QUEUE_COUNT];

/* One 0xC-byte record of the event slot table at g_BattleEventSlots; D_801EB4DC points at the running event. */
typedef struct BattleEventSlot {
    u8  active;     /* 0x00 set while the event runs */
    u8  event_type; /* 0x01 indexes g_BattleEvents.steps and its flag bit */
    u8  value;      /* 0x02 the event's value byte */
    u8  group;      /* 0x03 event pass: group 0 before group 1 */
    u8* payload;    /* 0x04 the event's data pointer */
    u16 timer;      /* 0x08 counts down; 0xFF means no countdown */
    u8  text_style; /* 0x0A text style argument UI_TextDraw draws the payload with */
    u8  pad_0B;     /* 0x0B */
} BattleEventSlot;

ASSERT_OFFSET(BattleEventSlot, active, 0x00);
ASSERT_OFFSET(BattleEventSlot, event_type, 0x01);
ASSERT_OFFSET(BattleEventSlot, value, 0x02);
ASSERT_OFFSET(BattleEventSlot, group, 0x03);
ASSERT_PSX_OFFSET(BattleEventSlot, payload, 0x04);
ASSERT_PSX_OFFSET(BattleEventSlot, timer, 0x08);
ASSERT_PSX_OFFSET(BattleEventSlot, text_style, 0x0A);
ASSERT_PSX_SIZE(BattleEventSlot, 0xC);

/* FAKE: g_Battle.ui_mode as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(volatile u8 g_BattleUIState);
/* Main-executable battle-selection cell consumed by the countdown arm. */
FAKE_ALIAS_DECL(u8 g_BattleActionType_nv);
FAKE_ALIAS_DECL(u8 g_BattleGeneAPCost[BATTLE_GENE_AP_COST_SLOTS]);
/* D_801EB0B0 */
extern Offset2S8   g_BattlePanelOffsets[COMBATANT_COUNT][BATTLE_SCROLL_DIR_COUNT];
extern BattleTurn* g_BattleActorTurn;
#define BATTLE_EVENT_SLOT_COUNT  8
#define BATTLE_ENEMY_MESSAGE_MAX 8

/* D_801EB4F0 */
extern BattleEventSlot g_BattleEventSlots[BATTLE_EVENT_SLOT_COUNT];
/* D_801EB5A8 */
extern u8              g_BattleEnemyMessageCount;
/* D_801EBF08 */
extern PartyMember*    g_BattleMessageSlot;
/* D_801EC328 */
extern u8              g_BattleMessageWriteIndex;

/* func_801DEA64 */
void Battle_ShowMessage(PartyMember* member);

/* Queued-slot records at g_BattleEffects (stride 0x78). */
/* BATTLE_EFFECT_COUNT lives in include/battle/records.h. */

/* D_801ED9B0 */
extern PanelOwner g_BattleEnemyMessages[BATTLE_ENEMY_MESSAGE_MAX];
/* Prototypes the images of this group share. */
/* func_80096A74 */
void              Battle_UpdateAttackCommand(void);
/* func_80096F00 */
void              Battle_UpdateAbilityCommand(void);
void              Battle_UpdateExamineCommand(void);
/* func_8009834C */
void              Battle_UpdateItemCommand(void);
/* func_8009B274 */
void              Battle_RunEscapeCommand(void);
void              Battle_TriggerEnemyEvents(void);
/* func_800A4688 */
void              Battle_UpdateGeneStep(void);
void              Battle_UpdateJumpAttack(void);
/* func_800A8C60 */
void              Battle_UpdateOverlayActor(void);
void              Battle_UpdateAfterimage(void);
/* func_800A94A8 */
u8                Battle_PickRandomLivingSlot(void);
u8                Battle_PickRandomEnemySlot(void);
/* func_800A99AC */
s32               Battle_AnyDamagePending(void);
/* func_800A9A84 */
s32               Battle_CanUseAbilityOnTarget(void);
/* func_800A9B44 */
s32               Battle_CanUseItemOnTarget(void);
/* func_800AA8FC */
s32               Battle_LearnSkill(void);
void              Battle_PlayActionSound(void);
/* func_800AD69C */
void              Battle_RunAccessionIcon(void);
/* func_800AD9CC */
void              Battle_RunGeneListIcon(void);
/* func_800ADCC4 */
void              Battle_RunCommandGridIcon(void);
void              Battle_RunActionEffect(void);
void              Battle_LoadSelectionEffect(s32 selection_index);
void              Battle_AllocActionEffect(u16 selection, PartyMember* payload);
/* func_800AE2D4 */
void              Battle_LoadItemSelectionEffect(u32 selection);
/* func_800AE34C */
void              Battle_UpdateEffectMode(void);
/* func_800AE4D0 */
void              Battle_UpdateStatPopup(void);
/* func_800AE788 */
void              Battle_UpdateSlotStatPopup(void);
void              func_800C1814(void);
void              func_800C1820(void);
void              func_800C1838(void);
void              func_800C184C(void);
void              func_800C1850(void);
void              func_800C1860(void);
void              func_800C1864(void);
void              func_800C18F0(void);
void              func_800C190C(void);
void              func_800C193C(void);
void              func_800C1950(void);
void              func_800C19E4(void);
void              func_800C19E8(void);
/* func_800B0118 */
void              Battle_SetDragonBreathOffset(void);
/* func_80164EF8 */
void              Char_PreviewEquipStats(s32 index, u8* patch, u8* flags, u16* values);
u8                Battle_TargetPrev(u8 slot);
void              Battle_SetTextActionName(u32 action_index, s8 queue_type);

#define BATTLE_COPY_MEMBER_BASE_STATS(index)                                                                   \
    PORT(if (BATTLER_IS_PLAYER(index)))                                                                        \
    memcpy(&((u8*)&g_Game.members[0].chr.stats)[(index) * sizeof(PartyMember)],                                \
           &((u8*)&g_Game.members[0].chr.stats)[(index) * sizeof(PartyMember) + sizeof(Stats)], sizeof(Stats))

/* D_801EB000 */
extern u8 s_BattleActionNames[BATTLE_ACTION_NAME_COUNT][BATTLE_ACTION_NAME_LENGTH];

/* Sets the battle phase mode and step, resetting sub_step to 0. */
#define BATTLE_SET_PHASE(mode_val, step_val) \
    g_Battle.phase.mode     = (mode_val);    \
    g_Battle.phase.step     = (step_val);    \
    g_Battle.phase.sub_step = 0

/* Sets the battle phase mode and step, resetting both sub_step and ui_step to 0. */
#define BATTLE_SET_PHASE_UI(mode_val, step_val) \
    BATTLE_SET_PHASE(mode_val, step_val);       \
    g_Battle.ui_step = 0

#endif
