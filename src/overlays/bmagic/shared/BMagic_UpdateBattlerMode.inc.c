/* Runs the handler that header.mode (byte 0x01) selects from the module head's seven-handler table. */
/* func_801EEC20 (magic088), func_801EEC20 (magic150) */
/* func_801EEC20 */
MATCH static void BMagic_UpdateBattlerMode(void) {
    Callback handlers[BMAGIC_BATTLER_MODE_COUNT];

    memcpy(handlers, g_BMagicOverlayModeHandlers, sizeof(handlers));
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.mode);
}
