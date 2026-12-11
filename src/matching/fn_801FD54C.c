typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptCmdPublishWarpStateState {
    u8 pad00[0x1C];
    u8 *cursor1C;
} ScriptCmdPublishWarpStateState;

extern void field_mode_request_leave_flagged(u8 *cursor);

/*
 * Script command 0xED (script_opcode_table[0xED], flags 0): consumes the command word
 * and publishes the route/warp transition state (field_mode_request_leave_flagged ignores the cursor).
 */
int script_cmd_publish_warp_state(u32 active, ScriptCmdPublishWarpStateState *state) {
    u8 *cursor;

    if (active & 1) {
        cursor = state->cursor1C;
        state->cursor1C = cursor + 4;
        field_mode_request_leave_flagged(cursor);
    }
    return 0;
}
