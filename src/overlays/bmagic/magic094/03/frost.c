/* magic094: one source file; the bytes show no boundary inside this image. */
#include "magic094_03.h"

#define BMAGIC_FROST_RING_TASK_MODE_COUNT 4

static void BMagic_FrostRingSetMatrix(void);
static void BMagic_FrostRingDraw(void);
/* func_801EF710 */
static void BMagic_FrostDrawStarburst(void);

static PORT(const) Callback s_BMagicFrostRingTaskModeHandlers[BMAGIC_FROST_RING_TASK_MODE_COUNT];

static void BMagic_FrostWait(void);
static void BMagic_FrostStart(void);

/* func_801EEC04 */
MATCH static void BMagic_FrostTask(void) {
    ACTOR_RUN_MODE_HANDLER(BMagic_FrostStart, BMagic_FrostWait);
}

/* func_801EEC5C */
MATCH static void BMagic_FrostStart(void) {
    PartyMember* actor;
    u32          effect_slot;

    actor                                     = g_Battle.selected_actor;
    SELF(PartyMember)->pos.x.fixed            = actor->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed            = actor->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed            = actor->pos.z.fixed;
    SELF(PartyMember)->screen_x.value         = actor->screen_x.value;
    SELF(PartyMember)->screen_y.value         = actor->screen_y.value - 16;
    effect_slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 21) & BYTE_MASK;
    g_BattleEffects[effect_slot].target.party = SELF(PartyMember);
    g_BattleEffects[effect_slot].facing       = actor->facing;
    g_BattleEffects[effect_slot].pos.x.fixed  = actor->pos.x.fixed;
    g_BattleEffects[effect_slot].pos.y.fixed  = actor->pos.y.fixed;
    g_BattleEffects[effect_slot].pos.z.fixed  = actor->pos.z.fixed;
    SELF(PartyMember)->param.timer            = 0;
    SELF(PartyMember)->header.mode++;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Copies the selected actor's unk_2E and unk_30 - 0x10; at unk_0B 0xFF releases the target and plays. */
/* func_801EED60 */
MATCH static void BMagic_FrostWait(void) {
    u32          slot;
    u8*          selector;
    PartyMember* battler;

    SELF(PartyMember)->screen_x.value = g_BattleSelectedActor->screen_x.value;
    SELF(PartyMember)->screen_y.value = g_BattleSelectedActor->screen_y.value - 0x10;
    if (SELF(PartyMember)->param.timer == 0xFF) {
        BMAGIC_RELEASE_TARGET_AND_PLAY();
    }
}

/* func_801EEE4C */
MATCH static void BMagic_FrostRingTask(void) {
    SYS_DISPATCH_BYTE(s_BMagicFrostRingTaskModeHandlers, SELF(PartyMember)->header.mode);
    if (g_BattleEffectBattler->param.timer != 0xFF) {
        BMagic_FrostRingSetMatrix();
        BMagic_FrostRingDraw();
        BMagic_FrostDrawStarburst();
        PopMatrix();
    }
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801EEF1C */
MATCH static void BMagic_FrostRingHit(void) {
    Battle_ApplyDamageFlags(g_Battle.target_selector, 32);
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 0;
    SELF(PartyMember)->header.mode++;
}

/* func_801EEF7C */
MATCH static void BMagic_FrostRingGrow(void) {
    u32          slot;
    u8           step;
    PartyMember* battler;

    SELF(PartyMember)->timer++;
    step                         = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = step;
    if (step == 0x10) {
        slot = LOBU(g_Battle.target_selector);
        if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
            battler = &g_Game.members[slot];
        } else {
            battler = (PartyMember*)&ENEMY_COMBATANT(slot);
        }
        GFX_PaletteFreeFadeTarget(battler);
        GFX_PaletteAllocFade(battler, 6, 4, 8, 0);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF078 */
MATCH static void BMagic_FrostRingSpin(void) {
    u8 timer;
    u8 count;

    timer = SELF(PartyMember)->timer;
    if (timer < 16U) {
        SELF(PartyMember)->timer = timer + 1;
    }
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x10) {
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF0FC */
MATCH static void BMagic_FrostRingFade(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x20) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* Draws the effect's six rings of Gouraud triangles. */
/* func_801EF14C */
MATCH static void BMagic_FrostRingDraw(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      half_step;
    s32      angle;
    s32      i;
    s32      ring;
    s32      tpage;
    s32      x;
    s32      y;
    s32      depth_step;

    for (ring = 0; ring < 6; ring++) {
        switch (SELF(PartyMember)->header.mode) {
            case 1:
            default:
                SPAD_WORDS[0] = (ring + 1) * 16;
                SPAD_WORDS[1] = ((ring + 1) << 2) * SELF(PartyMember)->arg.count;
                depth_step    = ((ring ^ 7) + 1) * 5;
                SPAD_WORDS[2] = -(depth_step * SELF(PartyMember)->arg.count);
                break;
            case 2:
                SPAD_WORDS[0] = (ring + 1) * 16;
                SPAD_WORDS[1] = (ring + 1) * 64;
                SPAD_WORDS[2] = -(((ring ^ 7) + 1) * 5 << 4);
                break;
            case 3:
                SPAD_WORDS[0] = (ring + 1) * 16;
                SPAD_WORDS[1] = (ring + 1) * 64 - SELF(PartyMember)->arg.count;
                SPAD_WORDS[2] = (SELF(PartyMember)->arg.count << 1) - (((ring ^ 7) + 1) * 5 << 4);
                break;
        }
        g_ScratchPadVectors[2].vx = FIXED_MUL(rcos(0), SPAD_WORDS[0]);
        g_ScratchPadVectors[2].vy = FIXED_MUL(rsin(0), SPAD_WORDS[0]);
        g_ScratchPadVectors[2].vz = 0;
        for (i = 1, half_step = 1; i < 9; i++) {
            angle                     = half_step << 8;
            g_ScratchPadVectors[0].vx = FIXED_MUL(rcos(angle), SPAD_WORDS[1]);
            g_ScratchPadVectors[0].vy = FIXED_MUL(rsin(angle), SPAD_WORDS[1]);
            g_ScratchPadVectors[1].vz = 0;
            g_ScratchPadVectors[0].vz = SPAD_WORDS[2];
            g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
            g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
            angle                     = i << 9;
            g_ScratchPadVectors[2].vx = FIXED_MUL(rcos(angle), SPAD_WORDS[0]);
            g_ScratchPadVectors[2].vy = FIXED_MUL(rsin(angle), SPAD_WORDS[0]);
            g_ScratchPadVectors[2].vz = 0;
            x                         = (g_ScratchPadVectors[2].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y                         = (TO_COORD(g_ScratchPadVectors[2].vy) >> 7) + SELF(PartyMember)->pos.y.fixed;
            tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));
            prim = GFX_CURSOR(POLY_G3);
            SetPolyG3(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            if (SELF(PartyMember)->header.mode == 3) {
                SPAD_WORDS[3] = (ring + 1) * 16;
                SPAD_WORDS[3] = SPAD_WORDS[3] - (SPAD_WORDS[3] / 16) * (SELF(PartyMember)->arg.count >> 1);
                if (SPAD_WORDS[3] < 0) {
                    SPAD_WORDS[3] = 1;
                }
                setRGB0(prim, 1, 1, 1);
                setRGB1(prim, SPAD_WORDS[3], SPAD_WORDS[3], 0xC1 - SELF(PartyMember)->arg.count * 6);
                setRGB2(prim, prim->r1, prim->g1, prim->b1);
            } else {
                SPAD_WORDS[3] = (ring + 1) * 16;
                setRGB0(prim, 1, 1, 1);
                setRGB1(prim, SPAD_WORDS[3], SPAD_WORDS[3], 0xC0);
                setRGB2(prim, SPAD_WORDS[3], SPAD_WORDS[3], 0xC0);
            }
            RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                          (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
            Area_CellAddPrim(x, y, 2, sizeof(POLY_G3));
            half_step += 2;
        }
    }
}

/* func_801EF654 */
MATCH static void BMagic_FrostRingSetMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, 0, 0, SELF(PartyMember)->timer << 4);
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801EF710 */
MATCH static void BMagic_FrostDrawStarburst(void) {
    POLY_G3* prim;
    s32      tpage;
    s32      i;
    s32      angle;
    s32      next;

    switch (SELF(PartyMember)->header.mode) {
        /* FAKE: retail compare tree needs a third case below 2 on the default body; the bytes do not say which mode. */
        case 1:
        default:
            SPAD_WORDS[0] = SELF(PartyMember)->arg.count * 3 + 16;
            break;
        case 2:
            SPAD_WORDS[0] = 64;
            break;
        case 3:
            SPAD_WORDS[0] = 64 - SELF(PartyMember)->arg.count * 2;
            break;
    }
    i = 0;
    do {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, g_BattleEffectBattler->screen_x.value, g_BattleEffectBattler->screen_y.value);
        angle    = i << 7;
        prim->x1 = g_BattleEffectBattler->screen_x.value + FIXED_MUL(rsin(angle), SPAD_WORDS[0]);
        prim->y1 = g_BattleEffectBattler->screen_y.value + FIXED_MUL(rcos(angle), SPAD_WORDS[0]);
        next     = (i + 1) << 7;
        prim->x2 = g_BattleEffectBattler->screen_x.value + FIXED_MUL(rsin(next), SPAD_WORDS[0]);
        prim->y2 = g_BattleEffectBattler->screen_y.value + FIXED_MUL(rcos(next), SPAD_WORDS[0]);
        setRGB0(prim, 0x20, 0x20, 0xC0);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
        i++;
    } while (i < 32);
}

/* D_801EF988 */
static PORT(const) Callback s_BMagicFrostRingTaskModeHandlers[BMAGIC_FROST_RING_TASK_MODE_COUNT] = {
    BMagic_FrostRingHit, BMagic_FrostRingGrow, BMagic_FrostRingSpin, BMagic_FrostRingFade};
