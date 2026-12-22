extern char script_cmd_delete_bg_stub_message[];
extern void debug_print_compiled_out(const char* format, ...);

/*
 * Script command 0x3A (flags 1): logs "scptDELL BG: SYNTAX ERROR!!!" and does
 * not consume the command word.
 */
int script_cmd_delete_bg_stub(void) {
    debug_print_compiled_out(script_cmd_delete_bg_stub_message);
    return 0;
}
