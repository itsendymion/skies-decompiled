typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptOpRefreshPartyRowState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptOpRefreshPartyRowState;

extern void ship_party_menu_rows(u8* cursor);

/* Script opcode 0xFE (script_opcode_table handler): consume the opcode word and run
 * ship_party_menu_rows (party row panel refresh) once; the old cursor it receives is ignored. */
int script_op_refresh_party_row(u32 message, ScriptOpRefreshPartyRowState* state) {
    u8* cursor;

    /* Bit 0 of the message word is the parse message; returning 0 inserts no record. */
    if (message & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        ship_party_menu_rows(cursor);
        return 0;
    }
    return 1;
}
