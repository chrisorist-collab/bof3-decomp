/* The selection effects and the action effects. */
#include "battle_15.h"

/* Selection record at 0x800B65F8: a u16 id followed by the handler word that
 * D_800B65FC exposes as BattleSelectionAction. */

/* func_800AE1F8 */
MATCH void Battle_LoadSelectionEffect(s32 selection_index) {
    volatile u16* flags;
    u16           value;

    value = g_BattleSelections[g_BattleActionSelection[selection_index & BYTE_MASK]].id;
    if (value != 0xFFFF) {
        EMI_ArchiveLoad(value);
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_LOADING);
    }
}

/* func_800AE260 */
MATCH void Battle_AllocActionEffect(u16 selection, PartyMember* payload) {
    u8* steps;
    u32 slot;

    g_Battle.action_id = selection;
    steps              = g_BattleItemSelectionRows[(selection >> 8) & BYTE_MASK];
    slot               = Battle_AllocEffect(BATTLE_EFFECT_MODE_ACTION, steps[selection & BYTE_MASK]) & BYTE_MASK;
    g_BattleEffects[slot].target.party = payload;
}

/* Selection record at 0x800B65F8: a u16 id followed by the handler word. */

/* func_800AE2D4 */
MATCH void Battle_LoadItemSelectionEffect(u32 selection) {
    volatile u16* flags;
    u8*           row;
    u16           value;

    row   = g_BattleItemSelectionRows[(selection >> 8) & BYTE_MASK];
    value = g_BattleSelections[row[selection & BYTE_MASK]].id;
    if (value != 0xFFFF) {
        EMI_ArchiveLoad(value);
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_LOADING);
    }
}

/* func_800AE34C */
MATCH void Battle_UpdateEffectMode(void) {
    g_BattleEffectActorModeHandlers[SELF(PartyMember)->header.mode]();
}

/* Starts the battle screen fade. */
/* func_800AE390 */
MATCH static void Battle_EffectActorStartFade(void) {
    PartyMember* work;

    SELF(PartyMember)->arg.count = 0;
    work                         = SELF(PartyMember);
    work->header.mode            = (work->header.mode + 1);
}

/* func_800AE3C0 */
MATCH static void Battle_ScreenFadeOut(void) {
    PartyMember* work;
    s8           counter;

    work            = SELF(PartyMember);
    counter         = work->arg.count - 1;
    work->arg.count = counter;
    if (counter == -6) {
        SELF(PartyMember)->header.mode++;
    }
    Area_PaletteUpdateTint((s8)SELF(PartyMember)->arg.count);
}

/* @increments byte at offset 1 of the scratchpad pointer if g_Battle.flags has bit
 * 2 set. Uses volatile casts for scratchpad access (0x1F80xxxx).
 */
/* func_800AE438 */
MATCH static void Battle_ScreenFadeWait(void) {
    volatile u8* sp_byte;

    if (g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) {
        sp_byte    = SELF(volatile u8);
        sp_byte[1] = sp_byte[1] + 1;
    }
}

/* func_800AE474 */
MATCH static void Battle_ScreenFadeIn(void) {
    EFFECT_DIM_UP();
}

/* func_800AE4D0 */
MATCH void Battle_UpdateStatPopup(void) {
    BattleRunHandlerQuad(&g_BattleSelectionEffectModeHandlers[0]);
}

/* func_800AE574 */
MATCH void Battle_StatPopupStart(void) {
    /* FAKE: retail keeps the projected-frame pointer in v0. */
    FAKE_REG(PartyMember*, third, "v0");
    PartyMember* first;
    PartyMember* second;
    PartyMember* flag;
    PartyMember* last;
    PartyMember* source;
    u8           next;
    u16          height;
    u16          base;

    first = SELF(PartyMember);
    first->arg.count--;
    if (first->arg.count != 0) {
        return;
    }

    source = g_BattleEffectBattler;
    second = SELF(PartyMember);
    WorldPos_Copy(&second->pos, &source->pos);
    Battle_ProjectRange();

    third          = SELF(PartyMember);
    third->vars[1] = -0xE;
    /* FAKE: holds the work store ahead of the field reloads. */
    FAKE_BARRIER();
    height = third->screen_x.value;
    next   = third->timer;
    /* FAKE: holds the drop-byte load ahead of the base-halfword load. */
    FAKE_BARRIER();
    base             = third->screen_y.value;
    third->arg.count = 0;
    height -= 24;
    LOHU(third->screen_x.value) = height;
    flag                        = SELF(PartyMember);
    base -= next;
    LOHU(third->screen_y.value) = base;
    flag->timer                 = 1;

    last              = SELF(PartyMember);
    last->header.mode = (last->header.mode + 1);
}

/* func_800AE640 */
MATCH void Battle_StatPopupRise(void) {
    /* FAKE: Pin the battle work pointer to $a0; clean C left
     * the long-lived pointer in $a1 while $a0 stayed free. */
    FAKE_REG(PartyMember*, work, "a0");
    u8           step;
    PartyMember* tail;
    u32          counter;
    u16          sum;
    u8           count;

    work = SELF(PartyMember);
    if (work->timer < 8) {
        work->timer++;
        work = SELF(PartyMember);
    }
    step                 = work->arg.count + 1;
    counter              = work->vars[1] + 2;
    sum                  = work->screen_y.value + counter;
    work->arg.count      = step;
    work->vars[1]        = counter;
    work->screen_y.value = sum;
    if (step == 12) {
        tail              = SELF(PartyMember);
        count             = tail->header.mode;
        tail->vars[1]     = -6;
        tail->header.mode = count + 1;
    }
}

/* func_800AE6C8 */
MATCH void Battle_StatPopupBounce(void) {
    s32          value;
    u8           counter;
    u16          total;
    BattleRange* work;

    work           = SELF(BattleRange);
    counter        = work->timer + 1;
    value          = work->vy + 2;
    total          = work->screen_y + value;
    work->timer    = counter;
    work->vy       = value;
    work->screen_y = total;
    if (counter == 16) {
        SELF(PartyMember)->header.mode++;
    }
}

/* EXE-side pointer to the shared battle state record. */

/* func_800AE728 */
MATCH void Battle_StatPopupHold(void) {
    PartyMember* work;
    u8           next;

    work            = SELF(PartyMember);
    next            = work->arg.count + 1;
    work->arg.count = next;
    if (next == 0x1C) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}

/* func_800AE788 */
MATCH void Battle_UpdateSlotStatPopup(void) {
    BattleRunHandlerQuad(&g_BattleSelectionEffectModeHandlers[1]);
}

/* func_800AE82C */
MATCH void Battle_SlotStatPopupStart(void) {
    PartyMember* work;
    PartyMember* member;
    PartyMember* task;
    u32          slot;
    u8           count;
    s32          value;

    work            = SELF(PartyMember);
    count           = work->arg.count - 1;
    work->arg.count = count;
    if (count == 0) {
        member = SELF(PartyMember);
        slot   = member->param.timer;
        if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
            member->pos.x.fixed = g_Game.members[slot].pos.x.fixed;
            member->pos.y.fixed = g_Game.members[member->param.timer].pos.y.fixed;
            value               = g_Game.members[member->param.timer].pos.z.fixed;
        } else {
            member->pos.x.fixed = ENEMY_COMBATANT(member->param.timer).pos.x.fixed;
            member->pos.y.fixed = ENEMY_COMBATANT(member->param.timer).pos.y.fixed;
            value               = ENEMY_COMBATANT(member->param.timer).pos.z.fixed;
        }
        member->pos.z.fixed = value;
        Battle_ProjectRange();
        task            = SELF(PartyMember);
        task->vars[1]   = -0xE;
        task->arg.count = 0;
        task->screen_x.value -= 0x18;
        task->screen_y.value -= task->timer;
        SELF(PartyMember)->timer = 1;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* The panel geometry the draw code reads: the origin x and y place the quad
 * on screen and the height is the quad's row count. */
typedef struct BattlePanelGeometry {
    u8      pad_00[BATTLE_PANEL_GEOMETRY_PAD_00_BYTES];
    u8      height;
    u8      pad_0B[BATTLE_PANEL_GEOMETRY_PAD_0B_BYTES];
    Vec2U16 origin;
} BattlePanelGeometry;

ASSERT_SIZE(BattlePanelGeometry, 0x32);
ASSERT_OFFSET(BattlePanelGeometry, height, 0x0A);
ASSERT_OFFSET(BattlePanelGeometry, origin, 0x2E);

/* Each panel texture entry is four bytes: the u pair then the v pair. */
#define BATTLE_PANEL_TEX_STRIDE 4

/* The panel quad is 0x30 pixels wide. */
#define BATTLE_PANEL_WIDTH      0x30
/* The texture page and the clut the panel quads share. */
#define BATTLE_PANEL_TPAGE_X    0x380
#define BATTLE_PANEL_TPAGE_Y    0x100
#define BATTLE_PANEL_CLUT_X     0x10
#define BATTLE_PANEL_CLUT_Y     (STAGE_PALETTE_Y + 26)

/* Draws the two panel quads at the active battle-work origin, one normal and one dark. */
/* func_800AE9C4 */
MATCH void Battle_DrawStatPopup(u8 texture_index) {
    POLY_FT4*            prim;
    u32                  tex_offset;
    s32                  mode;
    BattlePanelGeometry* panel;
    /* The second quad reads the work record again, the way the retail code does. */
    BattlePanelGeometry* panel2;

    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, AREA_TPAGE_X, AREA_TPAGE_Y);
    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT, mode);
    prim = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(prim);
    panel = SELF(BattlePanelGeometry);
    setXY4(prim, panel->origin.x + 1, panel->origin.y + 1, panel->origin.x + 49, panel->origin.y + 1,
           panel->origin.x + 1, panel->origin.y + (panel->height + 1), panel->origin.x + 0x31,
           panel->origin.y + (panel->height + 1));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, BATTLE_PANEL_TPAGE_X, BATTLE_PANEL_TPAGE_Y);
    setClut(prim, BATTLE_PANEL_CLUT_X, BATTLE_PANEL_CLUT_Y);
    /* The texture entry is read through the table symbol at every use: the retail
     * code materializes the table address again for each access. */
    tex_offset = texture_index * BATTLE_PANEL_TEX_STRIDE;
    setUV4(prim, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x,
           SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y);
    setRGB0(prim, 1, 1, 1);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    panel2 = SELF(BattlePanelGeometry);
    setXY4(prim, panel2->origin.x, panel2->origin.y, panel2->origin.x + BATTLE_PANEL_WIDTH, panel2->origin.y,
           panel2->origin.x, panel2->origin.y + panel2->height, panel2->origin.x + BATTLE_PANEL_WIDTH,
           panel2->origin.y + panel2->height);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, BATTLE_PANEL_TPAGE_X, BATTLE_PANEL_TPAGE_Y);
    setClut(prim, BATTLE_PANEL_CLUT_X, BATTLE_PANEL_CLUT_Y);
    /* The second texture block reads the work record again for its last row, the
     * way the retail code reloads the scratchpad work pointer there. */
    setUV4(prim, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y, ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x,
           SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y,
           ((Vec2U16*)&g_BattlePanelUV[tex_offset])->x + BATTLE_PANEL_WIDTH,
           SELF(BattlePanelGeometry)->height + ((Vec2U16*)&g_BattlePanelUV[tex_offset])->y);
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
}

/* D_800B65F8 */
PORT(const)
BattleSelection g_BattleSelections[BATTLE_SELECTION_COUNT] = {
    {0xFFFF, 0, Battle_UpdateDamageDelay          },
    {0x0125, 0, BMagic_NueStompTask               },
    {0x0126, 0, func_801EEC18                     },
    {0x0127, 0, func_801EEC28                     },
    {0x0130, 0, BMagic_ChargeUpdate               },
    {0x0133, 0, BMagic_SkillStrikeGrowUpdate      },
    {0x0134, 0, func_801EF058                     },
    {0x0130, 0, func_801EF248                     },
    {0x0135, 0, BMagic_DisembowelTask             },
    {0x012D, 0, func_801EEC14                     },
    {0x017D, 0, func_801EEC24                     },
    {0x017E, 0, BMagic_FireWhipTask               },
    {0x0179, 0, func_801EEC14                     },
    {0x0170, 0, func_801EEC10                     },
    {0x0174, 0, func_801EEC14                     },
    {0x015E, 0, func_801EEC04                     },
    {0x0183, 0, func_801EEC10                     },
    {0x0152, 0, func_801EEC10                     },
    {0x0153, 0, func_801EEC24                     },
    {0x016D, 0, func_801EEC04                     },
    {0x016A, 0, func_801EEC04                     },
    {0x0167, 0, func_801EEC10                     },
    {0x016B, 0, func_801EEC18                     },
    {0x01A5, 0, func_801EEC04                     },
    {0x0177, 0, func_801EEC04                     },
    {0x0178, 0, func_801EEC04                     },
    {0x0171, 0, func_801EEC18                     },
    {0x0160, 0, func_801EEC04                     },
    {0x0164, 0, func_801EEC1C                     },
    {0x0166, 0, func_801EEC20                     },
    {0x015D, 0, func_801EEC28                     },
    {0x0144, 0, func_801EEC10                     },
    {0x0162, 0, func_801EEC1C                     },
    {0x0136, 0, func_801EEC28                     },
    {0x01A6, 0, func_801EEC04                     },
    {0x019A, 0, func_801EEC24                     },
    {0x016F, 0, func_801EEC18                     },
    {0x016E, 0, func_801EEC04                     },
    {0x017A, 0, func_801EEC1C                     },
    {0x014D, 0, func_801EEC34                     },
    {0x0154, 0, func_801EEC18                     },
    {0x0142, 0, func_801EEC10                     },
    {0x012B, 0, func_801EFD30                     },
    {0x0132, 0, func_801EEC38                     },
    {0x0156, 0, func_801EEC28                     },
    {0x0157, 0, func_801EEC28                     },
    {0x015B, 0, func_801EEC10                     },
    {0x0159, 0, func_801EEC28                     },
    {0x0165, 0, func_801EEC04                     },
    {0x0168, 0, func_801EEC04                     },
    {0x012F, 0, func_801EEC14                     },
    {0x012C, 0, func_801EEC28                     },
    {0x015F, 0, func_801EEC04                     },
    {0x0133, 0, func_801EF384                     },
    {0x0133, 0, func_801EF75C                     },
    {0x0130, 0, func_801EF644                     },
    {0x0147, 0, BMagic_HowlingTask                },
    {0x0173, 0, func_801EEC10                     },
    {0x0131, 0, func_801EF248                     },
    {0x0180, 0, func_801EEC14                     },
    {0x0182, 0, func_801EEC18                     },
    {0x013F, 0, func_801EEC04                     },
    {0x0140, 0, func_801EEC28                     },
    {0x0141, 0, func_801EEC28                     },
    {0x0175, 0, func_801EEC14                     },
    {0x0148, 0, func_801EEC10                     },
    {0x0194, 0, func_801EEC04                     },
    {0x0195, 0, func_801EEC04                     },
    {0x0133, 0, BMagic_SkillStrikeThreeBlowsUpdate},
    {0x0172, 0, func_801EEC14                     },
    {0x0151, 0, func_801EEC24                     },
    {0x012E, 0, func_801EEC04                     },
    {0x0198, 0, func_801EEC20                     },
    {0x0181, 0, func_801EEC24                     },
    {0x0185, 0, func_801EEC04                     },
    {0x0155, 0, func_801EEC04                     },
    {0x0186, 0, func_801EEC04                     },
    {0x0150, 0, func_801EEC7C                     },
    {0x0139, 0, func_801EEC34                     },
    {0x013A, 0, func_801EEC20                     },
    {0x013B, 0, func_801EEC38                     },
    {0x013C, 0, func_801EEC18                     },
    {0x014B, 0, func_801EEC28                     },
    {0x014C, 0, func_801EEC04                     },
    {0x014A, 0, func_801EEC50                     },
    {0x0161, 0, BMagic_UpdateRottenBreath         },
    {0x0199, 0, func_801EEC50                     },
    {0x01A8, 0, func_801EEC10                     },
    {0x0128, 0, func_801EEC28                     },
    {0x019D, 0, func_801EEC04                     },
    {0x01A1, 0, func_801EEC04                     },
    {0x01A2, 0, func_801EEC1C                     },
    {0x019B, 0, func_801EEC28                     },
    {0x019C, 0, func_801EEC28                     },
    {0x0163, 0, func_801EEC04                     },
    {0x014E, 0, func_801EEC1C                     },
    {0x013E, 0, func_801EEC04                     },
    {0x01A4, 0, func_801EEC38                     },
    {0x0129, 0, func_801EEC28                     },
    {0x0143, 0, func_801EEC28                     },
    {0x0137, 0, func_801EEC28                     },
    {0x0192, 0, func_801EEC1C                     },
    {0x016C, 0, func_801EEC24                     },
    {0x0169, 0, func_801EEC04                     },
    {0x0176, 0, func_801EEC04                     },
    {0x0125, 0, func_801EF72C                     },
    {0x0181, 0, func_801EF000                     },
    {0x0145, 0, func_801EEC1C                     },
    {0xFFFF, 0, Battle_UpdateMemberActEffect      },
    {0x012A, 0, func_801EEC38                     },
    {0x013D, 0, func_801EEC18                     },
    {0x019F, 0, func_801EEC24                     },
    {0x0149, 0, func_801EEC34                     },
    {0x0158, 0, func_801EEC28                     },
    {0x015A, 0, func_801EEC28                     },
    {0x017F, 0, func_801EEC14                     },
    {0x01A0, 0, func_801EEC28                     },
    {0x01A3, 0, func_801EEC28                     },
    {0x0193, 0, func_801EEC28                     },
    {0x017B, 0, func_801EEC1C                     },
    {0x019E, 0, func_801EEC04                     },
    {0x0138, 0, func_801EEC10                     },
    {0x0184, 0, func_801EEC04                     },
    {0xFFFF, 0, Boss_RunAttackEffect              },
    {0x0187, 0, func_801EEC14                     },
    {0x0188, 0, func_801EEC04                     },
    {0xFFFF, 0, Battle_UpdateDamageDelay          },
    {0x0189, 0, func_801EEC04                     },
    {0xFFFF, 0, func_800C19C4                     },
    {0x018E, 0, func_801EEC28                     },
    {0x018F, 0, func_801EEC28                     },
    {0x0190, 0, func_801EEC28                     },
    {0x0191, 0, func_801EEC28                     },
    {0x01AD, 0, func_801EEC10                     },
    {0x0146, 0, func_801EEC10                     },
    {0x01B0, 0, func_801EEC10                     },
    {0x01AB, 0, func_801EEC10                     },
    {0x01AE, 0, func_801EEC10                     },
    {0x01AA, 0, func_801EEC14                     },
    {0x018D, 0, func_801EEC18                     },
    {0x01AF, 0, func_801EEC14                     },
    {0x018B, 0, func_801EEC10                     },
    {0x01A9, 0, func_801EEC04                     },
    {0x014F, 0, func_801EEC18                     },
    {0x018C, 0, func_801EEC24                     },
    {0x018A, 0, func_801EEC10                     },
    {0x01AC, 0, func_801EEC10                     },
    {0x01B1, 0, func_801EEC10                     },
    {0x01A7, 0, func_801EEC04                     },
    {0x0196, 0, func_801EEC10                     },
    {0x0197, 0, func_801EEC10                     },
};
#define BATTLE_ITEM_SEL_ROW0_COUNT 100
#define BATTLE_ITEM_SEL_ROW1_COUNT 92
#define BATTLE_ITEM_SEL_ROW2_COUNT 72
#define BATTLE_ITEM_SEL_ROW3_COUNT 40

static u8 s_BattleItemSelectionRow0[BATTLE_ITEM_SEL_ROW0_COUNT];
static u8 s_BattleItemSelectionRow1[BATTLE_ITEM_SEL_ROW1_COUNT];
static u8 s_BattleItemSelectionRow2[BATTLE_ITEM_SEL_ROW2_COUNT];
static u8 s_BattleItemSelectionRow3[BATTLE_ITEM_SEL_ROW3_COUNT];
/* D_800B6AB0 */
u8*       g_BattleItemSelectionRows[BATTLE_ITEM_SELECTION_CATEGORY_COUNT] = {
    s_BattleItemSelectionRow0, s_BattleItemSelectionRow1, s_BattleItemSelectionRow2, s_BattleItemSelectionRow3};
static u8 s_BattleItemSelectionRow0[BATTLE_ITEM_SEL_ROW0_COUNT] = {
    0x00, 0x2C, 0x2C, 0x2C, 0x2D, 0x71, 0x2F, 0x2C, 0x2D, 0x2E, 0x2E, 0x2E, 0x2E, 0x2E, 0x1E, 0x2F, 0x45,
    0x1A, 0x25, 0x68, 0x20, 0x67, 0x66, 0x0E, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x77, 0x59,
    0x00, 0x2C, 0x2E, 0x00, 0x00, 0x2D, 0x2C, 0x2C, 0x2D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x2C, 0x15, 0x2C, 0x2C, 0x45, 0x2D, 0x95, 0x2F, 0x72, 0x2C, 0x2C,
    0x94, 0x2D, 0x2C, 0x2D, 0x96, 0x45, 0x24, 0x72, 0x2F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x2C, 0x00, 0x00, 0x00, 0x2D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static u8 s_BattleItemSelectionRow1[BATTLE_ITEM_SEL_ROW1_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1D,
    0x00, 0x00, 0x00, 0x31, 0x20, 0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x15, 0x30, 0x00,
    0x13, 0x2C, 0x1E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x39, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static u8 s_BattleItemSelectionRow2[BATTLE_ITEM_SEL_ROW2_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static u8 s_BattleItemSelectionRow3[BATTLE_ITEM_SEL_ROW3_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
/* D_800B6BF0 */
u8       g_BattleStatChangeStats[BATTLE_STAT_CHANGE_COUNT]               = {0x01, 0x02, 0x00, 0x03};
/* D_800B6BF4 */
Callback g_BattleEffectActorModeHandlers[BATTLE_EFFECT_ACTOR_MODE_COUNT] = {
    Battle_EffectActorStartFade, Battle_ScreenFadeOut, Battle_ScreenFadeWait, Battle_ScreenFadeIn};
/* D_800B6C04 */
u8 g_BattlePanelUV[BATTLE_PANEL_UV_BYTES] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x18, 0x00, 0x40, 0x00,
    0x00, 0x00, 0x40, 0x00, 0x08, 0x00, 0x40, 0x00, 0x10, 0x00, 0x40, 0x00, 0x18, 0x00, 0x80, 0x00, 0x00, 0x00,
};
