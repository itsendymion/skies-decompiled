typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptOpShipSceneControllerClearFlagState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ScriptOpShipSceneControllerClearFlagState;

extern void ship_scene_controller_clear_flag(u8* cursor);

/* Script opcode 0xD1 (script_opcode_table handler): consume the opcode word and run
 * ship_scene_controller_clear_flag once; the old cursor it receives is ignored. */
int script_op_ship_scene_controller_clear_flag(u32 message, ScriptOpShipSceneControllerClearFlagState* state) {
    u8* cursor;

    /* Bit 0 of the message word is the parse message; returning 0 inserts no record. */
    if (message & 1) {
        cursor = state->cursor_1C;
        state->cursor_1C = cursor + 4;
        ship_scene_controller_clear_flag(cursor);
        return 0;
    }
    return 1;
}
