#ifndef OVERLAY_BMAGIC_MAGIC064_03_H
#define OVERLAY_BMAGIC_MAGIC064_03_H

/* The bmagic/magic064/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 4

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_WERETIGER_RING_COUNT       192
#define BMAGIC_WERETIGER_SPRITE_U_V_COUNT 4

/* The twelve step callbacks at D_801EEC10, copied to the stack and indexed by the work state byte. */

/* The battle work image a party member's record begins with. */
static inline Battler* BMagic_MemberImage(PartyMember* member) {
    return (Battler*)member;
}

/* D_801EEC50 */
/* The five step handlers of BMagic_WeretigerBurstUpdate, copied to the stack and run by header.step. */

#define BMAGIC_WERETIGER_FACING_COUNT 4

/* The screen offset of the ring centre from a battler, by facing. */
extern Offset2S8 g_BMagicWeretigerCenterOffsets[BMAGIC_WERETIGER_FACING_COUNT];

/* One sprite cell's texture coordinates: u and v of the cell in the effect's texture page. */
extern Vec2U16 g_BMagicWeretigerSpriteUVs[BMAGIC_WERETIGER_SPRITE_U_V_COUNT];

/* The record D_801F28B4 points at: a ring of line segments that spreads from its centre. */
typedef struct Magic064Ring {
    u8    active;      /* +0x00 nonzero while the ring is live */
    u8    mode;        /* +0x01 the handler BMagic_WeretigerStreakUpdate runs */
    s16   angle;       /* +0x02 the angle of the first segment */
    s32   x;           /* +0x04 the centre */
    s32   y;           /* +0x08 */
    Coord inner;       /* +0x0C the inner radius, 16.16 */
    Coord outer;       /* +0x10 the outer radius, 16.16 */
    s32   inner_speed; /* +0x14 added to the inner radius each frame */
    s32   outer_speed; /* +0x18 added to the outer radius each frame */
} Magic064Ring;

ASSERT_OFFSET(Magic064Ring, mode, 0x01);
ASSERT_OFFSET(Magic064Ring, angle, 0x02);
ASSERT_OFFSET(Magic064Ring, x, 0x04);
ASSERT_OFFSET(Magic064Ring, y, 0x08);
ASSERT_OFFSET(Magic064Ring, inner, 0x0C);
ASSERT_OFFSET(Magic064Ring, outer, 0x10);
ASSERT_OFFSET(Magic064Ring, inner_speed, 0x14);
ASSERT_OFFSET(Magic064Ring, outer_speed, 0x18);
ASSERT_SIZE(Magic064Ring, 0x1C);

/* The 0xC0 rings; BMagic_WeretigerBurstUpdate runs each live one through D_801F28B4. */
#define MAGIC064_RING_COUNT 0xC0

/* D_80149336 */
extern u16 g_AreaTileRemainderX;
/* D_8014933D */
extern u8  g_AreaCellPacketCount;

extern Magic064Ring  g_BMagicWeretigerRings[MAGIC064_RING_COUNT];
extern Magic064Ring* g_BMagicWeretigerActiveRing;

void BMagic_WeretigerDimDown(void);
void BMagic_WeretigerDimUp(void);
void BMagic_WeretigerDimWaitOwner(void);
void Effect_ClearTimerNextStep(void);

void BMagic_WeretigerNextMode(void);
void BMagic_WeretigerUpdate(void);
void BMagic_WeretigerEnd(void);

#endif
