#include "magic060_00.h"
#include "platform/seams.h"
#include "hooks/viewport.h"

#define BMAGIC_IDENTIFY_DIM_STEP_COUNT    4
#define BMAGIC_IDENTIFY_SQUARE_STEP_COUNT 4

static void BMagic_IdentifyRoll(void);
static void BMagic_IdentifyDrawPartyName(void);
static bool BMagic_IdentifyIsTargetMarked(void);
static void BMagic_IdentifyMarkTarget(void);
static void BMagic_IdentifyDrawEnemyStats(void);
static void BMagic_IdentifyDrawText(u8* text, s32 x, s32 y);
static void BMagic_IdentifyDrawCaption(u8* text, s32 x, s32 y);
static void BMagic_IdentifyDrawName(u8* text, s32 x, s32 y);
static void BMagic_IdentifyDrawNumber(s32 value, s32 x, s32 y);
static PORT(const) Callback s_BMagicIdentifyDimStepHandlers[BMAGIC_IDENTIFY_DIM_STEP_COUNT];
static PORT(const) Callback s_BMagicIdentifySquareStepHandlers[BMAGIC_IDENTIFY_SQUARE_STEP_COUNT];

/* func_801EF470 */
static void BMagic_IdentifyDrawDrop(u8 item_id, u8 category, s32 y);

/* func_801EEC34 */
MATCH static void BMagic_IdentifyTask(void) {
    BMagicIdentifyStepHandlers handlers;

    handlers = g_BMagicIdentifyStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* func_801EECA4 */
MATCH void BMagic_IdentifyStart(void) {
    PartyMember* work;
    PartyMember* work2;
    u32          slot;

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 18) & BYTE_MASK;
    work                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].target.party = work;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 18) & BYTE_MASK;
    work2                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].target.party = work2;
    BMagic_IdentifyRoll();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EED68 */
MATCH void BMagic_IdentifyWaitOpen(void) {
    u32          slot;
    PartyMember* work;

    if (SELF(PartyMember)->param.timer == 2) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 18) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 2;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->arg.count       = 0x10;
        SELF(PartyMember)->header.mode     = SELF(PartyMember)->header.mode + 1;
    }
}

/* func_801EEE00 */
MATCH void BMagic_IdentifyShowTimed(void) {
    u8 timer;

    if (g_Battle.target_selector < 3U) {
        BMagic_IdentifyDrawPartyName();
    } else {
        BMagic_IdentifyDrawEnemyStats();
    }
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEE84 */
MATCH void BMagic_IdentifyShowUntilInput(void) {
    if (g_Battle.target_selector < 3) {
        BMagic_IdentifyDrawPartyName();
    } else {
        BMagic_IdentifyDrawEnemyStats();
    }
    if (g_PadStates[0].pressed != 0) {
        SELF(PartyMember)->param.timer = 131;
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EEF04 */
MATCH void BMagic_IdentifyEnd(void) {
    u16* flags;

    if (SELF(PartyMember)->param.timer == 128) {
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
        Effect_Reset();
    }
}

/* func_801EEF50 */
MATCH static void BMagic_IdentifyRoll(void) {
    s32 value;
    s32 threshold;
    u8  identified;

    Seam_GuardIdentifyTarget(g_Battle.target_selector, BATTLE_PARTY_CHARACTERS_COUNT, COMBATANT_COUNT,
                             &SELF(PartyMember)->pick.vars);

    value     = g_Game.members[g_Battle.active_battler].chr.level - ENEMY_COMBATANT(g_Battle.target_selector).level;
    threshold = 16;
    if (value < 15) {
        threshold = 14;
    }
    if (value < 10) {
        threshold = 12;
    }
    if (value < 5) {
        threshold = 10;
    }
    if (value < 0) {
        threshold = 8;
    }
    if (value < -5) {
        threshold = 6;
    }
    if (value < -10) {
        threshold = 4;
    }
    if (value < -15) {
        threshold = 2;
    }
    value      = threshold > RANDOM_MASK(0xF);
    identified = BMagic_IdentifyIsTargetMarked();
    if (identified != 0) {
        SELF(PartyMember)->pick.vars = 1;
    } else if (value != 0 && ENEMY_COMBATANT(g_Battle.target_selector).identified != 0) {
        BMagic_IdentifyMarkTarget();
        SELF(PartyMember)->pick.vars = 1;
    } else {
        SELF(PartyMember)->pick.vars = 0;
    }
}

/* Sets the bit of the targeted enemy's id in g_IdentifiedEnemies. */
/* func_801EF0B8 */
MATCH static void BMagic_IdentifyMarkTarget(void) {
    u8 id;

    id = ENEMY_COMBATANT(g_Battle.target_selector).enemy_id.byte.type;
    BIT_ARRAY_SET(g_SaveData.identified_enemies, id);
}

/* Whether the bit of the targeted enemy's id is set in g_IdentifiedEnemies. */
/* func_801EF118 */
MATCH static bool BMagic_IdentifyIsTargetMarked(void) {
    u8 id;

    id = ENEMY_COMBATANT(g_Battle.target_selector).enemy_id.byte.type;
    return BIT_ARRAY_TEST(g_SaveData.identified_enemies, id) != 0;
}

/* func_801EF174 */
MATCH static void BMagic_IdentifyDrawPartyName(void) {
    u8 id;

    /* kept: retail reloads the target row at each access; a PartyMember* local changes the bytes. */
    id = g_Game.members[g_Battle.target_selector].chr.character_id;
    g_Game.members[g_Battle.target_selector].chr.character_id = CHAR_ID_RYU_YOUNG;
    BMagic_IdentifyDrawText(g_Game.members[g_Battle.target_selector].chr.name, 112, 48);
    g_Game.members[g_Battle.target_selector].chr.character_id = id;
    BMagic_IdentifyDrawCaption(g_BMagicIdentifyWeakText, 90, 68);
    BMagic_IdentifyDrawCaption(g_BMagicIdentifyPointText, 128, 68);
    BMagic_IdentifyDrawText(g_BMagicIdentifyMaskBar, 112, 80);
    BMagic_IdentifyDrawText(g_BMagicIdentifyMaskGlyph, 156, 100);
    BMagic_IdentifyDrawText(g_BMagicIdentifyExpText, 176, 100);
    BMagic_IdentifyDrawText(g_BMagicIdentifyMaskGlyph, 156, 120);
    BMagic_IdentifyDrawText(g_BMagicIdentifyZennyText, 176, 120);
    BMagic_IdentifyDrawCaption(g_BMagicIdentifyItemText, 90, 138);
    BMagic_IdentifyDrawText(g_BMagicIdentifyMaskBar, 112, 152);
    BMagic_IdentifyDrawText(g_BMagicIdentifyMaskBar, 112, 172);
}

/* func_801EF2DC */
MATCH static void BMagic_IdentifyDrawEnemyStats(void) {
    u8 slot;

    slot = g_Battle.target_selector - BATTLE_PARTY_CHARACTERS_COUNT;
    if (g_BattleEnemyBattlers[slot].identified != 0) {
        BMagic_IdentifyDrawName(g_BattleEnemyBattlers[slot].name, 112, 48);
        BMagic_IdentifyDrawNumber(g_BattleEnemyBattlers[slot].exp, 112, 100);
        BMagic_IdentifyDrawText(g_BMagicIdentifyExpText, 176, 100);
        BMagic_IdentifyDrawNumber(g_BattleEnemyBattlers[slot].zenny, 112, 120);
    } else {
        BMagic_IdentifyDrawName(g_BattleEnemyBattlers[slot].name, 112, 48);
        BMagic_IdentifyDrawText(g_BMagicIdentifyMaskGlyph, 156, 100);
        BMagic_IdentifyDrawText(g_BMagicIdentifyExpText, 176, 100);
        BMagic_IdentifyDrawText(g_BMagicIdentifyMaskGlyph, 156, 120);
    }
    BMagic_IdentifyDrawText(g_BMagicIdentifyZennyText, 176, 120);
    BMagic_IdentifyDrawCaption(g_BMagicIdentifyItemText, 90, 138);
    BMagic_IdentifyDrawDrop(g_BattleEnemyBattlers[slot].drops[0].item & BYTE_MASK,
                            g_BattleEnemyBattlers[slot].drops[0].item >> 8, 152);
    BMagic_IdentifyDrawDrop(g_BattleEnemyBattlers[slot].drops[1].item & BYTE_MASK,
                            g_BattleEnemyBattlers[slot].drops[1].item >> 8, 172);
}

/* func_801EF470 */
MATCH static void BMagic_IdentifyDrawDrop(u8 item_id, u8 category, s32 y) {
    /* FAKE: the record pointer must stay in s0 through the switch; an unpinned local scales the table index in v1, and the best pure-C body differs in 11 instructions at the same 0x120-byte size. */
    FAKE_REG(u8*, record, "s0");

    if (SELF(PartyMember)->pick.vars != 0) {
        switch (category) {
            case ITEM_CATEGORY_ITEM:
            default:
                record = (u8*)&g_Items[item_id];
                break;
            case ITEM_CATEGORY_WEAPON:
                record = (u8*)&g_Weapons[item_id];
                break;
            case ITEM_CATEGORY_ARMOR:
                record = (u8*)&g_Armors[item_id];
                break;
            case ITEM_CATEGORY_ACCESSORY:
                record = (u8*)&g_Accessories[item_id];
                break;
        }
        UI_TextDraw(112, (s16)y, UI_TEXT_NORMAL, Game_ReadCommand(record) & BYTE_MASK, record);
    } else {
        BMagic_IdentifyDrawText(g_BMagicIdentifyMaskBar, 112, (s16)y);
    }
}

/* func_801EF590 */
MATCH static void BMagic_IdentifyDrawText(u8* text, s32 x, s32 y) {
    POLY_FT4* prim;
    s32       mode;
    s32       x1;
    s32       y1;
    s32       i;
    s32       code;
    s16       u;
    s16       v;

    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, mode);
    if (*text == 0) {
        return;
    }
    i  = 0;
    y1 = y + 0xC;
    while (*text != 0 && i < 12) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        x1 = x + 8;
        setXY4(prim, x, y, x1, y, x, y1, x1, y1);
        PSX_SET_NEUTRAL_RGB(prim);
        setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
        setClut(prim, 0, 0x1E0);
        code = *text - 0x30;
        u    = (code % 31) * 8;
        v    = (code / 31) * 12 + 0x48;
        setUV4(prim, u, v, u + 8, v, u, v + 0xC, u + 8, v + 0xC);
        if (*text != 0xFF) {
            GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
        }
        i++;
        /* The twelve-glyph mask bar has no terminator for the next loop test. */
        PORT(if (i == 12) break;)
        text++;
        x = x1;
    }
}

/* func_801EF76C */
MATCH static void BMagic_IdentifyDrawCaption(u8* text, s32 x, s32 y) {
    POLY_FT4* prim;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 0x140, 0x100));
    while (*text != 0) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        setXYWH(prim, x, y, 8, 8);
        PSX_SET_NEUTRAL_RGB(prim);
        setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
        setClut(prim, 0, 0x1E0);
        setUV4(prim, (*text - 0x40) * 8, 8, (*text - 0x40) * 8 + 8, 8, (*text - 0x40) * 8, 16, (*text - 0x40) * 8 + 8,
               16);
        if (*text != 0xFF) {
            GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
        }
        text++;
        x += 8;
    }
}

/* func_801EF924 */
MATCH static void BMagic_IdentifyDrawName(u8* text, s32 x, s32 y) {
    POLY_FT4* prim;
    s32       mode;
    s32       x1;
    s32       y1;
    s32       i;
    s32       code;
    s16       u;
    s16       v;

    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, mode);
    if (*text == 0) {
        return;
    }
    i  = 0;
    y1 = y + 0xC;
    while (*text != 0 && i < 8) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        x1 = x + 8;
        setXY4(prim, x, y, x1, y, x, y1, x1, y1);
        PSX_SET_NEUTRAL_RGB(prim);
        setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
        setClut(prim, 0, 0x1E0);
        code = *text - 0x30;
        u    = (code % 31) * 8;
        v    = (code / 31) * 12 + 0x48;
        setUV4(prim, u, v, u + 8, v, u, v + 0xC, u + 8, v + 0xC);
        if (*text != 0xFF) {
            GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
        }
        i++;
        text++;
        x = x1;
    }
}

/* Draws a five-digit number as 12x12 glyphs, leading zeros hidden. */
/* func_801EFB00 */
MATCH static void BMagic_IdentifyDrawNumber(s32 value, s32 x, s32 y) {
    POLY_FT4* prim;
    u16       digit;
    u32       scale;
    s32       i;
    s32       mode;
    s32       started;

    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, mode);
    started = 0;
    scale   = 10000;
    for (i = 0; i < 5; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        setXYWH(prim, x, y, 12, 12);
        PSX_SET_NEUTRAL_RGB(prim);
        setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
        setClut(prim, 0, 0x1E0);
        digit = (value & HALF_MASK) / (scale & HALF_MASK);
        if (digit != 0) {
            started = 1;
        }
        value -= (value & HALF_MASK) / (scale & HALF_MASK) * scale;
        scale = (scale & HALF_MASK) / 10;
        setUVWH(prim, (digit + 6) * 12, 24, 12, 12);
        if (started != 0 || (scale & HALF_MASK) == 0) {
            GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
        }
        x += 12;
    }
}

/* Draws the targeted enemy's resistance bar: one 12x12 textured segment per element. */
/* func_801EFCE8 */
MATCH static void BMagic_IdentifyDrawResistances(s32 x, s32 y) {
    POLY_FT4* prim;
    s32       selector;
    s32       i;

    selector = g_Battle.target_selector - 3;
    for (i = 0; i < 6; i++, x += 20) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        setXYWH(prim, x, y, 12, 12);
        g_ScratchPad.cells.words[1] = 0x30;
        switch (i) {
            case 0:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_FIRE] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 1:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_FROST] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 2:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_ELECTRIC] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 3:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_WIND] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 4:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_EARTH] < 2) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
            case 5:
                if (g_BattleEnemyBattlers[selector].stats.resistances[RES_INDEX_HOLY] < 4) {
                    g_ScratchPad.cells.words[1] = 0x80;
                }
                break;
        }
        setRGB0(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, 0x100);
        prim->clut  = GetClut(0, 0x1E0);
        setUVWH(prim, g_BMagicIdentifyResistanceCells[i].x, g_BMagicIdentifyResistanceCells[i].y, 12, 12);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
    }
}

/* func_801EFF44 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_IdentifyDimDraw(void);
static void BMagic_IdentifySquareDraw(void);

/* func_801EFF88 */
MATCH static void BMagic_IdentifyDimUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(s_BMagicIdentifyDimStepHandlers, BMagic_IdentifyDimDraw)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ClearTimerNextStep.inc.c"

/* func_801F0030 */
MATCH static void BMagic_IdentifyDimIn(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x10) {
        g_BattleEffectBattler->param.timer = 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0090 */
MATCH static void BMagic_IdentifyDimHold(void) {
    PartyMember* work;

    MAGIC060_ADVANCE_AT_EFFECT_PARAM(0x83);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* The shade the screen tile fades to. */
#define SCREEN_SHADE g_ScratchPad.cells.words[1]

/* func_801F012C */
MATCH static void BMagic_IdentifyDimDraw(void) {
    TILE* tile;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    tile->w      = HOOK_VIEWPORT_WIDTH();
    tile->y0     = 0;
    tile->x0     = HOOK_VIEWPORT_LEFT();
    tile->h      = SCREEN_HEIGHT;
    SCREEN_SHADE = SELF(PartyMember)->arg.count;
    setRGB0(tile, SCREEN_SHADE, SCREEN_SHADE, SCREEN_SHADE);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(TILE));
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801F0254 */
MATCH static void BMagic_IdentifySquareUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(s_BMagicIdentifySquareStepHandlers, BMagic_IdentifySquareDraw)}

/* func_801F02CC */
MATCH static void BMagic_IdentifySquareWait(void) {
    if (g_BattleEffectBattler->param.timer == 1) {
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F031C */
MATCH static void BMagic_IdentifySquareSpin(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x1E) {
        g_BattleEffectBattler->param.timer = 2;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F037C */
MATCH static void BMagic_IdentifySquareHold(void) {
    PartyMember* work;

    MAGIC060_ADVANCE_AT_EFFECT_PARAM(0x83);
}

/* func_801F03BC */
MATCH static void BMagic_IdentifyEffectEnd(void) {
    PartyMember* active;

    SELF(PartyMember)->arg.count = SELF(PartyMember)->arg.count - 2;
    if (SELF(PartyMember)->arg.count == 0) {
        active              = g_BattleEffectBattler;
        active->param.timer = active->param.timer - 1;
        Effect_Reset();
    }
}

/* Draws the turning grey square at the screen centre: four corners a quarter turn apart on a circle that grows with byte 0x09, shaded by a third of it. */
/* func_801F0428 */
MATCH static void BMagic_IdentifySquareDraw(void) {
    POLY_G4* prim;
    u8       shade;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    prim                        = GFX_BeginPolyG4(1);
    g_ScratchPad.cells.words[0] = SELF(PartyMember)->arg.count * 3 + 18;
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->arg.count + 6) & 0x1F) << 7;
    setXY0(prim, FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_WIDTH,
           FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_HEIGHT);
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->arg.count + 14) & 0x1F) << 7;
    prim->x1 = FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_WIDTH;
    prim->y1 = FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_HEIGHT;
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->arg.count + 30) & 0x1F) << 7;
    prim->x2 = FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_WIDTH;
    prim->y2 = FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_HEIGHT;
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->arg.count + 22) & 0x1F) << 7;
    prim->x3 = FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_WIDTH;
    prim->y3 = FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]) + SCREEN_HALF_HEIGHT;
    shade    = SELF(PartyMember)->arg.count / 3;
    g_ScratchPad.cells.words[1] = shade * 6;
    GFX_SET_RGB_ALL(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801F07E8 */
MATCH static void BMagic_IdentifyFadeUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicIdentifyFadeStepHandlers, step, g_Self);
}

/* func_801F082C */
MATCH void BMagic_IdentifyFadeStart(void) {
    PartyMember** actor;

    actor = &g_Battle.selected_actor;
    GFX_PaletteFreeFadeTarget(*actor);
    SELF(PartyMember)->param.timer = GFX_PaletteAllocFade(*actor, 0, 0, 0, 1);
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F08B8 */
MATCH void BMagic_IdentifyFadeUp(void) {
    if (g_FrameCount & 1) {
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.r += 1;
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.g += 1;
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.b += 1;
    }
    if (g_PaletteFades[SELF(PartyMember)->param.timer].offset.r == 8) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F09E0 */
MATCH void BMagic_IdentifyFadeDown(void) {
    if (g_FrameCount & 1) {
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.r -= 1;
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.g -= 1;
        g_PaletteFades[SELF(PartyMember)->param.timer].offset.b -= 1;
    }
    if (g_PaletteFades[SELF(PartyMember)->param.timer].offset.r == 0) {
        SELF(PartyMember)->header.step = 1;
    }
    if (g_BattleEffectBattler->param.timer & 0x80) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* D_801F0B64 */
u8 g_BMagicIdentifyWeakText[BMAGIC_IDENTIFY_WEAK_TEXT_COUNT] = {0x57, 0x45, 0x41, 0x4B, 0x00, 0x00, 0x00, 0x00};

/* D_801F0B6C */
u8 g_BMagicIdentifyExpText[BMAGIC_IDENTIFY_EXP_TEXT_COUNT] = {0x45, 0x58, 0x50, 0x00};

/* D_801F0B70 */
u8 g_BMagicIdentifyZennyText[BMAGIC_IDENTIFY_ZENNY_TEXT_COUNT] = {0x60, 0x00, 0x00, 0x00};

/* D_801F0B74 */
u8 g_BMagicIdentifyItemText[BMAGIC_IDENTIFY_ITEM_TEXT_COUNT] = {0x49, 0x54, 0x45, 0x4D, 0x00, 0x00, 0x00, 0x00};

/* D_801F0B7C */
u8 g_BMagicIdentifyPointText[BMAGIC_IDENTIFY_POINT_TEXT_COUNT] = {0x50, 0x4F, 0x49, 0x4E, 0x54, 0x00,
                                                                  0x00, 0x00, 0x47, 0x45, 0x54, 0x00};

/* D_801F0B88 */
u8 g_BMagicIdentifyMaskGlyph[BMAGIC_IDENTIFY_MASK_GLYPH_COUNT] = {0x5C, 0x00, 0x00, 0x00};

/* D_801F0B8C */
u8 g_BMagicIdentifyMaskBar[BMAGIC_IDENTIFY_MASK_BAR_COUNT] = {0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C,
                                                              0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C};

/* D_801F0B98 */
Vec2U16 g_BMagicIdentifyResistanceCells[BMAGIC_IDENTIFY_RESISTANCE_CELL_COUNT] = {
    {0x00B4, 0x006C},
    {0x0048, 0x0078},
    {0x0078, 0x0078},
    {0x0054, 0x0078},
    {0x0018, 0x003C},
    {0x00F0, 0x006C}
};

/* D_801F0BB0 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_IdentifyDimUpdate, BMagic_IdentifySquareUpdate,
                                                                 BMagic_IdentifyFadeUpdate};
/* D_801F0BBC */
static PORT(const) Callback s_BMagicIdentifyDimStepHandlers[BMAGIC_IDENTIFY_DIM_STEP_COUNT] = {
    Effect_ClearTimerNextStep, BMagic_IdentifyDimIn, BMagic_IdentifyDimHold, Effect_TickOnTimerZero};
/* D_801F0BCC */
static PORT(const) Callback s_BMagicIdentifySquareStepHandlers[BMAGIC_IDENTIFY_SQUARE_STEP_COUNT] = {
    BMagic_IdentifySquareWait, BMagic_IdentifySquareSpin, BMagic_IdentifySquareHold, BMagic_IdentifyEffectEnd};

/* D_801F0BDC */
Callback g_BMagicIdentifyFadeStepHandlers[BMAGIC_IDENTIFY_FADE_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_IdentifyFadeStart, (Callback)BMagic_IdentifyFadeUp, (Callback)BMagic_IdentifyFadeDown};
