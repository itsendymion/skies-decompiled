typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptOpShipClockPauseState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptOpShipClockPauseState;

extern void ship_clock_pause(u8* cursor);

/* Script opcode 0xAB (script_opcode_table handler): consume the opcode word and run
 * ship_clock_pause once; the old cursor it receives is ignored. */
int script_op_ship_clock_pause(u32 message, ScriptOpShipClockPauseState* state) {
    u8* cursor;

    /* Bit 0 of the message word is the parse message; returning 0 inserts no record. */
    if (message & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        ship_clock_pause(cursor);
        return 0;
    }
    return 1;
}
