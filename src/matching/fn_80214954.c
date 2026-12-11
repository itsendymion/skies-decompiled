typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptOpWarpMe099aState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptOpWarpMe099aState;

extern void ship_route_warp_me099a(u8* cursor);

/* Script opcode 0xD3 (script_opcode_table handler): consume the opcode word and run
 * ship_route_warp_me099a (warp to me099a.sct) once; the old cursor it receives is ignored. */
int script_op_warp_me099a(u32 message, ScriptOpWarpMe099aState* state) {
    u8* cursor;

    /* Bit 0 of the message word is the parse message; returning 0 inserts no record. */
    if (message & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        ship_route_warp_me099a(cursor);
        return 0;
    }
    return 1;
}
