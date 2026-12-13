#ifndef OVERLAY_ETC_SISYOU_00_H
#define OVERLAY_ETC_SISYOU_00_H

/* The master and skill menu overlay's local declarations. */

#include "shared/etc.h"
#include "platform/platform.h"

#define MASTER_MESSAGE_AT(slot)         ((u8*)AREA_MESSAGE_TABLE + *(u16*)(slot))

#define MASTER_MENU_OVERLAY_HEADER_SIZE 0x18
#define MASTER_MENU_FMT_A_SIZE          4
#define MASTER_MENU_FMT_BC_SIZE         8
#define MASTER_MENU_ATLAS_COUNT         12
#define MASTER_SKILL_SIZE               2
#define MASTER_MENU_LABEL_SIZE          4
#define MASTER_MENU_LABEL_LONG_SIZE     8
#define MASTER_MENU_MESSAGE_ID_COUNT    18

/* The messages of one master, as offsets from the master's entry of s_MenuMasterMessageIds. */
enum MasterMessage {
    MASTER_MESSAGE_GREETING = 0,
    MASTER_MESSAGE_FAREWELL = 4,
    MASTER_MESSAGE_OFFER,
    MASTER_MESSAGE_OFFER_REPLY,
    MASTER_MESSAGE_ALL_ENROLLED,
    MASTER_MESSAGE_ALL_ENROLLED_QUERY,
    MASTER_MESSAGE_NO_PUPILS,
    MASTER_MESSAGE_ENROLLED,
    MASTER_MESSAGE_ENROLLED_MORE_QUERY,
    MASTER_MESSAGE_DISMISSED,
    MASTER_MESSAGE_DISMISSED_MORE_QUERY,
    MASTER_MESSAGE_SKILL_LEARNED,
    /* The party-list captions and the yes/no prompt the panel drawers show. */
    MASTER_MESSAGE_PICK_APPRENTICE = 0xF, /* "Who shall apprentice?" */
    MASTER_MESSAGE_PICK_QUITTER,          /* "Who wants to quit?" */
    MASTER_MESSAGE_CONFIRM,               /* "Is this OK? Yes No" */
};

/* The absolute message Deis answers with while the party cannot meet her yet. */
#define MASTER_MESSAGE_DEIS_UNAVAILABLE 0x2E
#define MASTER_MENU_STEP_COUNT          7
#define MASTER_MENU_SUBSTEP_COUNT       2
#define SISYOU_SUB2_HANDLER_COUNT       6
#define SISYOU_SUB3_HANDLER_COUNT       9
#define SISYOU_SUB4_HANDLER_COUNT       9
#define SISYOU_SUB5_HANDLER_COUNT       3
#define MASTER_ACTOR_MODE_COUNT         20

/* The party screen layout, in pixels. */
#define MASTER_MENU_ROW_X               17
#define MASTER_MENU_ROW_TOP             62
#define MASTER_MENU_ROW_PITCH           54
#define MASTER_MENU_STAT_PANEL_X        137
#define MASTER_MENU_SELECT_WIDTH        272
#define MASTER_MENU_SELECT_HEIGHT       52
#define MASTER_MENU_FRAME_X             20
#define MASTER_MENU_FRAME_Y             16
#define MASTER_MENU_FRAME_WIDTH         280
#define MASTER_MENU_FRAME_HEIGHT        19
#define MASTER_MENU_TEXT_X              27
#define MASTER_MENU_TEXT_Y              19

/* The payload prologue. */
typedef struct MasterMenuOverlayHeader {
    OverlayHeader overlay;                        /* 0x00; module id 0x1F */
    char          fmt_a[MASTER_MENU_FMT_A_SIZE];  /* 0x04 "%3d" */
    char          fmt_b[MASTER_MENU_FMT_BC_SIZE]; /* 0x08 "%3d/   " */
    char          fmt_c[MASTER_MENU_FMT_BC_SIZE]; /* 0x10 "   /%3d" */
} MasterMenuOverlayHeader;

ASSERT_SIZE(MasterMenuOverlayHeader, MASTER_MENU_OVERLAY_HEADER_SIZE);

/* Master skill record: one level and the ability it teaches. */
typedef struct MasterSkill {
    u8 level;
    u8 ability;
} MasterSkill;

/* The empty slot: MASTER_SKILL_EMPTY as a pair. */
#define MASTER_SKILL_NONE {99, 0xFF}

ASSERT_OFFSET(MasterSkill, ability, 0x01);
ASSERT_SIZE(MasterSkill, MASTER_SKILL_SIZE);

/* Retail addresses. */

/* Data, in address order. */
extern const u8           D_801D0C04[];
/* D_801D0C08 */
extern const u8           g_MenuCurrentValueFormat[8];
/* D_801D0C10 */
extern const u8           g_MenuMaxValueFormat[8];
extern SpriteRunPart      g_MenuCharacterFrameSprites[47];
/* D_801D4044 */
extern u8                 g_MenuLabelAgility[MASTER_MENU_LABEL_SIZE];
/* D_801D4048 */
extern char               g_MenuLabelPoison[MASTER_MENU_LABEL_LONG_SIZE]; /* "Pois" */
/* D_801D4050 */
extern char               g_MenuLabelConfusion[MASTER_MENU_LABEL_LONG_SIZE]; /* "Conf" */
/* D_801D4058 */
extern MenuPortraitSprite g_MenuPortraitAtlas[MASTER_MENU_ATLAS_COUNT];
/* D_801D4088 */
/* D_801D4154 */
/* D_801D41BC */
/* D_801D4204 */
/* D_801D421C */
/* D_801D4240 */
/* D_801D4264 */
/* D_801D4270 */
extern u8                 g_MenuMasterBannerLock;
extern u8                 g_MenuMasterStep;
extern u8                 g_MenuMasterSubStep;
extern u8                 g_MenuMasterPanelLock;
extern u8                 D_801D4288;
extern u8                 g_MenuMasterScrollOffset;
extern u8                 g_MenuMasterCursor;
extern Callback           g_MasterMenuStepHandlers[MASTER_MENU_STEP_COUNT];

/* func_801D0C48 */
void Master_PartyListOpen(void);
/* func_801D0C88 */
void Master_PartyListSlideIn(void);
void func_801D0DD4(s32 message_id, s32 confirm);
void func_801D10AC(u32 message_id);
void Menu_DrawMasterPartyRow(u16 x, u16 y, u8 entry, u8 icon);
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);
void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index);
/* func_801D26C4 */
/* func_801D2738 */
/* func_801D282C */
/* func_801D28B0 */
/* func_801D29C8 */
/* func_801D2A4C */
/* func_801D2C24 */
/* func_801D2C64 */
/* func_801D2CA4 */
/* func_801D30C4 */
/* func_801D3148 */
/* func_801D3258 */
/* func_801D3350 */
/* func_801D3390 */
/* func_801D3714 */
/* func_801D3798 */
/* func_801D38A8 */
/* func_801D3960 */
/* func_801D3A24 */
void Menu_DrawSelectionBox(s32 x, s32 y, s32 width, s32 height, u8 color, u8 mask);

/* step values of g_MasterGreetingStepHandlers: one per handler. */
typedef enum MasterGreetingStep {
    MASTER_GREETING_STEP_START = 0,
    MASTER_GREETING_STEP_END   = 1,
} MasterGreetingStep;

void Menu_DrawExperienceLine(u16 x, u16 y, u8 char_id, u8 level, u32 exp);

#endif
