extern char lbl_802D4E18[];

extern void debug_print_compiled_out(const char* format, ...);

/*
 * Script command 0x43 (flags 0): logs "scptKill: SYNTAX ERROR!!!" and does
 * not consume the command word.
 */
int script_cmd_kill_stub(void) {
    debug_print_compiled_out(lbl_802D4E18);
    return 0;
}
