/* Draws a light pillar at the position of the actor that the scratchpad link cell (0x44) points to. */
/* Area_DrawLinkedLightPillar (area036 0x801F2DA8, area059 0x801F3060) */
/* func_801F2DA8 (area036), func_801F3060 (area059) */
MATCH static void Area_DrawLinkedLightPillar(void) {
    Actor* work;
    s32    pos[VEC3_AXIS_COUNT];

    work   = SELF(Actor);
    pos[0] = work->pos.x.fixed;
    pos[1] = work->pos.y.fixed;
    pos[2] = work->pos.z.fixed;
    Area_DrawLightPillar(pos);
}
