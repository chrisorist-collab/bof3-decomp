/* Copy the field focus point into the work position. */
/* func_801F2EC4 (area149), func_801F39D4 (area148), func_801F4434 (area167) */
MATCH void Area_ActorPlaceAtFocus(void) {
    Actor* work;

    work = SELF(Actor);
    COORD3_COPY(work->pos, g_AreaFocus);
}
