typedef struct StreamState {
    unsigned char pad[0x1C];
    unsigned int* cursor;
} StreamState;

/*
 * Script command handler (descriptor script_opcode_table[0x09], flags 1): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Skips forward to the word after the next 0x1D marker (unbounded scan).
 */
int script_cmd_skip_to_marker(void* unused, StreamState* state) {
    unsigned int* cursor = state->cursor + 1;
    while (*cursor != 0x1D) {
        cursor++;
    }
    state->cursor = cursor + 1;
    return 0;
}
