typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptOpShipPartyMenuEnterState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptOpShipPartyMenuEnterState;

extern void ship_party_menu_enter_once(u8* cursor);

/* Script opcode 0xA7 (script_opcode_table handler): consume the opcode word and run
 * ship_party_menu_enter_once once; the old cursor it receives is ignored. */
int script_op_ship_party_menu_enter(u32 message, ScriptOpShipPartyMenuEnterState* state) {
    u8* cursor;

    /* Bit 0 of the message word is the parse message; returning 0 inserts no record. */
    if (message & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        ship_party_menu_enter_once(cursor);
        return 0;
    }
    return 1;
}
