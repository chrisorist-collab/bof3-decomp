#ifndef OVERLAY_ETC_GAME_01_H
#define OVERLAY_ETC_GAME_01_H

/* The etc/game/01 frontend overlay's local declarations: the banner and glyph
 * records, the window masks and the handler entry points. Only this image
 * includes the file. */

#include "shared/etc.h"
#include "audio/bgm.h"

#define WIN_POPUP_PENDING_MASK        0x00FFFF00u
#define WIN_POPUP_PENDING_OPEN        0x00020000u
#define WIN_GLYPH_GEOMETRY_COUNT      20
#define WIN_GEOMETRY_STRIDE           5u
#define TITLE_STEP_COUNT              8
#define GAME_UI_BANNER_RESERVED_BYTES 11

typedef enum InputFlags {
    INPUT_START = PADstart,
} InputFlags;

typedef struct WinGlyphGeometry {
    u16 u0;     /* 0x00; copied to primitive[12] */
    u16 v0;     /* 0x02; copied to primitive[13] */
    u16 w;      /* 0x04; copied to primitive[16] */
    u16 h;      /* 0x06; copied to primitive[18] */
    u16 clut_y; /* 0x08; shifted left 6 for primitive[14] */
} WinGlyphGeometry;

ASSERT_SIZE(WinGlyphGeometry, 0xa);

typedef struct GameUIBannerState {
    u16 scroll;
    u16 alpha;
    u8  reserved[GAME_UI_BANNER_RESERVED_BYTES];
    u8  phase;
} GameUIBannerState;

ASSERT_SIZE(GameUIBannerState, 0x10);

void Title_WaitFade(void);
void Title_AdvanceFade(void);
void Title_StartFade(void);
void Title_StartSelectedGame(void);
void Title_WaitInput(void);
void Title_UpdateChoicePrompt(void);
void Title_Leave(void);
void Title_UpdateStartButton(void);
void Title_StartSelectionEffect(void);
void Title_StopSelectionEffect(void);
void Title_DrawChoicePrompt(void);
void Title_UpdateBannerFade(void);
void Title_UpdateWindowFade(void);

/* func_801D0C90 */
void Title_Begin(void);

#endif
