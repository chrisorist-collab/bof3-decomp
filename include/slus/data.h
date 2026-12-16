#ifndef SLUS_DATA_H
#define SLUS_DATA_H

#include "platform/platform.h"
#include "types.h"
#include "match/match.h"
#include "common/util.h"
#include "common/facing.h"
#include "common/geometry.h"
#include "area/area.h"
#include "area/map.h"
#include "scenario/flags.h"
#include "scenario/party.h"
#include "menu/save_data.h"
#include "sys/intr.h"
#include "sys/loader_tail.h"

/* SLUS_004.22 data the overlays share, in address order. */
#define PALETTE_WINDOW_COLOR_COUNT 0x100
/* Main-executable RAM state shared with overlays. */
/* D_80143C30 */
extern u32 g_UIPopupRequest;
/* A unit that must keep the read where it is written (Actor_SpawnFromDefRow) defines FAKE_DECL_GAME_AREA_ID_VOLATILE before its first include. */
#ifdef FAKE_DECL_GAME_AREA_ID_VOLATILE
/* D_80143F00 */
FAKE_ALIAS_DECL(volatile u16 g_GameAreaId);
#else
/* D_80143F00 */
FAKE_ALIAS_DECL(u16 g_GameAreaId);
#endif
/* The party's field position, 16.16; g_ScrollHeight is the integer half of z. */
/* D_80143F7C */
FAKE_ALIAS_DECL(Coord3 g_PartyPos);
/* D_80143F7C */
FAKE_ALIAS_DECL(s32 g_PartyX); /* 0x80143F7C */
/* D_80143F80 */
FAKE_ALIAS_DECL(s32 g_PartyY); /* 0x80143F80 */
/* D_801448FC */
FAKE_ALIAS_DECL(u16 g_SaveAreaId);
/* D_801448FF */
FAKE_ALIAS_DECL(u8 g_SaveEntryFacing);
/* D_80144900 */
FAKE_ALIAS_DECL(u32 g_SaveEntryX);
/* D_80144904 */
FAKE_ALIAS_DECL(u32 g_SaveEntryY);
FAKE_ALIAS_DECL(u8 g_SndBGMMuted);
/* D_80144F28 */
FAKE_ALIAS_DECL(u8 g_SceneEventFlags[SCENE_EVENT_FLAG_BYTES]);
/* The battle order: one character id per party slot, FORMATION_SLOT_EMPTY for an empty one. */
/* D_80144F5D */
FAKE_ALIAS_DECL(u8 g_PartyBattleOrder[PARTY_SLOT_COUNT]);
/* One bit per ability id: set once a party member has learned the ability, from a master or by watching an enemy. */
FAKE_ALIAS_DECL(u32 g_LearnedAbilities[BIT_ARRAY_WORDS(BYTE_VALUE_COUNT)]);
FAKE_ALIAS_DECL(u8 g_MastersMet[MASTER_FLAG_BYTES]);
FAKE_ALIAS_DECL(u8 g_MastersApprenticed[MASTER_FLAG_BYTES]);
/* A unit that must re-read the cell after every store (etc/game/00) defines FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE before its first include. */
#ifdef FAKE_DECL_GRAPHICS_PALETTE_PENDING_VOLATILE
/* D_80145988 */
extern FAKE(volatile) u8 g_GfxPalettePending; /* 0x80145988 */
#else
/* D_80145988 */
extern u8 g_GfxPalettePending; /* 0x80145988 */
#endif
FAKE_ALIAS_DECL(s32 g_PartyLeaderX);
FAKE_ALIAS_DECL(s32 g_PartyLeaderY);
/* Player battle-record copies (stride 0x140), selected by g_Battle.active_battler. */
#define CHARACTER_STAT_SPAN_BYTES 960
FAKE_ALIAS_DECL(u8 g_BattlePartyCharacters[CHARACTER_STAT_SPAN_BYTES]);
FAKE_ALIAS_DECL(s8 g_PartyLeaderEntryFlags);
/* FAKE: g_Battle.phase.mode as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattleMode);
/* FAKE: g_Battle.phase.step as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattleStep);
/* FAKE: g_Battle.phase.sub_step as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattleSubStep);
/* FAKE: g_Battle.flags as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u16 g_BattleState);
/* FAKE: g_Battle.active_actor as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(struct PartyMember* g_BattleActiveActor);
/* FAKE: g_Battle.target_selector as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(volatile u8 g_BattleTargetSelector);
/* D_80146854 */
extern u8   g_EmiStreamFlags;
/* D_8014686C */
extern u32* g_SceneFlags; /* 0x8014686C */
/* The area's focus point, 16.16. */
/* D_80147A8C */
FAKE_ALIAS_DECL(Coord3 g_AreaFocus);
FAKE_ALIAS_DECL(s32 g_AreaFocusX);
/* Per-slot effect work arrays at a 0x30-byte stride. */
/* D_80148208 */
extern struct Actor* g_ScriptActor;
FAKE_ALIAS_DECL(s16 g_MenuHeaderPanelX);
FAKE_ALIAS_DECL(u16 g_MenuHeaderPanelY);
FAKE_ALIAS_DECL(u8 g_MenuCommandPanelState);
FAKE_ALIAS_DECL(u8 g_ShopSkillPanelState);
FAKE_ALIAS_DECL(s8 g_StartCommandRow);
/* D_80148573 */
FAKE_ALIAS_DECL(u8 g_BattleChoicePhase);
FAKE_ALIAS_DECL(volatile u8 g_StartNextExpPanelState);
FAKE_ALIAS_DECL(u8 g_UICursorPanelActive);
FAKE_ALIAS_DECL(u8 g_UICursorPanelId);
FAKE_ALIAS_DECL(u8 g_UICursorPanelMode);
FAKE_ALIAS_DECL(volatile u8 g_UICursorPanelState);
/* g_MenuSelectValue */
/* D_80148654 */
#define CONFIG_SELECT_BYTES     2
#define INOCULATION_STATE_BYTES 8
/* D_80148654 */
extern u8 g_ConfigSelect[CONFIG_SELECT_BYTES];
/* D_80148656 */
extern u8 g_InoculationState[INOCULATION_STATE_BYTES];
/* The signed party selection shares the first inoculation byte. */
FAKE_ALIAS_DECL(s8 g_PartyCursor);
FAKE_ALIAS_DECL(u8 g_InoculationCursor);
FAKE_ALIAS_DECL(u8 g_CasinoPayoutSet);
FAKE_ALIAS_DECL(s8 g_MenuStateSlot2);
FAKE_ALIAS_DECL(s8 g_MenuYesNoCursor);
/* D_80148698 */
extern u8         g_ShopScreenType;
/* D_801492D8 */
extern AreaCamera g_AreaCamera;
/* D_801492E8 */
FAKE_ALIAS_DECL(MATRIX g_CameraMatrix);

/* Load the GTE with `matrix`, rotated by `rot` and viewed through the camera: the model matrix a 3D effect or scene part draws with. */
static inline void Camera_SetModelMatrix(SVECTOR* rot, MATRIX* matrix) {
    RotMatrix(rot, matrix);
    MulMatrix2(&g_CameraMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
}

/* The X and Y scroll targets as the one record retail reads them as: the second read stays behind the first store. */
typedef Vec2S32 AreaScrollTarget;

/* D_80149308 */
/* A unit that must re-read the target after storing it defines FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE before its first include. */
#ifdef FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE
/* D_80149308 */
FAKE_ALIAS_DECL(volatile s32 g_AreaScrollTargetX);
#else
FAKE_ALIAS_DECL(s32 g_AreaScrollTargetX);
#endif
/* The targets as Coord members: a member read stays behind a pointer store, a plain s32 read moves ahead of it. */
FAKE_ALIAS_DECL(Coord g_AreaScrollTargetCoordX);
/* D_8014930C */
#ifdef FAKE_DECL_AREA_SCROLL_TARGET_Y_VOLATILE
/* D_8014930C */
FAKE_ALIAS_DECL(volatile s32 g_AreaScrollTargetY);
#else
FAKE_ALIAS_DECL(s32 g_AreaScrollTargetY); /* 0x8014930C */
#endif
FAKE_ALIAS_DECL(Coord g_AreaScrollTargetCoordY);
/* D_80149310 */
FAKE_ALIAS_DECL(s32 g_AreaCameraX);
/* D_80149318 */
FAKE_ALIAS_DECL(s32 g_AreaCameraHeight);
/* D_8014931C */
extern AreaMap g_AreaMap;
/* D_80149320 */
FAKE_ALIAS_DECL(s16 g_AreaTileOriginX);
/* D_80149322 */
FAKE_ALIAS_DECL(s16 g_AreaTileOriginY);
/* D_80149328 */
extern AreaCameraMotion g_AreaCameraMotion;
/* D_80149328 */
FAKE_ALIAS_DECL(s16 g_AreaCameraOffsetX);
/* D_8014932A */
FAKE_ALIAS_DECL(s16 g_AreaCameraOffsetY);
/* D_8014932C */
FAKE_ALIAS_DECL(s16 g_AreaCameraOffsetZ);
/* D_8014932E */
FAKE_ALIAS_DECL(s16 g_AreaCameraSpeed);
/* D_80149330 */
FAKE_ALIAS_DECL(s16 g_AreaCameraHeightDelta);
/* D_80149332 */
FAKE_ALIAS_DECL(u8 g_AreaCameraMoving);
/* D_80149333 */
FAKE_ALIAS_DECL(u8 g_AreaCameraRefreshCount);
/* D_8014933A */
extern u8              g_AreaBackdropFlags;
/* D_8014933B */
extern u8              g_AreaSceneMode;
/* D_8014933C */
extern u8              g_AreaSceneScriptActive;
/* D_80149340 */
extern u8              g_AreaHeightOffsetEnabled;
extern AreaLoad* const g_AreaLoads[AREA_COUNT]; /* 0x8017F974 */
#define UI_ICON_CLUT_COLUMN_BYTES 0x18
#define ROUTE_SPEED_SCALE_COUNT   8
#define AREA_MUSIC_CHOICE_COUNT   15
#define PARTY_ARCHIVE_COUNT       20
extern const u8 g_UIIconClutColumns[UI_ICON_CLUT_COLUMN_BYTES];
/* Constant storage. A const-qualified import lets GCC 2.7.2 merge retail slot loads. */
/* D_80181B00 */
extern PORT(const) Step2 g_FacingCellSteps[FACING_COUNT];
/* D_80181B01 */
#define FACING_CELL_STEP_Y_BYTES 16
FAKE_ALIAS_DECL(s8 g_FacingCellStepsY[FACING_CELL_STEP_Y_BYTES]);
/* D_80181B10 */
extern PORT(const) u8 g_CharSlot[CHAR_ID_SLOT_COUNT];
/* D_80181B88 */
extern const u8         g_AreaClimbRiseSteps[CHAR_ID_SLOT_COUNT];
/* D_80181BD4 */
extern const u8         g_RouteSpeedScale[ROUTE_SPEED_SCALE_COUNT]; /* 0x80181BD4 */
/* D_80181E40 */
extern const ScriptList g_AreaMusicChoices[AREA_MUSIC_CHOICE_COUNT]; /* 0x80181E40 */

/* D_80143F22 */
extern s16           g_EncounterSteps;
/* D_80145E44 */
extern u8            g_FairyDeathCount;
/* D_80181B34 */
extern const u8      g_PartyArchiveMembers[PARTY_ARCHIVE_COUNT][PARTY_SLOT_COUNT];
/* D_801F294C */
extern u8            g_CommuStep;
/* D_801F294D */
extern u8            g_CommuSubStep;
/* D_801F294E */
extern u8            g_CommuSubSubStep;
/* The main executable keeps the interrupt dispatcher table and SPU handles.
 * D_80185690 stores the table address 0x80185670; libetc wrappers load it and
 * fetch one slot: DMACallback 0x04, InterruptCallback 0x08, ResetCallback
 * 0x0C, StopCallback 0x10 (`lw v0, 0x10(v0); jalr v0`,
 * exe/slus_004_22@0x801749E8) and VSyncCallback 0x14, called with (4,
 * callback); see IntrDispatch in sys/intr.h.
 *
 * _spu_RXX and g_SpuDelayRegister point at 0x1F801C00 and
 * 0x1F801014 (u16 array read at exe/slus_004_22@0x801690F8, u32
 * read-modify-write at @0x80168E68). D_80184448 and D_8018444C are the sound
 * callbacks the engine installs (0x8016C548 sits in the image, the second is
 * null-checked before the call). D_801856A4 is an s32 slot array whose address
 * is taken (`addiu v0, v0, %lo(D_801856A4)`, exe/slus_004_22@0x801750C4). */
/* PsyQ libetc interrupt dispatcher table and active table pointer. */
extern IntrDispatch  g_IntrDispatches;
extern IntrDispatch* g_IntrDispatch;
#endif
