typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptCmdDefaultWarpLoadState {
    u8 pad00[0x1C];
    u8 *cursor1C;
} ScriptCmdDefaultWarpLoadState;

extern void warp_request_default_stage(u8 *cursor);

/*
 * Script command 0x73 (script_opcode_table[0x73], flags 0): consumes the command word
 * and starts the default route-warp load me002z.sct (warp_request_default_stage).
 */
int script_cmd_default_warp_load(u32 active, ScriptCmdDefaultWarpLoadState *state) {
    u8 *cursor;

    if (active & 1) {
        cursor = state->cursor1C;
        state->cursor1C = cursor + 4;
        warp_request_default_stage(cursor);
    }
    return 0;
}
