extern char script_cmd_undefined_message[];

extern void debug_print_compiled_out(const char* format, ...);

/*
 * Handler for undefined script codes 0x01/0x02/0x04/0x08/0x0D/0x0E/0xB6/0xBD/
 * 0xC8: logs "scptSTUB: code error!" and does not consume the command word.
 */
int script_cmd_undefined(void) {
    debug_print_compiled_out(script_cmd_undefined_message);
    return 0;
}
