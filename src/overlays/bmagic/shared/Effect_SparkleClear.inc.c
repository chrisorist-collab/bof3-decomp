/* Frees the current sparkle record by clearing its header, shade row and type. */
/* func_801F0068 (magic162, magic168), func_801F006C (magic070, magic071, magic072) */
MATCH void Effect_SparkleClear(void) {
    g_BMagicSparkle->header.flags = 0;
    g_BMagicSparkle->header.mode  = 0;
    g_BMagicSparkle->header.step  = 0;
    g_BMagicSparkle->color_index  = 0;
    g_BMagicSparkle->sparkle_type = 0;
}
