/* Spawns one field record for the character: claims a free g_SpawnedActors slot, writes the type byte at +0x05, the caller's type at +0x01, the 16.16 position words at +0x34/+0x38, the ground height at +0x3E and clears the link byte at +0x0B. */
/* func_801CEF14 (plp012, plp015, plp016, plp025, plp026, plp034, plp056), func_801CF064 (plp478), func_801CF444 (plp578), func_801CF640 (plp278, plp27a), func_801CF660 (plp457), func_801CF85C (plp247), func_801CFC3C (plp257), func_801CFEF0 (plp678), func_801D010C (plp467), func_801D04EC (plp567), func_801D06E8 (plp267) */
MATCH void PlChar_SpawnActor(u8 type, s32 x, s32 y) {
    u8 slot;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x34;
        g_SpawnedActors[slot].header.mode  = type;
        COORD_SET_INT(g_SpawnedActors[slot].pos.x, x);
        COORD_SET_INT(g_SpawnedActors[slot].pos.y, y);
        COORD_INT(g_SpawnedActors[slot].pos.z) =
            Area_HeightSample(g_SpawnedActors[slot].pos.x.fixed, g_SpawnedActors[slot].pos.y.fixed) + 0x100;
        g_SpawnedActors[slot].link = 0;
    }
}

/* Probes the route cell the character stands in; returns nonzero when any probe hits. */
/* func_801CEFF8 (plp012, plp015, plp016, plp025, plp026, plp034, plp056), func_801CF148 (plp478), func_801CF528 (plp578), func_801CF724 (plp278, plp27a), func_801CF744 (plp457), func_801CF940 (plp247), func_801CFD20 (plp257), func_801CFFD4 (plp678), func_801D01F0 (plp467), func_801D05D0 (plp567), func_801D07CC (plp267) */
MATCH s32 PlChar_CheckFacingCell(void) {
    s32 cx;
    s32 cy;
    u8  hit;

    cx  = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[SELF(Actor)->direction].x * 2;
    cy  = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[SELF(Actor)->direction].y * 2;
    hit = Actor_FindInRange(cx, cy, 0) != -1;
    if ((Area_CellGetCode(FIX_INT(cx), FIX_INT(cy)) & BYTE_MASK) == 0xF2) {
        hit = 1;
    }
    if ((cx & HALF_MASK) != 0) {
        if ((Area_CellGetCode((s16)(FIX_INT(cx) + 1), FIX_INT(cy)) & BYTE_MASK) == 0xF2) {
            hit = 1;
        }
    }
    if ((cy & HALF_MASK) != 0) {
        if ((Area_CellGetCode(FIX_INT(cx), (s16)(FIX_INT(cy) + 1)) & BYTE_MASK) == 0xF2) {
            hit = 1;
        }
    }
    return hit;
}
