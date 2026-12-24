#include "magic095_03.h"

#define BMAGIC_ICEBLAST_SHARD_MODE_COUNT 2
#define BMAGIC_MAGIC095_MODE_COUNT       5
#define BMAGIC_ICEBLAST_HEADER_BYTES     40

static PORT(const) Callback s_BMagicIceblastShardModeHandlers[BMAGIC_ICEBLAST_SHARD_MODE_COUNT];
static void BMagic_IceblastDrawDisc(void);
static void BMagic_IceblastDrawSpires(void);
static void BMagic_IceblastDrawSpiresInner(void);
static void BMagic_IceblastIceShardDraw(void);

/* func_801EEC18 */
MATCH static void BMagic_IceblastTask(void) {
    Callback handlers[BMAGIC_MAGIC095_MODE_COUNT];

    memcpy(handlers, g_BMagicIceblastModeHandlers, sizeof(handlers));
    Effect_SetActorMatrix();
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.mode);
    PopMatrix();
}

/* func_801EEC9C */
MATCH void BMagic_IceblastStart(void) {
    PartyMember* actor;
    s8*          jitter;
    u8           slot;
    u32          i;

    actor                             = g_Battle.selected_actor;
    SELF(PartyMember)->screen_x.value = actor->screen_x.value;
    SELF(PartyMember)->screen_y.value = actor->screen_y.value;
    COORD3_COPY(SELF(PartyMember)->pos, actor->pos);
    jitter = g_BMagicIceblastVertexJitter;
    do {
        if RANDOM_MASK (1) {
            *jitter = -RANDOM_MASK(0xF);
        } else {
            *jitter = RANDOM_MASK(0xF);
        }
        jitter++;
    } while (jitter < &g_BMagicIceblastVertexJitter[56]);
    for (i = 0; i < 12; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 23);
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].facing       = actor->facing;
        COORD3_COPY(g_BattleEffects[slot].pos, SELF(PartyMember)->pos);
        g_BattleEffects[slot].arg.count   = 48 - i * 4;
        g_BattleEffects[slot].param.timer = i;
        g_BattleEffects[slot].timer       = 0;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEE60 */
MATCH void BMagic_IceblastChill(void) {
    u32          slot;
    PartyMember* battler;
    s32          timer;

    BMagic_IceblastDrawDisc();
    if (SELF(PartyMember)->timer == 12) {
        slot = LOBU(g_Battle.target_selector);
        if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
            battler = &g_Game.members[slot];
        } else {
            battler = (PartyMember*)&ENEMY_COMBATANT(slot);
        }
        GFX_PaletteFreeFadeTarget(battler);
        GFX_PaletteAllocFade(battler, 6, 4, 8, 0);
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x200);
    }
    timer                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer;
    if ((timer & BYTE_MASK) == 16) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEF64 */
MATCH void BMagic_IceblastRise(void) {
    u8 counter;

    BMagic_IceblastDrawSpires();
    BMagic_IceblastDrawSpiresInner();
    BMagic_IceblastDrawDisc();
    counter                      = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = counter;
    if ((counter & BYTE_MASK) == 0x40) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
        SELF(PartyMember)->arg.count = 0x30;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEFFC */
MATCH void BMagic_IceblastSink(void) {
    u8 timer;

    BMagic_IceblastDrawSpires();
    BMagic_IceblastDrawSpiresInner();
    BMagic_IceblastDrawDisc();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* func_801EF070 */
MATCH void BMagic_IceblastEnd(void) {
    u8           timer;
    u32          slot;
    u8*          selector;
    PartyMember* battler;

    BMagic_IceblastDrawDisc();
    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 0) {
        BMAGIC_RELEASE_TARGET_AND_PLAY();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* Draws a six-row ring of semi-transparent gouraud line quads around the effect, eight steps per turn. */
/* func_801EF1FC */
MATCH static void BMagic_IceblastDrawSpires(void) {
    LINE_G4* prim;
    s32      depth;
    s32      flag;
    s32      row;
    s32      i;
    s32      x;
    s32      y;
    s32      tpage;
    s32      fade;

    for (row = 0; row < 6; row++) {
        g_ScratchPad.cells.words[1] = 0x100 - row * 41;
        g_ScratchPad.cells.words[0] = g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[row * 8];
        g_ScratchPadVectors[0].vx   = FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vy   = FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vz   = -(g_BMagicIceblastVertexJitter[row * 8] + row * 72);
        g_ScratchPad.cells.words[1] = 0x100 - (row + 1) * 41;
        g_ScratchPad.cells.words[0] = g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[row * 8 + 8];
        g_ScratchPadVectors[1].vx   = FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[1].vy   = FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[1].vz   = -((row + 1) * 72 + g_BMagicIceblastVertexJitter[row * 8 + 8]);
        if (row == 5) {
            g_ScratchPadVectors[1].vy = 0;
            g_ScratchPadVectors[1].vx = 0;
        }
        for (i = 1; i < 9; i++) {
            g_ScratchPadVectors[2].vx   = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[2].vy   = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[2].vz   = g_ScratchPadVectors[1].vz;
            g_ScratchPadVectors[3].vx   = g_ScratchPadVectors[0].vx;
            g_ScratchPadVectors[3].vy   = g_ScratchPadVectors[0].vy;
            g_ScratchPadVectors[3].vz   = g_ScratchPadVectors[0].vz;
            g_ScratchPad.cells.words[1] = 0x100 - row * 41;
            g_ScratchPad.cells.words[0] = g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[row * 8 + (i & 7)];
            setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.words[0]),
                      FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.words[0]),
                      -(g_BMagicIceblastVertexJitter[row * 8 + (i & 7)] + row * 72));
            g_ScratchPad.cells.words[1] = 0x100 - (row + 1) * 41;
            g_ScratchPad.cells.words[0] =
                g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[(row + 1) * 8 + (i & 7)];
            setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.words[0]),
                      FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.words[0]),
                      -(g_BMagicIceblastVertexJitter[(row + 1) * 8 + (i & 7)] + (row + 1) * 72));
            if (row == 5) {
                g_ScratchPadVectors[1].vy = 0;
                g_ScratchPadVectors[1].vx = 0;
            }
            x     = (g_ScratchPadVectors[0].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y     = (g_ScratchPadVectors[0].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
            prim = GFX_CURSOR(LINE_G4);
            SetLineG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            fade = SELF(PartyMember)->arg.count - row * 7;
            if (fade > 0) {
                g_ScratchPad.cells.words[2] = fade * 6;
                if (g_ScratchPad.cells.words[2] > 0x30) {
                    g_ScratchPad.cells.words[2] = 0x30;
                }
                if (i & 1) {
                    setRGB0(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2],
                            g_ScratchPad.cells.words[2]);
                    setRGB1(prim, 1, 1, 1);
                    setRGB2(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2],
                            g_ScratchPad.cells.words[2]);
                    setRGB3(prim, 1, 1, 1);
                } else {
                    setRGB0(prim, 1, 1, 1);
                    setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2],
                            g_ScratchPad.cells.words[2]);
                    setRGB2(prim, 1, 1, 1);
                    setRGB3(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2],
                            g_ScratchPad.cells.words[2]);
                }
                Area_CellAddPrim(x, y, 0, sizeof(LINE_G4));
            }
        }
    }
}

/* Draws the same six-row ring as BMagic_IceblastDrawSpires with semi-transparent gouraud quads. */
/* func_801EF804 */
MATCH static void BMagic_IceblastDrawSpiresInner(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      row;
    s32      i;
    s32      x;
    s32      y;
    s32      tpage;
    s32      fade;

    for (row = 0; row < 6; row++) {
        g_ScratchPad.cells.words[1] = 0x100 - row * 41;
        g_ScratchPad.cells.words[0] = g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[row * 8];
        g_ScratchPadVectors[0].vx   = FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vy   = FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vz   = -(g_BMagicIceblastVertexJitter[row * 8] + row * 72);
        g_ScratchPad.cells.words[1] = 0x100 - (row + 1) * 41;
        g_ScratchPad.cells.words[0] = g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[row * 8 + 8];
        g_ScratchPadVectors[1].vx   = FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[1].vy   = FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[1].vz   = -((row + 1) * 72 + g_BMagicIceblastVertexJitter[row * 8 + 8]);
        if (row == 5) {
            g_ScratchPadVectors[1].vy = 0;
            g_ScratchPadVectors[1].vx = 0;
        }
        for (i = 1; i < 9; i++) {
            g_ScratchPadVectors[2].vx   = g_ScratchPadVectors[0].vx;
            g_ScratchPadVectors[2].vy   = g_ScratchPadVectors[0].vy;
            g_ScratchPadVectors[2].vz   = g_ScratchPadVectors[0].vz;
            g_ScratchPadVectors[3].vx   = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[3].vy   = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[3].vz   = g_ScratchPadVectors[1].vz;
            g_ScratchPad.cells.words[1] = 0x100 - row * 41;
            g_ScratchPad.cells.words[0] = g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[row * 8 + (i & 7)];
            setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.words[0]),
                      FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.words[0]),
                      -(g_BMagicIceblastVertexJitter[row * 8 + (i & 7)] + row * 72));
            g_ScratchPad.cells.words[1] = 0x100 - (row + 1) * 41;
            g_ScratchPad.cells.words[0] =
                g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[(row + 1) * 8 + (i & 7)];
            setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.words[0]),
                      FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.words[0]),
                      -(g_BMagicIceblastVertexJitter[(row + 1) * 8 + (i & 7)] + (row + 1) * 72));
            if (row == 5) {
                g_ScratchPadVectors[1].vy = 0;
                g_ScratchPadVectors[1].vx = 0;
            }
            x     = (g_ScratchPadVectors[0].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y     = (g_ScratchPadVectors[0].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            fade = SELF(PartyMember)->arg.count - row * 8;
            if (fade > 0) {
                g_ScratchPad.cells.words[2] = fade;
                if (fade < 5) {
                    g_ScratchPad.cells.words[2] = fade * 48;
                    if (g_ScratchPad.cells.words[2] > 0xC0) {
                        g_ScratchPad.cells.words[2] = 0xC0;
                    }
                    setRGB0(prim, 1, 1, g_ScratchPad.cells.words[2]);
                    setRGB1(prim, 1, 1, 1);
                    setRGB2(prim, 1, 1, g_ScratchPad.cells.words[2]);
                    setRGB3(prim, 1, 1, 1);
                } else {
                    g_ScratchPad.cells.words[2] = (fade - 4) * 48;
                    if (g_ScratchPad.cells.words[2] > 0xC0) {
                        g_ScratchPad.cells.words[2] = 0xC0;
                    }
                    setRGB0(prim, 1, 1, 0xC0);
                    setRGB1(prim, 1, 1, g_ScratchPad.cells.words[2]);
                    setRGB2(prim, 1, 1, 0xC0);
                    setRGB3(prim, 1, 1, g_ScratchPad.cells.words[2]);
                }
                Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
            }
        }
    }
}

/* func_801EFDDC */
MATCH static void BMagic_IceblastDrawDisc(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;

    g_ScratchPad.cells.words[0] = 0x1C0;
    g_ScratchPadVectors[2].vx   = FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]);
    g_ScratchPadVectors[2].vy   = FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]);
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[0].vz = 0;
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[2].vz = 0;
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim                        = GFX_BeginPolyG3(1);
        g_ScratchPad.cells.words[2] = SELF(PartyMember)->timer * 8;
        setRGB0(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* func_801F0018 */
MATCH void BMagic_IceblastShardUpdate(void) {
    Effect_SetActorMatrix();
    s_BMagicIceblastShardModeHandlers[SELF(PartyMember)->header.mode]();
    PopMatrix();
}

/* func_801F0070 */
MATCH static void BMagic_IceblastShardWait(void) {
    u8 counter;

    if (g_BattleEffectBattler->header.mode == 3) {
        counter                      = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = counter;
        if (!(counter & BYTE_MASK)) {
            SELF(PartyMember)->header.mode += 1;
        }
    }
}

/* func_801F00D8 */
MATCH static void BMagic_IceblastIceShardRun(void) {
    u8 count;

    BMagic_IceblastIceShardDraw();
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x20) {
        Effect_Reset();
    }
}

/* Draws 32 semi-transparent flat triangles on a ring around the effect, one per 1/32 turn. */
/* func_801F012C */
MATCH static void BMagic_IceblastIceShardDraw(void) {
    POLY_F3* prim;
    SVECTOR  center;
    s32      depth;
    s32      flag;
    s32      i;
    s32      row;
    s32      x;
    s32      y;
    s32      tpage;
    s16      z;

    row = SELF(PartyMember)->param.timer >> 1;
    for (i = 1; i < 33; i++) {
        g_ScratchPad.cells.words[1] = 0x100 - row * 41;
        g_ScratchPad.cells.words[0] = g_ScratchPad.cells.words[1] + g_BMagicIceblastVertexJitter[row * 8 + (i / 8 & 7)];
        if (SELF(PartyMember)->timer != 0) {
            g_ScratchPad.cells.words[0] += SELF(PartyMember)->timer * 4;
        } else {
            g_ScratchPad.cells.words[0] += SELF(PartyMember)->arg.count * 4;
        }
        setVector(&center, FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.words[0]),
                  FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.words[0]),
                  -(g_BMagicIceblastVertexJitter[row * 8 + (i / 8 & 7)] + row * 72));
        if (SELF(PartyMember)->param.timer & 1) {
            center.vz -= 0x24;
        }
        center.vx += g_BMagicIceblastVertexJitter[i + row];
        center.vy += g_BMagicIceblastVertexJitter[i + row];
        center.vz += g_BMagicIceblastVertexJitter[i + row];
        x     = (center.vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y     = (center.vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_F3);
        SetPolyF3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.words[0] = 0x21 - SELF(PartyMember)->arg.count;
        g_ScratchPadVectors[0].vx   = center.vx + FIXED_MUL(rsin(((SELF(PartyMember)->arg.count + 0x10) & 0x3F) << 6),
                                                            g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vy   = center.vy + FIXED_MUL(rcos(((SELF(PartyMember)->arg.count + 0x10) & 0x3F) << 6),
                                                            g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[1].vx   = center.vx + FIXED_MUL(rsin(((SELF(PartyMember)->arg.count + 0x28) & 0x3F) << 6),
                                                            g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[1].vy   = center.vy + FIXED_MUL(rcos(((SELF(PartyMember)->arg.count + 0x28) & 0x3F) << 6),
                                                            g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[2].vx   = center.vx + FIXED_MUL(rsin(((SELF(PartyMember)->arg.count + 0x31) & 0x3F) << 6),
                                                            g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[2].vy   = center.vy + FIXED_MUL(rcos(((SELF(PartyMember)->arg.count + 0x31) & 0x3F) << 6),
                                                            g_ScratchPad.cells.words[0]);
        z                           = center.vz + SELF(PartyMember)->arg.count * 4;
        g_ScratchPadVectors[2].vz   = z;
        g_ScratchPadVectors[1].vz   = z;
        g_ScratchPadVectors[0].vz   = z;
        if (z > 0) {
            g_ScratchPadVectors[2].vz = 0;
            g_ScratchPadVectors[1].vz = 0;
            g_ScratchPadVectors[0].vz = 0;
            if (SELF(PartyMember)->timer == 0) {
                SELF(PartyMember)->timer = SELF(PartyMember)->arg.count;
            }
        }
        setRGB0(prim, 0x40, 0x40, RANDOM_MASK(0x7F) + 0x40);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_F3));
    }
}

u8 D_801F062C[BMAGIC_ICEBLAST_HEADER_BYTES] ALIGNED(4) = {0x18, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x18, 0x0C, 0x00, 0x00,
                                                          0x00, 0x00, 0x18, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                          0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                          0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10};

/* D_801F0654 */
static PORT(const) Callback s_BMagicIceblastShardModeHandlers[BMAGIC_ICEBLAST_SHARD_MODE_COUNT] = {
    BMagic_IceblastShardWait, BMagic_IceblastIceShardRun};

/* D_801F065C */
s8 g_BMagicIceblastVertexJitter[BMAGIC_ICEBLAST_VERTEX_JITTER_COUNT] = {0};
