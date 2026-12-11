typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptCmdPartyRestoreState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptCmdPartyRestoreState;

extern void party_swap_with_stored_copy(u8* cursor);

/*
 * Script command 0xE4 (script_opcode_table[0xE4], flags 1): consumes the command word
 * and restores the party from its saved copy (party_swap_with_stored_copy takes no argument).
 */
int script_cmd_party_restore(u32 active, ScriptCmdPartyRestoreState* state) {
    u8* cursor;

    if (active & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        party_swap_with_stored_copy(cursor);
    }
    return 0;
}
