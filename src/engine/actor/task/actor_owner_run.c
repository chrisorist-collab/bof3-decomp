/* The actor owner, the run and its helpers. */
#include "engine/slus/slus.h"

/* Classifies the active scratchpad work area. */
/* func_8015C148 */
MATCH s32 Actor_GetOwner(void) {
    void* work;

    work = SELF(void);
    if (work == &g_ScrollActor) {
        return 2;
    }
    if ((work == g_Game.members) || (work == &g_Game.members[1]) || (work == &g_Game.members[2])) {
        return 1;
    }
    return ((Actor*)work < g_PartyActors) ? 0 : 3;
}

/* Writes the two record fields selected by slot and sets the mode flag. */
/* func_8015C1A8 */
MATCH static void Actor_StartMemberAttach(s32 slot, u8 slot_var4, u8 slot_var3) {
    u32 index;
    u16 flags;

    index                             = slot & BYTE_MASK;
    flags                             = g_AreaWalkFlags;
    g_Game.members[index].vars[3]     = slot_var3;
    g_Game.members[index].vars[4]     = slot_var4;
    g_Game.walk_flags                 = flags | AREA_WALK_MAP_LOADING;
    g_Game.members[index].header.mode = 2;
    g_Game.members[index].header.step = PARTY_MOVE_STEP_ATTACH;
}

/* Writes the 0x140-stride record flags selected by slot. */
/* func_8015C214 */
MATCH void Actor_StartMemberFloorDamage(s32 slot, u8 value) {
    u32 index;

    index                              = slot & BYTE_MASK;
    g_Game.members[index].header.mode  = 2;
    g_Game.members[index].header.step  = PARTY_MOVE_STEP_FLOOR_DAMAGE;
    g_Game.members[index].sub.sub_step = 0;
    g_Game.members[index].param.vars   = value;
}

/* Build tag text in the loader tail; no reader. */
/* D_8017F44C */
const char g_SlusBuildStamp[SLUS_BUILD_STAMP_BYTES] = "CAPCOMMar 26 199809:43:00CAPCOM0000";

/* Pointer table of the 51 name cells in the g_ExceptionStrings string block (exception names, then register names); SYS_ShowException indexes it. */
#define S(off) ((const void*)(g_ExceptionStrings + ((off) - 0x14)))

const void* const g_ExceptionNames[EXCEPTION_NAME_COUNT] = {
    S(0xBC), S(0xB8), S(0xB4), S(0xB0), S(0xAC), S(0xA8), S(0xA4), S(0xA0), S(0x9C), S(0x98), S(0x94), S(0x90), S(0x8C),
    S(0x88), S(0x84), S(0x80), S(0x7C), S(0x78), S(0x74), S(0x70), S(0x6C), S(0x68), S(0x64), S(0x60), S(0x5C), S(0x58),
    S(0x54), S(0x50), S(0x4C), S(0x48), S(0x44), S(0x40), S(0x3C), S(0x34), S(0x2C), S(0x28), S(0x20),
};

/* D_8017F504 */
const void* const g_ExceptionTitle = S(0x14);

/* D_8017F508 */
const void* const g_ExceptionCauseNames[EXCEPTION_CAUSE_COUNT] = {
    S(0x184), S(0x180), S(0x180), S(0x180), S(0x168), S(0x150), S(0x134),
    S(0x120), S(0x118), S(0x104), S(0xEC),  S(0xD8),  S(0xC4),
};

#undef S

#include "hooks/overlay.h"

/* Small lookup tables read by the sprite, menu and step-table code (func_8014CF9C, Area_AddGridActor, SYS_StartFrontend, UI_TextDrawString, UI_TextDrawGlyph, UI_MessageAnswerSet1..UI_MessageAnswerSet15). */

/* Sprite cell sizes (width, height) in pixels: width 8 * ((i & 3) + 1), height 8 * ((i >> 2) + 1). */
/* D_8017F53C */
const Size2U8 g_SpriteSizes[GFX_SPRITE_SIZE_COUNT] = {
    {8,  8 },
    {16, 8 },
    {24, 8 },
    {32, 8 },
    {8,  16},
    {16, 16},
    {24, 16},
    {32, 16},
    {8,  24},
    {16, 24},
    {24, 24},
    {32, 24},
    {8,  32},
    {16, 32},
    {24, 32},
    {32, 32},
};

/* Stride 3: Area_AddGridActor takes the row at [SELF(Actor)->rotation * 3]. needs: type, the three members. */
/* D_8017F55C */
const s8 g_SpriteCellRotations[SPRITE_CELL_ROTATION_COUNT] = {
    0, 0, 0, 0, 1, 1, 1, 2, 3, 2, 2, 3, 0, 0, 1, 0,
};

/* D_8017F56C */
const u16 s_DefaultInputMasks[DEFAULT_INPUT_MASK_COUNT] = {
    0x0043, 0x0020, 0x0080, 0x0008, 0x0004, 0x0100, 0x0010, 0x0043, 0x0010, 0x0000,
};

/* D_8017F580 */
const u8 g_NumberRowShades[TEXT_NUMBER_SHADE_BYTES] = {
    0x00, 0x00, 0x00, 0x02, 0x00, 0x04, 0x00, 0x06, 0x00, 0x08, 0x00, 0x0A, 0x00, 0x0C, 0x00, 0x00,
    0x00, 0x00, 0x02, 0x02, 0x04, 0x04, 0x06, 0x06, 0x08, 0x08, 0x0A, 0x0A, 0x0C, 0x0C, 0x00, 0x00,
};

/* D_8017F5A0 */
const u8 g_TextRowShades[TEXT_SMALL_SHADE_BYTES] = {
    0x00, 0x00, 0x00, 0x02, 0x00, 0x04, 0x00, 0x06, 0x00, 0x08,
    0x00, 0x00, 0x02, 0x02, 0x04, 0x04, 0x06, 0x06, 0x08, 0x08,
};

/* D_8017F5B4 */
const u8 g_UIMessageSpeedDelays[UI_MESSAGE_SPEED_COUNT] = {0, 0, 1, 2};

/* D_8017F5B8 */
const MessageChoiceMotion g_UIMessageChoiceMotions[UI_MESSAGE_CHOICE_MOTION_COUNT] = {
    {1, 0,   60  },
    {1, 0,   120 },
    {1, 0,   -1  },
    {2, 6,   30  },
    {2, 11,  30  },
    {2, 24,  30  },
    {2, 6,   60  },
    {2, 11,  60  },
    {2, 24,  60  },
    {2, 6,   -1  },
    {2, 11,  -1  },
    {2, 24,  -1  },
    {3, 253, 30  },
    {3, 250, 30  },
    {3, 247, 30  },
    {3, 253, 60  },
    {3, 250, 60  },
    {3, 247, 60  },
    {3, 253, -1  },
    {3, 250, -1  },
    {3, 247, -1  },
    {4, 255, 3   },
    {4, 255, -1  },
    {5, 6,   -256},
    {5, 6,   -384},
    {5, 6,   -512},
};

/* D_8017F620 */
const u8 g_TextRowOffsets[TEXT_ROW_OFFSET_COUNT] = {
    0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0C, 0x0C,
};

/* D_8017F628 */
const u16 g_AnswerMessages[UI_ANSWER_MESSAGE_COUNT] = {
    0xFFFF, 0xFFFF, 0x0000, 0x0001, 0x0000, 0x0001, 0x0000, 0x0001, 0x0000, 0x0001, 0x0000,
    0x0001, 0x0000, 0x0001, 0x0000, 0x0001, 0x0000, 0x0001, 0x0000, 0x0001, 0x0000, 0x0001,
    0x0000, 0x0001, 0x0000, 0x0001, 0x0000, 0x0001, 0x0000, 0x0001, 0x0000, 0x0001,
};

/* Callback table read by Area_CellDrawLayer. */

/* D_8017F668 */
const CellDrawCallback g_AreaCellDrawHandlers[AREA_CELL_DRAW_HANDLER_COUNT] = {
    (CellDrawCallback)Area_DrawPartQuads,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    (CellDrawCallback)Area_DrawCellQuad,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellPlume,
    (CellDrawCallback)Area_DrawPartAnimation,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    (CellDrawCallback)Area_CellDrawNone,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    Area_CellDrawAtPoint,
    (CellDrawCallback)Area_CellDrawNone,
    (CellDrawCallback)Area_DrawGouraudQuads,
    (CellDrawCallback)Area_DrawParts,
    (CellDrawCallback)Area_CellDrawNone,
    (CellDrawCallback)Area_RetagBundle25AndRun,
    (CellDrawCallback)Area_RetagBundle23AndRun,
    (CellDrawCallback)Area_CellDrawNone,
    Area_SceneDrawSprite,
    (CellDrawCallback)BMagic_QuakeDrawTile,
    (CellDrawCallback)Effect_DrawShadedQuads,
    (CellDrawCallback)BMagic_QuakeMapCellDrawSpinQuads,
    BMagic_QuakeDrawGroundSprite,
    (CellDrawCallback)Area_CellDrawNone,
    (CellDrawCallback)Area_CellDrawNone,
    (CellDrawCallback)Area_CellDrawNone,
    (CellDrawCallback)Area_CellDrawNone,
    (CellDrawCallback)Area_CellDrawNone,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    (CellDrawCallback)Area_DrawCellQuad,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_DrawCellSpritePairs,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
    Area_CellDrawSides,
};

/* D_8017F79C */
const u8 g_SpriteCellPartCounts[SPRITE_CELL_ENTRY_COUNT] = {
    0x03, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x00, 0x00, 0x00,
};

/* D_8017F7A8 */
const s16 g_SpriteCellCornerX[SPRITE_CELL_CORNER_COUNT] = {
    -247, -66, 181, -181, 66, 247, -256, 0,   0,   256,  0,  0,   -123, -33, 90, -90, 33, 123,
    -123, -33, 90,  -90,  33, 123, -247, -66, 181, -181, 66, 247, -123, -33, 90, -90, 33, 123,
    -247, -66, 181, -181, 66, 247, -247, -66, 181, -181, 66, 247, -123, -33, 90, -90, 33, 123,
};

/* D_8017F814 */
const s16 g_SpriteCellCornerY[SPRITE_CELL_CORNER_COUNT] = {
    -66, -247, -181, 181, 247, 66, 0,   -256, 256,  0,   0,   0,  -33, -123, -90, 90, 123, 33,
    -33, -123, -90,  90,  123, 33, -66, -247, -181, 181, 247, 66, -33, -123, -90, 90, 123, 33,
    -66, -247, -181, 181, 247, 66, -66, -247, -181, 181, 247, 66, -33, -123, -90, 90, 123, 33,
};

/* D_8017F880 */
const u16 g_SpriteCellHeights[SPRITE_CELL_HEIGHT_COUNT] = {
    0x0200, 0x0200, 0x0100, 0x0080, 0x0280, 0x0100, 0x0200, 0x0200, 0x0100, 0x0000,
};

/* D_8017F894 */
const u8 g_SpriteCellTopV[SPRITE_CELL_V_COUNT] = {
    0x00, 0x3F, 0x00, 0x3F, 0x00, 0x1F, 0x20, 0x3F, 0x50, 0x8F,
    0x20, 0x3F, 0x50, 0x8F, 0x00, 0x3F, 0x00, 0x1F, 0x00, 0x00,
};

/* D_8017F8A8 */
const u8 g_SpriteCellBottomV[SPRITE_CELL_V_COUNT] = {
    0x1F, 0x20, 0x1F, 0x20, 0x0F, 0x10, 0x2F, 0x30, 0x6F, 0x70,
    0x2F, 0x30, 0x6F, 0x70, 0x1F, 0x20, 0x0F, 0x10, 0x00, 0x00,
};

/* D_8017F8BC */
const u8 g_SpriteCellLeftU[SPRITE_CELL_ENTRY_COUNT] = {
    0x00, 0x00, 0x40, 0x50, 0x00, 0x40, 0x50, 0x00, 0x40, 0x00, 0x00, 0x00,
};

/* D_8017F8C8 */
const u8 g_SpriteCellRightU[SPRITE_CELL_ENTRY_COUNT] = {
    0x3F, 0x3F, 0x5F, 0x5F, 0x4F, 0x5F, 0x8F, 0x3F, 0x5F, 0x00, 0x00, 0x00,
};

/* D_8017F8D4 */
const u8 g_SpriteCellCluts[SPRITE_CELL_ENTRY_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0xE0, 0x00, 0xB0, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* D_8017F8E0 */
const u32 g_AreaCellSideParts[AREA_CELL_SIDE_PART_COUNT] = {
    0xB1800007,
    0xB1810007,
    0xBD800006,
    0xBD810006,
};

/* D_8017F8F0 */
const BundleOpcodeCallback g_BundleOpcodes[BUNDLE_OPCODE_COUNT] = {
    (BundleOpcodeCallback)Area_ReadTintRecord,
    Area_LatchBundleColors,
    (BundleOpcodeCallback)Area_CellWriteRecord,
    (BundleOpcodeCallback)Area_AnimateClut,
    (BundleOpcodeCallback)Area_DrawGouraudQuad,
    Area_QueueMoveRect,
    Area_UpdateLayerRects,
};

/* D_8017F90C */
const Vec2U8 g_UIPanelOrigins[UI_PANEL_ORIGIN_BANKS][UI_PANEL_ORIGIN_COUNT] = {
    {{0x3C, 0xAA}, {0x3C, 0x5D}, {0x3C, 0x18}, {0x10, 0x18}, {0x68, 0x18}, {0x10, 0xAA}, {0x68, 0xAA}, {0x00, 0x00}},
    {{0x64, 0xAA}, {0x64, 0x5D}, {0x64, 0x18}, {0x10, 0x18}, {0xB8, 0x18}, {0x10, 0xAA}, {0xB8, 0xAA}, {0x00, 0x00}},
};

#define BUNDLE_OPCODE_PAD_HALVES 2

static const u16 s_gap_8017F92C[BUNDLE_OPCODE_PAD_HALVES] = {
    0x0000,
    0x0000,
};

/* D_8017F930 */
const u16 g_UIMessagePanelOrigins[UI_MESSAGE_PANEL_ORIGIN_HALVES] = {
    0x0036, 0x002C, 0x0030, 0x0052, 0x00DC, 0x0044, 0x0030, 0x0018, 0x00DC, 0x00C0,
};

/* D_8017F944 */
const ScreenOrigin g_UIPresetPanelOrigins[UI_PRESET_PANEL_ORIGIN_COUNT] = {
    {0x00BC, 0x0082},
    {0x00BC, 0x009E},
    {0x00BC, 0x0056},
    {0x0091, 0x0056},
    {0x00E2, 0x0056},
    {0x0091, 0x0082},
    {0x00E2, 0x0082},
};

/* D_8017F960 */
const WindowTextRow g_UIPresetRowLayouts[UI_PRESET_ROW_LAYOUT_COUNT] = {
    {8, 2, 16},
    {8, 2, 30},
    {8, 2, 30},
};

/* Table of 200 pointers into overlay memory (0x801F....), indexed by g_GameAreaId in the emi/etc/game/00 and emi/scenario/scena00/00 consumers. */
/* D_8017F974 */
AreaLoad* const g_AreaLoads[AREA_COUNT] ALIGNED(4) = {
    HOOK_AREA_LOAD_REF(0, D_801F3FF8),   HOOK_AREA_LOAD_REF(1, D_801F41D0),   HOOK_AREA_LOAD_REF(2, D_801F3A84),
    HOOK_AREA_LOAD_REF(3, D_801F3340),   HOOK_AREA_LOAD_REF(4, D_801F3988),   HOOK_AREA_LOAD_REF(5, D_801F3A90),
    HOOK_AREA_LOAD_REF(6, D_801F3210),   HOOK_AREA_LOAD_REF(7, D_801F35B0),   HOOK_AREA_LOAD_REF(8, D_801F53AC),
    HOOK_AREA_LOAD_REF(9, D_801F3608),   HOOK_AREA_LOAD_REF(10, D_801F35E8),  HOOK_AREA_LOAD_REF(11, D_801F30B0),
    HOOK_AREA_LOAD_REF(12, D_801F2F78),  HOOK_AREA_LOAD_REF(13, D_801F4300),  HOOK_AREA_LOAD_REF(14, D_801F367C),
    HOOK_AREA_LOAD_REF(15, D_801F40AC),  HOOK_AREA_LOAD_REF(16, D_801F4F80),  HOOK_AREA_LOAD_REF(17, D_801F2E54),
    HOOK_AREA_LOAD_REF(18, D_801F30E8),  HOOK_AREA_LOAD_REF(19, D_801F323C),  HOOK_AREA_LOAD_REF(20, D_801F2DD8),
    HOOK_AREA_LOAD_REF(21, D_801F3370),  HOOK_AREA_LOAD_REF(22, D_801F3830),  HOOK_AREA_LOAD_REF(23, D_801F36D4),
    HOOK_AREA_LOAD_REF(24, D_801F5ABC),  HOOK_AREA_LOAD_REF(25, D_801F398C),  HOOK_AREA_LOAD_REF(26, D_801F4C98),
    HOOK_AREA_LOAD_REF(27, D_801F4D20),  HOOK_AREA_LOAD_REF(28, D_801F3DBC),  HOOK_AREA_LOAD_REF(29, D_801F2DD4),
    HOOK_AREA_LOAD_REF(30, D_801F2C3C),  HOOK_AREA_LOAD_REF(31, D_801F3224),  HOOK_AREA_LOAD_REF(32, D_801F48BC),
    HOOK_AREA_LOAD_REF(33, D_801F4E60),  HOOK_AREA_LOAD_REF(34, D_801F3910),  HOOK_AREA_LOAD_REF(35, D_801F2EC8),
    HOOK_AREA_LOAD_REF(36, D_801F32C0),  HOOK_AREA_LOAD_REF(37, D_801F4A68),  HOOK_AREA_LOAD_REF(38, D_801F3D48),
    HOOK_AREA_LOAD_REF(39, D_801F4BCC),  HOOK_AREA_LOAD_REF(40, D_801F491C),  HOOK_AREA_LOAD_REF(41, D_801F5634),
    HOOK_AREA_LOAD_REF(42, D_801F5680),  HOOK_AREA_LOAD_REF(43, D_801F37B4),  HOOK_AREA_LOAD_REF(44, D_801F3F70),
    HOOK_AREA_LOAD_REF(45, D_801F5178),  HOOK_AREA_LOAD_REF(46, D_801F3538),  HOOK_AREA_LOAD_REF(47, D_801F3E64),
    HOOK_AREA_LOAD_REF(48, D_801F63B4),  HOOK_AREA_LOAD_REF(49, D_801F5C90),  HOOK_AREA_LOAD_REF(50, D_801F3EAC),
    HOOK_AREA_LOAD_REF(51, D_801F3474),  HOOK_AREA_LOAD_REF(52, D_801F50A4),  HOOK_AREA_LOAD_REF(53, D_801F35F8),
    HOOK_AREA_LOAD_REF(54, D_801F36C4),  HOOK_AREA_LOAD_REF(55, D_801F3FC8),  HOOK_AREA_LOAD_REF(56, D_801F3854),
    HOOK_AREA_LOAD_REF(57, D_801F4AB8),  HOOK_AREA_LOAD_REF(58, D_801F3B08),  HOOK_AREA_LOAD_REF(59, D_801F37E0),
    HOOK_AREA_LOAD_REF(60, D_801F3444),  HOOK_AREA_LOAD_REF(61, D_801F2FFC),  HOOK_AREA_LOAD_REF(62, D_801F2EC8),
    HOOK_AREA_LOAD_REF(63, D_801F2DD4),  HOOK_AREA_LOAD_REF(64, D_801F2DD4),  HOOK_AREA_LOAD_REF(65, D_801F50B8),
    HOOK_AREA_LOAD_REF(66, D_801F2E0C),  HOOK_AREA_LOAD_REF(67, D_801F5340),  HOOK_AREA_LOAD_REF(68, D_801F4D88),
    HOOK_AREA_LOAD_REF(69, D_801F3DAC),  HOOK_AREA_LOAD_REF(70, D_801F2C9C),  HOOK_AREA_LOAD_REF(71, D_801F30FC),
    HOOK_AREA_LOAD_REF(72, D_801F2DD4),  HOOK_AREA_LOAD_REF(73, D_801F2DD4),  HOOK_AREA_LOAD_REF(74, D_801F3C48),
    HOOK_AREA_LOAD_REF(75, D_801F576C),  HOOK_AREA_LOAD_REF(76, D_801F2CB0),  HOOK_AREA_LOAD_REF(77, D_801F6AD0),
    HOOK_AREA_LOAD_REF(78, D_801F4140),  HOOK_AREA_LOAD_REF(79, D_801F4C2C),  HOOK_AREA_LOAD_REF(80, D_801F4450),
    HOOK_AREA_LOAD_REF(81, D_801F37B8),  HOOK_AREA_LOAD_REF(82, D_801F62A8),  HOOK_AREA_LOAD_REF(83, D_801F3058),
    HOOK_AREA_LOAD_REF(84, D_801F3130),  HOOK_AREA_LOAD_REF(85, D_801F42C4),  HOOK_AREA_LOAD_REF(86, D_801F3CA8),
    HOOK_AREA_LOAD_REF(87, D_801F5594),  HOOK_AREA_LOAD_REF(88, D_801F604C),  HOOK_AREA_LOAD_REF(89, D_801F2C3C),
    HOOK_AREA_LOAD_REF(90, D_801F40EC),  HOOK_AREA_LOAD_REF(91, D_801F3B60),  HOOK_AREA_LOAD_REF(92, D_801F416C),
    HOOK_AREA_LOAD_REF(93, D_801F2C94),  HOOK_AREA_LOAD_REF(94, D_801F52F8),  HOOK_AREA_LOAD_REF(95, D_801F3E58),
    HOOK_AREA_LOAD_REF(96, D_801F3DCC),  HOOK_AREA_LOAD_REF(97, D_801F2E24),  HOOK_AREA_LOAD_REF(98, D_801F64CC),
    HOOK_AREA_LOAD_REF(99, D_801F4944),  HOOK_AREA_LOAD_REF(100, D_801F4F18), HOOK_AREA_LOAD_REF(101, D_801F30AC),
    HOOK_AREA_LOAD_REF(102, D_801F3A8C), HOOK_AREA_LOAD_REF(103, D_801F5D20), HOOK_AREA_LOAD_REF(104, D_801F6A20),
    HOOK_AREA_LOAD_REF(105, D_801F342C), HOOK_AREA_LOAD_REF(106, D_801F480C), HOOK_AREA_LOAD_REF(107, D_801F2EC4),
    HOOK_AREA_LOAD_REF(108, D_801F6328), HOOK_AREA_LOAD_REF(109, D_801F2F7C), HOOK_AREA_LOAD_REF(110, D_801F2DD4),
    HOOK_AREA_LOAD_REF(111, D_801F5B84), HOOK_AREA_LOAD_REF(112, D_801F48B8), HOOK_AREA_LOAD_REF(113, D_801F2DCC),
    HOOK_AREA_LOAD_REF(114, D_801F30C0), HOOK_AREA_LOAD_REF(115, D_801F4E4C), HOOK_AREA_LOAD_REF(116, D_801F34A4),
    HOOK_AREA_LOAD_REF(117, D_801F5594), HOOK_AREA_LOAD_REF(118, D_801F599C), HOOK_AREA_LOAD_REF(119, D_801F531C),
    HOOK_AREA_LOAD_REF(120, D_801F4EF0), HOOK_AREA_LOAD_REF(121, D_801F6770), HOOK_AREA_LOAD_REF(122, D_801F3AA0),
    HOOK_AREA_LOAD_REF(123, D_801F3B1C), HOOK_AREA_LOAD_REF(124, D_801F2DE0), HOOK_AREA_LOAD_REF(125, D_801F37F0),
    HOOK_AREA_LOAD_REF(126, D_801F33B8), HOOK_AREA_LOAD_REF(127, D_801F2D10), HOOK_AREA_LOAD_REF(128, D_801F3DA8),
    HOOK_AREA_LOAD_REF(129, D_801F2C3C), HOOK_AREA_LOAD_REF(130, D_801F5014), HOOK_AREA_LOAD_REF(131, D_801F3CB8),
    HOOK_AREA_LOAD_REF(132, D_801F4A44), HOOK_AREA_LOAD_REF(133, D_801F3DAC), HOOK_AREA_LOAD_REF(134, D_801F6374),
    HOOK_AREA_LOAD_REF(135, D_801F6A68), HOOK_AREA_LOAD_REF(136, D_801F43B4), HOOK_AREA_LOAD_REF(137, D_801F2CD0),
    HOOK_AREA_LOAD_REF(138, D_801F2C64), HOOK_AREA_LOAD_REF(139, D_801F45A0), HOOK_AREA_LOAD_REF(140, D_801F4A28),
    HOOK_AREA_LOAD_REF(141, D_801F4D50), HOOK_AREA_LOAD_REF(142, D_801F3B38), HOOK_AREA_LOAD_REF(143, D_801F52B8),
    HOOK_AREA_LOAD_REF(144, D_801F491C), HOOK_AREA_LOAD_REF(145, D_801F5C50), HOOK_AREA_LOAD_REF(146, D_801F3ABC),
    HOOK_AREA_LOAD_REF(147, D_801F37AC), HOOK_AREA_LOAD_REF(148, D_801F60F4), HOOK_AREA_LOAD_REF(149, D_801F453C),
    HOOK_AREA_LOAD_REF(150, D_801F37C0), HOOK_AREA_LOAD_REF(151, D_801F52F4), HOOK_AREA_LOAD_REF(152, D_801F4CB4),
    HOOK_AREA_LOAD_REF(153, D_801F3BB4), HOOK_AREA_LOAD_REF(154, D_801F318C), HOOK_AREA_LOAD_REF(155, D_801F2FA0),
    HOOK_AREA_LOAD_REF(156, D_801F3BB0), HOOK_AREA_LOAD_REF(157, D_801F3C30), HOOK_AREA_LOAD_REF(158, D_801F3528),
    HOOK_AREA_LOAD_REF(159, D_801F2CA4), HOOK_AREA_LOAD_REF(160, D_801F34DC), HOOK_AREA_LOAD_REF(161, D_801F34F0),
    HOOK_AREA_LOAD_REF(162, D_801F3508), HOOK_AREA_LOAD_REF(163, D_801F34D8), HOOK_AREA_LOAD_REF(164, D_801F3524),
    HOOK_AREA_LOAD_REF(165, D_801F3670), HOOK_AREA_LOAD_REF(166, D_801F38FC), HOOK_AREA_LOAD_REF(167, D_801F6870),
    HOOK_AREA_LOAD_REF(168, D_801F4F50), HOOK_AREA_LOAD_REF(169, D_801F3B58), HOOK_AREA_LOAD_REF(170, D_801F6474),
    HOOK_AREA_LOAD_REF(171, D_801F4144), HOOK_AREA_LOAD_REF(172, D_801F672C), HOOK_AREA_LOAD_REF(173, D_801F58D0),
    HOOK_AREA_LOAD_REF(174, D_801F6668), HOOK_AREA_LOAD_REF(175, D_801F531C), HOOK_AREA_LOAD_REF(176, D_801F376C),
    HOOK_AREA_LOAD_REF(177, D_801F3784), HOOK_AREA_LOAD_REF(178, D_801F3784), HOOK_AREA_LOAD_REF(179, D_801F3784),
    HOOK_AREA_LOAD_REF(180, D_801F3784), HOOK_AREA_LOAD_REF(181, D_801F3784), HOOK_AREA_LOAD_REF(182, D_801F3784),
    HOOK_AREA_LOAD_REF(183, D_801F379C), HOOK_AREA_LOAD_REF(184, D_801F379C), HOOK_AREA_LOAD_REF(185, D_801F3A44),
    HOOK_AREA_LOAD_REF(186, D_801F3B34), HOOK_AREA_LOAD_REF(187, D_801F35E0), HOOK_AREA_LOAD_REF(188, D_801F6848),
    HOOK_AREA_LOAD_REF(189, D_801F62AC), HOOK_AREA_LOAD_REF(190, D_801F2C18), HOOK_AREA_LOAD_REF(191, D_801F418C),
    HOOK_AREA_LOAD_REF(192, D_801F37C8), HOOK_AREA_LOAD_REF(193, D_801F39B8), HOOK_AREA_LOAD_REF(194, D_801F3048),
    HOOK_AREA_LOAD_REF(195, D_801F2D20), HOOK_AREA_LOAD_REF(196, D_801F42B0), HOOK_AREA_LOAD_REF(197, D_801F49E8),
    HOOK_AREA_LOAD_REF(198, D_801F4298), HOOK_AREA_LOAD_REF(199, D_801F548C),
};

/* Per-map rectangle lists. */
/* D_8017FC94 */
StoredEncounterZone g_AreaEncounterZones[MAP_ZONE_COUNT] = {
    /* list 0 */
    {2,   2,   39,  38,  2, 0,  1,   1},
    {1,   68,  12,  77,  0, 1,  1,   1},
    {28,  66,  34,  77,  0, 2,  1,   1},
    {50,  66,  61,  77,  0, 3,  1,   1},
    {91,  68,  97,  77,  0, 4,  1,   1},
    {91,  41,  97,  52,  0, 5,  1,   1},
    {86,  13,  97,  22,  0, 6,  1,   1},
    {52,  1,   63,  10,  0, 7,  1,   1},
    /* list 1 */
    {1,   1,   57,  57,  0, 0,  110, 0},
    {76,  50,  86,  59,  0, 1,  110, 0},
    {76,  26,  86,  35,  0, 2,  110, 0},
    {74,  2,   86,  11,  0, 3,  110, 0},
    /* list 2 */
    {0,   0,   255, 255, 0, 0,  2,   0},
    /* list 3 */
    {2,   2,   56,  57,  2, 0,  5,   0},
    {74,  49,  81,  56,  0, 1,  5,   0},
    {72,  23,  84,  33,  0, 2,  5,   0},
    /* list 4 */
    {1,   1,   37,  84,  0, 0,  8,   1},
    {47,  47,  80,  76,  0, 1,  7,   1},
    {47,  1,   82,  28,  0, 2,  7,   1},
    /* list 5 */
    {1,   2,   59,  48,  2, 0,  7,   0},
    {76,  32,  89,  42,  0, 1,  7,   0},
    {77,  4,   88,  11,  0, 2,  7,   0},
    {111, 27,  114, 44,  0, 3,  7,   0},
    {104, 4,   114, 9,   0, 4,  7,   0},
    /* list 6 */
    {1,   3,   87,  48,  2, 0,  5,   0},
    /* list 7 */
    {2,   2,   39,  38,  2, 0,  0,   0},
    {1,   68,  12,  77,  0, 1,  0,   0},
    {28,  66,  34,  77,  0, 2,  0,   0},
    {50,  66,  61,  77,  0, 3,  0,   0},
    {91,  68,  97,  77,  0, 4,  0,   0},
    {91,  41,  97,  52,  0, 5,  0,   0},
    {86,  13,  97,  22,  0, 6,  0,   0},
    {52,  1,   63,  10,  0, 7,  0,   0},
    /* list 8 */
    {2,   2,   56,  57,  2, 0,  10,  0},
    {74,  49,  81,  56,  0, 1,  10,  0},
    {72,  23,  84,  33,  0, 2,  10,  0},
    /* list 9 */
    {1,   3,   87,  48,  2, 0,  10,  0},
    /* list 10 */
    {1,   2,   59,  47,  2, 0,  7,   0},
    {78,  32,  89,  42,  0, 1,  7,   0},
    {77,  4,   88,  11,  0, 2,  7,   0},
    {93,  17,  97,  21,  0, 0,  7,   0},
    {103, 3,   114, 9,   0, 3,  7,   0},
    {111, 27,  114, 44,  0, 4,  7,   0},
    {0,   0,   255, 255, 0, 0,  7,   0},
    /* list 11 */
    {1,   2,   59,  48,  0, 0,  12,  0},
    {76,  32,  89,  42,  0, 1,  12,  0},
    {77,  4,   88,  11,  0, 2,  12,  0},
    {111, 27,  114, 44,  0, 3,  12,  0},
    {104, 4,   114, 9,   0, 4,  12,  0},
    /* list 12 */
    {1,   2,   59,  48,  2, 0,  6,   1},
    {76,  32,  89,  42,  0, 1,  6,   1},
    {77,  4,   88,  11,  0, 2,  6,   1},
    {111, 27,  114, 44,  0, 3,  6,   1},
    {104, 4,   114, 9,   0, 4,  6,   1},
    /* list 13 */
    {2,   3,   77,  65,  0, 0,  16,  0},
    {4,   80,  12,  87,  0, 1,  16,  0},
    /* list 14 */
    {2,   3,   77,  65,  0, 0,  16,  0},
    {4,   80,  12,  87,  0, 1,  16,  0},
    /* list 15 */
    {0,   0,   10,  12,  0, 1,  16,  0},
    {0,   34,  17,  83,  2, 0,  16,  0},
    {18,  0,   78,  83,  2, 0,  16,  0},
    /* list 16 */
    {1,   1,   255, 255, 5, 0,  2,   1},
    /* list 17 */
    {0,   0,   10,  12,  0, 1,  16,  0},
    {0,   34,  17,  83,  0, 0,  16,  0},
    {18,  0,   78,  83,  0, 0,  16,  0},
    /* list 18 */
    {2,   3,   58,  77,  2, 0,  2,   1},
    /* list 19 */
    {2,   3,   58,  77,  2, 0,  19,  0},
    /* list 20 */
    {2,   2,   51,  51,  3, 0,  3,   1},
    /* list 21 */
    {6,   8,   53,  46,  0, 0,  5,   1},
    {64,  2,   77,  11,  0, 1,  5,   1},
    /* list 22 */
    {1,   1,   34,  80,  3, 0,  24,  0},
    {35,  1,   43,  49,  3, 0,  24,  0},
    {51,  1,   71,  24,  0, 1,  24,  0},
    {76,  1,   97,  32,  0, 2,  24,  0},
    {36,  55,  49,  79,  3, 3,  24,  0},
    {55,  37,  70,  73,  3, 4,  24,  0},
    {73,  60,  100, 77,  3, 5,  24,  0},
    /* list 23 */
    {1,   3,   42,  99,  2, 0,  27,  0},
    {42,  34,  75,  100, 2, 0,  27,  0},
    {69,  3,   77,  12,  0, 1,  27,  0},
    /* list 24 */
    {0,   0,   73,  79,  0, 0,  255, 0},
    {88,  1,   120, 34,  0, 1,  255, 0},
    {132, 16,  160, 39,  0, 2,  255, 0},
    {190, 0,   198, 16,  0, 3,  255, 0},
    {160, 16,  188, 39,  0, 4,  255, 0},
    /* list 25 */
    {5,   2,   21,  97,  0, 0,  255, 0},
    {38,  2,   43,  97,  0, 1,  255, 0},
    /* list 26 */
    {21,  1,   79,  94,  0, 0,  30,  0},
    {2,   2,   13,  16,  0, 1,  30,  0},
    /* list 27 */
    {2,   1,   41,  76,  2, 0,  33,  0},
    {48,  1,   78,  37,  2, 1,  33,  0},
    {48,  1,   78,  74,  2, 2,  33,  0},
    {90,  3,   96,  10,  2, 3,  33,  0},
    {90,  69,  96,  76,  0, 4,  33,  0},
    /* list 28 */
    {2,   1,   78,  62,  2, 0,  38,  0},
    {2,   85,  77,  97,  0, 1,  35,  0},
    /* list 29 */
    {2,   2,   51,  51,  3, 0,  3,   1},
    /* list 30 */
    {1,   1,   30,  70,  0, 0,  40,  0},
    /* list 31 */
    {0,   0,   10,  210, 0, 0,  3,   0},
    /* list 32 */
    {0,   0,   73,  79,  0, 0,  107, 0},
    {88,  1,   120, 34,  0, 1,  107, 0},
    {132, 16,  160, 39,  0, 2,  107, 0},
    {190, 0,   198, 16,  0, 3,  107, 0},
    {160, 16,  188, 39,  0, 4,  107, 0},
    {1,   1,   255, 255, 0, 5,  255, 0},
    /* list 33 */
    {1,   1,   255, 255, 5, 0,  19,  0},
    /* list 34 */
    {0,   0,   255, 255, 0, 0,  107, 0},
    /* list 35 */
    {0,   0,   82,  84,  2, 0,  44,  0},
    /* list 36 */
    {0,   0,   43,  43,  2, 0,  2,   1},
    {62,  0,   77,  13,  2, 1,  2,   1},
    {64,  28,  79,  43,  2, 2,  123, 0},
    /* list 37 */
    {1,   1,   60,  67,  0, 0,  45,  0},
    {75,  1,   86,  9,   0, 1,  45,  0},
    {73,  24,  85,  30,  0, 2,  45,  0},
    {75,  56,  87,  68,  0, 3,  45,  0},
    {99,  1,   112, 13,  0, 4,  45,  0},
    {100, 28,  112, 34,  0, 5,  45,  0},
    {100, 48,  112, 55,  0, 6,  45,  0},
    {100, 56,  112, 62,  0, 7,  45,  0},
    {100, 63,  112, 68,  0, 8,  45,  0},
    /* list 38 */
    {1,   1,   50,  59,  0, 0,  45,  0},
    {63,  1,   73,  13,  0, 1,  45,  0},
    {87,  1,   100, 19,  0, 2,  45,  0},
    {115, 1,   128, 19,  0, 3,  45,  0},
    {63,  25,  74,  36,  0, 4,  45,  0},
    {85,  45,  97,  58,  0, 5,  45,  0},
    {110, 40,  128, 58,  0, 6,  45,  0},
    /* list 39 */
    {2,   1,   50,  78,  0, 0,  46,  0},
    {63,  1,   74,  12,  0, 1,  46,  0},
    {87,  12,  98,  23,  0, 2,  46,  0},
    {63,  25,  74,  36,  0, 3,  46,  0},
    {86,  37,  98,  53,  0, 4,  46,  0},
    {62,  47,  72,  56,  0, 5,  46,  0},
    {63,  68,  72,  78,  0, 6,  46,  0},
    {86,  62,  98,  78,  0, 7,  46,  0},
    /* list 40 */
    {2,   5,   35,  38,  3, 0,  48,  0},
    {48,  1,   71,  20,  3, 1,  48,  0},
    {75,  1,   90,  29,  3, 2,  48,  0},
    {103, 1,   131, 37,  3, 3,  48,  0},
    {144, 1,   152, 10,  3, 4,  48,  0},
    {170, 1,   186, 17,  0, 5,  48,  0},
    {144, 28,  154, 39,  0, 6,  48,  0},
    {170, 30,  181, 38,  3, 7,  48,  0},
    /* list 41 */
    {1,   1,   21,  24,  0, 0,  46,  0},
    {26,  7,   45,  53,  0, 1,  49,  0},
    {46,  7,   61,  18,  0, 1,  49,  0},
    {61,  27,  97,  53,  0, 2,  46,  0},
    {82,  1,   112, 13,  0, 3,  49,  0},
    {127, 1,   143, 28,  0, 4,  46,  0},
    /* list 42 */
    {1,   1,   47,  55,  2, 0,  64,  0},
    {61,  1,   79,  34,  2, 1,  48,  0},
    {64,  52,  71,  59,  2, 2,  48,  0},
    {91,  48,  127, 58,  2, 3,  48,  0},
    /* list 43 */
    {1,   1,   43,  36,  0, 0,  12,  1},
    {57,  4,   80,  14,  0, 1,  12,  1},
    {78,  28,  83,  35,  0, 2,  12,  1},
    /* list 44 */
    {1,   1,   26,  33,  3, 0,  48,  0},
    {40,  1,   69,  20,  3, 1,  48,  0},
    {83,  1,   109, 16,  3, 2,  48,  0},
    {129, 1,   134, 23,  3, 3,  48,  0},
    {148, 1,   154, 21,  3, 4,  48,  0},
    {83,  30,  93,  38,  3, 5,  48,  0},
    {108, 29,  118, 38,  3, 6,  48,  0},
    {170, 30,  179, 38,  3, 7,  48,  0},
    /* list 45 */
    {1,   1,   255, 255, 5, 0,  2,   1},
    /* list 46 */
    {1,   1,   37,  76,  0, 0,  2,   1},
    {51,  10,  62,  29,  0, 1,  2,   1},
    {51,  44,  61,  53,  0, 2,  2,   1},
    /* list 47 */
    {1,   1,   47,  58,  0, 0,  2,   1},
    {89,  1,   131, 23,  0, 1,  39,  0},
    {123, 50,  131, 58,  0, 2,  46,  0},
    /* list 48 */
    {1,   1,   30,  30,  0, 0,  48,  0},
    {48,  2,   67,  19,  3, 1,  48,  0},
    {94,  1,   107, 33,  3, 2,  48,  0},
    {122, 1,   141, 20,  0, 3,  48,  0},
    {1,   40,  9,   48,  3, 4,  48,  0},
    {69,  27,  82,  46,  3, 5,  48,  0},
    /* list 49 */
    {1,   1,   78,  70,  0, 0,  16,  0},
    {2,   28,  20,  94,  0, 1,  16,  0},
    {36,  82,  47,  92,  0, 2,  16,  0},
    {63,  82,  84,  100, 0, 3,  16,  0},
    /* list 50 */
    {1,   1,   48,  76,  0, 0,  52,  0},
    {1,   91,  14,  103, 0, 1,  52,  0},
    {33,  91,  46,  103, 0, 2,  52,  0},
    {1,   117, 14,  129, 0, 3,  52,  0},
    {33,  117, 46,  129, 0, 4,  52,  0},
    {1,   143, 6,   151, 0, 5,  52,  0},
    {21,  140, 26,  148, 0, 6,  52,  0},
    {42,  149, 47,  157, 0, 7,  52,  0},
    /* list 51 */
    {1,   1,   48,  77,  2, 0,  54,  0},
    /* list 52 */
    {0,   8,   56,  41,  2, 0,  56,  0},
    {56,  21,  75,  42,  2, 1,  56,  0},
    {91,  1,   165, 37,  2, 2,  56,  0},
    /* list 53 */
    {0,   0,   43,  47,  0, 0,  77,  0},
    {55,  7,   68,  18,  0, 1,  77,  0},
    /* list 54 */
    {0,   0,   53,  59,  2, 0,  76,  0},
    /* list 55 */
    {0,   0,   59,  39,  2, 0,  121, 0},
    /* list 56 */
    {1,   1,   54,  58,  2, 0,  24,  0},
    {55,  1,   79,  40,  2, 1,  24,  0},
    {79,  45,  85,  58,  2, 2,  24,  0},
    {86,  1,   130, 58,  2, 2,  24,  0},
    {138, 2,   157, 54,  2, 3,  24,  0},
    /* list 57 */
    {1,   1,   53,  84,  2, 0,  66,  0},
    {65,  0,   92,  16,  2, 1,  66,  0},
    {63,  28,  73,  41,  2, 2,  66,  0},
    {83,  28,  93,  41,  2, 3,  66,  0},
    {71,  51,  80,  62,  2, 4,  66,  0},
    {64,  73,  73,  83,  2, 5,  66,  0},
    {83,  73,  92,  83,  2, 6,  66,  0},
    /* list 58 */
    {1,   1,   43,  53,  2, 0,  131, 0},
    {54,  2,   67,  20,  2, 1,  131, 0},
    {79,  1,   91,  23,  2, 2,  131, 0},
    {116, 1,   143, 18,  2, 3,  131, 0},
    {56,  35,  69,  47,  2, 4,  131, 0},
    {81,  34,  92,  47,  2, 5,  131, 0},
    {116, 36,  143, 53,  2, 6,  131, 0},
    /* list 59 */
    {0,   0,   56,  49,  2, 0,  2,   1},
    {66,  0,   78,  11,  0, 1,  2,   1},
    {64,  34,  79,  49,  0, 2,  123, 0},
    /* list 60 */
    {0,   0,   69,  99,  2, 0,  120, 0},
    /* list 61 */
    {0,   0,   255, 255, 2, 0,  5,   0},
    /* list 62 */
    {0,   0,   52,  55,  2, 0,  2,   1},
    {62,  0,   78,  15,  2, 1,  2,   1},
    /* list 63 */
    {0,   0,   255, 255, 3, 0,  3,   1},
    /* list 64 */
    {0,   0,   255, 255, 3, 0,  3,   1},
    /* list 65 */
    {0,   0,   255, 255, 5, 0,  2,   1},
    /* list 66 */
    {2,   2,   40,  45,  2, 0,  3,   1},
    {54,  4,   69,  17,  2, 1,  3,   1},
    /* list 67 */
    {1,   1,   63,  74,  0, 0,  68,  0},
    {51,  85,  62,  97,  0, 1,  68,  0},
    /* list 68 */
    {5,   4,   62,  63,  2, 0,  124, 0},
    {9,   80,  34,  96,  2, 1,  124, 0},
    /* list 69 */
    {1,   3,   59,  78,  2, 0,  2,   1},
    {86,  1,   97,  11,  0, 1,  2,   1},
    /* list 70 */
    {0,   0,   68,  79,  2, 0,  71,  0},
    {78,  48,  95,  78,  2, 1,  71,  0},
    {73,  0,   99,  38,  2, 2,  71,  0},
    /* list 71 */
    {1,   57,  48,  148, 2, 0,  81,  0},
    {2,   1,   20,  26,  2, 1,  81,  0},
    {34,  3,   48,  22,  2, 2,  81,  0},
    {9,   35,  20,  45,  2, 3,  81,  0},
    {35,  40,  47,  51,  2, 4,  81,  0},
    /* list 72 */
    {0,   0,   255, 255, 3, 0,  3,   1},
    /* list 73 */
    {0,   0,   255, 255, 3, 0,  3,   1},
    /* list 74 */
    {3,   3,   66,  43,  2, 0,  0,   0},
    {86,  2,   96,  16,  2, 1,  0,   0},
    {110, 1,   119, 17,  2, 2,  0,   0},
    {131, 2,   141, 19,  2, 3,  0,   0},
    {157, 1,   174, 19,  2, 4,  0,   0},
    {86,  30,  94,  42,  2, 5,  0,   0},
    {113, 31,  124, 41,  2, 6,  0,   0},
    /* list 75 */
    {1,   1,   58,  75,  2, 0,  87,  0},
    {1,   98,  32,  118, 2, 1,  87,  0},
    /* list 76 */
    {0,   0,   79,  99,  2, 0,  89,  0},
    /* list 77 */
    {0,   0,   71,  58,  2, 0,  91,  0},
    {104, 0,   128, 29,  2, 1,  93,  0},
    {88,  33,  103, 58,  0, 2,  91,  0},
    /* list 78 */
    {1,   131, 27,  179, 2, 0,  74,  0},
    {32,  169, 41,  177, 2, 1,  74,  0},
    {30,  110, 43,  143, 2, 0,  74,  0},
    {2,   72,  41,  94,  2, 3,  74,  0},
    {2,   36,  41,  58,  2, 4,  74,  0},
    {2,   1,   41,  23,  2, 5,  74,  0},
    /* list 79 */
    {2,   1,   15,  25,  2, 0,  74,  0},
    {29,  1,   36,  17,  2, 1,  74,  0},
    {49,  1,   56,  13,  2, 2,  74,  0},
    {68,  1,   74,  14,  2, 3,  74,  0},
    {87,  1,   94,  17,  2, 4,  74,  0},
    {126, 1,   132, 13,  2, 5,  74,  0},
    {35,  26,  68,  33,  2, 6,  74,  0},
    {81,  29,  107, 33,  2, 7,  74,  0},
    {108, 14,  117, 33,  2, 7,  74,  0},
    {131, 27,  157, 31,  2, 8,  74,  0},
    {158, 11,  175, 34,  2, 8,  74,  0},
    {180, 3,   219, 25,  2, 9,  74,  0},
    /* list 80 */
    {2,   1,   15,  25,  2, 0,  74,  0},
    {29,  1,   36,  17,  2, 1,  74,  0},
    {49,  1,   56,  13,  2, 2,  74,  0},
    {68,  1,   74,  14,  2, 3,  74,  0},
    {87,  1,   94,  17,  2, 4,  74,  0},
    {126, 1,   132, 13,  2, 5,  74,  0},
    {35,  26,  68,  33,  2, 6,  74,  0},
    {81,  29,  107, 13,  2, 7,  74,  0},
    {108, 14,  117, 33,  2, 7,  74,  0},
    {131, 27,  157, 31,  2, 8,  74,  0},
    {158, 11,  175, 34,  2, 8,  74,  0},
    {179, 0,   221, 28,  2, 9,  74,  0},
    /* list 81 */
    {2,   1,   15,  25,  2, 0,  74,  0},
    {29,  1,   36,  17,  2, 1,  74,  0},
    {49,  1,   56,  13,  2, 2,  74,  0},
    {68,  1,   74,  14,  2, 3,  74,  0},
    {87,  1,   94,  17,  2, 4,  74,  0},
    {126, 1,   132, 13,  2, 5,  74,  0},
    {35,  26,  68,  33,  2, 6,  74,  0},
    {81,  29,  107, 13,  2, 7,  74,  0},
    {108, 14,  117, 33,  2, 7,  74,  0},
    {131, 27,  157, 31,  2, 8,  74,  0},
    {158, 11,  175, 34,  2, 8,  74,  0},
    {180, 3,   219, 25,  2, 9,  74,  0},
    /* list 82 */
    {1,   1,   81,  74,  2, 0,  62,  0},
    {65,  79,  82,  93,  0, 1,  255, 0},
    /* list 83 */
    {17,  45,  78,  98,  1, 0,  80,  0},
    {1,   1,   49,  28,  2, 1,  80,  0},
    {71,  1,   78,  23,  2, 2,  80,  0},
    /* list 84 */
    {1,   1,   57,  31,  2, 0,  80,  0},
    {7,   56,  23,  98,  2, 1,  80,  0},
    {52,  50,  65,  83,  2, 2,  80,  0},
    {53,  85,  65,  95,  0, 3,  80,  0},
    /* list 85 */
    {1,   1,   78,  98,  0, 0,  80,  0},
    /* list 86 */
    {1,   1,   68,  41,  2, 0,  91,  0},
    {42,  55,  68,  67,  2, 1,  91,  0},
    /* list 87 */
    {0,   0,   255, 255, 5, 0,  2,   1},
    /* list 88 */
    {0,   0,   255, 255, 5, 0,  2,   1},
    /* list 89 */
    {0,   0,   255, 255, 2, 0,  40,  0},
    /* list 90 */
    {0,   0,   43,  47,  0, 0,  13,  1},
    {55,  7,   68,  18,  0, 1,  13,  1},
    /* list 91 */
    {0,   0,   79,  64,  2, 0,  5,   0},
    /* list 92 */
    {0,   0,   255, 255, 2, 0,  60,  0},
    /* list 93 */
    {0,   0,   49,  64,  2, 0,  2,   1},
    /* list 94 */
    {0,   0,   99,  79,  2, 0,  66,  0},
    /* list 95 */
    {0,   0,   255, 255, 2, 0,  5,   0},
    /* list 96 */
    {0,   0,   255, 255, 2, 0,  5,   0},
    /* list 97 */
    {1,   1,   83,  88,  2, 0,  54,  0},
    /* list 98 */
    {27,  8,   85,  66,  2, 0,  67,  0},
    {1,   1,   10,  22,  2, 1,  67,  0},
    /* list 99 */
    {1,   101, 51,  179, 2, 0,  81,  0},
    {32,  78,  47,  101, 0, 1,  81,  0},
    {1,   30,  11,  42,  0, 2,  81,  0},
    {1,   1,   13,  14,  0, 3,  81,  0},
    {32,  1,   51,  20,  0, 4,  81,  0},
    {0,   0,   255, 255, 0, 10, 81,  0},
    /* list 100 */
    {0,   0,   57,  58,  2, 0,  2,   1},
    {64,  0,   79,  14,  2, 1,  2,   1},
    {72,  22,  79,  35,  2, 2,  46,  0},
    {64,  45,  79,  59,  2, 3,  123, 0},
    /* list 101 */
    {0,   0,   50,  46,  2, 0,  128, 0},
    {64,  0,   77,  13,  2, 1,  129, 0},
    /* list 102 */
    {1,   49,  47,  112, 2, 0,  90,  0},
    {48,  79,  68,  112, 2, 0,  90,  0},
    {1,   1,   39,  43,  2, 1,  90,  0},
    {40,  1,   65,  24,  2, 1,  90,  0},
    {48,  32,  68,  53,  2, 2,  90,  0},
    /* list 103 */
    {20,  5,   97,  77,  2, 0,  90,  0},
    {1,   1,   14,  27,  2, 1,  90,  0},
    /* list 104 */
    {0,   0,   255, 255, 2, 0,  9,   1},
    /* list 105 */
    {0,   0,   29,  79,  2, 0,  24,  0},
    {53,  0,   80,  60,  2, 1,  24,  0},
    /* list 106 */
    {0,   0,   48,  49,  2, 0,  24,  0},
    {69,  0,   99,  25,  2, 1,  24,  0},
    {72,  60,  99,  76,  2, 2,  24,  0},
    /* list 107 */
    {0,   0,   33,  90,  3, 0,  24,  0},
    {33,  0,   43,  75,  3, 0,  24,  0},
    {44,  0,   61,  40,  3, 0,  24,  0},
    {28,  91,  65,  119, 2, 1,  24,  0},
    {35,  76,  65,  90,  2, 1,  24,  0},
    {44,  47,  65,  75,  2, 1,  24,  0},
    /* list 108 */
    {0,   40,  68,  99,  2, 0,  107, 0},
    {0,   2,   13,  17,  2, 1,  107, 0},
    {34,  6,   53,  21,  0, 2,  107, 0},
    {67,  0,   78,  12,  2, 3,  107, 0},
    /* list 109 */
    {20,  0,   30,  9,   2, 0,  107, 0},
    {49,  1,   78,  7,   2, 1,  107, 0},
    {0,   5,   9,   43,  2, 2,  107, 0},
    {10,  24,  37,  36,  2, 2,  107, 0},
    {53,  25,  78,  32,  2, 3,  107, 0},
    {16,  46,  36,  65,  2, 4,  107, 0},
    {1,   70,  40,  98,  2, 5,  107, 0},
    {46,  50,  78,  98,  2, 6,  107, 0},
    /* list 110 */
    {0,   0,   255, 255, 3, 0,  3,   1},
    /* list 111 */
    {0,   212, 30,  248, 2, 0,  91,  0},
    {0,   170, 29,  199, 0, 1,  91,  0},
    {0,   127, 31,  156, 2, 2,  91,  0},
    {0,   89,  20,  109, 2, 3,  91,  0},
    {0,   44,  31,  67,  2, 4,  91,  0},
    {0,   0,   22,  21,  2, 5,  91,  0},
    /* list 112 */
    {0,   0,   40,  38,  0, 0,  91,  0},
    {0,   57,  11,  66,  2, 1,  91,  0},
    {26,  59,  35,  71,  2, 2,  91,  0},
    {0,   75,  25,  99,  0, 3,  91,  0},
    {43,  26,  79,  53,  2, 4,  91,  0},
    {38,  54,  79,  99,  2, 4,  91,  0},
    {47,  0,   79,  18,  2, 5,  91,  0},
    /* list 113 */
    {0,   0,   59,  39,  2, 0,  93,  0},
    /* list 114 */
    {0,   0,   55,  59,  2, 0,  2,   1},
    {64,  0,   78,  13,  2, 1,  2,   1},
    /* list 115 */
    {0,   0,   255, 255, 5, 0,  2,   1},
    /* list 116 */
    {0,   0,   51,  59,  2, 0,  2,   1},
    {61,  0,   78,  13,  2, 1,  2,   1},
    {65,  45,  79,  59,  2, 2,  123, 0},
    /* list 117 */
    {1,   1,   45,  40,  2, 0,  97,  0},
    {1,   66,  20,  78,  2, 1,  97,  0},
    {60,  2,   69,  10,  2, 2,  97,  0},
    {83,  6,   93,  16,  0, 3,  97,  0},
    {77,  37,  97,  51,  2, 4,  97,  0},
    {66,  73,  98,  78,  2, 5,  97,  0},
    /* list 118 */
    {1,   1,   20,  32,  2, 0,  97,  0},
    {27,  3,   41,  16,  2, 1,  97,  0},
    {57,  2,   78,  29,  2, 2,  97,  0},
    {1,   51,  19,  73,  2, 3,  97,  0},
    {33,  63,  77,  98,  2, 4,  97,  0},
    /* list 119 */
    {56,  43,  98,  78,  2, 0,  97,  0},
    {1,   1,   18,  20,  0, 1,  97,  0},
    {1,   45,  22,  58,  2, 2,  97,  0},
    /* list 120 */
    {0,   0,   59,  32,  2, 0,  131, 0},
    {0,   46,  13,  57,  2, 1,  131, 0},
    {45,  46,  58,  57,  2, 2,  131, 0},
    {0,   68,  22,  91,  2, 3,  131, 0},
    {35,  68,  57,  91,  2, 4,  131, 0},
    {23,  105, 49,  127, 2, 5,  10,  1},
    /* list 121 */
    {0,   0,   255, 255, 0, 0,  134, 0},
    /* list 122 */
    {0,   0,   255, 255, 2, 0,  121, 0},
    /* list 123 */
    {0,   0,   255, 255, 2, 0,  121, 0},
    /* list 124 */
    {0,   0,   255, 255, 3, 0,  3,   1},
    /* list 125 */
    {0,   0,   255, 255, 3, 0,  3,   1},
    /* list 126 */
    {0,   0,   119, 59,  2, 0,  112, 0},
    /* list 127 */
    {0,   0,   65,  84,  2, 0,  97,  0},
    {77,  47,  90,  57,  2, 1,  97,  0},
    {76,  71,  91,  83,  2, 2,  97,  0},
    /* list 128 */
    {0,   0,   69,  78,  2, 0,  136, 0},
    {84,  52,  94,  62,  2, 1,  11,  1},
    {82,  28,  97,  38,  2, 2,  11,  1},
    {76,  2,   97,  13,  2, 3,  11,  1},
    /* list 129 */
    {0,   0,   255, 255, 2, 0,  40,  0},
    /* list 130 */
    {0,   0,   54,  65,  2, 0,  131, 0},
    {0,   76,  14,  89,  2, 1,  131, 0},
    {33,  76,  46,  91,  2, 2,  131, 0},
    {0,   108, 13,  115, 2, 3,  131, 0},
    {38,  103, 52,  116, 2, 4,  131, 0},
    {0,   126, 16,  143, 2, 5,  131, 0},
    {40,  129, 53,  143, 2, 6,  131, 0},
    /* list 131 */
    {0,   0,   76,  60,  2, 0,  136, 0},
    {1,   88,  10,  98,  2, 1,  11,  1},
    {26,  88,  41,  98,  2, 2,  11,  1},
    {56,  87,  74,  98,  2, 3,  11,  1},
    /* list 132 */
    {0,   0,   99,  60,  2, 0,  136, 0},
    {1,   65,  10,  75,  2, 1,  136, 0},
    {23,  68,  38,  78,  2, 2,  136, 0},
    {78,  67,  99,  78,  2, 3,  136, 0},
    /* list 133 */
    {0,   0,   79,  61,  2, 0,  138, 0},
    {1,   88,  10,  98,  2, 1,  138, 0},
    {26,  88,  41,  98,  2, 2,  138, 0},
    {56,  87,  74,  98,  2, 3,  138, 0},
    /* list 134 */
    {0,   0,   119, 59,  2, 0,  119, 0},
    /* list 135 */
    {0,   0,   49,  27,  0, 0,  139, 0},
    {0,   34,  21,  46,  3, 1,  139, 0},
    {0,   52,  8,   59,  3, 2,  139, 0},
    {37,  38,  49,  65,  3, 3,  139, 0},
    {0,   73,  28,  96,  3, 4,  139, 0},
    {37,  78,  48,  90,  3, 5,  139, 0},
    {0,   109, 24,  127, 3, 6,  139, 0},
    {40,  104, 48,  119, 3, 7,  139, 0},
    {0,   152, 19,  159, 3, 8,  139, 0},
    {32,  137, 49,  159, 3, 9,  139, 0},
    /* list 136 */
    {0,   0,   34,  24,  3, 0,  139, 0},
    {0,   24,  14,  40,  3, 1,  139, 0},
    {0,   58,  23,  68,  3, 2,  139, 0},
    {40,  36,  57,  45,  3, 3,  139, 0},
    {46,  60,  58,  76,  3, 4,  139, 0},
    {0,   81,  15,  95,  0, 5,  139, 0},
    {24,  119, 58,  126, 3, 6,  139, 0},
    /* list 137 */
    {0,   0,   255, 255, 2, 0,  139, 0},
    /* list 138 */
    {0,   0,   66,  77,  2, 0,  91,  0},
    /* list 139 */
    {0,   0,   53,  40,  2, 0,  91,  0},
    {54,  0,   74,  15,  2, 0,  91,  0},
    {68,  31,  89,  52,  2, 1,  91,  0},
    {87,  2,   98,  21,  0, 2,  91,  0},
    {55,  63,  71,  77,  0, 3,  91,  0},
    {1,   66,  16,  79,  2, 4,  91,  0},
    {29,  68,  41,  78,  2, 5,  91,  0},
    /* list 140 */
    {0,   0,   99,  42,  2, 0,  91,  0},
    {29,  43,  99,  79,  2, 1,  91,  0},
    {0,   63,  14,  77,  2, 2,  91,  0},
    {0,   0,   42,  11,  2, 3,  91,  0},
    /* list 141 */
    {24,  0,   106, 20,  2, 0,  80,  0},
    {24,  29,  106, 73,  2, 1,  80,  0},
    {0,   3,   22,  61,  2, 2,  80,  0},
    /* list 142 */
    {10,  9,   24,  63,  2, 1,  80,  0},
    {53,  8,   84,  15,  2, 2,  80,  0},
    {27,  30,  58,  46,  2, 3,  80,  0},
    {0,   0,   99,  79,  2, 0,  80,  0},
    /* list 143 */
    {0,   0,   68,  62,  2, 0,  111, 0},
    {44,  90,  68,  111, 2, 1,  111, 0},
    {1,   73,  15,  88,  2, 2,  111, 0},
    {0,   98,  15,  112, 2, 3,  111, 0},
    {28,  77,  37,  84,  2, 4,  111, 0},
    {27,  103, 34,  112, 2, 5,  111, 0},
    /* list 144 */
    {6,   55,  32,  72,  2, 0,  111, 0},
    {0,   0,   10,  42,  2, 1,  111, 0},
    {27,  22,  45,  37,  2, 2,  111, 0},
    {18,  0,   40,  7,   2, 3,  111, 0},
    {59,  0,   70,  11,  2, 4,  111, 0},
    {65,  32,  75,  42,  2, 5,  111, 0},
    /* list 145 */
    {0,   0,   71,  56,  2, 0,  91,  0},
    {1,   57,  14,  78,  2, 1,  91,  0},
    {28,  63,  40,  76,  2, 2,  91,  0},
    {61,  61,  70,  74,  2, 3,  91,  0},
    {0,   88,  22,  109, 2, 4,  91,  0},
    {43,  90,  70,  108, 0, 5,  91,  0},
    /* list 146 */
    {0,   0,   46,  59,  2, 0,  2,   1},
    {62,  32,  78,  59,  2, 1,  2,   1},
    /* list 147 */
    {0,   0,   63,  59,  2, 0,  140, 0},
    {69,  0,   105, 13,  2, 1,  140, 0},
    {115, 0,   132, 21,  2, 2,  140, 0},
    {69,  23,  82,  35,  2, 3,  140, 0},
    {93,  23,  106, 36,  2, 4,  140, 0},
    {69,  45,  82,  58,  2, 5,  140, 0},
    {100, 42,  132, 59,  2, 6,  140, 0},
    /* list 148 */
    {0,   0,   54,  66,  2, 0,  140, 0},
    {59,  0,   89,  41,  0, 1,  140, 0},
    {90,  26,  105, 38,  0, 1,  140, 0},
    {99,  0,   117, 17,  2, 2,  140, 0},
    {68,  53,  79,  64,  0, 3,  140, 0},
    {98,  46,  118, 66,  2, 4,  140, 0},
    /* list 149 */
    {0,   0,   42,  49,  2, 0,  140, 0},
    /* list 150 */
    {0,   0,   42,  65,  2, 0,  16,  0},
    {54,  7,   66,  18,  2, 1,  16,  0},
    {54,  29,  66,  40,  2, 2,  16,  0},
    {54,  50,  66,  62,  2, 3,  16,  0},
    {54,  74,  66,  86,  2, 4,  16,  0},
    /* list 151 */
    {0,   0,   255, 255, 5, 0,  2,   1},
    /* list 152 */
    {0,   0,   255, 255, 5, 0,  2,   1},
    /* list 153 */
    {0,   0,   43,  47,  0, 0,  14,  1},
    {55,  7,   68,  18,  0, 1,  14,  1},
    /* list 154 */
    {0,   0,   43,  47,  0, 0,  14,  1},
    {55,  7,   68,  18,  0, 1,  14,  1},
    /* list 155 */
    {0,   0,   36,  71,  2, 0,  112, 0},
    {37,  21,  70,  52,  2, 0,  112, 0},
    {54,  0,   69,  13,  2, 1,  112, 0},
    {81,  0,   98,  23,  2, 2,  112, 0},
    {52,  65,  67,  78,  2, 3,  112, 0},
    {81,  54,  98,  78,  2, 4,  112, 0},
    /* list 156 */
    {0,   0,   255, 255, 2, 0,  3,   1},
    /* list 157 */
    {33,  17,  46,  22,  2, 1,  56,  0},
    {41,  23,  46,  32,  2, 1,  56,  0},
    {47,  17,  50,  24,  2, 2,  56,  0},
    {19,  23,  32,  32,  2, 3,  56,  0},
    {33,  23,  40,  32,  2, 4,  56,  0},
    {15,  41,  24,  50,  2, 5,  56,  0},
    {33,  33,  50,  50,  2, 6,  56,  0},
    {25,  51,  32,  60,  2, 7,  56,  0},
    {33,  51,  42,  56,  2, 8,  56,  0},
    {13,  61,  32,  64,  2, 9,  56,  0},
    {43,  61,  52,  67,  2, 10, 56,  0},
    {0,   0,   79,  79,  2, 0,  56,  0},
    /* list 158 */
    {1,   13,  14,  28,  2, 0,  56,  0},
    {25,  1,   40,  13,  2, 1,  56,  0},
    /* list 159 */
    {1,   13,  14,  28,  2, 0,  56,  0},
    {27,  1,   42,  14,  2, 1,  56,  0},
    /* list 160 */
    {1,   13,  14,  28,  2, 0,  56,  0},
    {27,  1,   42,  14,  2, 1,  56,  0},
    /* list 161 */
    {1,   13,  16,  28,  2, 0,  56,  0},
    {29,  1,   42,  16,  2, 1,  56,  0},
    /* list 162 */
    {1,   13,  16,  26,  2, 0,  56,  0},
    {27,  1,   40,  16,  2, 1,  56,  0},
    /* list 163 */
    {1,   13,  16,  26,  2, 0,  56,  0},
    {27,  1,   42,  14,  2, 1,  56,  0},
    /* list 164 */
    {1,   13,  15,  25,  2, 0,  56,  0},
    {27,  1,   39,  15,  2, 1,  56,  0},
    /* list 165 */
    {1,   13,  16,  26,  2, 0,  56,  0},
    {27,  1,   42,  14,  2, 1,  56,  0},
    /* list 166 */
    {1,   13,  13,  28,  2, 0,  56,  0},
    {27,  1,   42,  14,  2, 1,  56,  0},
    {59,  1,   74,  14,  2, 2,  56,  0},
    {92,  2,   105, 17,  2, 3,  56,  0},
    /* list 167 */
    {0,   59,  49,  123, 2, 0,  140, 0},
    {0,   130, 49,  159, 2, 1,  140, 0},
    {20,  1,   49,  20,  2, 2,  140, 0},
    {4,   21,  49,  41,  2, 2,  140, 0},
    {32,  46,  48,  57,  2, 3,  140, 0},
    {0,   0,   5,   5,   2, 4,  140, 0},
    /* list 168 */
    {0,   0,   53,  44,  2, 0,  140, 0},
    {65,  0,   76,  15,  2, 1,  140, 0},
    {65,  31,  80,  42,  2, 2,  140, 0},
    {93,  23,  114, 43,  0, 3,  140, 0},
    {121, 0,   133, 20,  2, 4,  140, 0},
    {148, 12,  167, 35,  2, 5,  140, 0},
    {131, 36,  167, 43,  2, 5,  140, 0},
    /* list 169 */
    {0,   0,   32,  13,  2, 0,  140, 0},
    {0,   27,  8,   35,  0, 1,  140, 0},
    {26,  27,  35,  36,  2, 2,  140, 0},
    {0,   52,  20,  61,  2, 3,  140, 0},
    /* list 170 */
    {0,   0,   49,  28,  2, 0,  140, 0},
    {21,  39,  48,  52,  2, 1,  140, 0},
    {0,   57,  39,  79,  2, 2,  140, 0},
    {10,  85,  46,  107, 2, 3,  140, 0},
    {0,   110, 15,  134, 2, 4,  140, 0},
    {0,   140, 41,  158, 2, 5,  140, 0},
    /* list 171 */
    {0,   0,   25,  15,  2, 0,  140, 0},
    {38,  0,   64,  16,  2, 1,  140, 0},
    {0,   30,  9,   55,  2, 2,  140, 0},
    {23,  33,  32,  44,  0, 3,  140, 0},
    {52,  32,  61,  49,  2, 4,  140, 0},
    {0,   72,  64,  119, 2, 5,  140, 0},
    /* list 172 */
    {0,   23,  64,  83,  2, 0,  8,   0},
    {0,   0,   34,  10,  2, 1,  140, 0},
    /* list 173 */
    {0,   0,   59,  61,  2, 0,  140, 0},
    {11,  63,  24,  97,  2, 1,  142, 0},
    {19,  120, 39,  129, 2, 2,  142, 0},
    {40,  91,  59,  129, 2, 2,  142, 0},
    /* list 174 */
    {15,  0,   106, 72,  2, 0,  142, 0},
    {0,   0,   14,  14,  2, 1,  142, 0},
    /* list 175 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    /* list 176 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    /* list 177 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    /* list 178 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    /* list 179 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    /* list 180 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    /* list 181 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    /* list 182 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    /* list 183 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    {58,  62,  75,  91,  2, 3,  4,   1},
    /* list 184 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    {58,  62,  75,  91,  2, 3,  4,   1},
    /* list 185 */
    {0,   0,   77,  47,  2, 0,  4,   1},
    {40,  88,  50,  98,  2, 1,  4,   1},
    {0,   66,  25,  97,  2, 2,  4,   1},
    {58,  62,  75,  91,  2, 3,  4,   1},
    /* list 186 */
    {0,   0,   9,   240, 2, 0,  142, 0},
    /* list 187 */
    {0,   0,   76,  60,  2, 0,  136, 0},
    {1,   88,  10,  98,  2, 1,  137, 0},
    {26,  88,  41,  98,  2, 2,  137, 0},
    {56,  87,  74,  98,  2, 3,  137, 0},
    /* list 188 */
    {0,   0,   34,  24,  3, 0,  139, 0},
    {0,   24,  14,  40,  3, 1,  139, 0},
    {0,   58,  23,  68,  3, 2,  139, 0},
    {40,  36,  57,  45,  3, 3,  139, 0},
    {46,  60,  58,  76,  3, 4,  139, 0},
    {0,   81,  15,  95,  0, 5,  139, 0},
    {24,  119, 58,  126, 3, 6,  139, 0},
    {0,   0,   255, 255, 3, 0,  139, 0},
    /* list 189 */
    {0,   0,   255, 255, 2, 0,  145, 0},
    /* list 190 */
    {0,   0,   255, 255, 2, 0,  145, 0},
    /* list 191 */
    {0,   0,   52,  46,  2, 0,  149, 0},
    {67,  8,   78,  18,  2, 1,  149, 0},
    /* list 192 */
    {0,   0,   40,  45,  2, 0,  14,  1},
    {56,  8,   67,  18,  2, 1,  14,  1},
    /* list 193 */
    {0,   0,   255, 255, 2, 0,  149, 0},
    /* list 194 */
    {0,   0,   255, 255, 2, 0,  113, 0},
    /* list 195 */
    {0,   0,   255, 255, 2, 0,  54,  0},
    /* list 196 */
    {0,   0,   255, 255, 2, 0,  145, 0},
    /* list 197 */
    {0,   0,   49,  28,  2, 0,  158, 0},
    {21,  39,  48,  52,  2, 1,  158, 0},
    {0,   57,  39,  79,  2, 2,  158, 0},
    {10,  85,  46,  107, 2, 3,  158, 0},
    {0,   110, 15,  134, 2, 4,  158, 0},
    {0,   140, 41,  158, 2, 5,  158, 0},
    /* list 198 */
    {0,   0,   255, 255, 2, 0,  142, 0},
    /* list 199 */
    {0,   0,   255, 255, 2, 0,  255, 0},
};

/* Per-index start of a record list in g_AreaEncounterZones (MAP_ZONE_LIST_COUNT entries), indexed in the emi/etc/game/00 consumers. */
/* D_80181164 */
StoredEncounterZone* const g_EncounterZones[MAP_ZONE_LIST_COUNT] = {
    &g_AreaEncounterZones[0],   &g_AreaEncounterZones[8],   &g_AreaEncounterZones[12],  &g_AreaEncounterZones[13],
    &g_AreaEncounterZones[16],  &g_AreaEncounterZones[19],  &g_AreaEncounterZones[24],  &g_AreaEncounterZones[25],
    &g_AreaEncounterZones[33],  &g_AreaEncounterZones[36],  &g_AreaEncounterZones[37],  &g_AreaEncounterZones[44],
    &g_AreaEncounterZones[49],  &g_AreaEncounterZones[54],  &g_AreaEncounterZones[56],  &g_AreaEncounterZones[58],
    &g_AreaEncounterZones[61],  &g_AreaEncounterZones[62],  &g_AreaEncounterZones[65],  &g_AreaEncounterZones[66],
    &g_AreaEncounterZones[67],  &g_AreaEncounterZones[68],  &g_AreaEncounterZones[70],  &g_AreaEncounterZones[77],
    &g_AreaEncounterZones[80],  &g_AreaEncounterZones[85],  &g_AreaEncounterZones[87],  &g_AreaEncounterZones[89],
    &g_AreaEncounterZones[94],  &g_AreaEncounterZones[96],  &g_AreaEncounterZones[97],  &g_AreaEncounterZones[98],
    &g_AreaEncounterZones[99],  &g_AreaEncounterZones[105], &g_AreaEncounterZones[106], &g_AreaEncounterZones[107],
    &g_AreaEncounterZones[108], &g_AreaEncounterZones[111], &g_AreaEncounterZones[120], &g_AreaEncounterZones[127],
    &g_AreaEncounterZones[135], &g_AreaEncounterZones[143], &g_AreaEncounterZones[149], &g_AreaEncounterZones[153],
    &g_AreaEncounterZones[156], &g_AreaEncounterZones[164], &g_AreaEncounterZones[165], &g_AreaEncounterZones[168],
    &g_AreaEncounterZones[171], &g_AreaEncounterZones[177], &g_AreaEncounterZones[181], &g_AreaEncounterZones[189],
    &g_AreaEncounterZones[190], &g_AreaEncounterZones[193], &g_AreaEncounterZones[195], &g_AreaEncounterZones[196],
    &g_AreaEncounterZones[197], &g_AreaEncounterZones[202], &g_AreaEncounterZones[209], &g_AreaEncounterZones[216],
    &g_AreaEncounterZones[219], &g_AreaEncounterZones[220], &g_AreaEncounterZones[221], &g_AreaEncounterZones[223],
    &g_AreaEncounterZones[224], &g_AreaEncounterZones[225], &g_AreaEncounterZones[226], &g_AreaEncounterZones[228],
    &g_AreaEncounterZones[230], &g_AreaEncounterZones[232], &g_AreaEncounterZones[234], &g_AreaEncounterZones[237],
    &g_AreaEncounterZones[242], &g_AreaEncounterZones[243], &g_AreaEncounterZones[244], &g_AreaEncounterZones[251],
    &g_AreaEncounterZones[253], &g_AreaEncounterZones[254], &g_AreaEncounterZones[257], &g_AreaEncounterZones[263],
    &g_AreaEncounterZones[275], &g_AreaEncounterZones[287], &g_AreaEncounterZones[299], &g_AreaEncounterZones[301],
    &g_AreaEncounterZones[304], &g_AreaEncounterZones[308], &g_AreaEncounterZones[309], &g_AreaEncounterZones[311],
    &g_AreaEncounterZones[312], &g_AreaEncounterZones[313], &g_AreaEncounterZones[314], &g_AreaEncounterZones[316],
    &g_AreaEncounterZones[317], &g_AreaEncounterZones[318], &g_AreaEncounterZones[319], &g_AreaEncounterZones[320],
    &g_AreaEncounterZones[321], &g_AreaEncounterZones[322], &g_AreaEncounterZones[323], &g_AreaEncounterZones[325],
    &g_AreaEncounterZones[331], &g_AreaEncounterZones[335], &g_AreaEncounterZones[337], &g_AreaEncounterZones[342],
    &g_AreaEncounterZones[344], &g_AreaEncounterZones[345], &g_AreaEncounterZones[347], &g_AreaEncounterZones[350],
    &g_AreaEncounterZones[356], &g_AreaEncounterZones[360], &g_AreaEncounterZones[368], &g_AreaEncounterZones[369],
    &g_AreaEncounterZones[375], &g_AreaEncounterZones[382], &g_AreaEncounterZones[383], &g_AreaEncounterZones[385],
    &g_AreaEncounterZones[386], &g_AreaEncounterZones[389], &g_AreaEncounterZones[395], &g_AreaEncounterZones[400],
    &g_AreaEncounterZones[403], &g_AreaEncounterZones[409], &g_AreaEncounterZones[410], &g_AreaEncounterZones[411],
    &g_AreaEncounterZones[412], &g_AreaEncounterZones[413], &g_AreaEncounterZones[414], &g_AreaEncounterZones[415],
    &g_AreaEncounterZones[418], &g_AreaEncounterZones[422], &g_AreaEncounterZones[423], &g_AreaEncounterZones[430],
    &g_AreaEncounterZones[434], &g_AreaEncounterZones[438], &g_AreaEncounterZones[442], &g_AreaEncounterZones[443],
    &g_AreaEncounterZones[453], &g_AreaEncounterZones[460], &g_AreaEncounterZones[461], &g_AreaEncounterZones[462],
    &g_AreaEncounterZones[469], &g_AreaEncounterZones[473], &g_AreaEncounterZones[476], &g_AreaEncounterZones[480],
    &g_AreaEncounterZones[486], &g_AreaEncounterZones[492], &g_AreaEncounterZones[498], &g_AreaEncounterZones[500],
    &g_AreaEncounterZones[507], &g_AreaEncounterZones[513], &g_AreaEncounterZones[514], &g_AreaEncounterZones[519],
    &g_AreaEncounterZones[520], &g_AreaEncounterZones[521], &g_AreaEncounterZones[523], &g_AreaEncounterZones[525],
    &g_AreaEncounterZones[531], &g_AreaEncounterZones[532], &g_AreaEncounterZones[544], &g_AreaEncounterZones[546],
    &g_AreaEncounterZones[548], &g_AreaEncounterZones[550], &g_AreaEncounterZones[552], &g_AreaEncounterZones[554],
    &g_AreaEncounterZones[556], &g_AreaEncounterZones[558], &g_AreaEncounterZones[560], &g_AreaEncounterZones[564],
    &g_AreaEncounterZones[570], &g_AreaEncounterZones[577], &g_AreaEncounterZones[581], &g_AreaEncounterZones[587],
    &g_AreaEncounterZones[593], &g_AreaEncounterZones[595], &g_AreaEncounterZones[599], &g_AreaEncounterZones[601],
    &g_AreaEncounterZones[603], &g_AreaEncounterZones[605], &g_AreaEncounterZones[608], &g_AreaEncounterZones[611],
    &g_AreaEncounterZones[614], &g_AreaEncounterZones[617], &g_AreaEncounterZones[620], &g_AreaEncounterZones[623],
    &g_AreaEncounterZones[627], &g_AreaEncounterZones[631], &g_AreaEncounterZones[635], &g_AreaEncounterZones[636],
    &g_AreaEncounterZones[640], &g_AreaEncounterZones[648], &g_AreaEncounterZones[649], &g_AreaEncounterZones[650],
    &g_AreaEncounterZones[652], &g_AreaEncounterZones[654], &g_AreaEncounterZones[655], &g_AreaEncounterZones[656],
    &g_AreaEncounterZones[657], &g_AreaEncounterZones[658], &g_AreaEncounterZones[664], &g_AreaEncounterZones[665],
};

/* Two flag bytes per scene id (SCENE_FLAG_COUNT ids); Area_SceneSelectRecord copies the pair selected by the matched scene id into the scratchpad work record. */

/* D_80181484 */
const SceneFlagPair g_SceneFlagPairs[SCENE_FLAG_COUNT] = {
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 3},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {3, 3},
    {3, 3},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 2},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {1, 1},
    {1, 1},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {1, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {1, 1},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 3},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {2, 3},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {1, 3},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {2, 3},
    {0, 0},
    {0, 0},
    {2, 3},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {1, 1},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {2, 3},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {3, 2},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {2, 2},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 1},
    {0, 0},
    {0, 0},
    {1, 1},
    {0, 0},
    {0, 0},
    {0, 0},
};

#include "audio/bgm.h"
#include "common/facing.h"
#include "common/geometry.h"
#include "sys/cd_format.h"
#include "game/character.h"
#include "game/records.h"
#include "scenario/party.h"
#include "slus/data.h"
#include "sys/loader_tail.h"

/* Route, step and lookup tables of the resident executable. */

/* D_80181AC0 */
const Offset2 g_FacingOffsets[FACING_COUNT] = {
    {-2048, -2048},
    {0,     -2048},
    {1024,  -1024},
    {2048,  0    },
    {2048,  2048 },
    {0,     2048 },
    {-1024, 1024 },
    {-2048, 0    },
};

/* The x and y cell step of each of the eight facings. */
/* D_80181B00 */
const Step2 g_FacingCellSteps[FACING_COUNT] = {
    {-1, -1},
    {0,  -1},
    {1,  -1},
    {1,  0 },
    {1,  1 },
    {0,  1 },
    {-1, 1 },
    {-1, 0 },
};

/* D_80181B10 */
const u8 g_CharSlot[CHAR_ID_SLOT_COUNT] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x00, 0x01, 0x00, 0x07, 0x00,
};

/* D_80181B1C */
const u8 g_CharFootprintFlags[CHAR_ID_SLOT_COUNT] = {
    0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

/* D_80181B28 */
const u8 g_CharIndicatorHeights[CHAR_ID_SLOT_COUNT] = {
    0x1C, 0x1C, 0x30, 0x1C, 0x30, 0x28, 0x14, 0x2D, 0x2D, 0x1C, 0x1E, 0x00,
};

/* D_80181B34 */
const u8 g_PartyArchiveMembers[PARTY_ARCHIVE_COUNT][PARTY_SLOT_COUNT] = {
    {0, 1, 2 },
    {0, 1, 5 },
    {0, 1, 6 },
    {0, 2, 5 },
    {0, 2, 6 },
    {0, 3, 4 },
    {0, 5, 6 },
    {2, 4, 7 },
    {2, 5, 7 },
    {2, 6, 7 },
    {2, 7, 8 },
    {2, 7, 10},
    {3, 4, 9 },
    {4, 5, 7 },
    {4, 6, 7 },
    {4, 7, 8 },
    {5, 6, 7 },
    {5, 7, 8 },
    {6, 7, 8 },
    {0, 0, 0 },
};

/* D_80181B70 */
const s16 g_AreaClimbHeightOffsets[CHAR_ID_SLOT_COUNT] = {
    128, 192, 448, 128, 384, 384, 128, 384, 384, 128, 128, 0,
};

/* D_80181B88 */
const u8 g_AreaClimbRiseSteps[CHAR_ID_SLOT_COUNT] = {
    0x20, 0x20, 0x30, 0x20, 0x30, 0x30, 0x20, 0x30, 0x30, 0x20, 0x20, 0x00,
};

/* D_80181B94 */
const Offset2 g_FacingStepOffsets[FACING_COUNT] = {
    {-32768, -32768},
    {0,      -32768},
    {32768,  -32768},
    {32768,  0     },
    {32768,  32768 },
    {0,      32768 },
    {-32768, 32768 },
    {-32768, 0     },
};

/* D_80181BD4 */
const u8 g_RouteSpeedScale[ROUTE_SPEED_SCALE_COUNT] = {
    0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x00, 0x00,
};

/* D_80181BDC */
enum {
    CHAR_SCRIPT_COUNT           = 40,
    AREA_MUSIC_LIST_SHORT_BYTES = 8,
    AREA_MUSIC_LIST_LONG_BYTES  = 12
};

/* D_80181BDC */
static const ScriptEntry s_CharScripts[CHAR_SCRIPT_COUNT] = {
    {0x0040, 0x00, 0x00},
    {0x0040, 0x01, 0x01},
    {0x0040, 0x02, 0x00},
    {0x0041, 0x00, 0x01},
    {0x0040, 0x03, 0x00},
    {0x0056, 0x00, 0x00},
    {0x0056, 0x01, 0x00},
    {0x0040, 0x04, 0x01},
    {0x0056, 0x02, 0x01},
    {0x0056, 0x03, 0x01},
    {0x00F8, 0x00, 0x00},
    {0x00F8, 0x01, 0x00},
    {0x0155, 0x00, 0x00},
    {0x0159, 0x00, 0x00},
    {0x0159, 0x01, 0x00},
    {0x018A, 0x00, 0x01},
    {0x018A, 0x01, 0x01},
    {0x018A, 0x02, 0x01},
    {0x018A, 0x03, 0x01},
    {0x018A, 0x04, 0x01},
    {0x0000, 0x00, 0x00},
    {0x003E, 0x00, 0x00},
    {0x003E, 0x00, 0x01},
    {0x003E, 0x01, 0x00},
    {0x003E, 0x01, 0x01},
    {0x003F, 0x00, 0x01},
    {0x003F, 0x01, 0x01},
    {0x0077, 0x00, 0x00},
    {0x0078, 0x00, 0x00},
    {0x0000, 0x00, 0x00},
    {0x0000, 0x00, 0x00},
    {0x01B0, 0x00, 0x00},
    {0x01B0, 0x01, 0x00},
    {0x01B1, 0x00, 0x01},
    {0x0000, 0x00, 0x00},
    {0x003C, 0x00, 0x01},
    {0x003C, 0x01, 0x01},
    {0x003D, 0x00, 0x00},
    {0x003D, 0x01, 0x00},
    {0x0000, 0x00, 0x00},
};

/* The 0x80181BDC table is declared by the image header; this data unit needs only the record type, so it names the base table it points into. */

/* Start of each list inside s_CharScripts; Script_Begin selects an entry by the scratchpad work index. */

/* D_80181C7C */
const ScriptEntry* const g_CharScriptLists[CHAR_SCRIPT_LIST_COUNT] = {
    &s_CharScripts[0],  &s_CharScripts[10], &s_CharScripts[15], &s_CharScripts[20],
    &s_CharScripts[21], &s_CharScripts[29], &s_CharScripts[30], &s_CharScripts[31],
    &s_CharScripts[34], &s_CharScripts[35], &s_CharScripts[39],
};

/* Formation offsets, byte records and the {list, count} index into the byte records, read by the emi/etc/game/00 consumers. */

/* D_80181CA8 */
const Offset2 g_FormationPartyOffsets[FORMATION_COUNT * PARTY_SLOT_COUNT] = {
    {0,        0       },
    {0,        0       },
    {0,        0       },
    {0,        0x10000 },
    {0,        -0x10000},
    {0,        0       },
    {-0x10000, 0       },
    {0x10000,  0       },
    {0,        0       },
    {-0x10000, 0x10000 },
    {-0x10000, -0x10000},
    {0,        0       },
    {-0x10000, 0x10000 },
    {-0x10000, -0x10000},
    {0x10000,  0       },
    {-0x10000, 0       },
    {0x10000,  0x10000 },
    {0x10000,  -0x10000},
    {0,        0       },
    {0,        0x18000 },
    {0,        -0x18000},
    {-0x18000, 0x18000 },
    {0,        0       },
    {0x18000,  -0x18000},
    {0,        0x18000 },
    {0,        -0x18000},
    {0x10000,  0       },
    {-0x18000, 0       },
    {0,        0x8000  },
    {0x10000,  -0x10000},
};

/* Per-character battle effect screen offsets read by Battle_PartySpawnBattlerEffect. */
/* D_80181D98 */
const Offset2S8 g_BattlePartyEffectOffsets[CHAR_ID_SLOT_COUNT] = {
    {3, 30},
    {3, 30},
    {8, 50},
    {3, 30},
    {3, 50},
    {3, 50},
    {3, 30},
    {3, 50},
    {3, 44},
    {3, 30},
    {3, 30},
    {0, 0 },
};

static const u8 s_AreaMusicChoice0[AREA_MUSIC_LIST_LONG_BYTES]   = {0x13, 0x01, 0x03, 0xFF, 0x01, 0x02,
                                                                    0x13, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice1[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x00, 0x01, 0x3A, 0xFF, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice2[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x64, 0x08, 0x01, 0x13, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice3[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x7F, 0x08, 0x01, 0x7E, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice4[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x72, 0x14, 0xF5, 0x62, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice5[AREA_MUSIC_LIST_LONG_BYTES]   = {0x34, 0x08, 0x15, 0x74, 0x08, 0x11,
                                                                    0xFF, 0x08, 0x10, 0x34, 0x00, 0x00};
static const u8 s_AreaMusicChoice6[AREA_MUSIC_LIST_LONG_BYTES]   = {0x0F, 0x08, 0x0C, 0xFF, 0x08, 0x0B,
                                                                    0x0F, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice7[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x6B, 0x08, 0x01, 0x06, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice8[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x6B, 0x08, 0x01, 0xFF, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice9[AREA_MUSIC_LIST_SHORT_BYTES]  = {0x93, 0x0B, 0x0C, 0x92, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice10[AREA_MUSIC_LIST_LONG_BYTES]  = {0x83, 0x0A, 0x3C, 0xFF, 0x0A, 0x39,
                                                                    0x83, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice11[AREA_MUSIC_LIST_LONG_BYTES]  = {0x89, 0x0A, 0x12, 0x42, 0x0A, 0x17,
                                                                    0x88, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice12[AREA_MUSIC_LIST_LONG_BYTES]  = {0x64, 0x08, 0x15, 0x65, 0x08, 0x14,
                                                                    0x64, 0x00, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice13[AREA_MUSIC_LIST_SHORT_BYTES] = {0xFF, 0x14, 0x77, 0x4D, 0x00, 0x00, 0x00, 0x00};
static const u8 s_AreaMusicChoice14[AREA_MUSIC_LIST_SHORT_BYTES] = {0xFF, 0x14, 0x77, 0x71, 0x00, 0x00, 0x00, 0x00};

/* D_80181E40 */
const ScriptList g_AreaMusicChoices[AREA_MUSIC_CHOICE_COUNT] = {
    {s_AreaMusicChoice0,  1},
    {s_AreaMusicChoice1,  1},
    {s_AreaMusicChoice2,  1},
    {s_AreaMusicChoice3,  1},
    {s_AreaMusicChoice4,  1},
    {s_AreaMusicChoice5,  3},
    {s_AreaMusicChoice6,  2},
    {s_AreaMusicChoice7,  1},
    {s_AreaMusicChoice8,  1},
    {s_AreaMusicChoice9,  1},
    {s_AreaMusicChoice10, 2},
    {s_AreaMusicChoice11, 2},
    {s_AreaMusicChoice12, 2},
    {s_AreaMusicChoice13, 1},
    {s_AreaMusicChoice14, 1},
};

/* Selection rows indexed by id; SND_BGMRequest compares the halfword and SND_BGMPlay reads the two bytes (g_SelectionSepSlots, g_SelectionSequences). */
/* D_80181EB8 */
const BGMTrack g_BGMTracks[BGM_TRACK_COUNT] = {
    {EMI_SLOT_BGM,      0x00, 0x00},
    {EMI_SLOT_BGM,      0x00, 0x01},
    {EMI_SLOT_BGM + 4,  0x00, 0x01},
    {EMI_SLOT_BGM + 1,  0x00, 0x00},
    {EMI_SLOT_BGM + 2,  0x00, 0x00},
    {EMI_SLOT_BGM + 3,  0x00, 0x00},
    {EMI_SLOT_BGM + 4,  0x00, 0x00},
    {EMI_SLOT_BGM + 5,  0x00, 0x00},
    {EMI_SLOT_BGM + 6,  0x00, 0x00},
    {EMI_SLOT_BGM + 7,  0x00, 0x02},
    {EMI_SLOT_BGM + 7,  0x00, 0x00},
    {EMI_SLOT_BGM + 7,  0x00, 0x01},
    {EMI_SLOT_BGM + 8,  0x00, 0x00},
    {EMI_SLOT_BGM + 8,  0x00, 0x01},
    {EMI_SLOT_BGM + 5,  0x00, 0x01},
    {EMI_SLOT_BGM + 9,  0x00, 0x00},
    {EMI_SLOT_BGM + 10, 0x00, 0x00},
    {EMI_SLOT_BGM + 10, 0x00, 0x01},
    {EMI_SLOT_BGM + 10, 0x00, 0x02},
    {EMI_SLOT_BGM + 11, 0x00, 0x00},
    {EMI_SLOT_BGM + 11, 0x00, 0x01},
    {EMI_SLOT_BGM + 13, 0x00, 0x00},
    {EMI_SLOT_BGM + 13, 0x00, 0x01},
    {EMI_SLOT_BGM + 14, 0x00, 0x00},
    {EMI_SLOT_BGM + 15, 0x00, 0x00},
    {EMI_SLOT_BGM + 15, 0x00, 0x01},
    {EMI_SLOT_BGM + 15, 0x00, 0x02},
    {EMI_SLOT_BGM + 16, 0x00, 0x00},
    {EMI_SLOT_BGM + 16, 0x00, 0x01},
    {EMI_SLOT_BGM + 16, 0x00, 0x02},
    {EMI_SLOT_BGM + 17, 0x00, 0x00},
    {EMI_SLOT_BGM + 17, 0x00, 0x01},
    {EMI_SLOT_BGM + 17, 0x00, 0x02},
    {EMI_SLOT_BGM + 18, 0x00, 0x00},
    {EMI_SLOT_BGM + 18, 0x00, 0x01},
    {EMI_SLOT_BGM + 19, 0x00, 0x00},
    {EMI_SLOT_BGM + 24, 0x00, 0x01},
    {EMI_SLOT_BGM + 19, 0x00, 0x01},
    {EMI_SLOT_BGM + 19, 0x00, 0x02},
    {EMI_SLOT_BGM + 24, 0x00, 0x02},
    {EMI_SLOT_BGM + 20, 0x00, 0x00},
    {EMI_SLOT_BGM + 20, 0x00, 0x01},
    {EMI_SLOT_BGM + 20, 0x00, 0x02},
    {EMI_SLOT_BGM + 21, 0x00, 0x00},
    {EMI_SLOT_BGM + 22, 0x00, 0x00},
    {EMI_SLOT_BGM + 23, 0x00, 0x00},
    {EMI_SLOT_BGM + 24, 0x00, 0x00},
    {EMI_SLOT_BGM + 25, 0x00, 0x00},
    {EMI_SLOT_BGM + 26, 0x00, 0x00},
    {EMI_SLOT_BGM + 28, 0x00, 0x00},
    {EMI_SLOT_BGM + 28, 0x00, 0x01},
    {EMI_SLOT_BGM + 80, 0x00, 0x00},
    {EMI_SLOT_BGM + 30, 0x00, 0x00},
    {EMI_SLOT_BGM + 30, 0x00, 0x01},
    {EMI_SLOT_BGM + 31, 0x00, 0x00},
    {EMI_SLOT_BGM + 31, 0x00, 0x01},
    {EMI_SLOT_BGM + 32, 0x00, 0x00},
    {EMI_SLOT_BGM + 32, 0x00, 0x01},
    {EMI_SLOT_BGM + 38, 0x00, 0x02},
    {EMI_SLOT_BGM + 32, 0x00, 0x02},
    {EMI_SLOT_BGM + 49, 0x00, 0x00},
    {EMI_SLOT_BGM + 49, 0x00, 0x01},
    {EMI_SLOT_BGM + 48, 0x00, 0x00},
    {EMI_SLOT_BGM + 26, 0x00, 0x01},
    {EMI_SLOT_BGM + 26, 0x00, 0x02},
    {EMI_SLOT_BGM + 27, 0x00, 0x00},
    {EMI_SLOT_BGM + 35, 0x00, 0x00},
    {EMI_SLOT_BGM + 50, 0x00, 0x00},
    {EMI_SLOT_BGM + 38, 0x00, 0x00},
    {EMI_SLOT_BGM + 38, 0x00, 0x01},
    {EMI_SLOT_BGM + 46, 0x00, 0x01},
    {EMI_SLOT_BGM + 40, 0x00, 0x00},
    {EMI_SLOT_BGM + 51, 0x00, 0x02},
    {EMI_SLOT_BGM + 51, 0x00, 0x03},
    {EMI_SLOT_BGM + 44, 0x00, 0x00},
    {EMI_SLOT_BGM + 44, 0x00, 0x03},
    {EMI_SLOT_BGM + 34, 0x00, 0x00},
    {EMI_SLOT_BGM + 33, 0x00, 0x00},
    {EMI_SLOT_BGM + 44, 0x00, 0x02},
    {EMI_SLOT_BGM + 44, 0x00, 0x01},
    {EMI_SLOT_BGM + 46, 0x00, 0x00},
    {EMI_SLOT_BGM + 51, 0x00, 0x00},
    {EMI_SLOT_BGM + 51, 0x00, 0x01},
    {EMI_SLOT_BGM + 27, 0x00, 0x01},
    {EMI_SLOT_BGM + 26, 0x00, 0x03},
    {EMI_SLOT_BGM + 28, 0x00, 0x02},
    {EMI_SLOT_BGM + 46, 0x00, 0x02},
    {EMI_SLOT_BGM + 41, 0x00, 0x00},
    {EMI_SLOT_BGM + 41, 0x00, 0x01},
    {EMI_SLOT_BGM + 42, 0x00, 0x00},
    {EMI_SLOT_BGM + 53, 0x00, 0x00},
    {EMI_SLOT_BGM + 43, 0x00, 0x00},
    {EMI_SLOT_BGM + 43, 0x00, 0x01},
    {EMI_SLOT_BGM + 43, 0x00, 0x02},
    {EMI_SLOT_BGM + 53, 0x00, 0x01},
    {EMI_SLOT_BGM + 56, 0x00, 0x00},
    {EMI_SLOT_BGM + 66, 0x00, 0x02},
    {EMI_SLOT_BGM + 57, 0x00, 0x00},
    {EMI_SLOT_BGM + 66, 0x00, 0x00},
    {EMI_SLOT_BGM + 66, 0x00, 0x01},
    {EMI_SLOT_BGM + 12, 0x00, 0x00},
    {EMI_SLOT_BGM + 12, 0x00, 0x01},
    {EMI_SLOT_BGM + 45, 0x00, 0x00},
    {EMI_SLOT_BGM + 35, 0x00, 0x01},
    {EMI_SLOT_BGM + 21, 0x00, 0x01},
    {EMI_SLOT_BGM + 32, 0x00, 0x03},
    {EMI_SLOT_BGM + 45, 0x00, 0x01},
    {EMI_SLOT_BGM + 55, 0x00, 0x00},
    {EMI_SLOT_BGM + 55, 0x00, 0x01},
    {EMI_SLOT_BGM + 55, 0x00, 0x02},
    {EMI_SLOT_BGM + 55, 0x00, 0x03},
    {EMI_SLOT_BGM + 61, 0x00, 0x00},
    {EMI_SLOT_BGM + 64, 0x00, 0x00},
    {EMI_SLOT_BGM + 63, 0x00, 0x00},
    {EMI_SLOT_BGM + 67, 0x00, 0x00},
    {EMI_SLOT_BGM + 9,  0x00, 0x01},
    {EMI_SLOT_BGM + 14, 0x00, 0x01},
    {EMI_SLOT_BGM + 29, 0x00, 0x00},
    {EMI_SLOT_BGM + 29, 0x00, 0x01},
    {EMI_SLOT_BGM + 36, 0x00, 0x00},
    {EMI_SLOT_BGM + 37, 0x00, 0x00},
    {EMI_SLOT_BGM + 48, 0x00, 0x01},
    {EMI_SLOT_BGM + 47, 0x00, 0x00},
    {EMI_SLOT_BGM + 50, 0x00, 0x01},
    {EMI_SLOT_BGM + 39, 0x00, 0x00},
    {EMI_SLOT_BGM + 39, 0x00, 0x01},
    {EMI_SLOT_BGM + 11, 0x00, 0x02},
    {EMI_SLOT_BGM + 12, 0x00, 0x02},
    {EMI_SLOT_BGM + 52, 0x00, 0x00},
    {EMI_SLOT_BGM + 52, 0x00, 0x01},
    {EMI_SLOT_BGM + 65, 0x00, 0x01},
    {EMI_SLOT_BGM + 58, 0x00, 0x00},
    {EMI_SLOT_BGM + 58, 0x00, 0x01},
    {EMI_SLOT_BGM + 58, 0x00, 0x02},
    {EMI_SLOT_BGM + 59, 0x00, 0x00},
    {EMI_SLOT_BGM + 59, 0x00, 0x01},
    {EMI_SLOT_BGM + 59, 0x00, 0x02},
    {EMI_SLOT_BGM + 59, 0x00, 0x03},
    {EMI_SLOT_BGM + 60, 0x00, 0x00},
    {EMI_SLOT_BGM + 60, 0x00, 0x01},
    {EMI_SLOT_BGM + 62, 0x00, 0x00},
    {EMI_SLOT_BGM + 79, 0x00, 0x00},
    {EMI_SLOT_BGM + 65, 0x00, 0x00},
    {EMI_SLOT_BGM + 68, 0x00, 0x00},
    {EMI_SLOT_BGM + 68, 0x00, 0x01},
    {EMI_SLOT_BGM + 69, 0x00, 0x00},
    {EMI_SLOT_BGM + 54, 0x00, 0x00},
    {EMI_SLOT_BGM + 54, 0x00, 0x01},
    {EMI_SLOT_BGM + 54, 0x00, 0x02},
    {EMI_SLOT_BGM + 63, 0x00, 0x01},
    {EMI_SLOT_BGM + 78, 0x00, 0x00},
    {EMI_SLOT_BGM + 71, 0x00, 0x00},
    {EMI_SLOT_BGM + 72, 0x00, 0x00},
    {EMI_SLOT_BGM + 73, 0x00, 0x00},
    {EMI_SLOT_BGM + 74, 0x00, 0x00},
    {EMI_SLOT_BGM + 75, 0x00, 0x00},
    {EMI_SLOT_BGM + 76, 0x00, 0x00},
    {EMI_SLOT_BGM + 77, 0x00, 0x00},
    {EMI_SLOT_BGM + 62, 0x00, 0x01},
    {EMI_SLOT_BGM + 76, 0x00, 0x03},
    {EMI_SLOT_BGM + 78, 0x00, 0x01},
    {EMI_SLOT_BGM + 56, 0x00, 0x01},
    {EMI_SLOT_BGM + 70, 0x00, 0x00},
    {EMI_SLOT_BGM + 24, 0x00, 0x03},
    {EMI_SLOT_BGM + 36, 0x00, 0x01},
};

/* Colour matrix, 16-byte copy block and the script handler table of the resident executable; the emi/etc/game/00 script interpreter indexes the handlers and its tail (g_ScriptFlowOperandHandlers). */

/* D_8018214C */
const MATRIX g_AreaDefaultColorMatrix = {
    {{3096, 0, 0}, {3096, 0, 0}, {3096, 0, 0}},
    {0,            0,            0           },
};

/* Default camera rotation bias loaded by Game_EnterArea when an area supplies no color matrix block. */
/* D_8018216C */
const CameraAngle g_AreaDefaultCameraBias = {0x0A00, 0, 0, 0x1000};

/* Screen-space actor culling margins (standard and wide footprint). */
/* D_80182174 */
const ActorCullMargin g_ActorCullMargins[ACTOR_CULL_MARGIN_COUNT] = {
    {0x50, 0x50, 0x50, 0x50},
    {0x64, 0x64, 0xA0, 0x64},
};

/* D_8018217C */
const ScriptOpCallback g_AreaScriptTests[AREA_SCRIPT_TEST_COUNT] = {
    (ScriptOpCallback)Game_IsScenarioEqual,
    (ScriptOpCallback)Game_IsAreaEqual,
    (ScriptOpCallback)Game_TestSceneFlag,
    (ScriptOpCallback)Game_IsScriptVar0Equal,
    (ScriptOpCallback)Game_IsScriptVar1Equal,
    (ScriptOpCallback)Game_IsScriptVar2Equal,
    (ScriptOpCallback)Game_IsScriptVar3Equal,
    (ScriptOpCallback)Game_IsScenarioStateEqual,
    (ScriptOpCallback)Game_IsCellTypeEqual,
    (ScriptOpCallback)Game_TestScenarioFlag,
    0,
    (ScriptOpCallback)Game_IsLeaderEqual,
    (ScriptOpCallback)Game_TestEventFlag,
    (ScriptOpCallback)Game_HasVitalItem,
    (ScriptOpCallback)Game_IsScenarioAtMost,
    (ScriptOpCallback)Game_HasPartyFlag,
    (ScriptOpCallback)Game_IsGeneFound,
};

/* The script variable ops by opcode & 3; the table g_AreaScriptTests ends where it begins. */
/* D_801821C0 */
const ScriptVarOpCallback g_ScriptFlowOperandHandlers[SCRIPT_FLOW_OPERAND_HANDLER_COUNT] = {
    Game_ScriptVarSet,
    Game_ScriptVarIsEqual,
    Game_ScriptVarInc,
    Game_TestNever,
};

/* Dispatch ABI of the reviewed dispatch table this unit owns (0x801821D0, 16 bytes): four handler entries taking the caller's seven arguments and returning a byte result code. */

/* D_801821D0 */
ActorMovementCallback const g_ActorMovementHandlers[ACTOR_MOVEMENT_HANDLER_COUNT] = {
    Actor_MovementInit,
    Actor_MovementStep,
    Actor_StepScroll,
    Actor_RiseToGround,
};

/* Forwards the caller's seven arguments to the handler the work area's dispatch byte at +0x04 selects and returns the handler's byte result. */
/* func_8015C264 */
MATCH s32 Actor_DispatchMovement(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script,
                                 u8 landing_flags) {
    return ((ActorMovementCallback*)(void*)&g_ActorMovementHandlers)[SELF(Actor)->vars[1]](
        entry, dir_x, dir_y, vz_start, vz_delta, landing_script, landing_flags);
}
