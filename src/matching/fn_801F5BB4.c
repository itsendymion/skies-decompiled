typedef unsigned char u8;

typedef struct ScriptCmdEndTickState {
    u8 pad_00[4];
    int field_04;
    u8 pad_08[0x14];
    u8* cursor_1C;
} ScriptCmdEndTickState;

/*
 * Script command handler (descriptor script_opcode_table[0x0F], flags 0): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Clears the record flags and consumes the command word, which ends this
 * tick's command chain (a one-tick yield).
 */
int script_cmd_end_tick(void* unused, ScriptCmdEndTickState* state) {
    u8* cursor = state->cursor_1C;

    state->field_04 = 0; /* record flags word */
    state->cursor_1C = cursor + 4;
    return 0;
}
