#ifndef SLUS_EXPORTS_H
#define SLUS_EXPORTS_H

/* The main executable's exports to the overlays, in address order. */

#include "types.h"
#include "match/match.h"
#include "common/geometry.h"
#include "gfx/prim.h"
#include "menu/gameui.h"
#include "menu/panel.h"
#include "menu/save_data.h"
#include "slus/functions.h"
#include "battle/records.h"
#include "common/callback.h"
#include "game/fairy.h"
#include "game/text.h"
#include "scenario/flags.h"
#include "sys/scene.h"
#include "sys/sched.h"
#include "platform/platform.h"

/* The menu, shop and start overlays dispatch on the step, then the sub-step and the state within it. */
typedef struct MenuPhase {
    u8 step;
    u8 sub_step;
    u8 state;
} MenuPhase;

ASSERT_SIZE(MenuPhase, 3);

/* The g_SceneEvents handlers with a known role; the other handlers stay numeric. */
typedef enum SceneEventMode {
    SCENE_EVENT_NONE           = 0,
    SCENE_EVENT_MASTER         = 4,
    SCENE_EVENT_MINE_ENTRY     = 5,
    SCENE_EVENT_MESSAGE        = 6,
    SCENE_EVENT_INN            = 10,
    SCENE_EVENT_LOCATION_GUIDE = 27,
    SCENE_EVENT_GENE_FOUND     = 44,
    SCENE_EVENT_FAIRY_ENTRY    = 55,
} SceneEventMode;

/* The rows of g_SndXAStateHandlers, the steps of one XA stream: seek, read, pause. */
typedef enum XAState {
    SND_XA_STATE_IDLE          = 0,
    SND_XA_STATE_SEEK          = 1,
    SND_XA_STATE_SEEK_RESULT   = 2,
    SND_XA_STATE_READ          = 3,
    SND_XA_STATE_READ_PROGRESS = 4,
    SND_XA_STATE_READ_RESULT   = 5,
    SND_XA_STATE_PAUSE         = 6,
    SND_XA_STATE_PAUSE_RESULT  = 7,
    SND_XA_STATE_WAIT_SYNC     = 8,
    SND_XA_STATE_COUNT         = 9,
} XAState;

/* The area message table offsets in PSX_ARENA_TEXT (slots 2 and 4). */
#define TEXT_ARENA_OFFSET_COUNT 32
FAKE_ALIAS_DECL(u16 g_TextArenaOffsets[TEXT_ARENA_OFFSET_COUNT]);
FAKE_ALIAS_DECL(s32 g_TextArenaLinkOffset);
FAKE_ALIAS_DECL(u16 g_TextArenaOffset4);
/* 0x80143xxx: shared area and UI state. */

/* One list of the cell ordering table: its first and its last packet. */
typedef struct AreaCellPacketList {
    P_TAG* head;
    P_TAG* tail;
} AreaCellPacketList;

ASSERT_PSX_SIZE(AreaCellPacketList, 0x8);

#define AREA_CELL_PACKET_BANK_COUNT 6
/* D_80142CC0 as lists: six per grid row. */
extern AreaCellPacketList g_AreaCellPacketLists[AREA_CELL_GRID_ROWS][AREA_CELL_PACKET_BANK_COUNT];
/* D_80143B92 */
FAKE_ALIAS_DECL(u16 g_GameEntrySubstate);
/* D_80143C10 */
FAKE_ALIAS_DECL(volatile u16 g_UITitleState);
/* D_80143C20 */
FAKE_ALIAS_DECL(u16 g_UITitleTimer);
/* D_80143C22 */
FAKE_ALIAS_DECL(volatile u16 g_UITitleBannerScroll);
/* D_80143C24 */
FAKE_ALIAS_DECL(volatile u16 g_UITitleBannerAlpha);
/* D_80143C26 */
FAKE_ALIAS_DECL(volatile u16 g_UITitlePrimaryAlpha);
/* D_80143C28 */
FAKE_ALIAS_DECL(volatile u16 g_UITitleSecondaryAlpha);
/* D_80143C31 */
FAKE_ALIAS_DECL(volatile u8 g_UITitleFadePhase);
/* D_80143C32 */
FAKE_ALIAS_DECL(volatile u8 g_UITitleChoicePhase);
/* D_80143C33 */
FAKE_ALIAS_DECL(u8 g_UITitleInputGate);
/* D_80143D40 */
extern Thread* g_SysCurrentThread;
/* D_80143D44 */
extern u8      g_GfxBufferIndex;

/* The double-buffered display record: the display and draw environments and the eight ordering-table heads, 0x90 bytes per buffer. */
typedef struct GfxFrame {
    DISPENV disp;                /* 0x00 */
    DRAWENV draw;                /* 0x14 */
    OT_TYPE ot[GFX_LAYER_COUNT]; /* 0x70 */
} GfxFrame;

ASSERT_PSX_OFFSET(GfxFrame, draw, 0x14);
ASSERT_PSX_OFFSET(GfxFrame, ot, 0x70);
ASSERT_PSX_SIZE(GfxFrame, 0x90);

/* D_80143D48 */
extern GfxFrame  g_GfxBuffers[GFX_BUFFER_COUNT];
/* D_80143E68 */
extern GfxFrame* g_GfxCurrentBuffer;
/* D_80143E6C */
extern u32       g_FrameCount;
/* D_80143EF8 */
extern s32       g_SysLastVSync;
/* The VSync count captured when drawing finished. */
/* D_80143EFC */
extern s32       g_SysDrawTime;
/* D_80143F10 */
FAKE_ALIAS_DECL(u16 g_GameEntryAreaId);
/* D_80143F1C */
FAKE_ALIAS_DECL(u8 g_GameEntryFacing);
/* D_80143F1D */
FAKE_ALIAS_DECL(u8 g_GameRequestType);
/* D_80143F20 */
extern u16 g_SndBGMCueLevel;

/* D_80143F44 */
extern u8 g_SysResetHoldFrames;
FAKE_ALIAS_DECL(u8 g_SaveBlockBytes);
/* D_801448EB */
FAKE_ALIAS_DECL(s8 g_SceneEventMode);
/* D_801448EC */
FAKE_ALIAS_DECL(s8 g_SceneEventStep);
/* D_801448ED */
FAKE_ALIAS_DECL(u8 g_SceneEventSelection);
/* D_80144951 */
FAKE_ALIAS_DECL(volatile u8 g_SndMono);
/* D_80144952 */
FAKE_ALIAS_DECL(u8 g_WindowStyle);
FAKE_ALIAS_DECL(u8 g_BattlePanelOff);
/* D_80144E98 */
FAKE_ALIAS_DECL(u8 g_Scenario2Flags[SCENE_FLAG_ROW_BYTES]);
/* 0x80145xxx: pad state, shared text buffer and field words. */
/* g_SaveData.return_point.area_id as a scalar. */
FAKE_ALIAS_DECL(u8 g_WorldBannerState);
struct AreaActorDef;
/* D_801459F4 */
FAKE_ALIAS_DECL(struct AreaActorDef* g_SceneActorDefs);
/* D_801459F8 */
FAKE_ALIAS_DECL(void* g_SysSectorBuffer);
/* D_801459FC */
FAKE_ALIAS_DECL(u8* g_GfxUploadCursor);
/* Event descriptors opened by the executable's card setup. */
/* The palette cell map: 4 rows of 16 cells, 0xFF where a cell is free. */
#define PALETTE_MAP_ROWS    4
#define PALETTE_MAP_COLUMNS 16
/* The palette cell map: which palette cells are in use. */
/* D_80145D54 */
extern u8            g_PaletteCells[PALETTE_MAP_ROWS][PALETTE_MAP_COLUMNS];
/* D_80145E14 */
extern SysCardEvents g_SysCardEvents;
/* D_80145E14 */
FAKE_ALIAS_DECL(s32 g_SysCardSoftwareIoEvent);
/* D_80145E18 */
FAKE_ALIAS_DECL(s32 g_SysCardSoftwareTimeoutEvent);
/* D_80145E1C */
FAKE_ALIAS_DECL(s32 g_SysCardSoftwareNewEvent);
FAKE_ALIAS_DECL(u8 g_Scenario3Flags[SCENE_FLAG_ROW_BYTES]);
FAKE_ALIAS_DECL(u8 g_Scenario4Flags[SCENE_FLAG_ROW_BYTES]);
FAKE_ALIAS_DECL(u8 g_PartyBattleOrderSlot1);
FAKE_ALIAS_DECL(u8 g_FishingRank);
/* D_801455C0 */
FAKE_ALIAS_DECL(u16 g_FairyVisitedAreaId);
/* D_801457A9 */
FAKE_ALIAS_DECL(u8 g_FairyRoomSubtypes[FAIRY_ROOM_BYTES]);
/* D_801457AA */
FAKE_ALIAS_DECL(u8 g_FairyRoomStyles[FAIRY_ROOM_BYTES]);
/* D_801457AB */
FAKE_ALIAS_DECL(u8 g_FairyRoomLevels[FAIRY_ROOM_BYTES]);
/* D_801457AC */
FAKE_ALIAS_DECL(s32 g_FairyRoomTimers);
/* D_801457E8 */
FAKE_ALIAS_DECL(u8 g_FairySavedNames[FAIRY_JOB_COUNT][FAIRY_NAME_LENGTH]);
/* D_80145E20 */
FAKE_ALIAS_DECL(s32 g_SysCardSoftwareErrorEvent);
/* D_80145E24 */
FAKE_ALIAS_DECL(s32 g_SysCardHardwareIoEvent);
/* D_80145E28 */
FAKE_ALIAS_DECL(s32 g_SysCardHardwareTimeoutEvent);
/* D_80145E2C */
FAKE_ALIAS_DECL(s32 g_SysCardHardwareErrorEvent);
/* D_80145E5C */
extern u8 g_FairyVillagePendingQueueCount;
/* D_80145E5D */
extern u8 g_FairyVillageUpdateCount;
/* 0x80146xxx-0x80149xxx: UI buffers, area queries and shared tables. */
FAKE_ALIAS_DECL(u16 g_GameInput);
FAKE_ALIAS_DECL(u8 g_GameIndicatorMode);
/* FAKE: g_Battle.choose_ending_hook as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(Callback g_BattleChooseEndingHook);
/* g_EncounterEnemies */
/* D_801463DC */
extern EncounterEnemy g_EncounterEnemies[ENCOUNTER_ENEMY_COUNT];
/* D_80146855 */
extern u8             g_EmiPendingSepSlot;
/* D_80146856 */
extern u8             g_EmiPendingSequence;
/* D_8014686B */
extern u8             g_AreaTowerLightCount;
/* D_80146880 */
extern volatile u8    g_AreaDesertThirstSteps;
/* D_80146881 */
extern volatile u8    g_AreaDesertDrainCounter;
/* D_801481D8 */
extern CameraAngle    g_CameraOrbitAngle;
FAKE_ALIAS_DECL(u16 g_CameraOrbitAngleZ);
/* D_801481E8 */
extern Vec3S32 g_CameraOrbitOrigin;
/* D_801481F8 */
extern Vec3S32 g_CameraOrbitStep;
/* D_8014820C */
extern s16     g_ScriptScenarioId;
FAKE_ALIAS_DECL(u8 g_ShopSubPanelMode);
FAKE_ALIAS_DECL(s16 g_MenuSubPanelX);
FAKE_ALIAS_DECL(s16 g_MenuSubPanelY);
FAKE_ALIAS_DECL(u8 g_ShopMasterListScroll);
FAKE_ALIAS_DECL(u8 g_ShopMasterListFirst);
FAKE_ALIAS_DECL(s16 g_MenuCommandPanelX);
FAKE_ALIAS_DECL(s16 g_MenuCommandPanelY);
FAKE_ALIAS_DECL(u8 g_BattleMessagePanelActive);
FAKE_ALIAS_DECL(s16 g_StartAbilityPanelX);
FAKE_ALIAS_DECL(u8 g_StartAbilityMode);
FAKE_ALIAS_DECL(u8 g_StartAbilityTabs);
FAKE_ALIAS_DECL(u8 g_UIChoicePanelGroup);
FAKE_ALIAS_DECL(u8 g_StartAbilityType);
FAKE_ALIAS_DECL(u8 g_StartAbilityCursor);
FAKE_ALIAS_DECL(u8 g_StartAbilityMark);
FAKE_ALIAS_DECL(s16 g_StartAbilityListTabs);
/* D_8014859F */
FAKE_ALIAS_DECL(u8 g_BattleListCursor);
/* D_801485BB */
FAKE_ALIAS_DECL(volatile u8 g_BattlePanelMode);
/* D_801485C2 */
FAKE_ALIAS_DECL(u8 g_BattleEquipSlot);
/* D_801485C8 */
FAKE_ALIAS_DECL(s16 g_BattleTargetCursorCol);
FAKE_ALIAS_DECL(volatile u8 g_UICursorFrameActive);
FAKE_ALIAS_DECL(volatile u16 g_UICursorFrameX);
FAKE_ALIAS_DECL(volatile u16 g_UICursorFrameY);
FAKE_ALIAS_DECL(volatile u8 g_BattleEquipChoiceCursor);
/* D_8014864C */
extern u8        g_UIPanelMode;
/* D_80148650 */
extern MenuPhase g_MenuStep;
/* FAKE: retail reads the three bytes as separate symbols; where the shared base
 * of g_MenuStep changes the code, the shop and start overlays keep these. */
FAKE_ALIAS_DECL(u8 g_MenuPhaseStep);
FAKE_ALIAS_DECL(u8 g_MenuPhaseSubStep);
FAKE_ALIAS_DECL(u8 g_MenuPhaseState);
/* D_80148653 */
extern u8 g_MenuConfigStep;
FAKE_ALIAS_DECL(u8 g_MenuStateSlot7);
extern u8 D_8014865F;
/* D_80148660 */
extern u8 g_MenuDirectFormation;
/* D_80148661 */
extern u8 g_MenuPartyChanged;
extern s8 D_80148662;
extern u8 D_80148663;
extern s8 D_80148664;
#ifdef FAKE_DECL_START08_PENDING_CURSOR_VOLATILE
/* D_80148665 */
extern FAKE(volatile) u8 g_MenuSkillsPartyCursor;
#else
extern u8 g_MenuSkillsPartyCursor;
#endif
extern s8 D_80148668[BATTLE_PARTY_CHARACTERS_COUNT];
FAKE_ALIAS_DECL(s8 D_80148669);
FAKE_ALIAS_DECL(s8 D_8014866A);
/* D_8014866C */
#define CHAR_STAT_BONUS_COUNT 5
/* D_8014866C */
extern u8 g_CharStatBonuses[CHAR_INDEX_COUNT * CHAR_STAT_BONUS_COUNT];
extern u8 D_80148694;
/* D_8014869C */
extern u8 g_MenuCampRequest;
/* D_8014869D */
extern u8 g_MenuWarpAreaId;
#define SND_SEQ_STATE_SIZE (2 * 4 * SS_SEQ_TABSIZ)
extern u8 D_80148A50[SND_SEQ_STATE_SIZE];
/* D_80148FC0 */
extern s8 g_SelectionEffectVoices[SND_SLOT_COUNT];
/* D_801490A1 */
FAKE_ALIAS_DECL(u8 g_UIMessageStep);
/* D_801490D8 */
extern u8 g_TextVariables[TEXT_VARIABLE_SLOTS][TEXT_VARIABLE_LENGTH];
#define TEXT_VAR_TAIL_BYTES 20
FAKE_ALIAS_DECL(u8 g_TextVariableNameEnd[TEXT_VAR_TAIL_BYTES]);
FAKE_ALIAS_DECL(u8 g_TextVariable1[TEXT_VARIABLE_LENGTH]);
FAKE_ALIAS_DECL(u8 g_TextVariable1NameEnd);
FAKE_ALIAS_DECL(u8 g_TextVariable14[TEXT_VARIABLE_LENGTH]);
/* D_8014930A */
FAKE_ALIAS_DECL(s16 g_AreaTargetCellX);
/* D_8014930E */
FAKE_ALIAS_DECL(s16 g_AreaTargetCellY);
/* D_80149314 */
FAKE_ALIAS_DECL(u32 g_AreaCameraY);
/* D_8014931C */
FAKE_ALIAS_DECL(u8* g_AreaCellCodes);
/* D_80149338 */
extern u16 g_AreaTileRemainderY;
/* D_8014933E */
extern u8  g_AreaDrawMode;
/* D_8014933F */
extern u8  g_AreaBattleSortX;
#define LOGO_EXE_PATH_SIZE         0x14
#define EXCEPTION_STRINGS_SIZE     0x17C
#define EXCEPTION_CAUSE_COUNT      13
#define SPRITE_CELL_ROTATION_COUNT 16
#define SPRITE_CELL_ENTRY_COUNT    12
#define SPRITE_CELL_V_COUNT        20
#define EMI_HEADER_TAG_SIZE        12
extern const char        g_LogoExePath[LOGO_EXE_PATH_SIZE];
/* D_80149814 */
extern const char        g_ExceptionStrings[EXCEPTION_STRINGS_SIZE];
/* D_8017F504 */
extern const void* const g_ExceptionTitle; /* 0x8017F504 */
/* D_8017F508 */
extern const void* const g_ExceptionCauseNames[EXCEPTION_CAUSE_COUNT]; /* 0x8017F508 */
/* D_8017F53C */
extern const Size2U8     g_SpriteSizes[GFX_SPRITE_SIZE_COUNT];
/* D_8017F55C */
extern const s8          g_SpriteCellRotations[SPRITE_CELL_ROTATION_COUNT];
/* D_8017F580 */
extern const u8          g_NumberRowShades[TEXT_NUMBER_SHADE_BYTES];
/* D_8017F5A0 */
extern const u8          g_TextRowShades[TEXT_SMALL_SHADE_BYTES];
/* D_8017F620 */
extern const u8          g_TextRowOffsets[TEXT_ROW_OFFSET_COUNT];
/* D_8017F79C */
extern const u8          g_SpriteCellPartCounts[SPRITE_CELL_ENTRY_COUNT];
/* D_8017F894 */
extern const u8          g_SpriteCellTopV[SPRITE_CELL_V_COUNT];
/* D_8017F8A8 */
extern const u8          g_SpriteCellBottomV[SPRITE_CELL_V_COUNT];
/* D_8017F8BC */
extern const u8          g_SpriteCellLeftU[SPRITE_CELL_ENTRY_COUNT];
/* D_8017F8C8 */
extern const u8          g_SpriteCellRightU[SPRITE_CELL_ENTRY_COUNT];
/* D_8017F8D4 */
extern const u8          g_SpriteCellCluts[SPRITE_CELL_ENTRY_COUNT];
/* D_8017F90C */
extern const Vec2U8      g_UIPanelOrigins[UI_PANEL_ORIGIN_BANKS][UI_PANEL_ORIGIN_COUNT];
/* The other tables of the tail 0x80181484..0x801821D0 are defined by g_SceneFlagPairs.c, data_80181AC0.c, g_CharScriptLists.c,
 * data_80181CA8.c, g_BGMTracks.c and data_8018214C.c without slus.h; their consumers keep the interior or scalar
 * views they declare (gameui.h, local externs) because one merged base symbol moves the generated bytes. */
/* D_80181B98 */
#define FACING_STEP_Y_WORDS 16
FAKE_ALIAS_DECL(s32 g_FacingStepY[FACING_STEP_Y_WORDS]);
/* D_80183224 */
extern char g_EmiHeaderTag[EMI_HEADER_TAG_SIZE];
/* D_8018B300 */
extern u8   g_SysHardwareInitialized;

/* Card event result codes, in event order: the software events (EvSpIOE, EvSpTIMOUT, EvSpNEW, EvSpERROR) and the hardware events that follow them. */
typedef enum CardEvent {
    CARD_EVENT_PENDING  = -1,
    CARD_EVENT_OK       = 0,
    CARD_EVENT_TIMEOUT  = 1,
    CARD_EVENT_NEW      = 2,
    CARD_EVENT_ERROR    = 3,
    CARD_EVENT_CAPACITY = 4,
} CardEvent;

/* D_8018E228 */
extern s32 g_SaveCardStatus; /* CardEvent */
/* D_8018E244 */
extern u8  g_MenuBateMode;
/* D_8018E260 */
extern s32 g_SaveCardPort;
extern u8  D_8018E268[SND_SEQ_STATE_SIZE];
/* D_8018E7CC */
extern u8* g_ShopActiveStock;

/* func_8017E3D4 */

/* Start scene event `event` at `step` with the script marked active. */
static inline void Scene_StartEvent(s32 event, s32 step) {
    Game_SetScriptActive();
    g_SceneEventMode = (s8)event;
    g_SceneEventStep = (s8)step;
}

#endif
