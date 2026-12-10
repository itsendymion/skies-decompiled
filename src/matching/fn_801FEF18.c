extern char lbl_802D4DFC[];
extern void debug_print_compiled_out(const char* format, ...);

/*
 * Script command 0x39 (flags 1): logs "scptINS BG: SYNTAX ERROR!!!" and does
 * not consume the command word.
 */
int script_cmd_insert_bg_stub(void) {
    debug_print_compiled_out(lbl_802D4DFC);
    return 0;
}
