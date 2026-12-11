typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptOpShipClockResumeState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptOpShipClockResumeState;

extern void ship_clock_resume(u8* cursor);

/* Script opcode 0xAA (script_opcode_table handler): consume the opcode word and run
 * ship_clock_resume once; the old cursor it receives is ignored. */
int script_op_ship_clock_resume(u32 message, ScriptOpShipClockResumeState* state) {
    u8* cursor;

    /* Bit 0 of the message word is the parse message; returning 0 inserts no record. */
    if (message & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        ship_clock_resume(cursor);
        return 0;
    }
    return 1;
}
