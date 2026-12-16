/* magic116: one source file; the bytes show no boundary inside this image. */
#include "magic116_03.h"

#include "overlays/bmagic/shared/BMagic_UpdateStepHandlers.inc.c"

static void BMagic_UtmostAttackClearStreaks(void);
/* func_801EF258 */
static void BMagic_UtmostAttackSpawnStreaks(void);

static u8 BMagic_UtmostAttackDrawStreaks(void);

/* func_801EEC80 */
MATCH void BMagic_UtmostAttackStart(void) {
    PartyMember* saved_work;

    SELF(PartyMember)->pos.x.fixed = g_BattleActiveEffect->target.party->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleActiveEffect->target.party->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleActiveEffect->target.party->pos.z.fixed + 0x01000000;
    BMagic_UtmostAttackClearStreaks();
    saved_work = SELF(PartyMember);
    SELF_SET(g_BattleActiveEffect->target.party);
    Script_Select(1U);
    SELF_SET(saved_work);
    saved_work->header.mode += 1;
}

/* func_801EED2C */
MATCH void BMagic_UtmostAttackWaitCaster(void) {
    PartyMember* saved;

    saved = SELF(PartyMember);
    SELF_SET(g_BattleActiveEffect->target.party);
    if (Script_AnimStepOnce() & BYTE_MASK) {
        SELF_SET(saved);
        saved->arg.count = 0x78;
        SELF(PartyMember)->header.mode++;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    }
    SELF_SET(saved);
}

/* func_801EEDB0 */
MATCH void BMagic_UtmostAttackStream(void) {
    u8 timer;

    BMagic_UtmostAttackSpawnStreaks();
    BMagic_UtmostAttackDrawStreaks();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
        Battle_MarkDamaged(g_Battle.target_selector);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x01));
    }
}

/* func_801EEE34 */
MATCH void BMagic_UtmostAttackEnd(void) {
    u16* flags;

    if ((BMagic_UtmostAttackDrawStreaks() & BYTE_MASK) == 0) {
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
        Effect_Reset();
    }
}

/* func_801EEE7C */
MATCH static void BMagic_UtmostAttackDrawStreak(BMagicStreakSegment* segment) {
    POLY_G4* prim;
    /* FAKE: retail reserves 8 bytes below point[] that no statement uses; pure C 60 of 79 instructions. */
    FAKE_STACK_PADS(u8, 8);
    s32 point[VEC3_AXIS_COUNT];

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    point[0] = segment->head.vx + 0x1000;
    point[1] = segment->head.vy;
    point[2] = segment->head.vz;
    Camera_ProjectPoint(point, POLY_XY(prim, 0));
    point[0] = segment->head.vx - 0x1000;
    Camera_ProjectPoint(point, POLY_XY(prim, 1));
    point[0] = segment->tail.vx + 0x1000;
    point[1] = segment->tail.vy;
    point[2] = segment->tail.vz;
    Camera_ProjectPoint(point, POLY_XY(prim, 2));
    point[0] = segment->tail.vx - 0x1000;
    Camera_ProjectPoint(point, POLY_XY(prim, 3));
    setRGB0(prim, prim->r1 = segment->head_color.r, prim->g1 = segment->head_color.g, prim->b1 = segment->head_color.b);
    setRGB2(prim, prim->r3 = segment->tail_color.r, prim->g3 = segment->tail_color.g, prim->b3 = segment->tail_color.b);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
}

/* func_801EEFB8 */
MATCH static BMagicStreakSegment* BMagic_UtmostAttackAllocStreak(void) {
    BMagicStreakSegment* record;
    u8                   index;

    record = g_BMagicUtmostAttackStreaks;
    for (index = 0; index < 128; index++, record++) {
        if (record->active == 0) {
            return record;
        }
    }
    return NULL;
}

/* func_801EEFF4 */
MATCH static void BMagic_UtmostAttackClearStreaks(void) {
    BMagicStreakSegment* record;
    u8                   index;

    record = g_BMagicUtmostAttackStreaks;
    index  = 0;
    do {
        record->active = 0;
        index++;
        record++;
    } while (index < 128);
}

/* func_801EF020 */
MATCH static void BMagic_UtmostAttackInitStreak(BMagicStreakSegment* record) {
    s32 offset;

    record->active = 1;
    record->unk_01 = 0;
    record->life   = 16;
    offset         = (RANDOM_MASK(0x1FF) - 0x100) << 8;
    setVector(&record->head, SELF(PartyMember)->pos.x.fixed + offset + offset, SELF(PartyMember)->pos.y.fixed + 0x20000,
              SELF(PartyMember)->pos.z.fixed);
    setVector(&record->tail, SELF(PartyMember)->pos.x.fixed + offset, SELF(PartyMember)->pos.y.fixed,
              SELF(PartyMember)->pos.z.fixed);
    record->head_color.r = RANDOM_MASK(1) << 7;
    record->head_color.g = RANDOM_MASK(1) << 7;
    record->head_color.b = RANDOM_MASK(1) << 7;
    setVector(&record->velocity, offset >> 1, 0x10000, 0);
    record->tail_color.r = 0;
    record->tail_color.g = 0;
    record->tail_color.b = 0;
}

/* func_801EF118 */
MATCH static u8 BMagic_UtmostAttackDrawStreaks(void) {
    BMagicStreakSegment* record;
    u8                   i;
    u8                   drawn;

    drawn = 0;
    GFX_ADD_LAYER_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS,
                            GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x2C0, 0x100) & HALF_MASK);
    func_801AFE18();
    for (record = g_BMagicUtmostAttackStreaks, i = 0; i < 128; record++, i++) {
        if (record->active != 0) {
            BMagic_UtmostAttackDrawStreak(record);
            drawn = 1;
            record->head.vx += record->velocity.vx;
            record->head.vy += record->velocity.vy;
            record->head.vz += record->velocity.vz;
            record->tail.vx += record->velocity.vx;
            record->tail.vy += record->velocity.vy;
            record->tail.vz += record->velocity.vz;
            if (--record->life == 0) {
                record->active = 0;
            }
        }
    }
    return drawn;
}

/* func_801EF258 */
MATCH static void BMagic_UtmostAttackSpawnStreaks(void) {
    BMagicStreakSegment* record;
    u8                   i;

    for (i = 0; i < 8; i++) {
        record = BMagic_UtmostAttackAllocStreak();
        if (record != NULL) {
            BMagic_UtmostAttackInitStreak(record);
        }
    }
}
