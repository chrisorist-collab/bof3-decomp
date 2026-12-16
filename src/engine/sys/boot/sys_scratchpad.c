/* The scratchpad init. */
#include "engine/slus/slus.h"
#include "platform/platform.h"

/* Arms the scratch task for a panel record. */
/* func_8015AC8C */
MATCH void SYS_InitScratchpad(u8* panel) {
    Actor* work;
    sptr   value;
    u8     index;

    SELF(Actor)->header.flags = ACTOR_FLAG_IN_USE;
    SELF(Actor)->active_flags = ACTOR_ACTIVE_READY;
    SELF(Actor)->scale_flag   = 1;
    work                      = SELF(Actor);
    work->scale.x             = ONE;
    work->scale.y             = ONE;
    value                     = (sptr)((AreaDefRow*)panel)->quads;
    /* Embedded models already hold native pointers. Separate panel blocks live in PS1 RAM. */
    PORT(if ((uptr)value >= AREA_PANEL_BASE && (uptr)value < PSX_ARENA_SND_HEAP) value = (sptr)PSX_ADDR(value);)
    index                = work->direction;
    work->range_54.table = panel;
    work->angle.y        = 0;
    work->angle.x        = 0;
    work->script         = (u8*)value;
    work->angle.z        = g_ActorFacingAngles[index];
}

/* Projects the panel's textured-quad table through the GTE into the primitive list, fills one sort-list row per quad and returns the quad count. */
/* func_8015AD00 */
MATCH s8 SYS_ProjectPanelQuads(PanelSortItem* sort_list) {
    CVECTOR        color;
    VECTOR         unused_vector; /* Unused vector slot at sp+0x18. */
    VECTOR         normal;
    VECTOR         vec;
    MATRIX         light;
    MATRIX         m;
    s32            z;
    u8             abr;
    u16            count;
    u16            tpage;
    u8*            prim;
    u8*            p;
    PanelPiece*    piece;
    PanelQuadPrim* quad;
    u16            otz;
    s32            i;

    vec = g_SysZeroVector;
    PushMatrix();
    count = SELF(Actor)->range_54.table[0];
    Actor_BuildTransformMatrix(&m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    if (SELF(Actor)->scale_flag == 0) {
        normal.vx = normal.vy = normal.vz = SELF(Actor)->scale.x;
        ScaleMatrix(&m, &normal);
    }
    light = m;
    SYS_TransformLightVector(g_SysLightMatrix.m[0], &SELF(Actor)->angle.x);
    Camera_ApplyMatrix(&light);
    SetLightMatrix(&g_SysLightMatrix);

    abr = SELF(Actor)->range_54.table[3];
    if ((abr & 0x40) == 0) {
        abr = 2;
    }
    piece = (PanelPiece*)SELF(Actor)->script;
    tpage = GetTPage(TPAGE_DEPTH_4BIT, abr & 0x3, 704, 256);
    prim  = g_GfxPrimCursor;
    p     = prim;
    if (MEM_PTR(u8, g_GfxBufferIndex * 0x9000 + PRIM_ARENA_BASE) < (prim + count * sizeof(POLY_FT4))) {
        return 0;
    }
    i = 0;
    if (count != 0) {
        do {
            quad = (PanelQuadPrim*)p;
            SetPolyFT4(&quad->ft4);

            setVector(&g_ScratchPadVectors[0], piece->vertices[0][0], piece->vertices[0][1], piece->vertices[0][2]);
            setVector(&g_ScratchPadVectors[1], piece->vertices[1][0], piece->vertices[1][1], piece->vertices[1][2]);
            setVector(&g_ScratchPadVectors[2], piece->vertices[2][0], piece->vertices[2][1], piece->vertices[2][2]);
            setVector(&g_ScratchPadVectors[3], piece->vertices[3][0], piece->vertices[3][1], piece->vertices[3][2]);
            setVector(&normal, piece->normal[0], piece->normal[1], piece->normal[2]);
            quad->halves.uv0 = piece->uv[0];
            quad->halves.uv1 = piece->uv[1];
            quad->halves.uv2 = piece->uv[2];
            quad->halves.uv3 = piece->uv[3];

            gte_ldv0(&g_ScratchPadVectors[0]);
            gte_rtps();
            gte_stsxy(&quad->ft4.x0);
            gte_stszotz(&z);
            otz                 = z;
            sort_list->z        = otz;
            sort_list->tagged_z = otz;

            gte_ldv0(&g_ScratchPadVectors[1]);
            gte_rtps();
            gte_stsxy(&quad->ft4.x1);
            gte_stszotz(&z);
            if (sort_list->z < z) {
                sort_list->z = z;
            }

            gte_ldv0(&g_ScratchPadVectors[2]);
            gte_rtps();
            gte_stsxy(&quad->ft4.x2);
            gte_stszotz(&z);
            if (sort_list->z < z) {
                sort_list->z = z;
            }

            gte_ldv0(&g_ScratchPadVectors[3]);
            gte_rtps();
            gte_stsxy(&quad->ft4.x3);
            gte_stszotz(&z);
            if (sort_list->z < z) {
                sort_list->z = z;
            }

            sort_list->work      = SELF(u8);
            sort_list->primitive = p;
            setRGB0(&quad->ft4, SELF(Actor)->tint.rgb.r, SELF(Actor)->tint.rgb.g, SELF(Actor)->tint.rgb.b);
            if ((SELF(Actor)->range_54.table[3] & 0x80) != 0) {
                VectorNormalS(&normal, g_ScratchPadVectors);
                color.r  = SELF(Actor)->tint.rgb.r;
                color.g  = SELF(Actor)->tint.rgb.g;
                color.b  = SELF(Actor)->tint.rgb.b;
                color.cd = quad->ft4.code;
                NormalColorCol(g_ScratchPadVectors, &color, (CVECTOR*)&quad->ft4.r0);
            }

            quad->ft4.tpage = tpage;
            quad->ft4.clut  = GetClut(piece->clut * 16, STAGE_PALETTE_Y + 3);
            SetSemiTrans(p, (abr >> 6) & 0x1);

            i++;
            sort_list++;
            p += sizeof(POLY_FT4);
            piece++;
        } while ((u16)i < count);
    }
    g_GfxPrimCursor = prim + count * sizeof(POLY_FT4);
    PopMatrix();
    return count;
}

/* Transforms a point by the camera and object matrices. */
/* func_8015B2AC */
MATCH void SYS_TransformLightVector(s16* out, s32* in) {
    MATRIX  matrix;
    VECTOR  vec;
    SVECTOR rot;
    s32     flag;

    vec = g_SysZeroVector;
    setVector(&g_CameraOrbitAngle, g_AreaCameraBias.vx, g_AreaCameraBias.vy, g_AreaCameraBias.vz);
    PushMatrix();
    RotMatrix(&g_CameraOrbitAngle, &matrix);
    TransMatrix(&matrix, &vec);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = g_AreaCameraBias.pad;
    RotTrans(&rot, &vec, &flag);
    setVector(&rot, in[0], in[1], in[2]);
    RotMatrix(&rot, &matrix);
    TransposeMatrix(&matrix, &matrix);
    ApplyMatrixLV(&matrix, &vec, &vec);
    out[0] = vec.vx;
    out[1] = vec.vy;
    out[2] = vec.vz;
    PopMatrix();
}
