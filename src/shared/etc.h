#ifndef ETC_FAMILY_H
#define ETC_FAMILY_H

#include "game.h"
#include "match/match.h"
#include "sys/cd.h"
#include "sys/exe.h"
#include "sys/scene.h"
#include "area/map.h"
#include "sys/actor.h"
#include "sys/emi.h"
#include "menu/clock.h"
#include "menu/draw.h"
#include "menu/inventory.h"
#include "menu/panel.h"
#include "menu/save.h"
#include "menu/shop.h"
#include "scenario/effect.h"
#include "scenario/runtime.h"
#include "common/facing.h"
#include "platform/platform.h"

typedef struct PartySwapSlotFlags {
    u8 active;
    u8 reserve;
} PartySwapSlotFlags;

ASSERT_OFFSET(PartySwapSlotFlags, reserve, 0x01);
ASSERT_SIZE(PartySwapSlotFlags, 0x02);

#define MENU_CHARACTER_FRAME_PART_COUNT  47
#define MENU_STAT_FRAME_LEFT_PART_COUNT  14
#define MENU_STAT_FRAME_MID_PART_COUNT   3
#define MENU_STAT_FRAME_RIGHT_PART_COUNT 8
#define MENU_CAPTION_SIDE_PART_COUNT     4
#define MENU_CAPTION_MID_PART_COUNT      3
#define MENU_CLOCK_CAPTION_PART_COUNT    6
#define MENU_FORMATION_FRAME_LEFT_PARTS  11
#define MENU_FORMATION_FRAME_MID_PARTS   3
#define MENU_FORMATION_FRAME_RIGHT_PARTS 7
#define MENU_COMMAND_FRAME_PART_COUNT    8
#define MENU_EXPERIENCE_SPRITE_COUNT     30
#define MENU_EQUIP_STAT_SPRITE_COUNT     30
#define MENU_SHORT_LABEL_SIZE            4
#define MENU_MEDIUM_LABEL_SIZE           8
#define MENU_STAT_LABELS_BYTES           24
#define MENU_PORTRAIT_ATLAS_BYTES        48
#define MENU_PORTRAIT_ATLAS_COUNT        12
#define MENU_EQUIP_COMPARE_FLAG_COUNT    8
#define MENU_COMMAND_LABEL_COUNT         23
#define MENU_COMMAND_ROW_COUNT           9
#define MENU_COMMAND_ROW_BYTES           5
#define MENU_SORT_HEADER_PART_COUNT      12
#define MENU_SORT_ROW_FRAME_PART_COUNT   3
#define MENU_SORT_FOOTER_PART_COUNT      15
#define MENU_CLUT_STRIP_CELL_COUNT       43
#define MENU_CLUT_STRIP_ENTRY_COUNT      0x4C
#define MENU_CLUT_STRIP_PALETTE_COUNT    4
#define SAVE_SLOT_ROW_COUNT              3
#define SAVE_CARD_DIGIT_BYTES            4
#define SAVE_CARD_DIGIT_COUNT            10
#define SAVE_CARD_PORT_LABEL_BYTES       4
#define FAIRY_ROSTER_COUNT               60
#define FAIRY_ROSTER_ENTRY_BYTES         9
#define FAIRY_ROOM_STRIDE_BYTES          8
#define MENU_ABILITY_LIST_COUNT          4
#define MENU_CLOCK_FORMAT_SIZE           12
#define MENU_SAVE_SLOT_TIME_FORMAT_SIZE  12
#define MENU_INVENTORY_COUNT_FORMAT_SIZE 8
#define ETC_ALIAS_BYTE_SLOTS             1

FAKE_ALIAS_DECL(s8 g_SceneStep[ETC_ALIAS_BYTE_SLOTS]);
/* The game state the overlay tests. */
FAKE_ALIAS_DECL(u32 g_ChestsOpened); /* 0x80145034 */
FAKE_ALIAS_DECL(u32 g_SearchSpotsFound);
FAKE_ALIAS_DECL(u8 g_FairyCulture);
FAKE_ALIAS_DECL(u8 g_FairyJobSum);
/* The fairy village rooms, eight bytes each. */
/* D_801457A8 */
FAKE_ALIAS_DECL(const u8 g_FairyRooms[FAIRY_ROOM_STRIDE_BYTES]);
FAKE_ALIAS_DECL(u8 g_ShopSellPanelId);
FAKE_ALIAS_DECL(u8 g_ShopSellPanelMode);
FAKE_ALIAS_DECL(u8 g_ShopSellPanelState);
FAKE_ALIAS_DECL(u16 g_ShopSellPanelX);
FAKE_ALIAS_DECL(s16 g_ShopSellPanelY);
FAKE_ALIAS_DECL(s16 g_StartPlayTimePanelX);
FAKE_ALIAS_DECL(s16 g_StartPlayTimePanelY);
FAKE_ALIAS_DECL(s8 g_ShopBuyPanelId);
FAKE_ALIAS_DECL(s8 g_ShopBuyItemIndex);
FAKE_ALIAS_DECL(s8 g_StartTitlePanelId);
FAKE_ALIAS_DECL(s8 g_StartTitlePanelMode);
FAKE_ALIAS_DECL(s8 g_UISecondaryCursorFrameActive);
FAKE_ALIAS_DECL(u8 g_UISecondaryCursorFrameSize);
FAKE_ALIAS_DECL(u8 g_UISecondaryCursorFrameColor);
FAKE_ALIAS_DECL(u8 g_MenuSelectRow);
/* D_801D3F58 (sisyou), D_801D8780 (bate), D_801D97A4 (shisu), D_801E547C (shop), D_801EC598 (start) */
extern SpriteRunPart g_MenuCharacterFrameSprites[MENU_CHARACTER_FRAME_PART_COUNT];
/* D_801EC628 */
extern SpriteRunPart g_MenuStatFrameLeft[MENU_STAT_FRAME_LEFT_PART_COUNT];
/* D_801EC654 */
extern SpriteRunPart g_MenuStatFrameMiddle[MENU_STAT_FRAME_MID_PART_COUNT];
/* D_801EC660 */
extern SpriteRunPart g_MenuStatFrameRight[MENU_STAT_FRAME_RIGHT_PART_COUNT];
/* D_801EC678 */
extern SpriteRunPart g_MenuCaptionLeft[MENU_CAPTION_SIDE_PART_COUNT];
/* D_801EC684 */
extern SpriteRunPart g_MenuCaptionMiddle[MENU_CAPTION_MID_PART_COUNT];
extern SpriteRunPart g_MenuCaptionRight[MENU_CAPTION_SIDE_PART_COUNT];
extern SpriteRunPart g_MenuClockCaption[MENU_CLOCK_CAPTION_PART_COUNT];
extern SpriteRunPart g_MenuCommandFrame[MENU_COMMAND_FRAME_PART_COUNT];
extern SpriteRunPart g_MenuCommandFrameSelected[MENU_COMMAND_FRAME_PART_COUNT];
extern SpriteRunPart g_MenuListTab2OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_MenuListTab2OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_MenuListTab1OffSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_MenuListTab1OnSprites[MENU_INVENTORY_TAB_SPRITE_COUNT];
extern SpriteRunPart g_MenuExperienceSprites[MENU_EXPERIENCE_SPRITE_COUNT];
extern SpriteRunPart g_MenuSortWindowHeader[MENU_SORT_HEADER_PART_COUNT];
extern SpriteRunPart g_MenuSortRowFrame[MENU_SORT_ROW_FRAME_PART_COUNT];
extern SpriteRunPart g_MenuSortWindowFooter[MENU_SORT_FOOTER_PART_COUNT];
extern char          g_MenuClockFormat[MENU_CLOCK_FORMAT_SIZE];
extern u8            g_SaveCardPortLabelFirst[SAVE_CARD_PORT_LABEL_BYTES];
extern u8            g_SaveCardPortLabelSecond[SAVE_CARD_PORT_LABEL_BYTES];
/* D_801D4048 (sisyou), D_801D8B18 (bate), D_801D9B3C (shisu), D_801E5814 (shop), D_801EC930 (start) */
extern u8            g_MenuLabelPoison[MENU_MEDIUM_LABEL_SIZE];
/* D_801D4050 (sisyou), D_801D8B20 (bate), D_801D9B44 (shisu), D_801E581C (shop), D_801EC938 (start) */
extern u8            g_MenuLabelConfusion[MENU_MEDIUM_LABEL_SIZE];
/* D_801EC940 */
extern u8            g_MenuLabelPower[MENU_SHORT_LABEL_SIZE];
/* D_801EC944 */
extern u8            g_MenuLabelDefense[MENU_SHORT_LABEL_SIZE];
/* D_801EC948 */
extern u8            g_MenuLabelIntelligence[MENU_SHORT_LABEL_SIZE];
extern u8            g_MenuLabelAgility[MENU_SHORT_LABEL_SIZE];
extern u8            g_MenuEquipRowIcons[MENU_EQUIP_SLOT_ICON_BYTES];
extern u8            g_MenuLabelEquip[MENU_MEDIUM_LABEL_SIZE];
extern u8            g_MenuLabelExp[MENU_SHORT_LABEL_SIZE];
extern u8            g_MenuLabelNext[MENU_MEDIUM_LABEL_SIZE];
extern u8            g_MenuStatLabels[MENU_STAT_LABELS_BYTES];
extern u8            g_MenuCaptionIcon[MENU_SHORT_LABEL_SIZE];
extern u8            g_MenuClockColon[MENU_SHORT_LABEL_SIZE];
extern u8*           g_MenuCommandLabels[MENU_COMMAND_LABEL_COUNT];
extern u8            g_MenuCommandRows[MENU_COMMAND_ROW_COUNT][MENU_COMMAND_ROW_BYTES];
extern u8*           g_MenuAbilityListNames[MENU_ABILITY_LIST_COUNT];

/* D_801E5A24 (shop), D_801ECB40 (start) */
extern UvRect      g_MenuClutStripCells[MENU_CLUT_STRIP_CELL_COUNT];
/* D_801E5AD0 (shop), D_801ECBEC (start) */
extern u8          g_MenuClutStripEntries[MENU_CLUT_STRIP_ENTRY_COUNT];
/* D_801E5B1C (shop), D_801ECC38 (start) */
extern u8          g_MenuClutStripPalettes[MENU_CLUT_STRIP_PALETTE_COUNT];
/* D_801E6074 (shop), D_801ED804 (start) */
extern u8          g_SaveSlotFirst;
/* D_801E6078 (shop), D_801ED808 (start) */
extern u8          g_SaveSlotCount;
/* D_801E6098 (shop), D_801ED80C (start) */
extern SaveSlotRow g_SaveSlots[SAVE_SLOT_ROW_COUNT];
/* The fairy roster: nine bytes a fairy, the five-byte name first. */
/* D_801F2700 */
extern u8          g_Fairies[FAIRY_ROSTER_COUNT][FAIRY_ROSTER_ENTRY_BYTES];
/* Max room slots per Fairy Village area (175..185). */
extern u8          g_FairyAreaRoomLimits[FAIRY_AREA_LIMIT_COUNT];
/* The active village UI record the fairy scenes hand to one another. */
/* D_801F2948 */
extern u8*         g_FairyActiveActor;
/* Bate and Shisu read scenario_id from the resident scenario record. */
struct ScenarioState;

/* func_801B6470 */
bool Game_TryWorldMapExit(s32 unused);
void func_801D0C04(void);
/* func_801D0C04 */
void Fairy_UpdateCopyShop(void);
void func_801D0C10(void);
/* func_801D0C10 */
void Fairy_UpdateVillageReport(void);
/* func_801D0C2C */
void Fairy_Commu01Update(void);
/* func_801D0C44 */
void Fairy_RunMusicRoom(void);
/* func_801D0C50 */
void FairyCasino_UpdateHighLow(void);
void func_801D0D80(void);
/* func_801D0D9C */
void Menu_UpdateBateStep(void);
/* func_801D0EA0 */
void Menu_DispatchScreen(void);
/* func_801D1CC0 (sisyou), func_801D3384 (bate), func_801D432C (shisu), func_801D8E2C (shop), func_801DC324 (start) */
void Menu_DrawCursorFrame(u16 x, u16 y, s32 width, s32 height, u8 color, s32 frame_mode);
/* func_801D25D8 */
void Menu_UpdateMaster(void);
void func_801D2B64(void);
/* func_801D3568 */
void FairyCasino_UpdateNumbers(void);
/* func_801D5034 */
void Fairy_UpdateWordPhraseEvent(void);
/* func_801D5D5C */
void Fairy_UpdateNickname(void);
/* func_801D6470 (bate), func_801DBF18 (shop) */
void Menu_DrawFilledPanel(s16 x, s16 y, s16 width, s32 height);
/* func_801D67B0 */
void SAVE_DrawSlots(s16 panel_x, s16 panel_y, u8 slot_cursor);
/* func_801D78A8 (bate), func_801D8850 (shisu), func_801DD350 (shop) */
void Menu_DrawPanelFrame(s16 x, s16 y, s32 width, s32 height);
/* func_801DA1D8 */
void Menu_DrawExperienceLine(u16 x, u16 y, u8 char_id, u8 level, u32 exp);
/* func_801DA2F4 */
void Menu_DrawZennyWindow(s32 panel_x, s32 panel_y, s32 panel_type, s32 caption_value);
/* func_801DA678 */
u8   Menu_ChooseYesNo(void);
/* func_801DBD24 */
void Menu_DrawClutStrip(u8 clut_index);
void Master_PickQuitter(void);
void Menu_RunConfigStep(void);
s32  SAVE_ScanDirectory(const char* prefix, u8 length);
/* func_801EF27C */
void SAVE_BuildFileHeader(s8 block_entry, s8 type, char* title);
/* func_801F03D0 */
void Fairy_RollType8Labels(void);
/* func_801F16BC */
void Fairy_RunCommu01Scene(void);
/* func_801F18BC */
void Fairy_RunGiftScene(void);
/* func_801F1B8C */
void Fairy_RunExploreReward(void);
/* func_801F1E74 */
void Fairy_RunCommu02Scene(void);
/* func_801F1F9C */
void Fairy_RunCommu03Scene(void);
/* func_801F2020 */
void Fairy_RunCommu04Scene(void);
/* func_801F228C */
void Fairy_RunCommu05Scene(void);

FAKE_ALIAS_DECL(u8 g_SaveCardSlotDigit);

FAKE_ALIAS_DECL(s32 g_SaveCardFileSize);

void func_801F23A4(void);

#define COMMU_STEP_SCENE_EVENT()              \
    do {                                      \
        u8* state;                            \
                                              \
        state = &g_SaveData.scene_event.step; \
        *state += 1;                          \
    } while (0)

#endif
