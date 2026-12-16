#ifndef OVERLAY_WORLD00_FISHING_04_H
#define OVERLAY_WORLD00_FISHING_04_H

/* The world00/area030/04 world overlay's local declarations: the area work table, the
 * route-velocity tables, script state and handlers. Only this image includes
 * the file. */

#include "overlays/area/worlds/world00.h"
#include "platform/platform.h"
#include "platform/seams.h"

#define FISHING_ROW          ((Actor*)g_CurrentActor)
#define FISHING_ENTRY(index) (&g_FishingSpecies.rows[(index)])

/* The fishing messages: indexes into the message table the pond loads at
 * AREA_MESSAGE_TABLE (the AREA030, AREA089 and AREA129 payload). */
typedef enum FishingMessageId {
    FISHING_MESSAGE_CAUTION          = 60,
    FISHING_MESSAGE_FISH             = 61,
    FISHING_MESSAGE_RETRY            = 62,
    FISHING_MESSAGE_EXIT             = 63,
    FISHING_MESSAGE_QUIT_PROMPT      = 64,
    FISHING_MESSAGE_TOO_MANY_ITEMS   = 65,
    FISHING_MESSAGE_EQUIP_ROD_LURE   = 80,
    FISHING_MESSAGE_EQUIP_ROD        = 81,
    FISHING_MESSAGE_EQUIP_LURE       = 82,
    FISHING_MESSAGE_PICK_ROD         = 83,
    FISHING_MESSAGE_PICK_LURE        = 84,
    FISHING_MSG_DATA_TITLE           = 96,
    FISHING_MSG_DATA_PAGE_HINT       = 97,
    FISHING_MESSAGE_HOW_TO_FISH      = 111,
    FISHING_MESSAGE_HOW_TO_PAGE_HINT = 112,
} FishingMessageId;

/* The fish species the pond holds: the fish items from ITEM_JELLYFISH to ITEM_MACKEREL. */
#define FISHING_FISH_SPECIES      (ITEM_MACKEREL - ITEM_JELLYFISH + 1)

/* The pond camera follows the lure between these heights (16.16 cells); a
 * hooked fish out of the water is at FISHING_CATCH_HEIGHT. */
#define FISHING_CAMERA_Y_MIN      TO_COORD(21)
#define FISHING_CAMERA_Y_MAX      TO_COORD(60)
#define FISHING_CATCH_HEIGHT      TO_COORD_HALF(62)

#define FISHING_HEADER_SLIDE_STEP 16
#define FISHING_SHOP_COLUMNS_X    88
#define FISHING_SHOP_COLUMNS_Y    40
#define FISHING_SHOP_SLIDE_STEP   45
#define FISHING_EQUIP_PANEL_X     16
#define FISHING_ITEM_PANEL_X      164
#define FISHING_PANEL_CONTENT_Y   64
#define FISHING_CATCH_BAR_Y       78
#define FISHING_CATCH_ICON_X      128
#define FISHING_CATCH_ICON_Y      91
#define FISHING_CATCH_ICON_STEP   48
#define FISHING_CATCH_RANK_X      176
#define FISHING_CATCH_RANK_Y      156
#define FISHING_CATCH_ROW_Y       148
#define FISHING_CATCH_ROW_STEP    30

#define FISHING_BANNER_COUNTER_X  172
#define FISHING_BANNER_COUNTER_Y  148

/* Fishing scene modes indexed by g_FishingSceneModeHandlers[12]. */
typedef enum FishingSceneMode {
    FISHING_SCENE_ENTRY      = 0,
    FISHING_SCENE_READY      = 1,
    FISHING_SCENE_CAST       = 2,
    FISHING_SCENE_WAIT       = 3,
    FISHING_SCENE_HOOKED     = 4,
    FISHING_SCENE_SNAGGED    = 5,
    FISHING_SCENE_LINE_BROKE = 6,
    FISHING_SCENE_ESCAPED    = 7,
    FISHING_SCENE_RESET      = 8,
    FISHING_SCENE_MENU       = 9,
    FISHING_SCENE_SURVEY     = 10,
    FISHING_SCENE_EXIT       = 11,
} FishingSceneMode;

/* Reel winding sound states stored in g_FishingReelState. */
typedef enum FishingReelState {
    FISHING_REEL_IDLE = 0,
    FISHING_REEL_SLOW = 1,
    FISHING_REEL_FAST = 2,
} FishingReelState;

/* Lure type flags in FishingTarget.type_flags. */
#define FISHING_LURE_TYPE_MASK    0x0F
#define FISHING_LURE_ALWAYS_CHASE 0x80

/* The motion word at 0x34 is loaded as a whole (16.16 x position), and 0x36 is its upper half. */
typedef union FishingMotion {
    s32 fixed;

    struct {
        s16 frac;
        s16 cursor; /* the accessory selection row cursor */
    } half;
} FishingMotion;

ASSERT_SIZE(FishingMotion, 0x4);

/* The bounce accumulator at 0x3C is a 16.16 Coord; part.integer at 0x3E is its upper half. */

/* The low cell of 0x38 is read as a byte (shop list row count) and, by Fishing_StepCellSnap, as a
 * halfword over 0x38-0x39: the low half of the fixed-point y, whose sign bit
 * it keeps. */
typedef union FishingStateSlotLow {
    u8  row_count; /* shop list row count at 0x38 */
    s16 pos_low;
} FishingStateSlotLow;

ASSERT_SIZE(FishingStateSlotLow, 0x2);

typedef struct FishingStateSlot {
    FishingStateSlotLow low;
    s16                 slot; /* the accessory slot of the selected row; Fishing_ShopDrawLureList */
} FishingStateSlot;

ASSERT_SIZE(FishingStateSlot, 4);

/* The cell at 0x38 is read as a word, as a byte and, at 0x3A, as a halfword
 * of its own.  The word holds the work record's y position in 16.16 fixed
 * point: Fishing_FishAppear writes 0x3E0000 - facing * 0xC0000, Fishing_CastInput
 * writes 0x410000, Fishing_LureFly subtracts 0x4000 and Fishing_FishStepHeading calls
 * it pos_y while calling 0x34 pos_x.  The accessory drawer Fishing_ShopDrawLureList
 * stores the accessory slot of the selected row in the 0x3A halfword. */
typedef union FishingStateY {
    s32              pos_y;
    FishingStateSlot slot;
} FishingStateY;

ASSERT_SIZE(FishingStateY, 4);

/* One cue row of g_FishingLureFlyCueSteps: the 16.16 fixed-point height offset and the
 * per-step delta; four rows, indexed by cue_index (Fishing_LureFly). */
typedef struct FishingCueStep {
    s32 height_offset;
    s32 step_delta;
} FishingCueStep;

ASSERT_SIZE(FishingCueStep, 0x08);

/* One row of g_FishingLureCastSteps: the 16.16 lure step and its limit, indexed by cue_index. */
typedef struct FishingCastStep {
    s32 step;
    s32 limit;
} FishingCastStep;

ASSERT_SIZE(FishingCastStep, 0x08);

/* The item pointer at 0x50 and the message text pointer at 0x54 are stored as
 * words and dereferenced as bytes. */
typedef union FishingItemPointer {
    u8*  pointer;
    sptr raw;
} FishingItemPointer;

ASSERT_PSX_SIZE(FishingItemPointer, 0x4);

/* One fishing animation step: the animation func_8014D8D4 plays (bit 7 ends
 * the sequence), the next step index and the x/y deltas applied to the rod
 * position. D_801E207D..F are byte views of the following rows of D_801E207C. */
typedef struct FishingAnimationStep {
    s8 animation_id;
    u8 next_step;
    s8 delta_x;
    s8 delta_y;
} FishingAnimationStep;

ASSERT_SIZE(FishingAnimationStep, 0x4);

#define FISHING_STATE_PAD05_BYTES        0x1
#define FISHING_STATE_PAD2B_BYTES        0x1
#define FISHING_STATE_PAD32_BYTES        0x2
#define FISHING_PANEL_ICON_PAD_BYTES     2
#define FISHING_TARGET_PAD_BYTES         2
#define FISHING_ANCHOR_COUNT             3
#define FISHING_RANK_COUNT               13
#define FISHING_MESSAGE_PAD01_BYTES      3
#define FISHING_MESSAGE_PAD0A_BYTES      2
#define FISHING_LURE_LABEL_PAD_BYTES     3
#define FISHING_MESSAGE_COUNT            13
#define FISHING_HEADING_COUNT            8
#define FISHING_MENU_TAB_COUNT           3
#define FISHING_SURVEY_COORD_COUNT       4
#define FISHING_TWO_DIGIT_FORMAT_BYTES   4
#define FISHING_GUIDE_PAGE_FORMAT_BYTES  8
#define FISHING_SPECIES_COUNT_TEXT_BYTES 4
#define FISHING_COUNT_FORMAT_BYTES       (4 PORT(+1))
#define FISHING_FORMATS_TAIL_PAD_BYTES   4
#define FISHING_CATCH_ROW_FORMAT_BYTES   4
#define FISHING_POINTS_FORMAT_BYTES      4
#define FISHING_HUD_STEP_COUNT           5
#define FISHING_HUD_MODE_COUNT           4
#define FISHING_SUB_STEP_COUNT           2
#define FISHING_HUD_INIT_STEP_COUNT      3
#define FISHING_MARKER_FRAME_COUNT       4
#define FISHING_CAST_GAUGE_STEP_COUNT    4
#define FISHING_LURE_STEP_COUNT          6
#define FISHING_LURE_CAST_STEP_COUNT     4
#define FISHING_LURE_FLY_CUE_STEP_COUNT  4
#define FISHING_ACTOR_RUN_COUNT          2
#define FISHING_REEL_GAUGE_STEP_COUNT    3
#define FISHING_POPUP_MODE_COUNT         5
#define FISHING_POPUP_SCENE_COUNT        6
#define FISHING_PROMPT_SET_COUNT         9
#define FISHING_PROMPT_SET_COLS          4
#define FISHING_PROMPT_STEP_COUNT        13
#define FISHING_STEP_HANDLER_COUNT       17
#define FISHING_MODE_HANDLER_COUNT       6
#define FISHING_GUIDE_INTRO_COUNT        5
#define FISHING_GUIDE_DEPTH_COUNT        4
#define FISHING_GUIDE_TECH_COUNT         2
#define FISHING_CELL_ROW_COUNT           4
#define FISHING_CELL_COL_COUNT           8
#define FISHING_TECH_GLYPH_COUNT         2
#define FISHING_GUIDE_REEL_HANDLER_COUNT 2
#define FISHING_GUIDE_REEL_STEP_COUNT    18
#define FISHING_GUIDE_TENSION_HANDLERS   2
#define FISHING_GUIDE_TENSION_STEP_COUNT 18
#define FISHING_GUIDE_PAGE_COUNT         6
#define FISHING_GUIDE_LINE_COUNT         54
#define FISHING_WINDOW_FILL_COUNT        5
#define FISHING_GEAR_RULE_BYTES          12
#define FISHING_ROD_LABEL_BYTES          4
#define FISHING_SCENE_MODE_COUNT         12
#define FISHING_ENTRY_STEP_COUNT         3
#define FISHING_READY_STEP_COUNT         11
#define FISHING_CAST_STEP_COUNT          4
#define FISHING_WAIT_STEP_COUNT          4
#define FISHING_HOOKED_STEP_COUNT        15
#define FISHING_FAIL_STEP_COUNT          3
#define FISHING_LINE_BROKE_STEP_COUNT    3
#define FISHING_ESCAPED_STEP_COUNT       3
#define FISHING_RESET_STEP_COUNT         2
#define FISHING_MENU_STEP_COUNT          5
#define FISHING_MENU_TAB_HANDLER_COUNT   3
#define FISHING_MENU_EQUIP_STEP_COUNT    3
#define FISHING_SURVEY_HANDLER_COUNT     2
#define FISHING_EXIT_STEP_COUNT          4
#define FISHING_FISH_STEP_COUNT          7
#define FISHING_CELL_SNAP_STEP_COUNT     2
#define FISHING_CUE_STEP_COUNT           3
#define FISHING_CUE_END_FLAG_COUNT       24
#define FISHING_SPRITE_COUNT             74
#define FISHING_MANILLO_LABEL_BYTES      12
#define FISHING_UNKNOWN_LABEL_BYTES      12
#define FISHING_PULL_PATTERN_BYTES       16
#define FISHING_SPAWN_COUNT_ENTRIES      392

/* Scratchpad work area behind g_Self; widths follow the retail accesses. */
typedef struct FishingState {
    u8                            flags;
    u8                            handler_index;
    u8                            mode_index;
    u8                            sub_index;
    u8                            flag_04;
    u8                            pad_05[FISHING_STATE_PAD05_BYTES];
    u8                            cue_index;
    u8                            counter_07;
    u8                            counter_08;
    u8                            timer;
    u8                            step_index;
    u8                            saved_index;
    s32                           pos_x;
    s32                           cursor_10; /* the icon cursor; it steps by 8 and stops at 0xAE */
    s32                           bounce_speed;
    u32                           step_delta;
    u32                           counter_1C;
    u32                           bounce_accel;
    u8                            active_flags;
    u8                            saved_25; /* a value copied in from the entry table */
    u8                            saved_26; /* a value copied in from the entry table */
    u8                            saved_value_27;
    u8                            saved_value_28;
    u8                            state_29;
    u8                            state_2A;
    u8                            pad_2B[FISHING_STATE_PAD2B_BYTES];
    u16                           script_section;
    u16                           origin_x; /* the panel's screen origin x */
    u16                           origin_y; /* the panel's screen origin y */
    u8                            pad_32[FISHING_STATE_PAD32_BYTES];
    /* 0x34 */ FishingMotion      motion;
    /* 0x38 */ FishingStateY      y_38;
    /* 0x3C */ Coord              bounce;
    /* 0x40 */ u32                scale_x;
    /* 0x44 */ u32                scale_y;
    u8                            counter_48;
    u8                            counter_49;
    u8                            column; /* the table column the row is read from */
    u8                            row_4B; /* the table row the entry comes from */
    void*                         sprite_section;
    /* 0x50 */ FishingItemPointer item;
    /* 0x54 */ FishingItemPointer text;
    u16                           flags_58;
    u16                           frame_cells;
    u8                            tint_flags;
    RGBS8                         tint; /* 0x5D: the fade step of each channel; -0x80 ends a channel */
    u32                           screen_depth;
    u32                           angle_x;
    u32                           angle_y;
    u32                           angle_z;
} FishingState;

ASSERT_OFFSET(FishingState, y_38, 0x38);
ASSERT_PSX_OFFSET(FishingState, tint, 0x5D);
ASSERT_PSX_SIZE(FishingState, 0x70);
DECOMP_STATIC_ASSERT(FishingState_slot_3A, DECOMP_OFFSETOF(FishingState, y_38.slot.slot) == 0x3A);
DECOMP_STATIC_ASSERT(FishingState_item_parity, DECOMP_OFFSETOF(FishingState, item) == DECOMP_OFFSETOF(Actor, script));
DECOMP_STATIC_ASSERT(FishingState_tint_parity,
                     DECOMP_OFFSETOF(FishingState, tint) == DECOMP_OFFSETOF(Actor, tint.rgb.r));
DECOMP_STATIC_ASSERT(FishingState_angle_x_parity,
                     DECOMP_OFFSETOF(FishingState, angle_x) == DECOMP_OFFSETOF(Actor, angle));

#define FISHING_LURE_PREF_COUNT      6
#define FISHING_PULL_ODD_COUNT       16
#define FISHING_SPECIES_ROW_COUNT    22
#define FISHING_SPECIES_TOTAL_COUNT  23
#define FISHING_SPECIES_STAMINA_SPAN 0x31E
#define FISHING_SPECIES_LIMIT_SPAN   0x31D
#define FISHING_CUE_GLYPH_LENGTH     2
#define FISHING_CUE_COLOR_COUNT      4
#define FISHING_GUIDE_RYU_STEP_COUNT 12
#define FISHING_GUIDE_GAUGE_HANDLERS 2
#define FISHING_GUIDE_GAUGE_STEPS    4
#define FISHING_BANNER_STEP_COUNT    12
#define FISHING_MENU_EQUIP_LENGTH    5
#define FISHING_MENU_GUIDE_LENGTH    7
#define FISHING_TECH_PATTERN_COUNT   4
#define FISHING_ROD_COUNT            6
#define FISHING_LURE_COUNT           18
#define FISHING_TECH_STEP_COUNT      4
#define FISHING_TECH_TIMER_COUNT     12

/* The 0x24-byte fishing species rows at g_FishingSpecies, indexed by species id. */
typedef struct FishingSceneCue {
    /* 0x00 */ u16 scene_id;
    /* 0x02 */ u16 hook_scene_id;                       /* the scene Fishing_FishFight selects when the fish bites */
    /* 0x04 */ u8  lure_prefs[FISHING_LURE_PREF_COUNT]; /* lure interest grade per lure type 0..5 */
    /* 0x0A */ u8  count;                               /* minimum pond row / spawn depth */
    /* 0x0B */ u8  swim_range;                          /* vertical swim band half-extent */
    /* 0x0C */ u8  bite_chance;                         /* bite roll threshold against rand() & 0xF */
    /* 0x0D */ u8  size_grade;    /* >= 2 selects big-catch SE; low 3 bits mask fight pull speed */
    /* 0x0E */ u8  stamina_scale; /* species base stamina scaled by length */
    /* 0x0F */ u8  catch_limit;   /* the value at which Fishing_CatchScore pays in full */
    /* 0x10 */ u8  side_pull_flag;
    /* 0x11 */ u8  pad_11;
    /* 0x12 */ u16 catch_score;                       /* the score a catch at the limit pays */
    /* 0x14 */ u8  pull_odds[FISHING_PULL_ODD_COUNT]; /* fight pull behavior odds */
} FishingSceneCue;

ASSERT_OFFSET(FishingSceneCue, scene_id, 0x00);
ASSERT_OFFSET(FishingSceneCue, lure_prefs, 0x04);
ASSERT_OFFSET(FishingSceneCue, count, 0x0A);
ASSERT_OFFSET(FishingSceneCue, swim_range, 0x0B);
ASSERT_OFFSET(FishingSceneCue, bite_chance, 0x0C);
ASSERT_OFFSET(FishingSceneCue, size_grade, 0x0D);
ASSERT_OFFSET(FishingSceneCue, stamina_scale, 0x0E);
ASSERT_OFFSET(FishingSceneCue, catch_limit, 0x0F);
ASSERT_OFFSET(FishingSceneCue, side_pull_flag, 0x10);
ASSERT_OFFSET(FishingSceneCue, catch_score, 0x12);
ASSERT_OFFSET(FishingSceneCue, pull_odds, 0x14);
ASSERT_SIZE(FishingSceneCue, 0x24);

/* 22 full fish species rows plus row 22 (Manillo, 20 bytes without pull_odds). */
typedef struct FishingSpecies {
    FishingSceneCue rows[FISHING_SPECIES_ROW_COUNT];
    u16             manillo_scene_id;
    u16             manillo_hook_scene_id;
    u8              manillo_lure_prefs[FISHING_LURE_PREF_COUNT];
    u8              manillo_count;
    u8              manillo_swim_range;
    u8              manillo_bite_chance;
    u8              manillo_size_grade;
    u8              manillo_stamina_scale;
    u8              manillo_catch_limit;
    u8              manillo_side_pull_flag;
    u8              manillo_pad_11;
    u16             manillo_catch_score;
} FishingSpecies;

ASSERT_SIZE(FishingSpecies, 0x32C);

/* The world panel's selection state word at the head of each 0x98-byte field
 * work row; Fishing_HookedReel latches the pad state here and the byte at +1 is the
 * world mode. The rest of the row is the field work record. */
/* FishingSelectionState lives in include/sys/actor.h. */

/* One 0x10-byte panel icon row from D_801E2424: the CLUT origin, the quad
 * size and the U/V origin Fishing_DrawSprite copies into a sprite. */
typedef struct PanelIcon {
    s32 clut_x;
    s32 clut_y;
    u16 width;  /* 0x08 */
    u16 height; /* 0x0A */
    u8  u;      /* 0x0C */
    u8  v;      /* 0x0D */
    u8  pad_0E[FISHING_PANEL_ICON_PAD_BYTES];
} PanelIcon;

ASSERT_OFFSET(PanelIcon, width, 0x08);
ASSERT_OFFSET(PanelIcon, height, 0x0A);
ASSERT_OFFSET(PanelIcon, u, 0x0C);
ASSERT_OFFSET(PanelIcon, v, 0x0D);
ASSERT_SIZE(PanelIcon, 0x10);

/* g_FishingLureRow selects a 0x14-byte row from g_FishingLures (ACCESSORY_WORM..ACCESSORY_DING_FROG). */
typedef struct FishingTarget {
    s32 idle_vz;                          /* 0x00 16.16 vertical float/sink velocity when idle */
    s32 reel_vz;                          /* 0x04 16.16 vertical float/sink velocity while reeling */
    s32 sideways_vz;                      /* 0x08 16.16 vertical float/sink velocity while steering/twitching */
    u16 scene_id;                         /* 0x0C the scene record Area_SceneSelectRecord selects */
    u8  type_flags;                       /* 0x0E low nibble: lure type 0..5; bit 7 (0x80): guaranteed chase */
    u8  depth_level;                      /* 0x0F lure depth/tech tier 0..3 */
    u8  step_index;                       /* 0x10 the step the fishing state resumes at */
    s8  chance;                           /* 0x11 compared against RANDOM_MASK(0xF) */
    u8  pad_12[FISHING_TARGET_PAD_BYTES]; /* 0x12 */
} FishingTarget;

ASSERT_OFFSET(FishingTarget, idle_vz, 0x00);
ASSERT_OFFSET(FishingTarget, reel_vz, 0x04);
ASSERT_OFFSET(FishingTarget, sideways_vz, 0x08);
ASSERT_OFFSET(FishingTarget, scene_id, 0x0C);
ASSERT_OFFSET(FishingTarget, type_flags, 0x0E);
ASSERT_OFFSET(FishingTarget, depth_level, 0x0F);
ASSERT_OFFSET(FishingTarget, step_index, 0x10);
ASSERT_OFFSET(FishingTarget, chance, 0x11);
ASSERT_OFFSET(FishingTarget, pad_12, 0x12);
ASSERT_SIZE(FishingTarget, 0x14);

/* One 0xA-byte panel texture cell: the U/V origin, the quad width, the extra V
 * span and the texture page word. The D_801E218C..D_801E2194 tables are
 * indexed by the panel style and read by Fishing_DrawWindowFill. */
typedef struct PanelTexture {
    u16 u;
    u16 v;
    u16 width;
    u16 v_span;
    u16 tpage;
} PanelTexture;

ASSERT_SIZE(PanelTexture, 0xA);

/* One two-byte panel anchor: signed x/y offsets from the column base. */
typedef struct FishingAnchors {
    Vec2S8 anchor[FISHING_ANCHOR_COUNT];
} FishingAnchors;

ASSERT_SIZE(FishingAnchors, 6);

typedef struct FishingIcon {
    u8 icon;
    u8 offset;
    u8 first;
    u8 second;
} FishingIcon;

ASSERT_SIZE(FishingIcon, 0x4);

typedef struct FishingIcons {
    FishingIcon records[FISHING_RANK_COUNT];
} FishingIcons;

ASSERT_SIZE(FishingIcons, 0x34);

typedef struct FishingThreshold {
    u16 thresholds[FISHING_RANK_COUNT];
} FishingThreshold;

ASSERT_SIZE(FishingThreshold, 0x1a);

/* D_800396C0 and D_800396FE declared in area/area.h. */
/* D_800F724C */
extern u8 s_ShopMode;
/* D_800F724D */
extern u8 g_FishingShopStep;
extern u8 D_800F724E;
extern u8 D_800F724F;
/* D_80144216 */
FAKE_ALIAS_DECL(u8 g_FishingReelCounter);
/* D_801468A4 declared in sys/actor.h. */
/* Removed D_80146918: use g_Actors[i].roll_90 directly. */
/* D_80181AC0 */
extern PORT(const) Offset2 g_FacingOffsets[FACING_COUNT];
/* D_801D0C04 */
extern char             g_FishingTwoDigitFormat[FISHING_TWO_DIGIT_FORMAT_BYTES];
/* D_801D0C08 */
extern char             g_FishingGuidePageFormat[FISHING_GUIDE_PAGE_FORMAT_BYTES];
/* D_801D0C10 */
extern char             g_FishingSpeciesCountText[FISHING_SPECIES_COUNT_TEXT_BYTES];
/* D_801D0C14 */
extern char             g_FishingCountFormat[FISHING_COUNT_FORMAT_BYTES];
/* D_801D0C30 */
extern FishingAnchors   g_FishingCatchAnchors;
/* The format that prints a catch row's count and score. */
/* D_801D0C38 */
extern char             g_FishingCatchRowFormat[FISHING_CATCH_ROW_FORMAT_BYTES];
/* D_801D0C3C */
extern FishingIcons     g_FishingRankIcons;
/* D_801D0C70 */
extern FishingThreshold g_FishingRankThresholds;
/* D_801D0C8C */
extern char             g_FishingPointsFormat[FISHING_POINTS_FORMAT_BYTES];
/* D_801E1CD4 */
extern Callback         g_FishingHUDStepHandlers[FISHING_HUD_STEP_COUNT];
/* D_801E1CE8 */
extern Callback         g_FishingHUDModeHandlers[FISHING_HUD_MODE_COUNT];
/* D_801E1CF8 */
extern Callback         g_FishingSubStepHandlers[FISHING_SUB_STEP_COUNT];
/* D_801E1D00 */
extern Callback         g_FishingHUDInitStepHandlers[FISHING_HUD_INIT_STEP_COUNT];
/* D_801E1D0C */
extern u8               g_FishingMarkerFrames[FISHING_MARKER_FRAME_COUNT];
/* D_801E1D10 */
extern Callback         g_FishingCastGaugeStepHandlers[FISHING_CAST_GAUGE_STEP_COUNT];
/* D_801E1D20 */
extern Callback         g_FishingLureStepHandlers[FISHING_LURE_STEP_COUNT];
/* D_801E1D38 */
extern FishingCastStep  g_FishingLureCastSteps[FISHING_LURE_CAST_STEP_COUNT];
/* D_801E1D58 */
extern FishingCueStep   g_FishingLureFlyCueSteps[FISHING_LURE_FLY_CUE_STEP_COUNT];
/* D_801E1D78 */
extern Callback         g_FishingActorRunHandlers[FISHING_ACTOR_RUN_COUNT];
/* D_801E1D80 */
extern Callback         g_FishingReelGaugeStepHandlers[FISHING_REEL_GAUGE_STEP_COUNT];
/* D_801E1D8C */
extern Callback         g_FishingPopupModeHandlers[FISHING_POPUP_MODE_COUNT];
/* D_801E1DA0 */
extern u16              g_FishingPopupScenes[FISHING_POPUP_SCENE_COUNT];

/* One 12-byte fishing message row: the text length, the text pointer, the
 * palette index (0xFF for none) and the display duration reloaded when the
 * message finishes. The 13 rows are the fishing prompts and status lines. */
typedef struct {
    u8  length;
    u8  pad_01[FISHING_MESSAGE_PAD01_BYTES];
    u8* text;
    u8  palette;
    u8  duration;
    u8  pad_0A[FISHING_MESSAGE_PAD0A_BYTES];
} FishingMessage;

ASSERT_PSX_SIZE(FishingMessage, 0xC);

/* One 8-byte lure label slot: the frame string Fishing_StepLabelSlots steps and the
 * signed growth byte it folds into the bar. */
typedef struct {
    u8* frames;
    s8  growth;
    u8  pad_05[FISHING_LURE_LABEL_PAD_BYTES];
} FishingLureLabel;

ASSERT_PSX_SIZE(FishingLureLabel, 0x8);

extern FishingMessage g_FishingMessages[FISHING_MESSAGE_COUNT];

/* One 3-byte cue glyph + palette row in g_FishingCueColors. */
typedef struct FishingCueColor {
    u8 glyph[FISHING_CUE_GLYPH_LENGTH];
    u8 palette;
} FishingCueColor;

ASSERT_SIZE(FishingCueColor, 0x3);

typedef struct FishingCueColors {
    FishingCueColor entries[FISHING_CUE_COLOR_COUNT]; /* D_801E1F14 */
} FishingCueColors;

ASSERT_SIZE(FishingCueColors, 0xC);

/* One 2-byte Ryu guide demo step: script id and frame duration. */
typedef struct FishingGuideRyuStep {
    u8 script_id;
    u8 duration;
} FishingGuideRyuStep;

ASSERT_SIZE(FishingGuideRyuStep, 0x2);

/* One 3-byte cast gauge guide demo step: script id, frame duration, and gauge mode. */
typedef struct FishingGuideGaugeStep {
    u8 script_id;
    u8 duration;
    u8 mode;
} FishingGuideGaugeStep;

ASSERT_SIZE(FishingGuideGaugeStep, 0x3);

/* One 3-byte depth banner guide demo step: script id, frame duration, and depth delta. */
typedef struct FishingBannerStep {
    s8 script_id;
    u8 duration;
    s8 delta;
} FishingBannerStep;

ASSERT_SIZE(FishingBannerStep, 0x3);

struct FishingMenuLabels {
    u8 equip[FISHING_MENU_EQUIP_LENGTH]; /* D_801E21D4 */
    u8 guide[FISHING_MENU_GUIDE_LENGTH]; /* D_801E21D9 */
};

/* The script and swim state of each swim heading. */
typedef struct FishingHeading {
    u8 script;
    u8 state;
} FishingHeading;

ASSERT_OFFSET(FishingHeading, state, 0x01);
ASSERT_SIZE(FishingHeading, 0x02);

struct FishingPanelRows {
    FishingHeading heading[FISHING_HEADING_COUNT]; /* D_801E2330 */
};

/* D_801E1F14 */
extern FishingCueColors      g_FishingCueColors;
/* D_801E1F20 */
extern u8                    g_FishingPromptSets[FISHING_PROMPT_SET_COUNT][FISHING_PROMPT_SET_COLS];
/* D_801E1F44 */
extern Callback              g_FishingPromptStepHandlers[FISHING_PROMPT_STEP_COUNT];
/* D_801E1F78 */
extern Callback              g_FishingStepHandlers[FISHING_STEP_HANDLER_COUNT];
/* D_801E1FBC */
extern Callback              g_FishingModeModeHandlers[FISHING_MODE_HANDLER_COUNT];
/* D_801E1FD4 */
extern Callback              g_FishingGuideIntroHandlers[FISHING_GUIDE_INTRO_COUNT];
/* D_801E1FE8 */
extern FishingGuideRyuStep   g_FishingGuideRyuSteps[FISHING_GUIDE_RYU_STEP_COUNT];
/* D_801E2000 */
extern Callback              g_FishingGuideGaugeHandlers[FISHING_GUIDE_GAUGE_HANDLERS];
/* D_801E2008 */
extern FishingGuideGaugeStep g_FishingGuideGaugeSteps[FISHING_GUIDE_GAUGE_STEPS];
/* D_801E2014 */
extern Callback              g_FishingGuideDepthHandlers[FISHING_GUIDE_DEPTH_COUNT];
/* D_801E2024 */
extern FishingBannerStep     g_FishingBannerSteps[FISHING_BANNER_STEP_COUNT];
/* D_801E2048 */
extern Callback              g_FishingGuideTechHandlers[FISHING_GUIDE_TECH_COUNT];
/* D_801E2050 */
extern u8                    g_FishingCells[FISHING_CELL_ROW_COUNT][FISHING_CELL_COL_COUNT];

/* D_801E2070 */
typedef struct FishingTechGlyph {
    u8 glyph;
    u8 terminator;
} FishingTechGlyph;

ASSERT_SIZE(FishingTechGlyph, 0x2);

extern FishingTechGlyph         g_FishingTechGlyphs[FISHING_TECH_GLYPH_COUNT];
/* D_801E2074 */
extern Callback                 g_FishingGuideReelHandlers[FISHING_GUIDE_REEL_HANDLER_COUNT];
/* D_801E207C */
extern FishingAnimationStep     g_FishingGuideReelSteps[FISHING_GUIDE_REEL_STEP_COUNT];
/* D_801E20C4 */
extern Callback                 g_FishingGuideTensionHandlers[FISHING_GUIDE_TENSION_HANDLERS];
/* D_801E20CC */
extern FishingAnimationStep     g_FishingGuideTensionSteps[FISHING_GUIDE_TENSION_STEP_COUNT];
/* D_801E2114 */
extern u16                      g_FishingGuideTitles[FISHING_GUIDE_PAGE_COUNT];
/* D_801E2120 */
extern u16                      g_FishingGuideLines[FISHING_GUIDE_LINE_COUNT];
/* D_801E218C */
extern PanelTexture             g_FishingWindowFills[FISHING_WINDOW_FILL_COUNT];
/* D_801E21C0 */
extern u8                       g_FishingGearRule[FISHING_GEAR_RULE_BYTES];
/* D_801E21CC */
extern u8                       g_FishingRodLabel[FISHING_ROD_LABEL_BYTES];
/* D_801E21D0 */
extern s32                      g_FishingLureLabel;
/* D_801E21D4 */
extern struct FishingMenuLabels g_FishingMenuLabels;
/* D_801E21E0 */
extern Callback                 g_FishingSceneModeHandlers[FISHING_SCENE_MODE_COUNT];
/* D_801E2210 */
extern Callback                 g_FishingEntryStepHandlers[FISHING_ENTRY_STEP_COUNT];
/* D_801E221C */
extern Callback                 g_FishingReadyStepHandlers[FISHING_READY_STEP_COUNT];
/* D_801E2248 */
extern Callback                 g_FishingCastStepHandlers[FISHING_CAST_STEP_COUNT];
/* D_801E2258 */
extern Callback                 g_FishingWaitStepHandlers[FISHING_WAIT_STEP_COUNT];
/* D_801E2268 */
extern Callback                 g_FishingHookedStepHandlers[FISHING_HOOKED_STEP_COUNT];
/* D_801E22A4 */
extern Callback                 g_FishingFailStepHandlers[FISHING_FAIL_STEP_COUNT];
/* D_801E22B0 */
extern Callback                 g_FishingLineBrokeHandlers[FISHING_LINE_BROKE_STEP_COUNT];
/* D_801E22BC */
extern Callback                 g_FishingEscapedHandlers[FISHING_ESCAPED_STEP_COUNT];
/* D_801E22C8 */
extern Callback                 g_FishingResetHandlers[FISHING_RESET_STEP_COUNT];
/* D_801E22D0 */
extern Callback                 g_FishingMenuStepHandlers[FISHING_MENU_STEP_COUNT];
/* D_801E22E4 */
extern Callback                 g_FishingMenuTabHandlers[FISHING_MENU_TAB_HANDLER_COUNT];
/* D_801E22F0 */
extern Callback                 g_FishingMenuEquipStepHandlers[FISHING_MENU_EQUIP_STEP_COUNT];
/* D_801E22FC */
extern Callback                 g_FishingSurveyHandlers[FISHING_SURVEY_HANDLER_COUNT];
/* D_801E2304 */
extern Callback                 g_FishingExitStepHandlers[FISHING_EXIT_STEP_COUNT];
/* D_801E2314 */
extern Callback                 g_FishingFishStepHandlers[FISHING_FISH_STEP_COUNT];
/* D_801E2330 */
extern struct FishingPanelRows  g_FishingPanelRows; /* the script and swim state of each swim heading */
/* D_801E2340 */
extern Callback                 g_FishingCellSnapStepHandlers[FISHING_CELL_SNAP_STEP_COUNT];
/* D_801E2348 */
extern Callback                 g_FishingCueStepHandlers[FISHING_CUE_STEP_COUNT];
/* D_801E2354 */
extern u16                      g_FishingCueEndFlags[FISHING_CUE_END_FLAG_COUNT];
#define FISHING_DRAW_MODE_COUNT 10

/* The texture page of one fishing graphic. */
typedef struct FishingDrawMode {
    /* 0x00 */ s32 depth;
    /* 0x04 */ s32 blend;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
} FishingDrawMode;

ASSERT_SIZE(FishingDrawMode, 0x10);

extern FishingDrawMode  g_FishingDrawModes[FISHING_DRAW_MODE_COUNT];
/* D_801E2424 */
extern PanelIcon        g_FishingSprites[FISHING_SPRITE_COUNT];
/* D_801E28C4 */
extern u8               g_FishingManilloLabel[FISHING_MANILLO_LABEL_BYTES];
/* D_801E28D0 */
extern u8               g_FishingUnknownLabel[FISHING_UNKNOWN_LABEL_BYTES];
/* D_801E28F4 */
extern FishingLureLabel g_FishingTechPatterns[FISHING_TECH_PATTERN_COUNT];
/* D_801E2914 */
extern FishingRod       g_FishingRods[FISHING_ROD_COUNT];
/* D_801E2950 */
extern FishingTarget    g_FishingLures[FISHING_LURE_COUNT];
/* D_801E2AB8 */
extern u8               g_FishingPullPatterns[FISHING_PULL_PATTERN_BYTES];

/* Interior column views into g_FishingSpecies (needed to match GCC 2.7.2 symbol folding). */
typedef struct FishingSpeciesScore {
    u16 catch_score;
    u8  pad[sizeof(FishingSceneCue) - sizeof(u16)];
} FishingSpeciesScore;

ASSERT_SIZE(FishingSpeciesScore, sizeof(FishingSceneCue));

/* D_801E2AC8 */
extern FishingSpecies g_FishingSpecies;

/* Retail indexes g_FishingPullPatterns by cue_index * sizeof(FishingSceneCue), walking into
 * g_FishingSpecies.rows[cue_index - 1].pull_odds for species 1..22. Resolve the row in bounds on hosts. */
PORT_HELPER static inline u8* Fishing_GetPullOdds(u8 cue_index) {
    return (cue_index == 0) ? g_FishingPullPatterns : g_FishingSpecies.rows[cue_index - 1].pull_odds;
}

/* D_801E2ACC */
extern u8                  g_FishingSpeciesLurePrefs[FISHING_SPECIES_TOTAL_COUNT][sizeof(FishingSceneCue)];
/* D_801E2AD2 */
extern u8                  g_FishingSpeciesMinRows[FISHING_SPECIES_TOTAL_COUNT][sizeof(FishingSceneCue)];
/* D_801E2AD4 */
extern u8                  g_FishingSpeciesBiteChances[FISHING_SPECIES_TOTAL_COUNT][sizeof(FishingSceneCue)];
/* D_801E2AD6 */
extern u8                  g_FishingSpeciesStamina[FISHING_SPECIES_STAMINA_SPAN];
/* D_801E2AD7 */
extern u8                  g_FishingSpeciesCatchLimits[FISHING_SPECIES_LIMIT_SPAN];
/* D_801E2ADA */
extern FishingSpeciesScore g_FishingSpeciesCatchScores[FISHING_SPECIES_TOTAL_COUNT];
/* D_801E2DF4 */
extern s8                  g_FishingSpawnCounts[FISHING_SPAWN_COUNT_ENTRIES];
extern ManilloStock        g_FishingShopStock[MANILLO_SHOP_COUNT];
/* D_801E31E0 */
extern u8                  g_FishingTechSteps[FISHING_TECH_STEP_COUNT];
/* D_801E31E4 */
extern u8                  g_FishingTechTimers[FISHING_TECH_TIMER_COUNT];
/* D_801E31F0 */
extern u8                  g_FishingTechPressed;
/* D_801E31F4 */
extern u8                  g_FishingTechPrevPressed;
/* D_801E31F8 */
extern u8                  g_FishingReelState;
/* D_801E31FC */
extern u8                  g_FishingReelPrevState;
/* D_801E3200 */
extern u8                  g_FishingSplashActive;
/* D_801E3204 */
extern u8                  g_FishingFullNoticeShown;
/* D_801E3208 */
extern u8                  g_FishingHookedFish;
/* The equipped rod's row. */
/* D_801E320C */
extern FishingRod*         g_FishingRodRow;
/* D_801E3210 */
extern FishingTarget*      g_FishingLureRow;
/* D_801E3214 */
extern u8                  g_FishingNewRecord;

/* func_800F7094 */
s32  Fishing_ShopDrawItemIcon(s32 x, s32 y, s32 item_id, s32 category, u8 selected);
/* func_801D0C90 */
void Area_DoNothing(void);
/* func_801D0CDC */
void Fishing_HUDInit(void);
/* func_801D0DDC */
void Fishing_HUDSlideIn(void);
/* func_801D0E40 */
void Fishing_HUDUpdateMode(void);
/* func_801D0E9C */
void Fishing_HUDSlideOut(void);
/* func_801D0F18 */
void Fishing_UpdateSubStep(void);
/* func_801D0F5C */
void Fishing_LoadAreaClut(void);
/* func_801D10AC */
void Fishing_HUDTintBrighten(void);
/* func_801D11C0 */
void Fishing_CopyPlayerAnim(void);
/* func_801D12C8 */
void Fishing_UpdateHUDInitStep(void);
/* func_801D130C */
void Fishing_InitHUDClut(void);
/* func_801D1434 */
void Fishing_HUDTintDarken(void);
/* func_801D1538 */
void Fishing_SelectHUDMode(void);
/* func_801D1B54 */
void Fishing_CastGaugeInit(void);
/* func_801D1CF0 */
void Fishing_CastGaugeSweep(void);
/* func_801D1F38 */
void Fishing_CastGaugeShowGear(void);
/* func_801D210C */
void Fishing_LureCast(void);
/* func_801D23F4 */
void Fishing_LureFly(void);
/* func_801D25F0 */
void Fishing_LureSettle(void);
/* func_801D2648 */
void Fishing_LureFloat(void);
/* func_801D28DC */
void Fishing_LureHooked(void);
/* func_801D29BC */
void Fishing_ActorInit(void);
/* func_801D2AE0 */
void Fishing_ActorFollow(void);
/* func_801D2D74 */
void Fishing_ReelGaugeInit(void);
/* func_801D2DC4 */
void Fishing_ReelGaugeUpdate(void);
/* func_801D339C */
void Fishing_PopupInit(void);
/* func_801D34A0 */
void Fishing_PopupSlideIn(void);
/* func_801D3510 */
void Fishing_PopupHold(void);
/* func_801D3574 */
void Fishing_PopupSlideOut(void);
/* func_801D3650 */
void Fishing_PromptInit(void);
/* func_801D3684 */
void Fishing_PromptSlideIn(void);
/* func_801D36F8 */
void Fishing_PromptSpawnIcon(void);
/* func_801D3824 */
void Fishing_PromptDrawTitle(void);
/* func_801D3898 */
void Fishing_PromptHoldTitle(void);
/* func_801D3908 */
void Fishing_DrawPanelHeader(void);
/* func_801D3938 */
void Fishing_PromptSlideOut(void);
/* func_801D39B8 */
void Fishing_PromptPickText(void);
/* func_801D3A54 */
void Fishing_PromptScrollText(void);
/* func_801D3C74 */
void Fishing_PromptGrowGlyphs(void);
/* func_801D3F40 */
void Fishing_PromptScrollGlyphs(void);
/* func_801D41E4 */
void Fishing_PromptShrinkGlyphs(void);
/* func_801D42E4 */
void Fishing_InitCursor(void);
/* func_801D4378 */
void Fishing_StepPanelBack(void);
/* func_801D4570 */
void Fishing_DrawRodPage(void);
/* func_801D45F8 */
void Fishing_DrawLurePage(void);
/* func_801D4680 */
void Fishing_ShopPageSlideIn(void);
/* func_801D4884 */
void Fishing_CatchPageNext(void);
/* func_801D4984 */
void Fishing_CatchPageSlideIn(void);
/* func_801D4B60 */
void Fishing_CatchPageShow(void);
/* func_801D4C84 */
void Fishing_CatchPageIconOut(void);
/* func_801D4E70 */
void Fishing_CatchPageIconIn(void);
/* func_801D5048 */
void Fishing_CatchPageSlideOut(void);
/* func_801D52D4 */
void Fishing_RecordInit(void);
/* func_801D5398 */
void Fishing_RecordSlideIn(void);
/* func_801D54F8 */
void Fishing_RecordShow(void);
/* func_801D5574 */
void Fishing_RecordSlideOut(void);
/* func_801D56F4 */
void Fishing_UpdateSubStepByMode(void);
/* func_801D576C */
void Fishing_GuideIntroRun(void);
/* func_801D57B0 */
void Fishing_GuideRyuInit(void);
/* func_801D5958 */
void Fishing_GuideRyuStep(void);
/* func_801D5A48 */
void Fishing_GuideFishInit(void);
/* func_801D5B48 */
void Fishing_GuideStepActor(void);
/* func_801D5B70 */
void Fishing_GuideCastInit(void);
/* func_801D5C48 */
void Fishing_GuideGaugeRun(void);
/* func_801D5C8C */
void Fishing_GuideGaugeInit(void);
/* func_801D5D88 */
void Fishing_ScrollBanner(void);
/* func_801D6000 */
void Fishing_GuideDepthRun(void);
/* func_801D6044 */
void Fishing_GuideDepthInit(void);
/* func_801D6128 */
void Fishing_ScrollTitleBanner(void);
/* func_801D6414 */
void Fishing_GuideBiteInit(void);
/* func_801D64E8 */
void Fishing_BlinkUntilTimeout(void);
/* func_801D6554 */
void Fishing_GuideTechRun(void);
/* func_801D6598 */
void Fishing_GuideTechInit(void);
/* func_801D6684 */
void Fishing_GuideTechStep(void);
/* func_801D69E8 */
void Fishing_GuideReelRun(void);
/* func_801D6A2C */
void Fishing_GuideReelInit(void);
/* func_801D6CB0 */
void Fishing_GuideReelStep(void);
/* func_801D6EC4 */
void Fishing_GuideTensionRun(void);
/* func_801D6F08 */
void Fishing_GuideTensionInit(void);
/* func_801D6F34 */
void Fishing_GuideTensionStep(void);
/* func_801D799C */
void Fishing_DrawWindowFill(s16 x, s16 y, u8 height, u8 style);
/* func_801D7C10 */
void Fishing_DrawTabs(s32 x, s32 y, s32 flags);
/* func_801D7EB0 */
void Fishing_ShopDrawRodList(s16 x, u16 y);
/* func_801D8364 */
void Fishing_ShopDrawLureList(s16 panel_x, s16 panel_y);
/* func_801D88E0 */
void Fishing_ShopDrawEquipment(s16 x, s16 y);
/* func_801D9534 */
void Fishing_DrawWindowFrame(s16 frame_x, u16 frame_y, s16 frame_width, s16 frame_height, u8 frame_mode);
/* func_801D9B58 */
void Fishing_EntryRun(void);
/* func_801D9B9C */
void Fishing_EntryBegin(void);
/* func_801D9C4C */
void Fishing_EntryWait(void);
/* func_801D9C9C */
void Fishing_EntryDone(void);
/* func_801D9CF4 */
void Fishing_ReadyRun(void);
/* func_801D9D38 */
void Fishing_ReadyBegin(void);
/* func_801D9E08 */
void Fishing_ReadyWait(void);
/* func_801D9E40 */
void Fishing_ChooseAction(void);
/* func_801D9FE8 */
void Fishing_ReadyPrompt(void);
/* func_801DA058 */
void Fishing_QuitSlideIn(void);
/* func_801DA168 */
void Fishing_QuitInput(void);
/* func_801DA2A0 */
void Fishing_QuitSlideOut(void);
/* func_801DA3F4 */
void Fishing_CautionSlideIn(void);
/* func_801DA498 */
void Fishing_CautionInput(void);
/* func_801DA508 */
void Fishing_CautionSlideOut(void);
/* func_801DA5B4 */
void Fishing_CastRun(void);
/* func_801DA5F8 */
void Fishing_CastStart(void);
/* func_801DA638 */
void Fishing_CastInput(void);
/* func_801DA714 */
void Fishing_CastWaitAnim(void);
/* func_801DA78C */
void Fishing_CastSteerLure(void);
/* Fishing_WaitRun */
/* Fishing_WaitRun */
/* func_801DA8E8 */
void Fishing_WaitRun(void);
/* func_801DA92C */
void Fishing_WaitStart(void);
/* func_801DA9DC */
void Fishing_WaitInput(void);
/* func_801DAE3C */
void Fishing_WaitCameraBack(void);
/* func_801DAE84 */
void Fishing_WaitEnd(void);
/* func_801DAED4 */
void Fishing_HookedRun(void);
/* func_801DAF18 */
void Fishing_HookedStart(void);
/* func_801DAFBC */
void Fishing_HookedWaitBanner(void);
/* func_801DB140 */
void Fishing_HookedReel(void);
/* func_801DB554 */
void Fishing_CatchRecord(void);
/* func_801DB620 */
void Fishing_CatchBarSlideIn(void);
/* func_801DB738 */
void Fishing_CatchIconSlideIn(void);
/* func_801DB808 */
void Fishing_CatchRowSlideIn(void);
/* func_801DB8F0 */
void Fishing_CatchCountLength(void);
/* func_801DBA94 */
void Fishing_CatchRankSlideIn(void);
/* func_801DBBAC */
void Fishing_CatchPage(void);
/* func_801DBD6C */
void Fishing_CatchPromptSlideIn(void);
/* func_801DBEDC */
void Fishing_CatchWaitConfirm(void);
/* func_801DBFC8 */
void Fishing_CatchWaitAnyButton(void);
/* func_801DC0CC */
void Fishing_CatchChoose(void);
/* func_801DC248 */
void Fishing_CatchSlideOut(void);
/* Fishing_RunFailStep */
/* Fishing_RunFailStep */
/* func_801DC474 */
void Fishing_RunFailStep(void);
/* func_801DC4B8 */
void Fishing_LureConsume(void);
/* func_801DC514 */
void Fishing_FailWaitBanner(void);
/* func_801DC568 */
void Fishing_EndWait(void);
/* func_801DC590 */
void Fishing_LineBrokeRun(void);
/* func_801DC5D4 */
void Fishing_ShowLineBroke(void);
/* func_801DC64C */
void Fishing_EscapedRun(void);
/* func_801DC690 */
void Fishing_ShowCatchEscaped(void);
/* func_801DC708 */
void Fishing_ResetRun(void);
/* func_801DC74C */
void Fishing_EntryStart(void);
/* func_801DC7EC */
void Fishing_EntryEnd(void);
/* func_801DC838 */
void Fishing_MenuRun(void);
/* func_801DC888 */
void Fishing_MenuOpen(void);
/* func_801DC904 */
void Fishing_MenuWaitOpen(void);
/* func_801DC93C */
void Fishing_MenuTabSelect(void);
/* func_801DCC74 */
void Fishing_MenuTabUpdate(void);
/* Fishing_MenuEquipRun */
/* Fishing_MenuEquipRun */
/* func_801DCCB0 */
void Fishing_MenuEquipRun(void);
/* func_801DCCF4 */
void Fishing_MenuEquipCategory(void);
/* func_801DCDB8 */
void Fishing_MenuEquipList(void);
/* func_801DCFD0 */
void Fishing_MenuEquipConfirm(void);
/* func_801DD664 */
void Fishing_MenuRecordPage(void);
/* func_801DD7CC */
void Fishing_MenuHowToPage(void);
/* func_801DD90C */
void Fishing_MenuClose(void);
/* func_801DD95C */
void Fishing_SurveyRun(void);
/* func_801DD9A0 */
void Fishing_SurveyPond(void);
/* func_801DDB74 */
void Fishing_ResumeWhenCameraStops(void);
/* Fishing_RunExitStep */
/* Fishing_RunExitStep */
/* func_801DDBC8 */
void Fishing_RunExitStep(void);
/* func_801DDC0C */
void Fishing_StartFadeOut(void);
/* func_801DDC54 */
void Fishing_ExitToEntry(void);
/* func_801DDCB8 */
void Fishing_FadeInScene(void);
/* func_801DDCF8 */
void Fishing_ResumeWhenWindowIdle(void);
/* func_801DDDBC */
void Fishing_FailStart(void);
/* func_801DDE94 */
void Fishing_BannerRequest(s8 request);
/* func_801DE5EC */
void Fishing_FishAppear(void);
/* func_801DE82C */
void Fishing_FishSwim(void);
/* func_801DEBC4 */
void Fishing_FishTurn(void);
/* func_801DECDC */
void Fishing_FishChase(void);
/* func_801DF334 */
void Fishing_FishFight(void);
/* Fishing_RunCellSnapStep */
/* Fishing_RunCellSnapStep */
/* func_801DFFA8 */
void Fishing_RunCellSnapStep(void);
/* func_801DFFEC */
void Fishing_StartCellSnap(void);
/* func_801E0044 */
void Fishing_StepCellSnap(void);
/* Fishing_RunCueStep */
/* Fishing_RunCueStep */
/* func_801E00E0 */
void Fishing_RunCueStep(void);
/* func_801E0124 */
void Fishing_StartCueScene(void);
/* func_801E01DC */
void Fishing_WaitCueFlags(void);
/* func_801E023C */
void Fishing_CueClear(void);

/* When the AREA030 state byte is 3, arm the selection cue and advance the
 * sub-state, then run the shared world update. */
static inline void Fishing_AdvanceSubState(u8 sub_state) {
    if (g_SpawnedActors[4].header.mode == 3) {
        SND_SeqStop(0, 1);
        SND_BGMPlay(0x28, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        Fishing_BannerRequest(sub_state);
        SELF(FishingState)->sub_index += 1;
    }
    Script_AnimStepLoop();
}

/* Draw the area030 cue row and its cell; the cell drawer is the overlay's
 * accessory drawer or the default drawer. */
static inline void Fishing_DrawCue(u8 accessory_cue) {
    FishingState* record;
    s32           mask;

    Fishing_DrawWindowFrame(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, 0);
    mask = 0;
    if (g_PartyLeaderSubStep[0] >= 3u) {
        record = SELF(FishingState);
        mask   = BIT(record->cue_index) & BYTE_MASK;
    }
    Fishing_DrawTabs(FISHING_SHOP_COLUMNS_X, FISHING_SHOP_COLUMNS_Y, mask);
    Fishing_ShopDrawEquipment(FISHING_EQUIP_PANEL_X, FISHING_PANEL_CONTENT_Y);
    if (accessory_cue) {
        Fishing_ShopDrawLureList(FISHING_ITEM_PANEL_X, FISHING_PANEL_CONTENT_Y);
    } else {
        Fishing_ShopDrawRodList(FISHING_ITEM_PANEL_X, FISHING_PANEL_CONTENT_Y);
    }
}

/* The accessory slot list sits this far past the panel style byte. */
#define FISHING_ACCESSORY_SLOT_OFFSET 0x87A
/* The accessory slot list: one byte per slot, naming the accessory type. */
#define FISHING_ACCESSORY_SLOT_COUNT  128
/* Each accessory row is one icon cell tall. */
#define FISHING_ACCESSORY_ROW_HEIGHT  13

/* func_801E0BD0 */
void Fishing_RunFrame(void);

/* func_801E0C40 */
void Fishing_RunSceneFrame(void);

/* func_801E0C20 */
void Fishing_RunShopStep(void);

/* Signed-byte pull depth step rates written to FishingState.timer_75. */
enum {
    FISHING_PULL_STEP_FAST   = 0xFD,
    FISHING_PULL_STEP_MEDIUM = 0xFE,
    FISHING_PULL_STEP_SLOW   = 0xFF
};

#endif
