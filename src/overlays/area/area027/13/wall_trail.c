#include "area027_13.h"

#define AREA027_WALL_TRAIL_MODE_HANDLERS_COUNT  6
#define AREA027_OUT_COUNT                       4
#define AREA027_SCRATCH_COUNT                   8
#define AREA027_POINT_COUNT                     3
#define AREA027_WALL_TRAIL_RODATA_PADDING_BYTES 4
#define AREA027_EXITS_BYTES                     240
#define AREA027_UNK_2_C_BYTES                   576
#define AREA027_SETUP_STREAM_BYTES              428
#define AREA027_SCRIPT_0_BYTES                  16
#define AREA027_SCRIPT_1_BYTES                  16
#define AREA027_SCRIPT_11_BYTES                 24
#define AREA027_SCRIPT_12_BYTES                 24
#define AREA027_SCRIPT_16_BYTES                 20
#define AREA027_SCRIPT_2_BYTES                  16
#define AREA027_SCRIPT_13_BYTES                 4
#define AREA027_SCRIPT_14_BYTES                 4
#define AREA027_SCRIPT_15_BYTES                 4
#define AREA027_SCRIPT_4_BYTES                  36
#define AREA027_SCRIPT_5_BYTES                  40
#define AREA027_SCRIPT_8_BYTES                  4
#define AREA027_SCRIPT_10_BYTES                 4
#define AREA027_SCRIPT_17_BYTES                 28
#define AREA027_SCRIPT_7_BYTES                  36
#define AREA027_SCRIPT_9_BYTES                  24
#define AREA027_SCRIPT_3_BYTES                  4
#define AREA027_SCRIPT_6_BYTES                  4
#define AREA027_SCRIPT_18_BYTES                 20
#define AREA027_SCRIPT_19_BYTES                 8
#define AREA027_SCRIPT_20_BYTES                 4
#define AREA027_SCRIPTS_COUNT                   21
#define AREA027_SCRIPT_14_0_BYTES               8
#define AREA027_SCRIPT_14_1_BYTES               4
#define AREA027_SCRIPT_14_2_BYTES               4
#define AREA027_SCRIPT_14_3_BYTES               4
#define AREA027_SCRIPT_14_20_BYTES              8
#define AREA027_SCRIPT_14_4_BYTES               8
#define AREA027_SCRIPT_14_18_BYTES              8
#define AREA027_SCRIPT_14_5_BYTES               8
#define AREA027_SCRIPT_14_21_BYTES              8
#define AREA027_SCRIPT_14_26_BYTES              4
#define AREA027_SCRIPT_14_6_BYTES               4
#define AREA027_SCRIPT_14_7_BYTES               8
#define AREA027_SCRIPT_14_22_BYTES              8
#define AREA027_SCRIPT_14_8_BYTES               8
#define AREA027_SCRIPT_14_9_BYTES               8
#define AREA027_SCRIPT_14_10_BYTES              8
#define AREA027_SCRIPT_14_11_BYTES              8
#define AREA027_SCRIPT_14_23_BYTES              8
#define AREA027_SCRIPT_14_24_BYTES              8
#define AREA027_SCRIPT_14_12_BYTES              8
#define AREA027_SCRIPT_14_13_BYTES              8
#define AREA027_SCRIPT_14_14_BYTES              8
#define AREA027_SCRIPT_14_15_BYTES              4
#define AREA027_SCRIPT_14_16_BYTES              4
#define AREA027_SCRIPT_14_17_BYTES              4
#define AREA027_SCRIPT_14_19_BYTES              4
#define AREA027_SCRIPT_14_25_BYTES              4
#define AREA027_SCRIPT_14_27_BYTES              8
#define AREA027_SCRIPT_14_28_BYTES              8
#define AREA027_SCRIPT_14_29_BYTES              24
#define AREA027_SCRIPT_14_30_BYTES              16
#define AREA027_SCRIPT_14_31_BYTES              16
#define AREA027_SCRIPT_14_60_BYTES              28
#define AREA027_SCRIPT_14_61_BYTES              28
#define AREA027_SCRIPT_14_62_BYTES              28
#define AREA027_SCRIPT_14_32_BYTES              24
#define AREA027_SCRIPT_14_33_BYTES              16
#define AREA027_SCRIPT_14_34_BYTES              16
#define AREA027_SCRIPT_14_63_BYTES              28
#define AREA027_SCRIPT_14_64_BYTES              28
#define AREA027_SCRIPT_14_65_BYTES              28
#define AREA027_SCRIPT_14_35_BYTES              12
#define AREA027_SCRIPT_14_36_BYTES              4
#define AREA027_SCRIPT_14_37_BYTES              80
#define AREA027_SCRIPT_14_38_BYTES              96
#define AREA027_SCRIPT_14_68_BYTES              12
#define AREA027_SCRIPT_14_69_BYTES              20
#define AREA027_SCRIPT_14_39_BYTES              76
#define AREA027_SCRIPT_14_40_BYTES              44
#define AREA027_SCRIPT_14_74_BYTES              16
#define AREA027_SCRIPT_14_75_BYTES              24
#define AREA027_SCRIPT_14_85_BYTES              4
#define AREA027_SCRIPT_14_86_BYTES              4
#define AREA027_SCRIPT_14_41_BYTES              16
#define AREA027_SCRIPT_14_42_BYTES              36
#define AREA027_SCRIPT_14_43_BYTES              4
#define AREA027_SCRIPT_14_44_BYTES              4
#define AREA027_SCRIPT_14_76_BYTES              4
#define AREA027_SCRIPT_14_77_BYTES              4
#define AREA027_SCRIPT_14_45_BYTES              24
#define AREA027_SCRIPT_14_46_BYTES              16
#define AREA027_SCRIPT_14_78_BYTES              40
#define AREA027_SCRIPT_14_79_BYTES              4
#define AREA027_SCRIPT_14_47_BYTES              24
#define AREA027_SCRIPT_14_48_BYTES              16
#define AREA027_SCRIPT_14_80_BYTES              32
#define AREA027_SCRIPT_14_81_BYTES              4
#define AREA027_SCRIPT_14_49_BYTES              12
#define AREA027_SCRIPT_14_50_BYTES              12
#define AREA027_SCRIPT_14_51_BYTES              12
#define AREA027_SCRIPT_14_52_BYTES              12
#define AREA027_SCRIPT_14_53_BYTES              32
#define AREA027_SCRIPT_14_54_BYTES              40
#define AREA027_SCRIPT_14_55_BYTES              24
#define AREA027_SCRIPT_14_56_BYTES              36
#define AREA027_SCRIPT_14_57_BYTES              40
#define AREA027_SCRIPT_14_58_BYTES              16
#define AREA027_SCRIPT_14_59_BYTES              32
#define AREA027_SCRIPT_14_66_BYTES              12
#define AREA027_SCRIPT_14_67_BYTES              4
#define AREA027_SCRIPT_14_70_BYTES              28
#define AREA027_SCRIPT_14_71_BYTES              20
#define AREA027_SCRIPT_14_72_BYTES              128
#define AREA027_SCRIPT_14_73_BYTES              92
#define AREA027_SCRIPT_14_82_BYTES              32
#define AREA027_SCRIPT_14_83_BYTES              36
#define AREA027_SCRIPT_14_84_BYTES              36
#define AREA027_SCRIPTS_14_COUNT                87
#define AREA027_CAMERA_SCRIPT_0_BYTES           12
#define AREA027_CAMERA_SCRIPT_1_BYTES           12
#define AREA027_CAMERA_SCRIPT_2_BYTES           32
#define AREA027_CAMERA_SCRIPT_3_BYTES           28
#define AREA027_CAMERA_SCRIPT_4_BYTES           36
#define AREA027_CAMERA_SCRIPTS_COUNT            5
#define AREA027_SETUP_CHAIN_0_BYTES             12
#define AREA027_SETUP_CHAIN_1_BYTES             12
#define AREA027_SETUP_CHAIN_2_BYTES             12
#define AREA027_SETUP_LISTS_COUNT               3
#define AREA027_DEF_TARGET_0_COUNT              17
#define AREA027_DEF_ROWS_COUNT                  1
#define AREA027_ROUTE_POINTS_BYTES              24
#define AREA027_STEPS_COUNT                     7

static void      Area_WallTrailOpen(void);
static void      Area_WallTrailSpin(void);
static void      Area_WallTrailStart(void);
static void      Area_WallTrailArm(void);
static void      Area_WallTrailShut(void);
static void      Area_WallTrailSwing(void);
static void      Area_WallTrailInit(AreaTrail* trail);
static void      Area_WallTrailPush(AreaTrail* trail);
static void      Area_WallTrailDraw(const void* trail);
static POLY_FT4* Area_DrawDoorPanel(const Vec3S16* point, s32 angle, u32 texture);

/* Dispatch handlers, indexed by work byte +0x01. */
/* D_801F3AB4 */
static PORT(const) Callback s_WallTrailModeHandlers[AREA027_WALL_TRAIL_MODE_HANDLERS_COUNT] = {
    Area_WallTrailStart, Area_WallTrailSpin,  Area_WallTrailArm,
    Area_WallTrailShut,  Area_WallTrailSwing, Area_WallTrailOpen,
};
/* Variable-length script records; no reader names a field, so the block stays a byte array. */

/* func_801F2C30 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(s_WallTrailModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C74 */
MATCH static void Area_WallTrailStart(void) {
    s32  i;
    s32* dest;
    s16  angle;

    dest = AREA_WORK_AS(s32);
    i    = 0;
    do {
        dest[0]          = TO_COORD(2);
        dest[1]          = TO_COORD(12);
        dest[2]          = TO_COORD(11);
        dest[4]          = TO_COORD(2);
        angle            = (((i & BYTE_MASK) << 12) / 3);
        ((s16*)dest)[10] = angle;
        Area_WallTrailInit((AreaTrail*)dest);
        dest += 0x26;
        i++;
    } while ((i & BYTE_MASK) < 3u);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
    SELF(Actor)->timer = 64;
    SELF(Actor)->header.mode++;
}

/* func_801F2D5C */
MATCH static void Area_WallTrailSpin(void) {
    s32  inner;
    s32* arg;
    s32  outer;
    /* FAKE: s0 base pin plus non-volatile radius store fill delay slot.
     */
    FAKE_REG(volatile s32*, fld, "s0");
    s32 x;
    s32 z;
    u16 y;
    u8  v;

    arg   = AREA_WORK_AS(s32);
    outer = 0;
    fld   = &AREA_WORK_AS(volatile s32)[5];
    do {
        inner = 0;
        do {
            x                       = fld[-3];
            /* FAKE: volatile halfword load keeps the original load and store order. */
            y                       = *(volatile u16*)fld;
            fld[-3]                 = x - 0x400;
            z                       = fld[-1];
            *(u16*)(fld)            = (y + 0x40);
            *(s32*)(void*)(fld - 1) = z - 0x200;
            Area_WallTrailPush((AreaTrail*)arg);
            inner++;
        } while ((inner & BYTE_MASK) < 4u);
        Area_WallTrailDraw(arg);
        fld += 0x26;
        outer++;
        arg += 0x26;
    } while ((outer & BYTE_MASK) < 3u);
    v                  = (SELF(Actor)->timer - 1);
    SELF(Actor)->timer = v;
    if ((v & BYTE_MASK) == 0) {
        Actor_Clear();
    }
}

/* func_801F2E3C */
MATCH static void Area_WallTrailPush(AreaTrail* trail) {
    s32 out[AREA027_OUT_COUNT];
    s32 scratch[AREA027_SCRATCH_COUNT];
    s32 i;

    i = WORLD_TRAIL_MAX - 1;
    do {
        trail->points[i & BYTE_MASK] = trail->points[(i & BYTE_MASK) - 1];
        i--;
    } while ((i & BYTE_MASK) != 0);
    out[0] = trail->pos.x + FIXED_MUL(trail->radius, rcos(trail->angle));
    out[1] = trail->pos.y + FIXED_MUL(trail->radius, rsin(trail->angle));
    out[2] = trail->pos.z << 8;
    Camera_SetMatrix(scratch);
    Camera_ProjectPoint(out, trail->points);
}

/* func_801F2F0C */
MATCH static void Area_WallTrailDraw(const void* trail) {
    const u8* work;
    u8        i;
    LINE_G2*  prim;
    u16       red;
    u32       index;

    work = (const u8*)trail;
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 896, 256));
    i = 0u;
    do {
        prim = GFX_CURSOR(LINE_G2);
        SetLineG2(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        index = i & BYTE_MASK;

        setXY2(prim, *(s16*)(((const u8*)work + (index << 2) + 24)), *(s16*)(((const u8*)work + (index << 2) + 26)),
               *(s16*)(((const u8*)work + ((index + 1) << 2) + 24)),
               *(s16*)(((const u8*)work + ((index + 1) << 2) + 26)));

        red = ((32u - index) * 8u);
        red = MIN(red, 0xFFu);
        setRGB0(prim, red, 0u, 0u);

        red = ((31u - index) * 8u);
        red = MIN(red, 0xFFu);
        setRGB1(prim, red, 0u, 0u);

        GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_G2));
        i += 1u;
    } while (i < 31u);
}

/* func_801F304C */
MATCH static void Area_WallTrailInit(AreaTrail* trail) {
    s32 out[AREA027_OUT_COUNT];
    s32 scratch[AREA027_SCRATCH_COUNT];
    s32 i;

    out[0] = trail->pos.x + FIXED_MUL(trail->radius, rcos(trail->angle));
    out[1] = trail->pos.y + FIXED_MUL(trail->radius, rsin(trail->angle));
    out[2] = trail->pos.z << 8;
    Camera_SetMatrix(scratch);
    Camera_ProjectPoint(out, trail->points);
    i = 1;
    do {
        trail->points[i & BYTE_MASK] = trail->points[0];
        i++;
    } while ((i & BYTE_MASK) < 32u);
}

/* func_801F3120 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F3164 */
MATCH static void Area_WallTrailArm(void) {
    if (SYS_TestFlag(g_Scenario2Flags, 23) != 0) {
        SELF(Actor)->header.step = 3u;
        Area_WallTrailOpen();
    } else {
        SELF(Actor)->header.step += 1u;
        Area_WallTrailShut();
    }
}

/* func_801F31CC */
MATCH static void Area_WallTrailShut(void) {
    s16 point[AREA027_POINT_COUNT];

    if (SYS_TestFlag(g_Scenario2Flags, 23) != 0) {
        SELF(Actor)->header.step += 1u;
        SELF(Actor)->vel.x = 0u;
    }

    point[0] = 0xE340u;
    point[1] = 0xE3C0u;
    point[2] = 0;
    Area_DrawDoorPanel((const Vec3S16*)point, 0, 0x13500126u);
    Area_CellAddPrim(TO_COORD(70) + COORD_HALF, TO_COORD(71) + COORD_HALF, 0, sizeof(POLY_FT4));

    point[0] = 0xE340u;
    point[1] = 0xE4C0u;
    point[2] = 0;
    Area_DrawDoorPanel((const Vec3S16*)point, ONE / 2, 0x13510125u);
    Area_CellAddPrim(TO_COORD(70) + COORD_HALF, TO_COORD(73) + COORD_HALF, -1, sizeof(POLY_FT4));
}

/* FAKE: retail passes the low halfword of the angle word (lh). */
/* func_801F32B0 */
MATCH static void Area_WallTrailSwing(void) {
    s16 point[AREA027_POINT_COUNT];

    if (SELF(Actor)->vel.x >= ONE / 4) {
        SELF(Actor)->header.step += 1u;
    }
    SELF(Actor)->vel.x += 32;

    point[0] = 0xE340u;
    point[1] = 0xE3C0u;
    point[2] = 0;
    Area_DrawDoorPanel((const Vec3S16*)point, LOH(SELF(Actor)->vel.x), 0x13500126u);
    Area_CellAddPrim(TO_COORD(70) + COORD_HALF, TO_COORD(71) + COORD_HALF, -1, sizeof(POLY_FT4));

    point[0] = 0xE340u;
    point[1] = 0xE4C0u;
    point[2] = 0;
    Area_DrawDoorPanel((const Vec3S16*)point, (s16)(ONE / 2 - SELF(Actor)->vel.x), 0x13510125u);
    Area_CellAddPrim(TO_COORD(70) + COORD_HALF, TO_COORD(73) + COORD_HALF, -1, sizeof(POLY_FT4));
}

/* func_801F33A8 */
MATCH static void Area_WallTrailOpen(void) {
    s16 point[AREA027_POINT_COUNT];
    s32 u;
    s32 v;

    u = TO_COORD(70) + COORD_HALF;
    v = TO_COORD(71) + COORD_HALF;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
    Area_CellAddPrim(u, v, -1, sizeof(DR_MODE));
    point[0] = ((u >> 9) - AREA_CELL_ORIGIN);
    point[1] = ((v >> 9) - AREA_CELL_ORIGIN);
    point[2] = 0;
    Area_DrawDoorPanel((const Vec3S16*)point, ONE / 4, 0x13500126u);
    Area_CellAddPrim(u, v, -1, sizeof(POLY_FT4));
}

/* func_801F3480 */
MATCH static POLY_FT4* Area_DrawDoorPanel(const Vec3S16* point, s32 angle, u32 texture) {
    SVECTOR   rotation;
    MATRIX    matrix;
    s32       depth;
    s32       flag;
    POLY_FT4* prim;
    SVECTOR*  quad;
    SVECTOR*  q1;
    SVECTOR*  q2;
    SVECTOR*  q3;
    rotation.vy = 0;
    rotation.vx = 0;
    rotation.vz = angle;

    PushMatrix();
    RotTransMatrix((SVECTOR*)point, matrix, &flag);
    Camera_SetModelMatrix(&rotation, &matrix);

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);

    quad       = g_ScratchPadVectors;
    q1         = quad + 1;
    q2         = quad + 2;
    q3         = quad + 3;
    q3->vx     = 0;
    q2->vx     = 0;
    q1->vx     = 0;
    quad[0].vx = 0;
    quad[2].vy = 128;
    quad[0].vy = 128;
    quad[1].vz = -382;
    quad[0].vz = -382;

    quad[3].vy = 0;
    quad[1].vy = 0;
    quad[3].vz = 0;
    quad[2].vz = 0;
    RotTransPers4(quad, quad + 1, quad + 2, quad + 3, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                  (s32*)&prim->x3, &depth, &flag);

    PopMatrix();

    Area_ApplyTileToQuad(texture, prim, 1);
    return prim;
}

/* func_801F35E0 */
MATCH static void Area_AnswerDropEast(void) {
    g_UIMessageState.request = RESET_SENTINEL;
    if ((g_UIMessageChoice & 0x1) == 0) {
        g_SaveData.scene_event.mode = 1;
        g_SaveData.scene_event.step = 0;
    }
}

/* func_801F3618 */
MATCH static void Area_AnswerDropWest(void) {
    g_UIMessageState.request = RESET_SENTINEL;
    if ((g_UIMessageChoice & 0x1) == 0) {
        g_SaveData.scene_event.mode = 2;
        g_SaveData.scene_event.step = 0;
    }
}

/* func_801F3650 */
MATCH static void Area_AnswerPickScript(void) {
    u8 script_id;

    g_UIMessageState.request = RESET_SENTINEL;
    switch (g_UIMessageChoice) {
        case 0:
            script_id = 5;
            break;
        case 1:
            script_id = 6;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = script_id;
}

/* func_801F3690 */
MATCH static void Area_AnswerPickScript2(void) {
    u8 script_id;

    g_UIMessageState.request = RESET_SENTINEL;
    switch (g_UIMessageChoice) {
        case 0:
            script_id = 0x5B;
            break;
        case 1:
            script_id = 0x5A;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = script_id;
}

/* func_801F36D0 */
MATCH static void Area_AnswerPickScript3(void) {
    u8 script_id;

    g_UIMessageState.request = RESET_SENTINEL;
    switch (g_UIMessageChoice) {
        case 0:
            script_id = 92;
            break;
        case 1:
            script_id = 93;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = script_id;
}

/* Original sets no mode argument (etc/game/00 revision ignores it); declared
 * arg-less to match. Table is the etc/game/00 SpawnedActor table. */

/* func_801F3710 */
MATCH static void Area_SpawnWallTrail(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0x2F;
}

/* func_801F376C */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(39, 37, 0);
    Area_CellSetCode(39, 38, 0);
    Area_CellSetCode(39, 39, 0);
    Area_CellSetCode(40, 37, 0);
    Area_CellSetCode(40, 38, 0);
    Area_CellSetCode(40, 39, 0);
}

/* func_801F37E4 */
MATCH void Area_RunEastDropIn(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SaveData.scene_event_flags, 1);
                g_SaveData.scene_event.step = 1;
            }
            break;
        case 1:
            Scene_SetupParty(1);
            g_SaveData.scene_event.step = 2;
            break;
        case 2:
            if (g_ScriptVars[3] == 0x20) {
                g_SaveData.scene_event_timer = 16;
                g_SaveData.scene_event.step  = 3;
            }
            break;
        case 3: {
            u16* timer = &g_SaveData.scene_event_timer;
            u8*  flag;

            if (TIMER_EXPIRED(*timer)) {
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(75), TO_COORD(56), 143);
                g_SaveData.scene_event.step = 4;
                flag                        = &g_ScriptVars[3];
                (*flag)++;
            }
        } break;
        case 4: {
            u8* flag = &g_ScriptVars[3];

            if (*flag == 0x31) {
                *flag = 0;
                Game_ClearScriptActive();
                SYS_ClearFlag(g_SaveData.scene_event_flags, 1);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
        } break;
    }
}

/* Alignment bytes between the two state tables; no reader. */
/* D_801F2C18 */
const u8 g_AreaWallTrailRodataPadding[AREA027_WALL_TRAIL_RODATA_PADDING_BYTES] = {0, 0, 0, 0};

u8 g_AreaExits[AREA027_EXITS_BYTES] = {
    27, 28, 27, 0, 128, 63, 0,   27, 0, 2, 1, 0, 27, 48, 27, 0, 128, 63, 0,   49, 0, 2, 5, 0,
    14, 35, 27, 0, 0,   50, 128, 35, 1, 2, 7, 0, 14, 40, 27, 0, 0,   50, 128, 40, 1, 2, 7, 0,
    63, 28, 27, 0, 128, 27, 0,   29, 0, 2, 5, 0, 63, 48, 27, 0, 128, 27, 0,   47, 0, 2, 1, 0,
    51, 35, 27, 0, 0,   15, 128, 35, 1, 2, 3, 0, 51, 40, 27, 0, 0,   15, 128, 40, 1, 2, 3, 0,
    32, 52, 27, 0, 0,   92, 128, 70, 1, 2, 7, 0, 93, 70, 27, 0, 0,   33, 128, 52, 1, 2, 3, 0,
    32, 23, 27, 0, 0,   92, 128, 8,  1, 2, 7, 0, 93, 8,  27, 0, 0,   33, 128, 23, 1, 2, 3, 0,
    36, 23, 27, 0, 0,   77, 128, 23, 1, 2, 3, 0, 76, 23, 27, 0, 0,   35, 128, 23, 1, 2, 7, 0,
    14, 3,  27, 0, 0,   54, 128, 3,  1, 2, 3, 0, 53, 3,  27, 0, 0,   13, 128, 3,  1, 2, 7, 0,
    14, 72, 27, 0, 0,   54, 128, 72, 1, 2, 3, 0, 53, 72, 27, 0, 0,   13, 128, 72, 1, 2, 7, 0,
    89, 74, 28, 0, 0,   56, 128, 7,  1, 2, 7, 0, 40, 37, 26, 0, 0,   32, 128, 39, 1, 3, 3, 0};

u8 g_AreaUnk2C[AREA027_UNK_2_C_BYTES] = {
    12, 7,  135, 2, 1,   128, 0, 0, 12, 23, 135, 2, 14,  1,   255, 0, 25, 2,  135, 2, 23,  128, 1,   0,
    25, 4,  135, 2, 24,  128, 1, 0, 25, 6,  135, 2, 25,  128, 1,   0, 28, 2,  1,   2, 26,  128, 1,   0,
    30, 2,  1,   2, 27,  128, 1, 0, 32, 2,  1,   2, 28,  128, 1,   0, 27, 9,  5,   2, 29,  128, 1,   0,
    30, 14, 135, 2, 30,  128, 1, 0, 30, 17, 1,   2, 15,  26,  0,   0, 16, 26, 1,   1, 1,   128, 0,   0,
    20, 2,  1,   3, 4,   128, 0, 0, 17, 17, 1,   3, 4,   128, 0,   0, 36, 2,  1,   3, 4,   128, 0,   0,
    17, 52, 1,   3, 4,   128, 0, 0, 18, 70, 1,   3, 4,   128, 0,   0, 19, 68, 5,   3, 4,   128, 0,   0,
    34, 68, 5,   3, 4,   128, 0, 0, 37, 26, 1,   2, 1,   128, 0,   0, 14, 52, 1,   2, 1,   128, 0,   0,
    15, 61, 1,   2, 10,  4,   0, 0, 36, 54, 1,   1, 129, 128, 1,   0, 30, 58, 135, 2, 1,   128, 0,   0,
    30, 61, 135, 2, 1,   128, 0, 0, 30, 67, 135, 2, 11,  38,  0,   0, 37, 70, 1,   2, 12,  15,  255, 0,
    15, 15, 5,   2, 13,  13,  0, 0, 14, 68, 5,   2, 1,   128, 0,   0, 24, 12, 136, 2, 112, 128, 1,   0,
    29, 20, 136, 2, 112, 128, 1, 0, 29, 55, 136, 2, 112, 128, 1,   0, 15, 69, 8,   2, 112, 128, 1,   0,
    52, 6,  135, 2, 1,   128, 0, 0, 49, 22, 135, 2, 16,  5,   0,   0, 60, 4,  135, 2, 17,  3,   255, 0,
    75, 17, 1,   2, 18,  4,   0, 0, 75, 20, 135, 2, 1,   128, 0,   0, 49, 54, 135, 2, 1,   128, 0,   0,
    49, 56, 135, 2, 19,  3,   0, 0, 53, 49, 1,   2, 1,   128, 0,   0, 74, 61, 1,   2, 1,   128, 0,   0,
    63, 69, 5,   2, 20,  25,  0, 0, 49, 9,  1,   3, 4,   128, 0,   0, 73, 2,  1,   3, 4,   128, 0,   0,
    71, 8,  135, 2, 6,   128, 0, 0, 73, 54, 1,   1, 130, 128, 1,   0, 58, 65, 135, 1, 1,   128, 0,   0,
    71, 61, 135, 1, 1,   128, 0, 0, 71, 69, 135, 2, 68,  128, 1,   0, 58, 58, 135, 3, 4,   128, 0,   0,
    71, 64, 135, 3, 4,   128, 0, 0, 49, 60, 135, 5, 4,   128, 0,   0, 48, 49, 135, 2, 112, 128, 1,   0,
    57, 67, 136, 2, 112, 128, 1, 0, 70, 56, 136, 2, 112, 128, 1,   0, 63, 8,  1,   2, 113, 128, 1,   0,
    57, 10, 135, 2, 113, 128, 1, 0, 57, 15, 135, 2, 113, 128, 1,   0, 57, 20, 135, 2, 113, 128, 1,   0,
    57, 25, 135, 2, 113, 128, 1, 0, 70, 10, 131, 2, 113, 128, 1,   0, 70, 15, 131, 2, 113, 128, 1,   0,
    70, 25, 131, 2, 113, 128, 1, 0, 49, 65, 135, 3, 4,   128, 0,   0, 59, 50, 135, 3, 1,   128, 0,   0,
    90, 5,  1,   1, 1,   128, 0, 0, 91, 4,  7,   1, 1,   128, 0,   0, 91, 5,  8,   1, 21,  11,  0,   0,
    92, 3,  8,   1, 1,   128, 0, 0, 95, 5,  8,   1, 22,  18,  0,   0, 19, 59, 5,   2, 1,   128, 0,   0};

u8 g_AreaSetupStream[AREA027_SETUP_STREAM_BYTES] = {
    240, 12,  1,   181, 0,   75,  0,   53,  4,   2,   0,   0,   0,   11,  1,   255, 255, 253, 181, 0,   75,  0,   53,
    4,   2,   0,   0,   0,   1,   1,   255, 255, 254, 240, 12,  0,   181, 0,   38,  0,   53,  4,   2,   0,   0,   0,
    12,  0,   255, 255, 253, 181, 0,   38,  0,   53,  4,   2,   0,   0,   0,   0,   0,   255, 255, 254, 244, 8,   246,
    0,   16,  0,   217, 0,   1,   1,   0,   28,  0,   72,  6,   0,   0,   72,  0,   136, 0,   0,   217, 0,   1,   1,
    0,   39,  0,   29,  4,   2,   0,   137, 255, 255, 20,  241, 2,   16,  112, 0,   187, 3,   3,   0,   25,  0,   38,
    4,   2,   0,   201, 255, 255, 2,   0,   3,   0,   191, 0,   3,   3,   0,   25,  0,   38,  4,   2,   0,   193, 255,
    255, 16,  254, 241, 2,   17,  5,   0,   130, 0,   3,   3,   0,   5,   0,   49,  4,   2,   0,   192, 255, 255, 4,
    112, 0,   188, 3,   3,   0,   5,   0,   49,  4,   2,   0,   217, 255, 255, 5,   1,   254, 241, 2,   18,  113, 0,
    189, 3,   3,   0,   16,  0,   12,  4,   2,   0,   217, 255, 255, 7,   2,   0,   0,   193, 0,   3,   3,   0,   2,
    0,   12,  4,   2,   0,   201, 255, 255, 17,  254, 248, 246, 1,   16,  0,   217, 0,   5,   5,   0,   72,  0,   9,
    6,   0,   0,   88,  128, 1,   16,  0,   219, 0,   5,   5,   0,   50,  0,   10,  6,   0,   0,   72,  0,   134, 16,
    0,   217, 0,   5,   5,   0,   49,  0,   17,  6,   0,   0,   88,  0,   133, 248, 246, 2,   16,  0,   220, 0,   5,
    5,   0,   59,  0,   60,  6,   0,   0,   72,  0,   132, 16,  0,   134, 0,   5,   5,   0,   50,  0,   63,  6,   0,
    0,   88,  0,   135, 241, 2,   20,  113, 0,   190, 3,   3,   0,   66,  5,   72,  4,   2,   0,   193, 255, 255, 9,
    3,   0,   0,   194, 0,   3,   3,   0,   75,  5,   72,  4,   2,   0,   73,  255, 255, 18,  3,   0,   2,   0,   3,
    3,   0,   58,  0,   73,  4,   2,   0,   1,   255, 255, 3,   3,   0,   2,   0,   3,   3,   0,   58,  0,   72,  4,
    2,   0,   1,   255, 255, 6,   254, 248, 246, 4,   54,  0,   2,   0,   3,   3,   1,   93,  1,   74,  6,   0,   0,
    1,   128, 0,   0,   1,   1,   0,   75,  0,   1,   1,   0,   90,  0,   69,  4,   2,   0,   9,   128, 2,   19,  248,
    245, 240, 0,   2,   224, 24,  0,   0,   0,   0,   4,   253, 254, 255};

u8 g_AreaScript0[AREA027_SCRIPT_0_BYTES] = {244, 7, 64, 0, 173, 32, 178, 0, 244, 5, 64, 32, 255, 0, 0, 0};

u8 g_AreaScript1[AREA027_SCRIPT_1_BYTES] = {244, 0, 64, 0, 173, 16, 178, 0, 244, 2, 64, 32, 255, 0, 0, 0};

u8 g_AreaScript11[AREA027_SCRIPT_11_BYTES] = {244, 2,  64,  0, 244, 0, 64, 32, 178, 1, 172, 48,
                                              173, 16, 178, 0, 244, 2, 64, 32, 255, 0, 0,   0};

u8 g_AreaScript12[AREA027_SCRIPT_12_BYTES] = {244, 5,  64,  0, 244, 7, 64, 32, 178, 1, 172, 48,
                                              173, 32, 178, 0, 244, 5, 64, 32, 255, 0, 0,   0};

u8 g_AreaScript16[AREA027_SCRIPT_16_BYTES] = {161, 10, 178, 2,   235, 130, 80,  161, 11,  149,
                                              0,   28, 159, 227, 20,  162, 161, 15,  230, 0};

u8 g_AreaScript2[AREA027_SCRIPT_2_BYTES] = {161, 15, 178, 3, 235, 130, 81, 162, 161, 18, 232, 4, 79, 162, 230, 0};

u8 g_AreaScript13[AREA027_SCRIPT_13_BYTES] = {161, 2, 230, 0};

u8 g_AreaScript14[AREA027_SCRIPT_14_BYTES] = {161, 2, 230, 0};

u8 g_AreaScript15[AREA027_SCRIPT_15_BYTES] = {161, 2, 230, 0};

u8 g_AreaScript4[AREA027_SCRIPT_4_BYTES] = {161, 22,  14, 7, 1, 0, 253, 14, 1, 1, 0, 253, 227, 34,  162, 161, 28, 178,
                                            5,   192, 0,  0, 0, 1, 193, 1,  1, 1, 2, 252, 30,  235, 162, 230, 0,  0};

u8 g_AreaScript5[AREA027_SCRIPT_5_BYTES] = {161, 30,  235, 178, 3,   130, 81,  227, 38, 162, 161, 32,  223, 235,
                                            178, 5,   130, 162, 161, 34,  232, 4,   79, 178, 5,   148, 0,   4,
                                            159, 232, 1,   41,  26,  232, 4,   31,  30, 162, 230, 0};

u8 g_AreaScript8[AREA027_SCRIPT_8_BYTES] = {230, 0, 0, 0};

u8 g_AreaScript10[AREA027_SCRIPT_10_BYTES] = {230, 0, 0, 0};

u8 g_AreaScript17[AREA027_SCRIPT_17_BYTES] = {14, 1,  0,  1,  232, 4, 161, 43,  235, 95, 44,  44, 44, 44,
                                              44, 44, 44, 14, 3,   0, 1,   161, 44,  88, 230, 0,  0,  0};

u8 g_AreaScript7[AREA027_SCRIPT_7_BYTES] = {161, 44, 88,  235, 178, 3,   130, 227, 49,  227, 50,  162,
                                            227, 51, 162, 161, 48,  223, 235, 130, 227, 53,  232, 4,
                                            233, 0,  238, 0,   128, 248, 0,   0,   0,   162, 230, 0};

u8 g_AreaScript9[AREA027_SCRIPT_9_BYTES] = {161, 67, 178, 5,  235, 161, 68,  223, 178, 5,   235, 130,
                                            232, 4,  237, 47, 47,  47,  227, 66,  162, 255, 0,   0};

u8 g_AreaScript3[AREA027_SCRIPT_3_BYTES] = {161, 61, 230, 0};

u8 g_AreaScript6[AREA027_SCRIPT_6_BYTES] = {161, 61, 230, 0};

u8 g_AreaScript18[AREA027_SCRIPT_18_BYTES] = {161, 61,  235, 14, 3,   1,  0,   161, 64, 76,
                                              76,  162, 77,  77, 161, 67, 230, 0,   0,  0};

u8 g_AreaScript19[AREA027_SCRIPT_19_BYTES] = {244, 0, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript20[AREA027_SCRIPT_20_BYTES] = {222, 1, 255, 0};

u8* g_AreaScripts[AREA027_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19, g_AreaScript20};

u8 g_AreaScript14_0[AREA027_SCRIPT_14_0_BYTES] = {2, 0, 3, 0, 1, 0, 0, 0};

u8 g_AreaScript14_1[AREA027_SCRIPT_14_1_BYTES] = {195, 2, 3, 4};

u8 g_AreaScript14_2[AREA027_SCRIPT_14_2_BYTES] = {195, 5, 6, 7};

u8 g_AreaScript14_3[AREA027_SCRIPT_14_3_BYTES] = {130, 8, 9, 0};

u8 g_AreaScript14_20[AREA027_SCRIPT_14_20_BYTES] = {2, 0, 3, 45, 46, 0, 0, 0};

u8 g_AreaScript14_4[AREA027_SCRIPT_14_4_BYTES] = {2, 0, 3, 10, 11, 0, 0, 0};

u8 g_AreaScript14_18[AREA027_SCRIPT_14_18_BYTES] = {2, 0, 3, 41, 42, 0, 0, 0};

u8 g_AreaScript14_5[AREA027_SCRIPT_14_5_BYTES] = {2, 0, 3, 12, 13, 0, 0, 0};

u8 g_AreaScript14_21[AREA027_SCRIPT_14_21_BYTES] = {2, 0, 3, 47, 48, 0, 0, 0};

u8 g_AreaScript14_26[AREA027_SCRIPT_14_26_BYTES] = {130, 58, 59, 0};

u8 g_AreaScript14_6[AREA027_SCRIPT_14_6_BYTES] = {130, 14, 15, 0};

u8 g_AreaScript14_7[AREA027_SCRIPT_14_7_BYTES] = {2, 0, 3, 16, 17, 0, 0, 0};

u8 g_AreaScript14_22[AREA027_SCRIPT_14_22_BYTES] = {2, 0, 3, 49, 50, 0, 0, 0};

u8 g_AreaScript14_8[AREA027_SCRIPT_14_8_BYTES] = {2, 0, 3, 18, 19, 0, 0, 0};

u8 g_AreaScript14_9[AREA027_SCRIPT_14_9_BYTES] = {2, 3, 0, 20, 21, 0, 0, 0};

u8 g_AreaScript14_10[AREA027_SCRIPT_14_10_BYTES] = {2, 0, 3, 22, 23, 0, 0, 0};

u8 g_AreaScript14_11[AREA027_SCRIPT_14_11_BYTES] = {2, 3, 0, 24, 25, 0, 0, 0};

u8 g_AreaScript14_23[AREA027_SCRIPT_14_23_BYTES] = {2, 0, 3, 51, 52, 0, 0, 0};

u8 g_AreaScript14_24[AREA027_SCRIPT_14_24_BYTES] = {2, 3, 0, 53, 54, 0, 0, 0};

u8 g_AreaScript14_12[AREA027_SCRIPT_14_12_BYTES] = {2, 0, 3, 26, 27, 0, 0, 0};

u8 g_AreaScript14_13[AREA027_SCRIPT_14_13_BYTES] = {2, 3, 0, 28, 29, 0, 0, 0};

u8 g_AreaScript14_14[AREA027_SCRIPT_14_14_BYTES] = {3, 0, 4, 3, 30, 31, 32, 0};

u8 g_AreaScript14_15[AREA027_SCRIPT_14_15_BYTES] = {195, 33, 34, 35};

u8 g_AreaScript14_16[AREA027_SCRIPT_14_16_BYTES] = {195, 36, 37, 38};

u8 g_AreaScript14_17[AREA027_SCRIPT_14_17_BYTES] = {130, 39, 40, 0};

u8 g_AreaScript14_19[AREA027_SCRIPT_14_19_BYTES] = {130, 43, 44, 0};

u8 g_AreaScript14_25[AREA027_SCRIPT_14_25_BYTES] = {195, 55, 56, 57};

u8 g_AreaScript14_27[AREA027_SCRIPT_14_27_BYTES] = {13, 34, 0, 38, 0, 24, 239, 0};

u8 g_AreaScript14_28[AREA027_SCRIPT_14_28_BYTES] = {13, 32, 0, 39, 0, 24, 239, 0};

u8 g_AreaScript14_29[AREA027_SCRIPT_14_29_BYTES] = {44, 24, 248, 7,   0,  2,   16, 32,  40, 48,  56, 172,
                                                    8,  95, 85,  172, 32, 173, 40, 248, 4,  239, 0,  0};

u8 g_AreaScript14_30[AREA027_SCRIPT_14_30_BYTES] = {130, 248, 7, 0, 0, 16, 56, 173, 8, 131, 173, 40, 248, 4, 239, 0};

u8 g_AreaScript14_31[AREA027_SCRIPT_14_31_BYTES] = {130, 248, 7, 0, 1, 16, 56, 173, 8, 131, 173, 40, 248, 4, 239, 0};

u8 g_AreaScript14_60[AREA027_SCRIPT_14_60_BYTES] = {248, 7,   1,  2, 0,  56, 95, 173, 48,  248, 4,  14,  13,  0,
                                                    1,   247, 75, 0, 55, 0,  16, 5,   219, 228, 58, 174, 239, 0};

u8 g_AreaScript14_61[AREA027_SCRIPT_14_61_BYTES] = {248, 7,  1, 0,  0, 56, 173, 48,  248, 4,  14,  13, 0, 1,
                                                    247, 75, 0, 55, 0, 32, 5,   219, 228, 58, 239, 0,  0, 0};

u8 g_AreaScript14_62[AREA027_SCRIPT_14_62_BYTES] = {248, 7,  1, 1,  0, 56, 173, 48,  248, 4,  14,  13, 0, 1,
                                                    247, 75, 0, 55, 0, 32, 5,   219, 228, 58, 239, 0,  0, 0};

u8 g_AreaScript14_32[AREA027_SCRIPT_14_32_BYTES] = {44, 24, 248, 7,   1,  2,   16, 32,  40, 48,  56, 172,
                                                    8,  95, 85,  172, 16, 173, 32, 248, 4,  239, 0,  0};

u8 g_AreaScript14_33[AREA027_SCRIPT_14_33_BYTES] = {130, 248, 7, 1, 0, 16, 56, 173, 8, 131, 173, 32, 248, 4, 239, 0};

u8 g_AreaScript14_34[AREA027_SCRIPT_14_34_BYTES] = {130, 248, 7, 1, 1, 16, 56, 173, 8, 131, 173, 32, 248, 4, 239, 0};

u8 g_AreaScript14_63[AREA027_SCRIPT_14_63_BYTES] = {248, 7,  0, 2,  0, 56, 173, 48,  248, 4,  14,  13,  0, 1,
                                                    247, 38, 0, 55, 0, 16, 5,   219, 228, 58, 174, 239, 0, 0};

u8 g_AreaScript14_64[AREA027_SCRIPT_14_64_BYTES] = {248, 7,  0, 0,  0, 56, 173, 48,  248, 4,  14,  13, 0, 1,
                                                    247, 38, 0, 55, 0, 32, 5,   219, 228, 58, 239, 0,  0, 0};

u8 g_AreaScript14_65[AREA027_SCRIPT_14_65_BYTES] = {248, 7,  0, 1,  0, 56, 173, 48,  248, 4,  14,  13, 0, 1,
                                                    247, 38, 0, 55, 0, 32, 5,   219, 228, 58, 239, 0,  0, 0};

u8 g_AreaScript14_35[AREA027_SCRIPT_14_35_BYTES] = {160, 0, 14, 16, 0, 0, 251, 160, 1, 161, 99, 239};

u8 g_AreaScript14_36[AREA027_SCRIPT_14_36_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_37[AREA027_SCRIPT_14_37_BYTES] = {
    160, 0,   80,  14, 78,  0,  1,   146, 0,   38, 159, 161, 1,   247, 31, 0,   38,  0,  60,  3,
    219, 162, 161, 2,  228, 72, 161, 3,   14,  51, 0,   0,   88,  14,  7,  0,   0,   84, 14,  43,
    0,   0,   88,  14, 7,   0,  0,   84,  14,  51, 0,   0,   88,  14,  7,  0,   0,   84, 14,  43,
    0,   0,   88,  14, 7,   0,  0,   84,  227, 17, 160, 10,  145, 0,   28, 159, 161, 99, 239, 0};

u8 g_AreaScript14_38[AREA027_SCRIPT_14_38_BYTES] = {
    80,  14,  89, 0,  1,  146, 0,  38,  159, 162, 247, 33, 0,   38, 0,   60,  3,  219, 161, 2,   228, 72,  227, 16,
    162, 14,  51, 0,  0,  88,  14, 7,   0,   0,   84,  14, 43,  0,  0,   88,  14, 7,   0,   0,   84,  14,  51,  0,
    0,   88,  14, 7,  0,  0,   84, 14,  43,  0,   0,   88, 14,  7,  0,   0,   84, 161, 10,  145, 0,   28,  159, 227,
    18,  177, 1,  14, 69, 0,   0,  253, 14,  7,   0,   0,  227, 19, 162, 161, 12, 95,  95,  160, 15,  161, 99,  239};

u8 g_AreaScript14_68[AREA027_SCRIPT_14_68_BYTES] = {161, 17, 146, 0, 28, 159, 161, 20, 239, 0, 0, 0};

u8 g_AreaScript14_69[AREA027_SCRIPT_14_69_BYTES] = {161, 17,  146, 0,   28,  159, 227, 21, 162, 161,
                                                    19,  227, 22,  162, 161, 20,  239, 0,  0,   0};

u8 g_AreaScript14_39[AREA027_SCRIPT_14_39_BYTES] = {
    13, 6, 0, 65, 0,   24,  232, 3,  30,  29,  30, 27,  227, 33,  95, 95,  162, 161, 23,  177, 0,  14,  66, 0, 0, 253,
    14, 1, 0, 0,  162, 145, 0,   28, 159, 161, 25, 14,  29,  0,   0,  88,  14,  1,   0,   0,   84, 14,  29, 0, 0, 88,
    14, 1, 0, 0,  84,  227, 36,  95, 95,  227, 37, 160, 28,  161, 29, 146, 0,   28,  159, 161, 99, 239, 0,  0};

u8 g_AreaScript14_40[AREA027_SCRIPT_14_40_BYTES] = {
    13, 3,   0,   65, 0,   24, 232, 3,   30,  29, 30,  27, 161, 24,  40, 14,  17,  0,  0,   253, 145, 0,
    28, 159, 227, 35, 228, 32, 24,  162, 161, 29, 146, 0,  26,  159, 95, 162, 161, 99, 239, 0,   0,   0};

u8 g_AreaScript14_74[AREA027_SCRIPT_14_74_BYTES] = {161, 33, 146, 0,   28,  159, 161, 36,
                                                    147, 0,  28,  159, 162, 161, 37,  239};

u8 g_AreaScript14_75[AREA027_SCRIPT_14_75_BYTES] = {161, 33, 146, 0,   26,  159, 227, 39,  162, 161, 35, 14,
                                                    37,  0,  0,   253, 227, 40,  162, 161, 37,  239, 0,  0};

u8 g_AreaScript14_85[AREA027_SCRIPT_14_85_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_86[AREA027_SCRIPT_14_86_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_41[AREA027_SCRIPT_14_41_BYTES] = {160, 40, 88,  227, 48,  162, 56,  145,
                                                    0,   28, 159, 162, 161, 99,  239, 0};

u8 g_AreaScript14_42[AREA027_SCRIPT_14_42_BYTES] = {161, 41,  56, 161, 45, 14,  49,  0,  0,   88, 14, 5,
                                                    0,   0,   84, 14,  41, 0,   0,   88, 14,  5,  0,  0,
                                                    90,  161, 46, 227, 52, 162, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_43[AREA027_SCRIPT_14_43_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_44[AREA027_SCRIPT_14_44_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_76[AREA027_SCRIPT_14_76_BYTES] = {161, 49, 239, 0};

u8 g_AreaScript14_77[AREA027_SCRIPT_14_77_BYTES] = {161, 49, 239, 0};

u8 g_AreaScript14_45[AREA027_SCRIPT_14_45_BYTES] = {160, 60, 47, 47, 162, 161, 62, 145, 0,   28, 159, 162,
                                                    161, 64, 13, 59, 0,   73,  0,  40,  161, 99, 239, 0};

u8 g_AreaScript14_46[AREA027_SCRIPT_14_46_BYTES] = {161, 61, 95, 162, 161, 64, 13, 59, 0, 72, 0, 40, 161, 99, 239, 0};

u8 g_AreaScript14_78[AREA027_SCRIPT_14_78_BYTES] = {161, 69, 14, 31, 0, 0,  88, 14, 3,   0,   0,  84, 14, 31,
                                                    0,   0,  88, 14, 3, 0,  0,  84, 227, 67,  14, 31, 0,  0,
                                                    88,  14, 3,  0,  0, 84, 95, 95, 162, 161, 99, 239};

u8 g_AreaScript14_79[AREA027_SCRIPT_14_79_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_47[AREA027_SCRIPT_14_47_BYTES] = {160, 60, 47, 47, 162, 161, 62, 145, 0,   28, 159, 162,
                                                    161, 64, 13, 59, 0,   73,  0,  40,  161, 99, 239, 0};

u8 g_AreaScript14_48[AREA027_SCRIPT_14_48_BYTES] = {161, 61, 95, 162, 161, 64, 13, 59, 0, 72, 0, 40, 161, 99, 239, 0};

u8 g_AreaScript14_80[AREA027_SCRIPT_14_80_BYTES] = {161, 69, 14, 31, 0, 0,  90,  14, 3,  0,  0,   90,  14, 31,  0, 0,
                                                    90,  14, 3,  0,  0, 90, 227, 67, 95, 95, 162, 161, 99, 239, 0, 0};

u8 g_AreaScript14_81[AREA027_SCRIPT_14_81_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_49[AREA027_SCRIPT_14_49_BYTES] = {13, 60, 0, 72, 0, 40, 161, 75, 239, 0, 0, 0};

u8 g_AreaScript14_50[AREA027_SCRIPT_14_50_BYTES] = {13, 62, 0, 72, 0, 40, 161, 75, 239, 0, 0, 0};

u8 g_AreaScript14_51[AREA027_SCRIPT_14_51_BYTES] = {13, 60, 0, 72, 0, 40, 161, 75, 239, 0, 0, 0};

u8 g_AreaScript14_52[AREA027_SCRIPT_14_52_BYTES] = {13, 62, 0, 72, 0, 40, 161, 75, 239, 0, 0, 0};

u8 g_AreaScript14_53[AREA027_SCRIPT_14_53_BYTES] = {13, 94, 0,  73, 0, 24, 161, 1,  14, 29, 0, 0,  88,  14, 1, 0,
                                                    0,  84, 14, 29, 0, 0,  88,  14, 1,  0,  0, 84, 239, 0,  0, 0};

u8 g_AreaScript14_54[AREA027_SCRIPT_14_54_BYTES] = {13, 94,  0,  72,  0,   56, 95, 95, 95,  14, 25, 0, 0, 84,
                                                    14, 49,  0,  0,   84,  14, 41, 0,  0,   84, 14, 5, 0, 0,
                                                    84, 227, 80, 162, 161, 1,  95, 95, 239, 0,  0,  0};

u8 g_AreaScript14_55[AREA027_SCRIPT_14_55_BYTES] = {13, 94, 0,  73, 0, 24, 14,  52, 0,   0, 95, 95,
                                                    95, 95, 14, 1,  0, 0,  161, 1,  239, 0, 0,  0};

u8 g_AreaScript14_56[AREA027_SCRIPT_14_56_BYTES] = {13, 94, 0,  72, 0,  56, 95, 95,  95,  227, 80,  14,
                                                    33, 0,  0,  88, 14, 5,  0,  0,   84,  14,  33,  0,
                                                    0,  88, 14, 5,  0,  0,  84, 162, 161, 1,   239, 0};

u8 g_AreaScript14_57[AREA027_SCRIPT_14_57_BYTES] = {13, 94, 0,  73,  0,   24, 95,  95,  95, 227, 80, 14, 29, 0,
                                                    0,  90, 14, 1,   0,   0,  90,  14,  29, 0,   0,  90, 14, 1,
                                                    0,  0,  90, 162, 227, 81, 162, 161, 3,  239, 0,  0};

u8 g_AreaScript14_58[AREA027_SCRIPT_14_58_BYTES] = {13, 93, 0, 72, 0, 48, 161, 1, 14, 32, 0, 0, 161, 3, 239, 0};

u8 g_AreaScript14_59[AREA027_SCRIPT_14_59_BYTES] = {13, 94, 0,  72, 0, 56, 161, 2,  14, 33, 0, 0,  90,  14,  5, 0,
                                                    0,  90, 14, 33, 0, 0,  90,  14, 5,  0,  0, 90, 162, 161, 3, 239};

u8 g_AreaScript14_66[AREA027_SCRIPT_14_66_BYTES] = {232, 2, 74, 160, 1, 76, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_67[AREA027_SCRIPT_14_67_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_70[AREA027_SCRIPT_14_70_BYTES] = {13,  95, 0,  70,  5,   24, 95,  95,  95, 232, 2,  78,  59, 48,
                                                    145, 0,  28, 159, 227, 82, 162, 161, 2,  227, 83, 161, 6,  239};

u8 g_AreaScript14_71[AREA027_SCRIPT_14_71_BYTES] = {13, 95, 0,  70,  5,   24, 161, 1, 232, 2,
                                                    78, 56, 48, 162, 161, 6,  239, 0, 0,   0};

u8 g_AreaScript14_72[AREA027_SCRIPT_14_72_BYTES] = {
    13, 64, 0, 27, 0,  24,  160, 0,  95, 95,  95,  42, 24,  145, 0,   28,  159, 162, 161, 2,  16,  72, 14,  35,  0, 0,
    88, 14, 7, 0,  0,  84,  14,  35, 0,  0,   88,  14, 7,   0,   0,   84,  14,  35,  0,   0,  88,  14, 7,   0,   0, 84,
    14, 35, 0, 0,  88, 14,  7,   0,  0,  84,  227, 2,  14,  35,  0,   0,   90,  14,  7,   0,  0,   90, 162, 161, 4, 14,
    35, 0,  0, 90, 14, 7,   0,   0,  90, 162, 228, 74, 161, 6,   16,  24,  14,  37,  0,   0,  90,  14, 45,  0,   0, 90,
    14, 1,  0, 0,  90, 161, 7,   14, 45, 0,   0,   90, 227, 4,   162, 228, 32,  48,  40,  48, 161, 9,  239, 0};

u8 g_AreaScript14_73[AREA027_SCRIPT_14_73_BYTES] = {
    13, 63,  0, 27,  0,   24, 95,  74,  24, 145, 0,   28,  159, 161, 1,  227, 0,  95, 95,  146, 0, 28,  159,
    14, 37,  0, 0,   227, 1,  162, 161, 3,  14,  45,  0,   0,   90,  14, 37,  0,  0,  90,  14,  1, 0,   0,
    90, 227, 3, 162, 161, 5,  228, 42,  95, 95,  162, 32,  24,  14,  37, 0,   0,  90, 14,  45,  0, 0,   90,
    14, 1,   0, 0,   90,  14, 45,  0,   0,  90,  162, 161, 8,   228, 32, 48,  40, 48, 162, 161, 9, 239, 0};

u8 g_AreaScript14_82[AREA027_SCRIPT_14_82_BYTES] = {13, 73, 0, 10, 0, 40, 95, 95,  95, 95,  95, 95, 227, 137, 4,   92,
                                                    3,  64, 0, 64, 1, 10, 0,  161, 92, 239, 10, 1,  161, 93,  239, 0};

u8 g_AreaScript14_83[AREA027_SCRIPT_14_83_BYTES] = {13, 73, 0,  11,  0,  40,  10, 2,  80,  6,  92,  3,
                                                    64, 2,  64, 3,   10, 3,   4,  92, 3,   64, 4,   64,
                                                    5,  10, 4,  161, 92, 239, 10, 5,  161, 93, 239, 0};

u8 g_AreaScript14_84[AREA027_SCRIPT_14_84_BYTES] = {13, 73, 0,  12,  0,  40,  10, 6,  80,  6,  92,  3,
                                                    64, 6,  64, 7,   10, 7,   4,  92, 3,   64, 8,   64,
                                                    9,  10, 8,  161, 92, 239, 10, 9,  161, 93, 239, 0};

u8* g_AreaScripts14[AREA027_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51, g_AreaScript14_52, g_AreaScript14_53,
    g_AreaScript14_54, g_AreaScript14_55, g_AreaScript14_56, g_AreaScript14_57, g_AreaScript14_58, g_AreaScript14_59,
    g_AreaScript14_60, g_AreaScript14_61, g_AreaScript14_62, g_AreaScript14_63, g_AreaScript14_64, g_AreaScript14_65,
    g_AreaScript14_66, g_AreaScript14_67, g_AreaScript14_68, g_AreaScript14_69, g_AreaScript14_70, g_AreaScript14_71,
    g_AreaScript14_72, g_AreaScript14_73, g_AreaScript14_74, g_AreaScript14_75, g_AreaScript14_76, g_AreaScript14_77,
    g_AreaScript14_78, g_AreaScript14_79, g_AreaScript14_80, g_AreaScript14_81, g_AreaScript14_82, g_AreaScript14_83,
    g_AreaScript14_84, g_AreaScript14_85, g_AreaScript14_86};

u8 g_AreaCameraScript0[AREA027_CAMERA_SCRIPT_0_BYTES] = {232, 2, 13, 29, 0, 38, 0, 131, 239, 0, 0, 0};

u8 g_AreaCameraScript1[AREA027_CAMERA_SCRIPT_1_BYTES] = {161, 20, 13, 5, 0, 51, 0, 131, 227, 32, 162, 239};

u8 g_AreaCameraScript2[AREA027_CAMERA_SCRIPT_2_BYTES] = {232, 4,  161, 42, 13,  2,   0,   12, 0,  131, 222,
                                                         0,   95, 95,  95, 95,  162, 88,  44, 44, 44,  44,
                                                         44,  44, 44,  42, 232, 2,   160, 44, 28, 239};

u8 g_AreaCameraScript3[AREA027_CAMERA_SCRIPT_3_BYTES] = {161, 63,  232, 4,  44,  44,  44,  44,  44, 42,
                                                         162, 232, 2,   76, 76,  161, 65,  162, 76, 76,
                                                         76,  76,  227, 64, 227, 65,  162, 239};

u8 g_AreaCameraScript4[AREA027_CAMERA_SCRIPT_4_BYTES] = {95,  95, 95, 95, 232, 2,   227, 96, 29,  29, 95, 95,
                                                         227, 97, 29, 29, 95,  95,  227, 98, 30,  30, 95, 227,
                                                         99,  45, 45, 95, 227, 100, 160, 75, 239, 0,  0,  0};

u8* g_AreaCameraScripts[AREA027_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2,
                                                         g_AreaCameraScript3, g_AreaCameraScript4};

u8 g_AreaSetupChain0[AREA027_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 83, 208, 8, 128, 15, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA027_SETUP_CHAIN_1_BYTES] = {208, 0, 0, 131, 208, 8, 128, 26, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA027_SETUP_CHAIN_2_BYTES] = {208, 0, 0, 138, 208, 8, 128, 20, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA027_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2};

PanelPiece g_AreaDefTarget0[AREA027_DEF_TARGET_0_COUNT] = {
    {3,
     {{-160, 192, -352}, {-160, 192, -384}, {160, 192, -352}, {160, 192, -384}},
     {0, -ONE, 0},
     {0x5432, 0x5032, 0x545C, 0x505C}},
    {3,
     {{-192, -192, 0}, {-192, -192, -32}, {-192, 192, 0}, {-192, 192, -32}},
     {ONE, 0, 0},
     {0x8F8F, 0x8B8F, 0x8FBF, 0x8BBF}},
    {3,
     {{192, -192, 0}, {192, 192, 0}, {192, -192, -32}, {192, 192, -32}},
     {-ONE, 0, 0},
     {0x8F8F, 0x8F60, 0x8B8F, 0x8B60}},
    {3,
     {{-192, -192, 0}, {-192, 192, 0}, {192, -192, 0}, {192, 192, 0}},
     {0, 0, -ONE},
     {0x50EF, 0x7FEF, 0x50C0, 0x7FC0}},
    {3,
     {{-192, -192, 0}, {192, -192, 0}, {-192, -192, -32}, {192, -192, -32}},
     {0, ONE, 0},
     {0x8FBF, 0x8F8F, 0x8BBF, 0x8B8F}},
    {3,
     {{-192, 192, 0}, {-192, 192, -32}, {192, 192, 0}, {192, 192, -32}},
     {0, -ONE, 0},
     {0x8F2F, 0x8B2F, 0x8F60, 0x8B60}},
    {4,
     {{-192, -192, -32}, {-192, -192, -384}, {192, -192, -32}, {192, -192, -384}},
     {0, -ONE, 0},
     {0x8BBF, 0x50BF, 0x8B8F, 0x508F}},
    {3,
     {{192, -192, -384}, {48, -48, -416}, {-192, -192, -384}, {-48, -48, -416}},
     {0, -975, -3978},
     {0x502E, 0x601D, 0x5000, 0x6011}},
    {3,
     {{48, -48, -416}, {192, -192, -384}, {48, 48, -416}, {192, 192, -384}},
     {921, 0, -3991},
     {0x601D, 0x502E, 0x6D1D, 0x7F2E}},
    {3,
     {{-48, -48, -416}, {-48, 48, -416}, {-192, -192, -384}, {-192, 192, -384}},
     {-921, 0, -3991},
     {0x6011, 0x6D11, 0x5000, 0x7F00}},
    {3,
     {{-48, -48, -416}, {48, -48, -416}, {-48, 48, -416}, {48, 48, -416}},
     {0, 0, -ONE},
     {0x6011, 0x601D, 0x6D11, 0x6D1D}},
    {3,
     {{48, 48, -416}, {192, 192, -384}, {-48, 48, -416}, {-192, 192, -384}},
     {0, 928, -3989},
     {0x6D1D, 0x7F2E, 0x6D11, 0x7F00}},
    {4,
     {{-192, -192, -32}, {192, -192, -32}, {-192, 192, -32}, {192, 192, -32}},
     {0, 0, ONE},
     {0x50EF, 0x50C0, 0x7FEF, 0x7FC0}},
    {4,
     {{-192, 192, -32}, {-192, 192, -384}, {-192, -192, -32}, {-192, -192, -384}},
     {-ONE, 0, 0},
     {0x8BBF, 0x50BF, 0x8B8F, 0x508F}},
    {3,
     {{192, 192, -32}, {192, 192, -384}, {192, -192, -32}, {192, -192, -384}},
     {ONE, 0, 0},
     {0x8B60, 0x5160, 0x8B8F, 0x518F}},
    {3,
     {{-160, 192, -384}, {-160, 192, -32}, {-192, 192, -384}, {-192, 192, -32}},
     {0, ONE, -62},
     {0x5033, 0x8B33, 0x502F, 0x8B2F}},
    {3,
     {{160, 192, -384}, {192, 192, -384}, {160, 192, -32}, {192, 192, -32}},
     {-692, 4037, 0},
     {0x4F5C, 0x4F60, 0x8B5C, 0x8B60}},
};

AreaDefRow g_AreaDefRows[AREA027_DEF_ROWS_COUNT] = {
    {{17, 0, 2, 8}, g_AreaDefTarget0}
};

u8 g_AreaRoutePoints[AREA027_ROUTE_POINTS_BYTES] = {160, 255, 227, 255, 223, 255, 60, 0, 227, 255, 223, 255,
                                                    0,   0,   84,  0,   223, 255, 0,  0, 0,   0,   192, 253};

PORT(const)
Callback g_AreaSteps[AREA027_STEPS_COUNT] = {Area_AnswerDropEast,    Area_AnswerDropWest,    Area_AnswerPickScript,
                                             Area_AnswerPickScript2, Area_AnswerPickScript3, Area_SpawnWallTrail,
                                             Area_ClearCellCodes};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[27],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       19,
                       71,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[5],
                       NULL};

/* func_801F394C */
MATCH void Area_RunWestDropIn(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SaveData.scene_event_flags, 0);
                g_SaveData.scene_event.step = 1;
            }
            break;
        case 1:
            Scene_SetupParty(2);
            g_SaveData.scene_event.step = 2;
            break;
        case 2:
            if (g_ScriptVars[3] == 0x10) {
                g_SaveData.scene_event_timer = 16;
                g_SaveData.scene_event.step  = 3;
            }
            break;
        case 3: {
            u16* timer = &g_SaveData.scene_event_timer;
            u8*  flag;

            if (TIMER_EXPIRED(*timer)) {
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(38), TO_COORD(56), 144);
                g_SaveData.scene_event.step = 4;
                flag                        = &g_ScriptVars[3];
                (*flag)++;
            }
        } break;
        case 4: {
            u8* flag = &g_ScriptVars[3];

            if (*flag == 0x31) {
                *flag = 0;
                Game_ClearScriptActive();
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
        } break;
    }
}
