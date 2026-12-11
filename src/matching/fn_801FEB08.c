typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptCmdPartyMergeSavedState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptCmdPartyMergeSavedState;

extern void save_data_sum_category(u8* cursor);

/*
 * Script command 0xE5 (script_opcode_table[0xE5], flags 1): consumes the command word
 * and merges the saved party block (save_data_sum_category takes no argument).
 */
int script_cmd_party_merge_saved(u32 active, ScriptCmdPartyMergeSavedState* state) {
    u8* cursor;

    if (active & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        save_data_sum_category(cursor);
    }
    return 0;
}
