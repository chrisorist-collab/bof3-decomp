#ifndef OVERLAY_WORLD02_AREA077_14_H
#define OVERLAY_WORLD02_AREA077_14_H

/* The world02/area077/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA_SPIN_RADIUS     32
#define AREA_SPIN_PITCH      RANDOM_MASK(0x3FF)
#define AREA_SPIN_SCALE_MASK 0xf
#define AREA_SPIN_SCALE_BASE 1
#define AREA_SPIN_FADE       0
/* The spin quad's sprite word: Area_ApplyTileToQuad reads tile 0x33 in selector 2's
 * table A, the 0x80 neutral colour byte and clut row 0x1E4. */
#define AREA_SPIN_QUAD_WORD  ((0x2180u << 16) | 0x0133u)

/* The four corner vectors RotTransPers4 projects; g_ScratchPadVectors forwards. */
/* D_800E4800, D_800E5500, D_800E5502 declared in area/area.h. */
/* Main-RAM flag bank whose bit 0x2C gates the trigger search, and the scene mode byte
 * the trigger records are matched against. */
FAKE_ALIAS_DECL(u8 D_80144EB8[]);
/* D_80146954 declared in sys/actor.h. */

/* One of the 64 slots of AreaLighthouseTrailWork, 0x34 bytes each: the trail centre, its two
 * ribbon edges and the rotation angle. */
typedef struct AreaSlot {
    Vec3S32 pos;      /* 0x00 - the trail centre */
    s32     unk_0C;   /* 0x0C */
    VECTOR  edges[2]; /* 0x10, 0x20 - the ribbon's two edges */
    u16     angle;    /* 0x30 */
    u16     pad_32;   /* 0x32 */
} AreaSlot;

ASSERT_SIZE(AreaSlot, 0x34);

#define AREA_SLOT_COUNT       64

/* The lighthouse trace: Pos2 points from the base (the draw takes 72; the shift moves 36 and the start clears 32). */
#define AREA_LIGHTHOUSE_TRACE AREA_WORK_AS(Pos2)

/* The lighthouse trail: its 64 slots (0xD00 bytes), then the scatter's 32 spin triangles. */
typedef struct AreaLighthouseTrailWork {
    AreaSlot   slots[AREA_SLOT_COUNT]; /* 0x000 */
    u8         pad_D00[4];
    SpinEffect spins[32]; /* 0xD04 */
} AreaLighthouseTrailWork;

ASSERT_OFFSET(AreaLighthouseTrailWork, spins, 0xD04);
ASSERT_SIZE(AreaLighthouseTrailWork, 0x1284);

#define AREA_LIGHTHOUSE_TRAIL AREA_WORK_AS(AreaLighthouseTrailWork)

extern Callback g_AreaLighthouseTraceModeHandlers[];
extern Callback g_AreaLighthouseTrailModeHandlers[];
extern Callback g_AreaLighthouseScatterModeHandlers[];
extern Callback g_AreaLighthouseCrackleModeHandlers[];
extern u8       g_LighthouseInsidePaletteBanks[];
extern u8       D_801F627D[];
extern Callback g_AreaLighthousePaletteStepHandlers[];
extern u8       g_LighthouseInsidePaletteRows[];
extern u8       D_801F62A0[];
extern Callback g_AreaLighthouseSlideStepHandlers[];
extern Callback g_AreaLighthouseGlowStepHandlers[];
/* The two sprite tables the step draws index by the timer's low two bits. */
extern s32      g_LighthouseInsideGlowBank3Rows[];
extern s32      g_LighthouseInsideGlowBank7Rows[];
extern u8       g_LighthouseInsideMember4Spawn[];
/* The two 4-byte trigger records, one byte view per field so each read keeps its
 * own address pair: the cell x and y, the scene mode byte and the flag id to toggle. */
extern u8       g_LighthouseInsideSwitchTriggers[];
extern u8       D_801F6B15[];
extern u8       D_801F6B16[];
extern u8       D_801F6B17[];
extern u8       g_LighthouseInsideMemberSpawns[];
extern u8       D_801F6B30[];
extern u8       D_801F6B38[];
extern u8       D_801F6B40[];
extern u8       D_801F6B48[];
extern u8       D_801F6B50[];
extern u8       D_801F6B58[];
/* The twelve signed offset pairs the script row's entry byte selects. */
extern Step2    D_801F6B60[];
/* D_801F6B6C */
extern u8       g_AreaLighthousePanelR;
/* D_801F6B70 */
extern u8       g_AreaLighthousePanelG;
/* D_801F6B74 */
extern u8       g_AreaLighthousePanelB;

/* The spin-step draw reads six arguments from its two callers; the shared area.h cannot carry it
 * because three other images give Area_LighthouseTraceShift no arguments. */

/* func_801F5880 */
s32 Area_LighthouseToggleSwitch(s32 x, s32 y);

/* The resident scenario dispatcher that runs the motion helper the scratchpad work byte 0x04 selects. */
s8 func_801FD34C(ScriptState* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);

#endif
