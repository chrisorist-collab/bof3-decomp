#ifndef SLUS_004_22_H
#define SLUS_004_22_H
#define ENGINE_LOCAL_DECLS

/* The main executable's local declarations. */
#include "game.h"

#include "platform/platform.h"
#include "sys/cd.h"
#include "sys/exe.h"
#include "sys/loader_tail.h"
#include "sys/lz77.h"
#include "menu/save_data.h"
#include "engine/actor/task/task.h"
#include "engine/area/map/map.h"
#include "engine/state/progress/progress.h"
#include "engine/ui/text/text.h"

/* Constants. */

/* Fixed retail addresses the units dereference. */
#define SCENE_TABLE_BASE    PSX_ARENA_SCENES /* scene table: a u32 count, then AreaActorDef entries */
#define RESOURCE_TABLE_BASE 0x8001A000u      /* resource id table. @source: read:UI_MessageGetText@0x801502D0 */
#define RESOURCE_ID_GROUP_WORD(id)                                                                                    \
    (((id) >> 12) & 0xC)                          /* byte offset of the group base word: id bits 14 and 15 times 4 */
#define RESOURCE_ID_INDEX(id) ((id) & 0x3FFF)     /* index into the group's u16 offset table */
#define SLUS_LOAD_ADDRESS     PSX_ARENA_TEXT      /* the main executable's link address */
#define AREA_CODE_BASE        PSX_ARENA_AREA_CODE /* the area code base (AreaHandlerRecord.code_base) */
#define SND_BANK_COUNT        7                   /* sound banks per layout row */
#define SND_LAYOUT_COUNT      3                   /* layout rows of the bank tables */
#define SND_XA_STREAM_COUNT   3                   /* XA streams, each with a slot and a cue table */
#define WORD_SIGN_BIT         0x80000000u         /* the sign bit of a word */
#define MAP_ZONE_COUNT        666                 /* records in g_AreaEncounterZones */
#define MAP_ZONE_LIST_COUNT   200                 /* lists in g_EncounterZones, one per map index */
/* The tone a record reader looked up last. */
#define SE_TONE(vab_header)   MEM_PTR(VagAtr, g_VABToneOffset + (vab_header))
#define g_SceneRecord         (*(RecordKey*)&g_ScenarioState)

/* Kept: as an inline the row literal folds into `addiu` where retail shifts first (instruction 4 differs in 4 of 4 members); the member also returns from inside. */
#define SLUS_SELECT_ANSWER_MESSAGE(row, delay0, delay1)                                         \
    do {                                                                                        \
        u16 value;                                                                              \
                                                                                                \
        g_UIMessageState.request = g_AnswerMessages[(row) + g_UIMessageWindow.selection_index]; \
        switch (g_UIMessageWindow.selection_index) {                                            \
            case 0:                                                                             \
                value = (delay0);                                                               \
                break;                                                                          \
            case 1:                                                                             \
                value = (delay1);                                                               \
                break;                                                                          \
            default:                                                                            \
                return;                                                                         \
        }                                                                                       \
        g_ScriptVars[0] = (u8)value;                                                            \
    } while (0)

/* Force the word's top byte to the bundle tag and run its bundle-list entry. */
#define SLUS_RETAG_BUNDLE_AND_RUN(bundle_tag)                                                           \
    word    = (*record & 0x00FFFFFF) | (bundle_tag);                                                    \
    *record = word;                                                                                     \
    Area_ApplyCellPatches(AREA_MAP_BYTES + g_AreaMapBundle.object_list_28 * 4 + (word & HALF_MASK) * 4)

/* One alias arm of a record reader: the tone table and the record table of the bank `alias`. */
#define SLUS_SE_ALIAS_ARM(alias, tones, se_records)                  \
    case alias:                                                      \
        g_SndSELayer0Note     = SE_TONE(tones)->min;                 \
        g_SndSELayer0Fine     = SE_TONE(tones)->shift;               \
        g_SndSELayer0Pan      = SE_TONE(tones)->pan;                 \
        g_SndSELayer0VolumeL  = SE_TONE(tones)->vol;                 \
        g_SndSELayer0VolumeR  = SE_TONE(tones)->vol;                 \
        g_SndSELayer0SPUVoice = (se_records)[g_SndSERecord * 4 + 3]; \
        break;

/* Retail SE records in bank 6 can carry program == 4, reading past g_VABProgramOffsets[4] into g_VABToneOffsets[0] (0x0000). */
#define VAB_PROGRAM_OFFSET(prog)                                                                         \
    (FAKE(g_VABProgramOffsets[(prog)])                                                                   \
         PORT(((u32)(prog) < 4U) ? g_VABProgramOffsets[(prog)]                                           \
                                 : (((u32)(prog) - 4U < 80U) ? g_VABToneOffsets[(prog) - 4U] : (u16)0)))

/* Bank record reader: loads record g_SndSERecord of the bank's record table into layer 0 and fills one more layer on each next voice (wrapping at 24). */
#define SLUS_READ_BANK_SE_HEAD(bank, se_records, tones)                                                              \
    s32 record;                                                                                                      \
    s16 program;                                                                                                     \
    s16 tone;                                                                                                        \
    s16 voice;                                                                                                       \
                                                                                                                     \
    g_SndSEVABId          = (bank);                                                                                  \
    record                = g_SndSERecord * 4;                                                                       \
    g_SndSEAliasBank      = (se_records)[record];                                                                    \
    program               = (se_records)[record + 1] & EMI_SE_PROGRAM_MASK;                                          \
    g_SndSELayer0Program  = program;                                                                                 \
    g_SndSEUseVolume      = (se_records)[record + 1] & EMI_SE_USE_VOLUME_FLAG;                                       \
    tone                  = (se_records)[record + 2] >> 4;                                                           \
    g_SndSELayer0Tone     = tone;                                                                                    \
    g_SndSERetrigger      = (se_records)[record + 2] & EMI_SE_COMPARE_MASK;                                          \
    g_VABToneOffset       = VAB_PROGRAM_OFFSET(program) + VAB_TONE_TABLE + g_VABToneOffsets[tone];                   \
    g_SndSELayer0Note     = SE_TONE((tones))->min;                                                                   \
    g_SndSELayer0Fine     = SE_TONE((tones))->shift;                                                                 \
    g_SndSELayer0Pan      = SE_TONE((tones))->pan;                                                                   \
    g_SndSELayer0VolumeL  = SE_TONE((tones))->vol;                                                                   \
    g_SndSELayer0VolumeR  = SE_TONE((tones))->vol;                                                                   \
    voice                 = (se_records)[record + 3] & EMI_SE_VOICE_MASK;                                            \
    g_SndSELayer0SPUVoice = voice;                                                                                   \
    g_SndSELayers         = (se_records)[record + 3] & EMI_SE_LAYER_MASK;                                            \
    if (g_SndSELayers != 0) {                                                                                        \
        g_SndSELayers = g_SndSELayers >> 5;                                                                          \
        switch (g_SndSELayers) {                                                                                     \
            case 3:                                                                                                  \
                g_SndSELayer3Program = (se_records)[g_SndSERecord * 4 + 1] & EMI_SE_PROGRAM_MASK;                    \
                g_SndSELayer3Tone    = g_SndSELayer0Tone + g_SndSELayers;                                            \
                g_SndSELayer3Note    = g_SndSELayer0Note;                                                            \
                g_SndSELayer3Fine    = g_SndSELayer0Fine;                                                            \
                g_VABToneOffset =                                                                                    \
                    VAB_PROGRAM_OFFSET(g_SndSELayer3Program) + VAB_TONE_TABLE + g_VABToneOffsets[g_SndSELayer3Tone]; \
                g_SndSELayer3VolumeL  = SE_TONE((tones))->vol;                                                       \
                g_SndSELayer3VolumeR  = SE_TONE((tones))->vol;                                                       \
                g_SndSELayer3Pan      = SE_TONE((tones))->pan;                                                       \
                g_SndSELayer3SPUVoice = g_SndSELayer0SPUVoice + 3;                                                   \
                if (g_SndSELayer3SPUVoice >= 24) {                                                                   \
                    g_SndSELayer3SPUVoice = g_SndSELayer0SPUVoice + 3 - 24;                                          \
                }                                                                                                    \
            case 2:                                                                                                  \
                g_SndSELayer2Program = (se_records)[g_SndSERecord * 4 + 1] & EMI_SE_PROGRAM_MASK;                    \
                g_SndSELayer2Tone    = g_SndSELayer0Tone + g_SndSELayers;                                            \
                g_SndSELayer2Note    = g_SndSELayer0Note;                                                            \
                g_SndSELayer2Fine    = g_SndSELayer0Fine;                                                            \
                g_VABToneOffset =                                                                                    \
                    VAB_PROGRAM_OFFSET(g_SndSELayer2Program) + VAB_TONE_TABLE + g_VABToneOffsets[g_SndSELayer2Tone]; \
                g_SndSELayer2VolumeL  = SE_TONE((tones))->vol;                                                       \
                g_SndSELayer2VolumeR  = SE_TONE((tones))->vol;                                                       \
                g_SndSELayer2Pan      = SE_TONE((tones))->pan;                                                       \
                g_SndSELayer2SPUVoice = g_SndSELayer0SPUVoice + 2;                                                   \
                if (g_SndSELayer2SPUVoice >= 24) {                                                                   \
                    g_SndSELayer2SPUVoice = g_SndSELayer0SPUVoice + 2 - 24;                                          \
                }                                                                                                    \
            case 1:                                                                                                  \
                g_SndSELayer1Program = (se_records)[g_SndSERecord * 4 + 1] & EMI_SE_PROGRAM_MASK;                    \
                g_SndSELayer1Tone    = g_SndSELayer0Tone + g_SndSELayers;                                            \
                g_SndSELayer1Note    = g_SndSELayer0Note;                                                            \
                g_SndSELayer1Fine    = g_SndSELayer0Fine;                                                            \
                g_VABToneOffset =                                                                                    \
                    VAB_PROGRAM_OFFSET(g_SndSELayer1Program) + VAB_TONE_TABLE + g_VABToneOffsets[g_SndSELayer1Tone]; \
                g_SndSELayer1VolumeL  = SE_TONE((tones))->vol;                                                       \
                g_SndSELayer1VolumeR  = SE_TONE((tones))->vol;                                                       \
                g_SndSELayer1Pan      = SE_TONE((tones))->pan;                                                       \
                g_SndSELayer1SPUVoice = g_SndSELayer0SPUVoice + 1;                                                   \
                if (g_SndSELayer1SPUVoice >= 24) {                                                                   \
                    g_SndSELayer1SPUVoice = g_SndSELayer0SPUVoice + 1 - 24;                                          \
                }                                                                                                    \
                break;                                                                                               \
        }                                                                                                            \
    }

#define SLUS_READ_BANK_SE(bank, se_records, tones)                    \
    SLUS_READ_BANK_SE_HEAD(bank, se_records, tones)                   \
    if (g_SndSEAliasBank != 0) {                                      \
        g_SndSEVABId = g_SndSEAliasBank & EMI_SE_ALIAS_MASK;          \
        switch (g_SndSEVABId) {                                       \
            SLUS_SE_ALIAS_ARM(1, g_SndBankHeaders[1], g_SndBankSE[1]) \
            SLUS_SE_ALIAS_ARM(2, g_SndBankHeaders[2], g_SndBankSE[2]) \
            SLUS_SE_ALIAS_ARM(3, g_SndBankHeaders[3], g_SndBankSE[3]) \
        }                                                             \
    }

enum {
    LZ77_DECODE_CONTEXT_SLOTS      = 1,
    SCROLL_HEIGHT_SLOTS            = 1,
    LZ77_SPILL_REG_COUNT           = 8,
    EMI_RING_STEP_COUNT            = 6,
    EMI_AUDIO_LINK_PAD_BYTES       = 4,
    SND_SE_BANK_RECORD_COUNT       = 31,
    SND_SE_BANK_BYTES              = SND_SE_BANK_RECORD_COUNT * EMI_SE_RECORD_SIZE,
    PANEL_SORT_ITEM_CAPACITY       = 100,
    UI_MESSAGE_ALIAS_BYTES         = 1,
    SLUS_BUILD_STAMP_BYTES         = 36,
    EXCEPTION_NAME_COUNT           = 37,
    EXCEPTION_HEX_FORMAT_BYTES     = 8,
    SYS_MISSING_FILE_TEXT_BYTES    = 16,
    SYS_FILE_ID_FORMAT_BYTES       = 20,
    SLUS_RODATA_PAD_WORDS          = 4,
    DEFAULT_INPUT_MASK_COUNT       = SAVE_INPUT_MASK_COUNT + 1,
    UI_MESSAGE_SPEED_COUNT         = 4,
    UI_MESSAGE_CHOICE_MOTION_COUNT = 26,
    UI_ANSWER_MESSAGE_COUNT        = 32,
    AREA_CELL_DRAW_HANDLER_COUNT   = 77,
    SPRITE_CELL_CORNER_COUNT       = 54,
    SPRITE_CELL_HEIGHT_COUNT       = 10,
    AREA_CELL_SIDE_PART_COUNT      = 4,
    BUNDLE_OPCODE_COUNT            = 7,
    BUNDLE_RECORD_OPCODE_COUNT     = BUNDLE_OPCODE_COUNT - 3,
    UI_MESSAGE_PANEL_ORIGIN_HALVES = 10,
    UI_PRESET_PANEL_ORIGIN_COUNT   = 7,
    UI_PRESET_ROW_LAYOUT_COUNT     = 3,
    CHAR_SCRIPT_LIST_COUNT         = 11,
    ACTOR_MOVEMENT_HANDLER_COUNT   = 4,
    VAB_PROGRAM_OFFSET_COUNT       = 4,
    VAB_TONE_OFFSET_COUNT          = 80,
    SND_VOLUME_LEVEL_COUNT         = 80,
    EMI_ENTRY_TYPE_COUNT           = 11,
    AREA_SCENE_MODE_COUNT          = 4,
    AREA_GRID_ACTOR_ID_COUNT       = 32
};

/* Types. */

/* The spill offsets and the 0x40 extent are retail reads: the decoder stores s0-s7 with `sw s0..s7, 0x20..0x3C($t0)` on the context base. */
typedef struct EMIDecodeContext {
    PsxAddress dest;                        /* 0x00 decompressed output cursor */
    u32        unk_04;                      /* 0x04 not referenced by the decoder */
    PsxAddress src;                         /* 0x08 input cursor; match source while state is 12 */
    u32        unk_0C;                      /* 0x0C cleared by the initialiser, never read */
    u32        state;                       /* 0x10 resume state, stored as state * 4 (table offset) */
    u32        pending;                     /* 0x14 saved control byte or pending run length */
    PsxAddress limit;                       /* 0x18 end of the scratchpad input window */
    PsxAddress copy_entry;                  /* 0x1C copy-kernel resume entry (0x8016432C) */
    u32        spill[LZ77_SPILL_REG_COUNT]; /* 0x20-0x3C outer caller s0-s7, reloaded by LZ77_RestoreRegisters */
} EMIDecodeContext;

ASSERT_GUEST_OFFSET(EMIDecodeContext, dest, 0x00);
ASSERT_GUEST_OFFSET(EMIDecodeContext, src, 0x08);
ASSERT_GUEST_OFFSET(EMIDecodeContext, state, 0x10);
ASSERT_GUEST_OFFSET(EMIDecodeContext, pending, 0x14);
ASSERT_GUEST_OFFSET(EMIDecodeContext, limit, 0x18);
ASSERT_GUEST_OFFSET(EMIDecodeContext, copy_entry, 0x1C);
ASSERT_GUEST_OFFSET(EMIDecodeContext, spill, 0x20);
ASSERT_GUEST_SIZE(EMIDecodeContext, 0x40);

typedef struct PanelSortDepth {
    s32 depth;                                       /* 0x00 - z and z0 as one word; bit 31 tags a live row */
    u8  pad_04[sizeof(PanelSortItem) - sizeof(s32)]; /* matches PanelSortItem stride on 32-bit and 64-bit */
} PanelSortDepth;

ASSERT_PSX_SIZE(PanelSortDepth, 0xC);

typedef struct EmiRingSteps {
    uptr steps[EMI_RING_STEP_COUNT];
} EmiRingSteps;

ASSERT_PSX_SIZE(EmiRingSteps, 0x18);

typedef void (*BundleOpcodeCallback)(void* record);
typedef void (*CellDrawCallback)(u8* record, s32 cell_x, s32 cell_y);

/* Motion preset of the g_UIMessageChoiceMotions message-choice table, read by UI_MessageRunScript opcode 0x0F. */
typedef struct MessageChoiceMotion {
    u8  mode;         /* 0x00; choice_mode (1..5), indexes g_UIMessageChoiceModeHandlers */
    u8  scroll_delta; /* 0x01; sign-extended into MessageState.scroll */
    s16 timer;        /* 0x02; copied into MessageState.choice_timer */
} MessageChoiceMotion;

ASSERT_OFFSET(MessageChoiceMotion, mode, 0x00);
ASSERT_OFFSET(MessageChoiceMotion, scroll_delta, 0x01);
ASSERT_OFFSET(MessageChoiceMotion, timer, 0x02);
ASSERT_SIZE(MessageChoiceMotion, 0x04);

/* Row of the g_UIPresetRowLayouts panel table. */
typedef struct {
    s16 col_offset;
    s16 row_offset;
    s16 scale;
} WindowTextRow;

ASSERT_SIZE(WindowTextRow, 0x06);

/* The bank records at g_EmiBanks seen from its second symbol, 0x80146780 (EMIBank + 4): EMI_VABLoadHeader and SND_SetBankLayout reach it through this symbol and a typed EMIBank access moves their register allocation. */
typedef struct EMIAudioLink {
    u32 word;
    u8  unk_04[sizeof(PsxAddress) + 4];
    u16 index;
    u16 state;
    u8  unk_10[EMI_AUDIO_LINK_PAD_BYTES];
} EMIAudioLink;

ASSERT_GUEST_SIZE(EMIAudioLink, 0x14);

/* The selected record byte at 0x80146870/0x80146874: the equality and order tests read it unsigned, the getter returns it sign-extended. */
typedef union RecordKey {
    s8 sbyte; /* 0x00 */
    u8 ubyte; /* 0x00 */
} RecordKey;

ASSERT_SIZE(RecordKey, 0x1);

/* The six-byte panel row view that starts at row +2: its last halfword is the next row's +0. */
typedef struct PanelRowWindow {
    s16 row_offset;
    s16 scale;
    u16 next_row_first;
} PanelRowWindow;

ASSERT_SIZE(PanelRowWindow, 0x6);

/* The loader cursor cell 0x80146844: the header scan walks it by byte, the transfer path indexes it by the 0x10-byte slot. */
typedef union OverlaySlotCursor {
    u8*          bytes; /* 0x00 */
    EMITocEntry* slots; /* 0x00 */
} OverlaySlotCursor;

ASSERT_PSX_SIZE(OverlaySlotCursor, 0x4);

typedef s8 (*ActorMovementCallback)(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script,
                                    u8 flags);

/* Data. */

/* Scratchpad and low-RAM arena aliases live in sys/scratchpad.h, slus/exports.h, and area/area.h. */
FAKE_ALIAS_DECL(EMIDecodeContext g_LZ77DecodeContext[LZ77_DECODE_CONTEXT_SLOTS]);

/* D_80143740 */
extern u32           g_AreaCellPackets[BYTE_VALUE_COUNT];
/* SLUS-only state: overlays declare these addresses with their own views, so the registry does not emit them; g_SysThreads stays in sys/sched.h. */
/* D_80143E70 */
extern struct XF_HDR g_LogoHeader;
FAKE_ALIAS_DECL(s16 g_ScrollHeight[SCROLL_HEIGHT_SLOTS]); /* low half (+2) of the big-endian 0x80143F84 scroll word */
FAKE_ALIAS_DECL(s32 D_80144967);
/* Retail data D_80145000-D_80146FFF (one declaration each). */
FAKE_ALIAS_DECL(s32 D_80145030);
/* D_80145990 */
extern OT_TYPE  g_GfxLayerLinks[GFX_BUFFER_COUNT][GFX_LAYER_COUNT];
/* D_801459D0 */
extern OT_TYPE* g_GfxOTHeads[GFX_LAYER_COUNT];
/* D_801459F8 and D_801459FC declared as aliases of g_AreaRuntime in slus/exports.h. */
/* D_80145E9B declared in game/state.h. */
/* D_8014626C */
FAKE_ALIAS_DECL(ActorBase D_8014626C);
/* D_80146450 */
FAKE_ALIAS_DECL(volatile u32 g_EmiStartSector);
/* D_80146454 */
FAKE_ALIAS_DECL(volatile u32 g_EmiBytesLeft);
/* D_80146458 */
FAKE_ALIAS_DECL(volatile u32 g_EmiLoadArg);
/* D_8014645C */
FAKE_ALIAS_DECL(volatile u32 g_EmiFirstWord);
/* D_80146460 */
FAKE_ALIAS_DECL(volatile u16 g_EmiEntryType);
/* D_80146464 */
FAKE_ALIAS_DECL(volatile u32 g_EmiRingBase);
/* D_8014646C */
FAKE_ALIAS_DECL(u32 g_EmiStep);
FAKE_ALIAS_DECL(volatile u32 D_80146478);
/* D_80146480 */
FAKE_ALIAS_DECL(volatile u8 g_EmiReadStatus);
/* D_80146481 */
FAKE_ALIAS_DECL(volatile u8 g_EmiNextSlot);
/* D_80146483 */
FAKE_ALIAS_DECL(u8 g_EmiEntryBank);
FAKE_ALIAS_DECL(volatile u8 D_80146484);
FAKE_ALIAS_DECL(volatile u8 D_80146485);
FAKE_ALIAS_DECL(volatile u8 D_80146486);
/* D_80146488 */
FAKE_ALIAS_DECL(s8 g_EmiRingIndex);
/* D_80146489 */
FAKE_ALIAS_DECL(s8 g_EmiRingSlot);
/* D_801464A0 */
FAKE_ALIAS_DECL(volatile u8 g_EmiRingStates[EMI_CALLBACK_SLOT_COUNT]);
/* D_80146678 */
FAKE_ALIAS_DECL(u32 g_EmiSlotSectors[EMI_ARCHIVE_SLOT_COUNT]);
/* D_8014677C */
extern EMIBank g_EmiBanks[SND_BANK_COUNT];
/* D_80146780 */
FAKE_ALIAS_DECL(volatile EMIAudioLink g_EmiBankLinks[SND_BANK_COUNT]);
/* D_80146808 */
extern volatile u32 g_EmiSectorCursor;
/* D_80146810 */
FAKE_ALIAS_DECL(s32 g_SndXAEndSector);
/* D_80146814 */
FAKE_ALIAS_DECL(s32 g_SndXACurrentSector);
FAKE_ALIAS_DECL(s16 D_80146818);
FAKE_ALIAS_DECL(s8 D_8014682F);
FAKE_ALIAS_DECL(s8 D_80146832);
/* D_80146840 */
extern u8                g_EmiStreamMode;
/* D_80146844 */
extern OverlaySlotCursor g_EmiTocCursor;
/* D_80146848 */
extern u32*              g_EmiHeaderEntryCount;
/* D_8014684C */
extern RECT              g_EmiUploadRect;
extern volatile u32      D_80146858;
extern volatile u32      D_8014685C;
/* Retail data D_80147000-D_8014FFFF (one declaration each). */
FAKE_ALIAS_DECL(u8 D_8014871C[SND_SE_BANK_BYTES]);
FAKE_ALIAS_DECL(u8 D_80148798[SND_SE_BANK_BYTES]);
FAKE_ALIAS_DECL(u8 D_80148814[SND_SE_BANK_BYTES]);
FAKE_ALIAS_DECL(u8 D_80148890[SND_SE_BANK_BYTES]);
FAKE_ALIAS_DECL(u8 D_8014890C[SND_SE_BANK_BYTES]);
FAKE_ALIAS_DECL(u8 D_80148988[SND_SE_BANK_BYTES]);
/* D_80148A18 */
extern s32 g_SndBank0Header;
/* D_80148A1C */
extern s32 g_SndBank1Header;
/* D_80148A20 */
extern s32 g_SndBank2Header;
/* D_80148A24 */
extern s32 g_SndBank3Header;
/* D_80148A28 */
FAKE_ALIAS_DECL(s32 g_SndBank4Header);
/* D_80148A2C */
FAKE_ALIAS_DECL(s32 g_SndBank5Header);
/* D_80148A30 */
FAKE_ALIAS_DECL(s32 g_SndBank6Header);
/* D_80148A34 */
extern s32 g_SndBank0Sequence;
/* D_80148A38 */
extern s32 g_SndBank1Sequence;
/* D_80148A3C */
extern s32 g_SndBank2Sequence;
/* D_80148A40 */
extern s32 g_SndBank3Sequence;
/* D_80148A44 */
FAKE_ALIAS_DECL(s32 g_SndBank4Sequence);
/* D_80148A48 */
FAKE_ALIAS_DECL(s32 g_SndBank5Sequence);
/* D_80148A4C */
FAKE_ALIAS_DECL(s32 g_SndBank6Sequence);
/* D_80147D08 */
extern PanelSortItem  g_PanelSortItems[PANEL_SORT_ITEM_CAPACITY];
/* Only the PS1 linker supplies the word alias at z, even when native rows have the same stride. */
/* D_80147D0C */
extern PanelSortDepth g_PanelSortDepths[PANEL_SORT_ITEM_CAPACITY];

static inline s32 PanelSort_GetDepth(s32 row) {
    FAKE(return g_PanelSortDepths[row].depth;)
    PORT(return (s32)(g_PanelSortItems[row].z | ((u32)g_PanelSortItems[row].tagged_z << 16));)
}

static inline void PanelSort_SetDepth(s32 row, s32 depth) {
    FAKE(g_PanelSortDepths[row].depth = depth;)
    PORT(g_PanelSortItems[row].z = (u16)depth; g_PanelSortItems[row].tagged_z = (u16)((u32)depth >> 16);)
}

/* D_801481B8 */
extern MATRIX g_SysLightMatrix;
/* D_801481F0 */
FAKE_ALIAS_DECL(s32 g_CameraAngleStepValue);
/* D_801481F4 */
extern s32 g_CameraAngleStepFrames;
/* D_80148200 */
FAKE_ALIAS_DECL(s32 g_CameraAngleStepDelta);

enum {
    AREA_DRAW_ACTOR_CAPACITY = 30,
    AREA_GRID_ACTOR_CAPACITY = 40
};

/* Area_AddActor appends g_Self. Area_DrawActors sorts the queue by depth. */
/* D_80148214 */
extern Actor* g_AreaDrawActors[AREA_DRAW_ACTOR_CAPACITY];
/* D_8014828C */
extern sptr   g_AreaGridActors[AREA_GRID_ACTOR_CAPACITY];
/* D_80148332 declared in battle/records.h. */
/* D_801486A0 */
extern u8     g_SndBankSE[SND_BANK_COUNT][SND_SE_BANK_BYTES];
extern u16    D_80148A04;
extern u16    D_80148A06;
/* D_80148A0C */
extern u16    g_SndReservedVolumeLeft;
/* D_80148A0E */
extern u16    g_SndReservedVolumeRight;
/* D_80148A18 */
extern s32    g_SndBankHeaders[SND_BANK_COUNT];
/* D_80148A34 */
extern s32    g_SndBankSequences[SND_BANK_COUNT];
/* D_801490A3 */
FAKE_ALIAS_DECL(u8 g_UIMessageChoiceStep);
/* D_801490AC */
FAKE_ALIAS_DECL(u8* g_UIMessageScript);

FAKE_ALIAS_DECL(
    u8 D_801490B8[UI_MESSAGE_ALIAS_BYTES]); /* base form: UI_TextDrawGlyph takes its address and reads [0] */
FAKE_ALIAS_DECL(s8 D_801490BA[UI_MESSAGE_ALIAS_BYTES]);
FAKE_ALIAS_DECL(u8 D_801490BB[UI_MESSAGE_ALIAS_BYTES]);
/* D_801490BC */
FAKE_ALIAS_DECL(MenuState g_UIMessageWindow);
FAKE_ALIAS_DECL(s16 D_801490C8); /* cue counter; reads sign at the < 9 test and zero-extends elsewhere */
FAKE_ALIAS_DECL(s16 D_801490CA);
/* D_801490CE */
FAKE_ALIAS_DECL(u8 g_UIPanelPlacement);
extern s32        D_801492FC;
extern s32        D_80149300;
extern s32        D_80149304;
/* D_80149336 */
extern u16        g_AreaTileRemainderX;
/* D_8014933D */
extern u8         g_AreaCellPacketCount;
/* D_80149340 */
/* D_80149341 */
extern u8         g_AreaRingInset;
extern const char g_ExceptionHexFormat[EXCEPTION_HEX_FORMAT_BYTES];

/* The local UI modes (screen fades and wipes) UI_ModeDispatchLocal copies and runs, by local mode. */
typedef CallbackHandlers21 UIModeLocalHandlers;

extern const UIModeLocalHandlers   g_UIModeLocals;
/* D_80149A5C */
extern const StepHandlers8         g_UIMessageStateStepHandlers;
extern const StepHandlers8         g_UIMessageChoiceStateStepHandlers;
extern const StepHandlers6         g_UIMessageScrollStateStepHandlers;
/* D_80149AB4 */
extern const ModeHandlers6         g_UIMessageChoiceModeHandlers;
/* The 16-entry handler table (code addresses 0x80152370..0x801526C8, the step handlers that follow UI_MessageDispatchStep): the shared step byte's indices at and above 0x80 dispatch through it. */
/* D_80149ACC */
extern const StepHandlers16        g_UIMessageStepHandlers;
/* D_80149B30 */
extern const ModeHandlers3         g_UIMessagePanelModeHandlers;
/* D_80149B3C */
extern const StepHandlers5         g_UIMessageWindowStepHandlers;
/* D_80149B50 */
extern const StepHandlers5         g_UIMessageChoiceStepHandlers;
/* D_80149B64 */
extern const StepHandlers5         g_UIMessagePresetStepHandlers;
/* D_80149BF0 */
extern const VECTOR                g_SysZeroVector;
extern const Callback              g_CDStateHandlers[CD_STATE_COUNT];
extern const EmiRingSteps          g_EmiRingSteps;
/* D_80149F9C */
extern const char                  g_SysMissingFileText[SYS_MISSING_FILE_TEXT_BYTES];
/* D_80149FAC */
extern const char                  g_SysFileIdFormat[SYS_FILE_ID_FORMAT_BYTES];
extern const u32                   D_8014AAB8[SLUS_RODATA_PAD_WORDS];
extern u8                          D_8016432C;
/* D_8017F44C */
extern const char                  g_SlusBuildStamp[SLUS_BUILD_STAMP_BYTES];
extern const void* const           g_ExceptionNames[EXCEPTION_NAME_COUNT];
/* Retail data D_80170000-D_8017FFFF (one declaration each). */
extern const u16                   s_DefaultInputMasks[DEFAULT_INPUT_MASK_COUNT];
/* D_8017F5B4 */
extern const u8                    g_UIMessageSpeedDelays[UI_MESSAGE_SPEED_COUNT];
/* D_8017F5B8 */
extern const MessageChoiceMotion   g_UIMessageChoiceMotions[UI_MESSAGE_CHOICE_MOTION_COUNT];
/* D_8017F628 */
extern const u16                   g_AnswerMessages[UI_ANSWER_MESSAGE_COUNT];
/* D_8017F668 */
extern const CellDrawCallback      g_AreaCellDrawHandlers[AREA_CELL_DRAW_HANDLER_COUNT];
/* D_8017F7A8 */
extern const s16                   g_SpriteCellCornerX[SPRITE_CELL_CORNER_COUNT];
/* D_8017F814 */
extern const s16                   g_SpriteCellCornerY[SPRITE_CELL_CORNER_COUNT];
/* D_8017F880 */
extern const u16                   g_SpriteCellHeights[SPRITE_CELL_HEIGHT_COUNT];
/* D_8017F8E0 */
extern const u32                   g_AreaCellSideParts[AREA_CELL_SIDE_PART_COUNT];
/* D_8017F8F0 */
extern const BundleOpcodeCallback  g_BundleOpcodes[BUNDLE_OPCODE_COUNT];
extern u8                          D_8017F91C;
extern u8                          D_8017F91D;
/* D_8017F930 */
extern const u16                   g_UIMessagePanelOrigins[UI_MESSAGE_PANEL_ORIGIN_HALVES];
/* D_8017F944 */
extern const ScreenOrigin          g_UIPresetPanelOrigins[UI_PRESET_PANEL_ORIGIN_COUNT];
/* D_8017F946 */
extern u16                         g_UIPresetPanelOriginsY;
/* D_8017F960 */
extern const WindowTextRow         g_UIPresetRowLayouts[UI_PRESET_ROW_LAYOUT_COUNT];
/* D_8017F962 */
extern PanelRowWindow              g_UIPresetRowOffsets[UI_PRESET_ROW_LAYOUT_COUNT];
/* D_8017F964 */
extern s16                         g_UIPresetRowScales;
extern StoredEncounterZone         g_AreaEncounterZones[MAP_ZONE_COUNT];
/* D_80181164 */
extern StoredEncounterZone* const  g_EncounterZones[MAP_ZONE_LIST_COUNT];
/* D_80181484 */
extern const SceneFlagPair         g_SceneFlagPairs[SCENE_FLAG_COUNT];
/* D_80181C7C */
extern const ScriptEntry* const    g_CharScriptLists[CHAR_SCRIPT_LIST_COUNT];
extern u8                          D_80182174;
extern u8                          D_80182175;
extern u8                          D_80182176;
extern u8                          D_80182177;
/* D_801821D0 */
extern ActorMovementCallback const g_ActorMovementHandlers[ACTOR_MOVEMENT_HANDLER_COUNT];
/* Program 3 therefore reads 0, and programs 4-7 read the first tone-table halfwords (0, 32, 64, 96), so the slot is not `512 * program`. */
extern u16                         g_VABProgramOffsets[VAB_PROGRAM_OFFSET_COUNT];
extern u16                         g_VABToneOffsets[VAB_TONE_OFFSET_COUNT];
extern u16                         g_SndVolumeLevels[SND_VOLUME_LEVEL_COUNT];
/* D_8018232A */
extern s8                          g_SndSEFirstPlayFlag;
/* D_80182348 */
extern u32                         g_SndBankSPUAddress[SND_LAYOUT_COUNT][SND_BANK_COUNT];
/* D_8018239C */
extern u32                         g_SndBankHeaderSize[SND_LAYOUT_COUNT][SND_BANK_COUNT];
/* D_801823F0 */
extern u32                         g_SndBankSequenceSize[SND_LAYOUT_COUNT][SND_BANK_COUNT];
extern DiscLba                     g_EmiSlotLbas[EMI_SLOT_COUNT + 1];
/* D_80183230 */
extern u32                         g_SndXAStreamSlots[SND_XA_STREAM_COUNT];
/* D_8018323C */
extern uptr                        g_SndXACues[SND_XA_STREAM_COUNT];
extern uptr                        g_EmiEntryTypes[EMI_ENTRY_TYPE_COUNT];
/* D_80183274 */
extern Callback                    g_SndXAStateHandlers[SND_XA_STATE_COUNT];
/* D_80183A1C */
extern uptr                        g_CharMasterModifiers[MASTER_COUNT];
/* D_80183A60 */
extern Callback                    g_AreaSceneModeHandlers[AREA_SCENE_MODE_COUNT];
/* D_80183A70 */
extern u16                         g_AreaGridActorIds[AREA_GRID_ACTOR_ID_COUNT];
/* D_8018B2B8 */
extern u32                         g_SysStartupReturn; /* start of the BSS stup2 clears */
/* The four layers of the SE being played, one 0x28-byte block each: the bank readers fill them and SND_SEPlay keys each on with SsUtKeyOnV. The VAB id of every layer is g_SndSEVABId, in block 0. */
/* D_8018B308 */
extern s16                         g_SndSELayer0Program;
/* D_8018B30C */
extern s16                         g_SndSEVABId;
/* D_8018B310 */
extern s16                         g_SndSELayer0Tone;
/* D_8018B314 */
extern s16                         g_SndSELayer0Note;
/* D_8018B318 */
extern s16                         g_SndSELayer0SPUVoice;
/* D_8018B31C */
extern s16                         g_SndSELayer0KeyedVoice;
/* D_8018B320 */
extern s16                         g_SndSELayer0Fine;
/* D_8018B324 */
extern s16                         g_SndSELayer0VolumeL;
/* D_8018B328 */
extern s16                         g_SndSELayer0VolumeR;
/* D_8018B32C */
extern s16                         g_SndSELayer0Pan;
/* D_8018B330 */
extern s16                         g_SndSELayer1Program;
/* D_8018B338 */
extern s16                         g_SndSELayer1Tone;
/* D_8018B33C */
extern s16                         g_SndSELayer1Note;
/* D_8018B340 */
extern s16                         g_SndSELayer1SPUVoice;
/* D_8018B344 */
extern s16                         g_SndSELayer1KeyedVoice;
/* D_8018B348 */
extern s16                         g_SndSELayer1Fine;
/* D_8018B34C */
extern s16                         g_SndSELayer1VolumeL;
/* D_8018B350 */
extern s16                         g_SndSELayer1VolumeR;
/* D_8018B354 */
extern s16                         g_SndSELayer1Pan;
/* D_8018B358 */
extern s16                         g_SndSELayer2Program;
/* D_8018B360 */
extern s16                         g_SndSELayer2Tone;
/* D_8018B364 */
extern s16                         g_SndSELayer2Note;
/* D_8018B368 */
extern s16                         g_SndSELayer2SPUVoice;
/* D_8018B36C */
extern s16                         g_SndSELayer2KeyedVoice;
/* D_8018B370 */
extern s16                         g_SndSELayer2Fine;
/* D_8018B374 */
extern s16                         g_SndSELayer2VolumeL;
/* D_8018B378 */
extern s16                         g_SndSELayer2VolumeR;
/* D_8018B37C */
extern s16                         g_SndSELayer2Pan;
/* D_8018B380 */
extern s16                         g_SndSELayer3Program;
/* D_8018B388 */
extern s16                         g_SndSELayer3Tone;
/* D_8018B38C */
extern s16                         g_SndSELayer3Note;
/* D_8018B390 */
extern s16                         g_SndSELayer3SPUVoice;
/* D_8018B394 */
extern s16                         g_SndSELayer3KeyedVoice;
/* D_8018B398 */
extern s16                         g_SndSELayer3Fine;
/* D_8018B39C */
extern s16                         g_SndSELayer3VolumeL;
/* D_8018B3A0 */
extern s16                         g_SndSELayer3VolumeR;
/* D_8018B3A4 */
extern s16                         g_SndSELayer3Pan;
/* D_8018B3D8 */
extern s16                         g_SndSEVolumeL;
/* D_8018B3DC */
extern s16                         g_SndSEVolumeR;
/* D_8018B3E0 */
extern s16                         g_SndSEAliasBank;
/* D_8018B3E4 */
extern s16                         g_SndSELayers;
/* D_8018B3E8 */
extern s16                         g_SndSERetrigger;
/* D_8018B3EC */
extern s16                         g_SndSELastRetrigger;
/* D_8018B3F0 */
extern s16                         g_SndSELastVoice;
/* D_8018B3F4 */
extern s16                         g_SndSEUseVolume;
/* D_8018B404 */
extern u16                         g_SndSERecord;
/* D_8018B408 */
extern u16                         g_SndSEBank;
/* D_8018B40C */
extern u16                         g_VABToneOffset;
extern s32                         D_8018B410;
extern s32                         D_8018B414;
extern u16                         D_8018B418;
extern u16                         D_8018B41A;
/* D_8018B450 */
extern SpuVoiceAttr                g_SndReservedVoiceAttr;
/* D_8018B490 */
extern EmiSectorHeader             g_EmiSectorPosition;
/* D_8018B4A0 */
extern u8                          g_EmiVRAMType;
/* D_8018B4A4 */
extern u8                          g_EmiVRAMRow;
/* D_8018B4A8 */
extern u8                          g_EmiVRAMEntryCount;
/* D_8018B4AC */
extern u8                          g_EmiVRAMStep;
extern u32                         D_8018B4B0;
extern void (*D_8018E7D4)(s16 voice);
extern void (*D_8018E988)(s16 voice);
extern s8                      D_8018E98C;
extern u32                     D_80190C60; /* end of the BSS stup2 clears */
/* D_801C83D8 */
extern ActorModeCallback       g_ActorModeHandlers[ACTOR_MODE_COUNT];
/* Ability elements and flags share a 16-bit mask in this image. */
/* Not volatile: 37 matched SLUS readers keep the pointer in a register across a block (SYS_ProjectPanelQuads at +0xBC), and a volatile cell adds a reload there. */
extern u8                      D_801F2C18;
extern u8                      D_801F2C3C;
extern u8                      D_801F2C64;
extern u8                      D_801F2C94;
extern u8                      D_801F2C9C;
extern u8                      D_801F2CA4;
extern u8                      D_801F2CB0;
extern u8                      D_801F2CD0;
extern u8                      D_801F2D10;
extern u8                      D_801F2D20;
extern u8                      D_801F2DCC;
extern u8                      D_801F2DD4;
extern u8                      D_801F2DD8;
extern u8                      D_801F2DE0;
extern u8                      D_801F2E0C;
extern u8                      D_801F2E24;
extern u8                      D_801F2E54;
extern u8                      D_801F2EC4;
extern u8                      D_801F2EC8;
extern u8                      D_801F2F78;
extern u8                      D_801F2F7C;
extern u8                      D_801F2FA0;
extern u8                      D_801F2FFC;
extern u8                      D_801F3048;
extern u8                      D_801F3058;
extern u8                      D_801F30AC;
extern u8                      D_801F30B0;
extern u8                      D_801F30C0;
extern u8                      D_801F30E8;
extern u8                      D_801F30FC;
extern u8                      D_801F3130;
extern u8                      D_801F318C;
extern u8                      D_801F3210;
extern u8                      D_801F3224;
extern u8                      D_801F323C;
extern u8                      D_801F32C0;
extern u8                      D_801F3340;
extern u8                      D_801F3370;
extern u8                      D_801F33B8;
extern u8                      D_801F342C;
extern u8                      D_801F3444;
extern u8                      D_801F3474;
extern u8                      D_801F34A4;
extern u8                      D_801F34D8;
extern u8                      D_801F34DC;
extern u8                      D_801F34F0;
extern u8                      D_801F3508;
extern u8                      D_801F3524;
extern u8                      D_801F3528;
extern u8                      D_801F3538;
extern u8                      D_801F35B0;
extern u8                      D_801F35E0;
extern u8                      D_801F35E8;
extern u8                      D_801F35F8;
extern u8                      D_801F3608;
extern u8                      D_801F3670;
extern u8                      D_801F367C;
extern u8                      D_801F36C4;
extern u8                      D_801F36D4;
extern u8                      D_801F376C;
extern u8                      D_801F3784;
extern u8                      D_801F379C;
extern u8                      D_801F37AC;
extern u8                      D_801F37B4;
extern u8                      D_801F37B8;
extern u8                      D_801F37C0;
extern u8                      D_801F37C8;
extern u8                      D_801F37E0;
extern u8                      D_801F37F0;
extern u8                      D_801F3830;
extern u8                      D_801F3854;
extern u8                      D_801F38FC;
extern u8                      D_801F3910;
extern u8                      D_801F3988;
extern u8                      D_801F398C;
extern u8                      D_801F39B8;
extern u8                      D_801F3A44;
extern u8                      D_801F3A84;
extern u8                      D_801F3A8C;
extern u8                      D_801F3A90;
extern u8                      D_801F3AA0;
extern u8                      D_801F3ABC;
extern u8                      D_801F3B08;
extern u8                      D_801F3B1C;
extern u8                      D_801F3B34;
extern u8                      D_801F3B38;
extern u8                      D_801F3B58;
extern u8                      D_801F3B60;
extern u8                      D_801F3BB0;
extern u8                      D_801F3BB4;
extern u8                      D_801F3C30;
extern u8                      D_801F3C48;
extern u8                      D_801F3CA8;
extern u8                      D_801F3CB8;
extern u8                      D_801F3D48;
extern u8                      D_801F3DA8;
extern u8                      D_801F3DAC;
extern u8                      D_801F3DBC;
extern u8                      D_801F3DCC;
extern u8                      D_801F3E58;
extern u8                      D_801F3E64;
extern u8                      D_801F3EAC;
extern u8                      D_801F3F70;
extern u8                      D_801F3FC8;
extern u8                      D_801F3FF8;
extern u8                      D_801F40AC;
extern u8                      D_801F40EC;
extern u8                      D_801F4140;
extern u8                      D_801F4144;
extern u8                      D_801F416C;
extern u8                      D_801F418C;
extern u8                      D_801F41D0;
extern u8                      D_801F4298;
extern u8                      D_801F42B0;
extern u8                      D_801F42C4;
extern u8                      D_801F4300;
extern u8                      D_801F43B4;
extern u8                      D_801F4450;
extern u8                      D_801F453C;
extern u8                      D_801F45A0;
extern u8                      D_801F480C;
extern u8                      D_801F48B8;
extern u8                      D_801F48BC;
extern u8                      D_801F491C;
extern u8                      D_801F4944;
extern u8                      D_801F49E8;
extern u8                      D_801F4A28;
extern u8                      D_801F4A44;
extern u8                      D_801F4A68;
extern u8                      D_801F4AB8;
extern u8                      D_801F4BCC;
extern u8                      D_801F4C2C;
extern u8                      D_801F4C98;
extern u8                      D_801F4CB4;
extern u8                      D_801F4D20;
extern u8                      D_801F4D50;
extern u8                      D_801F4D88;
extern u8                      D_801F4E4C;
extern u8                      D_801F4E60;
extern u8                      D_801F4EF0;
extern u8                      D_801F4F18;
extern u8                      D_801F4F50;
extern u8                      D_801F4F80;
extern u8                      D_801F5014;
extern u8                      D_801F50A4;
extern u8                      D_801F50B8;
extern u8                      D_801F5178;
extern u8                      D_801F52B8;
extern u8                      D_801F52F4;
extern u8                      D_801F52F8;
extern u8                      D_801F531C;
extern u8                      D_801F5340;
extern u8                      D_801F53AC;
extern u8                      D_801F548C;
extern u8                      D_801F5594;
extern u8                      D_801F5634;
extern u8                      D_801F5680;
extern u8                      D_801F576C;
extern u8                      D_801F58D0;
extern u8                      D_801F599C;
extern u8                      D_801F5ABC;
extern u8                      D_801F5B84;
extern u8                      D_801F5C50;
extern u8                      D_801F5C90;
extern u8                      D_801F5D20;
extern u8                      D_801F604C;
extern u8                      D_801F60F4;
extern u8                      D_801F62A8;
extern u8                      D_801F62AC;
extern u8                      D_801F6328;
extern u8                      D_801F6374;
extern u8                      D_801F63B4;
extern u8                      D_801F6474;
extern u8                      D_801F64CC;
extern u8                      D_801F6668;
extern u8                      D_801F672C;
extern u8                      D_801F6770;
extern u8                      D_801F6848;
extern u8                      D_801F6870;
extern u8                      D_801F6A20;
extern u8                      D_801F6A68;
extern u8                      D_801F6AD0;
extern const CallbackHandlers9 g_UIPanels;

/* Retail function prototypes (one declaration each). */
s8          Area_FindOverlappingActor(void);
/* func_8014FB80 */
extern void UI_TextQueueGlyph(s16 x, s16 y, u16 clut, u8 shade);
/* func_80150E48 */
void        UI_MessageUpdateEnd(void);
/* func_80150E98 */
void        UI_MessageWaitEndInput(void);
/* func_80150F08 */
void        UI_MessageConfirmWhenClosed(void);
/* func_80150F3C */
void        UI_MessageUpdatePage(void);
/* func_80150F8C */
void        UI_MessageWaitInput(void);
/* func_8015102C */
void        UI_MessagePhaseEnd(void);
/* func_801510DC */
void        UI_MessageRunChoice(void);
/* func_8015115C */
void        UI_MessageOpenChoice(void);
/* func_801511C8 */
void        UI_MessageWaitChoiceReady(void);
/* func_80151334 */
void        UI_MessageToggleChoiceWindow(void);
/* func_80151480 */
void        UI_MessageEndAfterChoice(void);
/* func_80151538 */
void        UI_MessageUpdateScrollChoice(void);
/* func_801515F4 */
void        UI_MessageWaitChoiceOpen(void);
/* func_80151710 */
void        UI_MessageUpdateStepCloseChoice(void);
/* func_801517AC */
void        UI_MessageWaitChoiceClosed(void);
/* func_80151820 */
void        UI_MessageResumeScript(void);
/* func_80151844 */
void        UI_MessageUpdateBoxEnd(void);
/* func_80151894 */
void        UI_MessageTickBoxEnd(void);
/* func_80151964 */
void        UI_MessageChoiceIdle(void);
/* func_80151A98 */
void        UI_MessageChoiceRampUpdate(void);
/* func_80151B08 */
extern void UI_MessageChoiceRampBegin(void);
/* func_80151B50 */
extern void UI_MessageChoiceRampStep(void);
/* func_80151C00 */
void        UI_MessageChoiceBob(void);
/* func_80151D3C */
void        UI_MessageChoiceShiftUpdate(void);
/* func_80151D8C */
void        UI_MessageChoiceShiftBegin(void);
/* func_80151DCC */
void        UI_MessageChoiceShiftStep(void);
/* func_80152370 */
void        UI_MessageAnswerSet0(void);
/* func_801523D0 */
void        UI_MessageAnswerSet1(void);
/* func_80152420 */
void        UI_MessageAnswerSet2(void);
/* func_80152470 */
void        UI_MessageAnswerSet3(void);
/* func_801524C0 */
void        UI_MessageAnswerSet4(void);
void        UI_MessageAnswerSet5(void);
void        UI_MessageAnswerSet6(void);
void        UI_MessageAnswerSet7(void);
void        UI_MessageAnswerSet8(void);
void        UI_MessageAnswerSet9(void);
void        UI_MessageAnswerSet10(void);
void        UI_MessageAnswerSet11(void);
void        UI_MessageAnswerSet12(void);
void        UI_MessageAnswerSet13(void);
void        UI_MessageAnswerSet14(void);
void        UI_MessageAnswerSet15(void);
/* The cell record the tile-ring draw is working on. */
/* D_1F800010 declared in sys/scratchpad.h. */
/* func_8015642C */
void        Area_DrawCellSpritePairs(u8* obj, s32 x, s32 y);
/* func_8015684C */
void        Area_DrawCellQuad(u32* record, s32 cell_x, s32 cell_y);
/* func_801569B8 */
void        Area_DrawCellPlume(u8* record, s32 cell_x, s32 cell_y);
/* func_8015763C */
void        Area_CellDrawNone(void);
/* func_80157644 */
void        Area_RetagBundle25AndRun(u32* record, s32 unused_x, s32 unused_y);
/* func_801576A0 */
void        Area_RetagBundle23AndRun(u32* record, s32 unused_x, s32 unused_y);
/* func_801576FC */
void        Area_ApplyCellPatches(u8* record);
/* func_801583BC */
void        Area_LatchBundleColors(void* obj);
/* func_80158830 */
void        Area_QueueMoveRect(void* obj);
/* func_80158940 */
void        Area_UpdateLayerRects(void* obj);
/* func_8015A9A4 */
extern void Actor_ProjectVisible(void);
/* func_8015AD00 */
s8          SYS_ProjectPanelQuads(PanelSortItem* sort_list);
/* func_8015B2AC */
void        SYS_TransformLightVector(s16* out, s32* in);
/* func_8015B83C */
u8          Game_IsGeneFound(u8** cursor);
/* func_80163698 */
void        EMI_DoNothing(void);
/* func_801642F4 */
u8*         LZ77_CopyBytes(u8* dest, const u8* src, u32 count);
/* func_80167428 */
extern void Area_SceneCameraUpdate(void);
/* func_8016BA04 */
void        SND_QuitSPU(void);
/* D_8017F8FC */
FAKE_ALIAS_DECL(
    const BundleOpcodeCallback g_BundleRecordOpcodes
        [BUNDLE_RECORD_OPCODE_COUNT]); /* interior of g_BundleOpcodes (index 3); a separate symbol keeps Area_BundleRunRecords matching */
extern u8  D_8017F90D;
/* func_801A17A0 */
s32        Actor_StartMessage(ScriptState* entry_record);
void       func_800B0180(void);
void       func_800B2088(void);
void       func_801D0C04(void);
void       func_801D2F9C(void);
void       func_801E27BC(void);
void       func_801E8D14(void);
/* func_80199558 */
void       UI_PanelUpdateMode(void);
void       func_801E9074(void);
void       func_801EFD98(void);
void       func_801EFEFC(void);
void       func_801F016C(void);
void       func_801F0488(void);
void       func_801F0778(void);
extern s32 func_801F2C04(void);

/* Pause or replay the sequence player for the selected sound entry. */
static inline void Snd_ToggleSequencePlayer(void (*action)(short, short), s32 cue_id) {
    if ((cue_id & BYTE_MASK) != 0xFF) {
        action(g_SelectionEffectVoices[g_BGMTracks[cue_id & BYTE_MASK].sep_slot],
               g_BGMTracks[cue_id & BYTE_MASK].sequence);
    }
}

/* Draw the panel box from the record's position and size words. */
static inline void Slus_DrawPanelBox(void) {
    MenuPanelTask* panel;

    panel = g_UIPanelCurrent;
    UI_WindowDrawPanelBox((s16)panel->pos.vx >> 4, (s16)panel->pos.vy >> 4, (u8)(panel->u.grow.w >> 4),
                          (u8)(panel->u.grow.h >> 4));
}

s32 SYS_LoadExe(const char* path);

extern uptr g_SndSEReaders[SND_BANK_COUNT];

void SYS_ShowFileNotFound(void);

/* Set the background clear RGB channels on both draw buffers to the same brightness. */
#define GFX_SET_DRAW_RGB0(value)           \
    do {                                   \
        g_GfxBuffers[1].draw.b0 = (value); \
        g_GfxBuffers[1].draw.g0 = (value); \
        g_GfxBuffers[1].draw.r0 = (value); \
        g_GfxBuffers[0].draw.b0 = (value); \
        g_GfxBuffers[0].draw.g0 = (value); \
        g_GfxBuffers[0].draw.r0 = (value); \
    } while (0)

#endif
