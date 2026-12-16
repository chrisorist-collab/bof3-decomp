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

FAKE_ALIAS_DECL(s8 D_801448EA[1]);
/* The game state the overlay tests. */
FAKE_ALIAS_DECL(u32 D_80145034); /* 0x80145034 */
FAKE_ALIAS_DECL(u32 D_80145038);
FAKE_ALIAS_DECL(u8 D_801455C3);
FAKE_ALIAS_DECL(u8 D_801455C4);
FAKE_ALIAS_DECL(u8 D_801455C5);
/* The fairy village rooms, eight bytes each. */
/* D_801457A8 */
FAKE_ALIAS_DECL(const u8 g_FairyRooms[]);
FAKE_ALIAS_DECL(u8 D_8014842D);
FAKE_ALIAS_DECL(u8 D_8014842E);
FAKE_ALIAS_DECL(u8 D_8014842F);
FAKE_ALIAS_DECL(u16 D_80148430);
FAKE_ALIAS_DECL(s16 D_80148432);
FAKE_ALIAS_DECL(s16 D_80148454);
FAKE_ALIAS_DECL(s16 D_80148456);
FAKE_ALIAS_DECL(s8 D_80148475);
FAKE_ALIAS_DECL(s8 D_8014847F);
FAKE_ALIAS_DECL(s8 D_80148499);
FAKE_ALIAS_DECL(s8 D_8014849A);
FAKE_ALIAS_DECL(s8 D_80148600);
FAKE_ALIAS_DECL(u8 D_8014860A);
FAKE_ALIAS_DECL(u8 D_8014860B);
FAKE_ALIAS_DECL(u8 g_MenuSelectRow);
/* D_801D3F58 (sisyou), D_801D8780 (bate), D_801D97A4 (shisu), D_801E547C (shop), D_801EC598 (start) */
extern SpriteRunPart g_MenuCharacterFrameSprites[47];
/* D_801EC628 */
extern SpriteRunPart g_MenuStatFrameLeft[14];
/* D_801EC654 */
extern SpriteRunPart g_MenuStatFrameMiddle[3];
/* D_801EC660 */
extern SpriteRunPart g_MenuStatFrameRight[8];
/* D_801EC678 */
extern SpriteRunPart g_MenuCaptionLeft[4];
/* D_801EC684 */
extern SpriteRunPart g_MenuCaptionMiddle[3];
/* D_801D4048 (sisyou), D_801D8B18 (bate), D_801D9B3C (shisu), D_801E5814 (shop), D_801EC930 (start) */
extern u8            g_MenuLabelPoison[8];
/* D_801D4050 (sisyou), D_801D8B20 (bate), D_801D9B44 (shisu), D_801E581C (shop), D_801EC938 (start) */
extern u8            g_MenuLabelConfusion[8];
/* D_801EC940 */
extern u8            g_MenuLabelPower[4];
/* D_801EC944 */
extern u8            g_MenuLabelDefense[4];
/* D_801EC948 */
extern u8            g_MenuLabelIntelligence[4];

/* D_801E5A24 (shop), D_801ECB40 (start) */
extern UvRect      g_MenuClutStripCells[43];
/* D_801E5AD0 (shop), D_801ECBEC (start) */
extern u8          g_MenuClutStripEntries[0x4C];
/* D_801E5B1C (shop), D_801ECC38 (start) */
extern u8          g_MenuClutStripPalettes[4];
/* D_801E6074 (shop), D_801ED804 (start) */
extern u8          g_SaveSlotFirst;
/* D_801E6078 (shop), D_801ED808 (start) */
extern u8          g_SaveSlotCount;
/* D_801E6098 (shop), D_801ED80C (start) */
extern SaveSlotRow g_SaveSlots[];
/* The fairy roster: nine bytes a fairy, the five-byte name first. */
/* D_801F2700 */
extern u8          g_Fairies[][9];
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
void func_801D0C10(void);
/* func_801D0C2C */
void Fairy_Commu01Update(void);
/* func_801D0C44 */
void Fairy_RunMusicRoom(void);
/* func_801D0C50 */
void FairyCasino_UpdateHighLow(void);
/* func_801D0C04 */
void Fairy_UpdateCopyShop(void);
/* func_801D0C10 */
void Fairy_UpdateVillageReport(void);
/* func_801D3568 */
void FairyCasino_UpdateNumbers(void);
/* func_801D5034 */
void Fairy_UpdateWordPhraseEvent(void);
/* func_801D5D5C */
void Fairy_UpdateNickname(void);
void func_801D0D80(void);
/* func_801D0D9C */
void Menu_UpdateBateStep(void);
/* func_801D0EA0 */
void Menu_DispatchScreen(void);
/* func_801D25D8 */
void Menu_UpdateMaster(void);
/* func_801EF27C */
void SAVE_BuildFileHeader(s8 block_entry, s8 type, char* title);
/* func_801DA1D8 */
void Menu_DrawExperienceLine(u16 x, u16 y, u8 char_id, u8 level, u32 exp);
void func_801D2B64(void);
/* func_801DA2F4 */
void Menu_DrawZennyWindow(s32 panel_x, s32 panel_y, s32 panel_type, s32 caption_value);
/* func_801DA678 */
u8   Menu_ChooseYesNo(void);
/* func_801D6470 (bate), func_801DBF18 (shop) */
void Menu_DrawFilledPanel(s16 x, s16 y, s16 width, s32 height);
/* func_801D1CC0 (sisyou), func_801D3384 (bate), func_801D432C (shisu), func_801D8E2C (shop), func_801DC324 (start) */
void Menu_DrawCursorFrame(u16 x, u16 y, s32 width, s32 height, u8 color, s32 frame_mode);
/* func_801D67B0 */
void SAVE_DrawSlots(s16 panel_x, s16 panel_y, u8 slot_cursor);
/* func_801D78A8 (bate), func_801D8850 (shisu), func_801DD350 (shop) */
void Menu_DrawPanelFrame(s16 x, s16 y, s32 width, s32 height);
/* func_801DBD24 */
void Menu_DrawClutStrip(u8 clut_index);
void Master_PickQuitter(void);
void Menu_RunConfigStep(void);
s32  SAVE_ScanDirectory(const char* prefix, u8 length);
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

FAKE_ALIAS_DECL(s32 D_801457AC);

FAKE_ALIAS_DECL(u8 D_8018E9A1);

FAKE_ALIAS_DECL(s32 D_8018E9A4);

void func_801F23A4(void);

#define COMMU_STEP_SCENE_EVENT()              \
    do {                                      \
        u8* state;                            \
                                              \
        state = &g_SaveData.scene_event.step; \
        *state += 1;                          \
    } while (0)

#endif
