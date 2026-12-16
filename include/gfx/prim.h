#ifndef GFX_PRIM_H
#define GFX_PRIM_H

#include "platform/mem.h"
#include "platform/platform.h"
#include "types.h"
#include "engine/gfx/fade/fade.h"
#include "engine/gfx/prim/prim.h"

/* The shared primitive cursor and color packing used by the menu, field and effect drawers. */

/* A sprite rectangle in texture bytes: origin u, v and size w, h. */
typedef struct UvRect {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} UvRect;

ASSERT_OFFSET(UvRect, u, 0x00);
ASSERT_OFFSET(UvRect, v, 0x01);
ASSERT_OFFSET(UvRect, w, 0x02);
ASSERT_OFFSET(UvRect, h, 0x03);
ASSERT_SIZE(UvRect, 0x4);

/* One sprite of a run: its offset from the run's origin in 8-pixel units and its UI_SpriteDraw sprite id. A run ends
 * at the part whose sprite id is SPRITE_RUN_END. */
typedef struct SpriteRunPart {
    s8 dx;
    s8 dy;
    u8 sprite_id;
} SpriteRunPart;

ASSERT_SIZE(SpriteRunPart, 0x3);

#define SPRITE_RUN_END          0xFF

#define QUAD_VERTEX_COUNT       4
#define VEC3_AXIS_COUNT         3
#define VEC2_AXIS_COUNT         2
#define SCREEN_AXIS_COUNT       2

/* One 0x28-byte textured-quad record of a 3D panel/area model: clut index, four vertices,
 * the face normal and four packed uv pairs. */
#define PANEL_QUAD_PAD_04_BYTES 0x08
#define PANEL_QUAD_PAD_0E_BYTES 0x06
#define PANEL_QUAD_PAD_16_BYTES 0x06
#define PANEL_QUAD_PAD_1E_BYTES 0x06
#define PANEL_QUAD_PAD_26_BYTES 0x02

typedef struct PanelPiece {
    s16 clut;                                         /* 0x00 */
    s16 vertices[QUAD_VERTEX_COUNT][VEC3_AXIS_COUNT]; /* 0x02 */
    s16 normal[VEC3_AXIS_COUNT];                      /* 0x1A */
    u16 uv[QUAD_VERTEX_COUNT];                        /* 0x20 */
} PanelPiece;

ASSERT_OFFSET(PanelPiece, clut, 0x00);
ASSERT_OFFSET(PanelPiece, vertices, 0x02);
ASSERT_OFFSET(PanelPiece, normal, 0x1A);
ASSERT_OFFSET(PanelPiece, uv, 0x20);
ASSERT_SIZE(PanelPiece, 0x28);

/* One textured quad, with a halves view over the uv pairs retail stores whole. */
typedef union PanelQuadPrim {
    POLY_FT4 ft4;

    struct {
        O_TAG tag;
        u8    pad_04[PANEL_QUAD_PAD_04_BYTES];
        u16   uv0; /* 0x0C */
        u8    pad_0E[PANEL_QUAD_PAD_0E_BYTES];
        u16   uv1; /* 0x14 */
        u8    pad_16[PANEL_QUAD_PAD_16_BYTES];
        u16   uv2; /* 0x1C */
        u8    pad_1E[PANEL_QUAD_PAD_1E_BYTES];
        u16   uv3; /* 0x24 */
        u8    pad_26[PANEL_QUAD_PAD_26_BYTES];
    } halves;
} PanelQuadPrim;

ASSERT_PSX_SIZE(PanelQuadPrim, 0x28);

/* A screen rectangle: the corner and the size, with PsyQ RECT and signed/unsigned views. */
typedef union RectU16 {
    RECT rect;

    struct {
        u16 x;
        u16 y;
        u16 w;
        u16 h;
    } box;

    struct {
        s16 x;
        s16 y;
        u16 w;
        u16 h;
    } signed_box;
} RectU16;

ASSERT_SIZE(RectU16, 0x08);

/* The screen, in pixels. */
#define SCREEN_WIDTH                320
#define SCREEN_HEIGHT               240
#define SCREEN_HALF_WIDTH           (SCREEN_WIDTH / 2)
#define SCREEN_HALF_HEIGHT          (SCREEN_HEIGHT / 2)

/* retail addresses */
/* First primitive arena: bank n starts at this address + n * 0x9000. */
#define PRIM_ARENA_BASE             0x80028FCCu

/* Semi-transparent primitive: the PsyQ SetSemiTrans code bit, set. */
#define PSX_SET_SEMI_TRANSPARENT(p) SetSemiTrans((p), 1)

/* Neutral full-brightness colour: 0x80 is the midpoint of each 5-bit channel. */
#define PSX_SET_NEUTRAL_RGB(p)      setRGB0((p), 128, 128, 128)

/* Begin a draw-mode primitive at the shared cursor with the default
 * texture window and no extra argument. */
#define GFX_SET_DRAW_MODE(tpage)    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, (tpage), 0)

/* Draw one cue record's text at (x, y): the resource is the text bank. */
#define WinDrawCueText(x, y, cue)   UI_TextDraw((x), (y), 0, 0xFF, UI_MessageGetText(cue))
/* Fixed-address accessor global. */
#define g_GraphicsPaletteDest       MEM_PTR(volatile u16, PSX_ARENA_PALETTE_WORK)

/* The low nibble of a sprite cell's size byte indexes g_SpriteSizes. */
#define GFX_SPRITE_SIZE_MASK        0x0F
#define GFX_SPRITE_SIZE_COUNT       16

/* The texture page the 4-bit font sheets load into (@source: wiki:systems/rendering). */
#define FONT_TPAGE_X                960
#define FONT_TPAGE_Y                0

/* GetTPage `tp`: the colour depth of the texture page (bits 7-8 of the page word; PsyQ manual: 4-bit CLUT, 8-bit CLUT, 15-bit direct). */
#define TPAGE_DEPTH_4BIT            0
#define TPAGE_DEPTH_8BIT            1
#define TPAGE_DEPTH_15BIT           2

/* GetTPage `abr`: the semi-transparency rate (bits 5-6 of the page word): B is the back pixel, F the primitive's. */
#define TPAGE_ABR_HALF              0 /* 0.5 B + 0.5 F */
#define TPAGE_ABR_ADD               1 /* B + F */
#define TPAGE_ABR_SUB               2 /* B - F */
#define TPAGE_ABR_QUARTER           3 /* B + 0.25 F */

/* The eight ordering-table layers of GFX_AddPrim: layer 7 is linked first and draws first (behind everything), layer 0 last
 * (in front). Proof: SYS_Main clears the table with ClearOTagR(work + 0x70, 8) and draws it from work + 0x8C, which is entry 7.
 * The layers named here are the ones whose content the callers show; the battle-magic family names 2, 3 and 5
 * relative to GFX_LAYER_BATTLE_SCENE (src/overlays/bmagic/bmagic.h). */
#define GFX_BUFFER_COUNT            2
#define GFX_LAYER_COUNT             8
#define GFX_LAYER_TOP               0 /* the menu cursor and full-screen flashes */
#define GFX_LAYER_UI                1 /* text, windows and menu sprites */
#define GFX_LAYER_EFFECT_FRONT      2 /* screen effects and effect sprites in front of the scene */
#define GFX_LAYER_EFFECT            3 /* effect portraits, rings and quads over the scene */
#define GFX_LAYER_BATTLE_SCENE      4 /* g_AreaDrawMode while a battle runs (Game_BattleLoadPartySprites) */
#define GFX_LAYER_SCENE_BACK        5 /* scenery pieces and display moves behind the actors */
#define GFX_LAYER_FIELD_SCENE       6 /* g_AreaDrawMode in the field (Game_NewGame) */
#define GFX_LAYER_BACKDROP          7 /* gradients and map quads behind the scene */

/* A textured primitive's colour channel that leaves the texel unchanged (128 is 1.0 in the PSX modulation). */
#define GFX_COLOR_NEUTRAL           128

/* Color packing. */
#define PSX_COLOR_R(c)              ((u16)(c) & 0x1Fu)
#define PSX_COLOR_G(c)              (((u16)(c) >> 5) & 0x1Fu)
#define PSX_COLOR_B(c)              (((u16)(c) >> 10) & 0x1Fu)
/* The semi-transparency (STP) bit of a 15-bit colour word. */
#define PSX_COLOR_STP_BIT           0x8000

/* Shared primitive cursor (PsyQ SDK global, owned by the main exe). A named
 * symbol (not a fixed-address macro) so codegen emits the symbol-relative
 * `lui + lw reg, %lo(reg)` load the original binary uses. */
/* D_8014598C */
extern u8* g_GfxPrimCursor;
/* D_80145AD4 */
#define GFX_TRANSFER_QUEUE_COUNT   20
#define GFX_TRANSFER_PARAM_COUNT   40
#define UI_TEXT_FORMAT_BUFFER_SIZE 0x100

/* D_80145AD4 */
extern u8 g_UITextFormatBuffer[UI_TEXT_FORMAT_BUFFER_SIZE];

/* Queue a draw-mode primitive for the texture page at order-table slot 1: the default texture window. */
static inline void GFX_AddDrawMode(s32 tpage) {
    GFX_SET_DRAW_MODE(tpage);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
}

/* The same draw mode with dithering on, at order-table slot `layer`. */
static inline void GFX_AddDitheredDrawMode(u32 layer, s32 tpage) {
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, (tpage), 0);
    GFX_AddPrim(layer, sizeof(DR_MODE));
}

/* Queue a draw mode for the texture page `tpage` at order-table slot `layer`: the default texture window, dithering off. */
#define GFX_ADD_LAYER_DRAW_MODE(layer, tpage) \
    GFX_SET_DRAW_MODE(tpage);                 \
    GFX_AddPrim((layer), sizeof(DR_MODE))

/* The same draw mode at order-table slot 1. */
#define GFX_ADD_DRAW_MODE(tpage) GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_UI, tpage)

/* The same draw mode with dithering on. */
#define GFX_ADD_DITHERED_DRAW_MODE(layer, tpage)              \
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, (tpage), 0); \
    GFX_AddPrim((layer), sizeof(DR_MODE))

/* The shared cursor viewed as the primitive it is about to receive. */
/* Give all four vertices of a Gouraud quad one colour. */
#define GFX_SET_RGB_ALL(poly, r, g, b) \
    setRGB0(poly, r, g, b);            \
    setRGB1(poly, r, g, b);            \
    setRGB2(poly, r, g, b);            \
    setRGB3(poly, r, g, b)

#define GFX_CURSOR(type) ((type*)g_GfxPrimCursor)

/* Begin a semi-transparent, neutral-colour sprite at (x, y) on the shared cursor and return it. */
static inline SPRT* GFX_BeginSprite(s32 x, s32 y, u32 clut) {
    SPRT* sprt = (SPRT*)g_GfxPrimCursor;
    SetSprt(sprt);
    PSX_SET_SEMI_TRANSPARENT(sprt);
    PSX_SET_NEUTRAL_RGB(sprt);
    setXY0(sprt, x, y);
    sprt->clut = (u16)clut;
    return sprt;
}

/* Begin a poly on the shared cursor, with semi-transparency `semi_trans`, and return it. */
static inline POLY_G3* GFX_BeginPolyG3(s32 semi_trans) {
    POLY_G3* prim = (POLY_G3*)g_GfxPrimCursor;
    SetPolyG3(prim);
    SetSemiTrans(prim, semi_trans);
    return prim;
}

static inline POLY_G4* GFX_BeginPolyG4(s32 semi_trans) {
    POLY_G4* prim = (POLY_G4*)g_GfxPrimCursor;
    SetPolyG4(prim);
    SetSemiTrans(prim, semi_trans);
    return prim;
}

#endif
