typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptOpShipStoreFloatAsIntState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptOpShipStoreFloatAsIntState;

extern void ship_state_store_float_as_int(u8* cursor);

/* Script opcode 0xCE (script_opcode_table handler): consume the opcode word and run
 * ship_state_store_float_as_int once; the old cursor it receives is ignored. */
int script_op_ship_store_float_as_int(u32 message, ScriptOpShipStoreFloatAsIntState* state) {
    u8* cursor;

    /* Bit 0 of the message word is the parse message; returning 0 inserts no record. */
    if (message & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        ship_state_store_float_as_int(cursor);
        return 0;
    }
    return 1;
}
