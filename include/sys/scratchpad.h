#ifndef SYS_SCRATCHPAD_H
#define SYS_SCRATCHPAD_H

/* The PlayStation scratchpad, 1 KiB. Every overlay stages its current work in the base cells and
 * leaves its task in the cell at 0x44; the loader streams through the tail. */

#include "common/geometry.h"
#include "match/match.h"
#include "common/color.h"
#include "platform/mem.h"
#include "platform/platform.h"
#include "types.h"

/* The sparkle ray: the screen point it leaves, the sweep angle of its rays and the shade they fade to. */
#define SCRATCH_PAD_RAY_PAD_04_BYTES 2
#define SCRATCH_PAD_VECTOR_COUNT     4
#define SCRATCH_PAD_SCREEN_HALVES    6
#define SCRATCH_PAD_RIM_XY_COUNT     2
#define SCRATCH_PAD_WORK_BYTES       0x3B8
#define SCRATCH_PAD_VECTOR_HALVES    16
#define SCRATCH_PAD_WORD_COUNT       256

typedef struct ScratchPadRay {
    u16    x; /* 0x00 */
    u16    y; /* 0x02 */
    u8     pad_04[SCRATCH_PAD_RAY_PAD_04_BYTES];
    s16    angle; /* 0x06 */
    RGBU16 shade; /* 0x08 */
} ScratchPadRay;

#define SCRATCH_PAD_RAY_SIZE 0x0E
ASSERT_OFFSET(ScratchPadRay, angle, 0x06);
ASSERT_OFFSET(ScratchPadRay, shade, 0x08);
ASSERT_SIZE(ScratchPadRay, SCRATCH_PAD_RAY_SIZE);

/* The 16 bytes at the base, read at three widths: the entity slot the area and scene code stages in
 * byte 0 (the battle event slot in bytes 0-2), the halfword counters and effect parameters, and the
 * scene math scratch words. */
#define SCRATCH_PAD_CELLS_SIZE 0x10

typedef union ScratchPadCells {
    u8            bytes[SCRATCH_PAD_CELLS_SIZE];                /* 0x00 */
    s16           halves[SCRATCH_PAD_CELLS_SIZE / sizeof(s16)]; /* 0x00 */
    s32           words[SCRATCH_PAD_CELLS_SIZE / sizeof(s32)];  /* 0x00 */
    ScratchPadRay ray;                                          /* 0x00 */
} ScratchPadCells;

ASSERT_SIZE(ScratchPadCells, SCRATCH_PAD_CELLS_SIZE);

/* One scratchpad object for every mode. */
typedef struct ScratchPad {
    /* 0x000 */ ScratchPadCells cells;
    /* 0x010 */ s16* volatile area_load_record; /* the pointer cell a scene or draw pass walks */
    /* 0x014 */ SVECTOR vectors[SCRATCH_PAD_VECTOR_COUNT];
    /* 0x034 */ s16     screen
        [SCRATCH_PAD_SCREEN_HALVES]; /* D_1F800034: RotTransPers/RotTransPers3 XY pairs ([2]=emit_extent, [3]=emit_mode) */
    /* 0x040 */ union {
        s16 xy[SCRATCH_PAD_RIM_XY_COUNT];
        s32 word;
    } rim_screen; /* secondary RotTransPers projected x and y */
    /* 0x044 */ struct Self* self;
    /* 0x048 */ u8           work[SCRATCH_PAD_WORK_BYTES];
} ScratchPad;

ASSERT_OFFSET(ScratchPad, cells, 0x000);
ASSERT_OFFSET(ScratchPad, area_load_record, 0x010);
ASSERT_PSX_OFFSET(ScratchPad, vectors, 0x014);
ASSERT_PSX_OFFSET(ScratchPad, screen, 0x034);
ASSERT_PSX_OFFSET(ScratchPad, rim_screen, 0x040);
ASSERT_PSX_OFFSET(ScratchPad, self, 0x044);
ASSERT_PSX_OFFSET(ScratchPad, work, 0x048);
ASSERT_PSX_SIZE(ScratchPad, SCRATCH_PAD_SIZE);

/* The scratchpad as a typed object at a byte offset: SPAD(0u)->cells.bytes[0]. The existing
 * SCRATCH_PAD/SP/SP_PTR/SP_REF helpers in platform/mem.h keep working. */
#define SPAD(byte_offset) SP_PTR(ScratchPad, byte_offset)

/* ScratchPad.vectors as the symbol the area, bmagic and scenario code names directly. */
/* D_1F800014 */
FAKE_ALIAS_DECL(SVECTOR g_ScratchPadVectors[SCRATCH_PAD_VECTOR_COUNT]);
/* The same four vectors read a halfword at a time. */
FAKE_ALIAS_DECL(s16 g_ScratchPadVectorHalves[SCRATCH_PAD_VECTOR_HALVES]);

/* Advance the triangle fan on the scratchpad one step: vertex 0 stays at the origin, vertex 1 takes
 * the old rim point and vertex 2 moves to the rim point at `angle`, `radius` away. */
#define GFX_STEP_TRIANGLE_FAN(angle, radius)                      \
    g_ScratchPadVectors[0].vx = 0;                                \
    g_ScratchPadVectors[0].vy = 0;                                \
    g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;        \
    g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;        \
    g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(angle), (radius)); \
    g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(angle), (radius))

/* ScratchPad.cells and screen aliases declared once here; bound in match.h on host. */
FAKE_ALIAS_DECL(s16 g_ScratchPadHalves);
FAKE_ALIAS_DECL(s32 g_ScratchPadWords[SCRATCH_PAD_WORD_COUNT]);
FAKE_ALIAS_DECL(s32 g_ScratchPadWord1);
FAKE_ALIAS_DECL(s32 g_ScratchPadWord2);
FAKE_ALIAS_DECL(s16 g_ScratchEntryWord);
FAKE_ALIAS_DECL(s16 g_ScratchPadHalf2);
FAKE_ALIAS_DECL(s16 g_ScratchPadHalf4);
FAKE_ALIAS_DECL(s16 g_ScratchPadHalf6);
FAKE_ALIAS_DECL(u16 g_ScratchPadHalf7);
FAKE_ALIAS_DECL(s8* g_ScratchPadCellCursor);
FAKE_ALIAS_DECL(s16 g_ScratchPadVector0Y);
FAKE_ALIAS_DECL(s16 g_ScratchPadVector0Z);
FAKE_ALIAS_DECL(s16 g_ScratchPadScreen[SCRATCH_PAD_SCREEN_HALVES]);
/* ScratchPad.emit_extent/emit_mode: the area emit pair extent and its mode. */
FAKE_ALIAS_DECL(s16 g_ScratchPadScreen2);
FAKE_ALIAS_DECL(s16 g_ScratchPadScreen3);

/* Typed views of ScratchPad.screen as s16[] / u16[]. */
#define SPAD_WORDS       g_ScratchPadWords
#define SPAD_SCREEN      ((s16*)g_ScratchPadScreen)
#define SPAD_SCREEN_U16  ((u16*)g_ScratchPadScreen)
#define SPAD_SCREEN_VU16 ((volatile u16*)g_ScratchPadScreen)

#endif
