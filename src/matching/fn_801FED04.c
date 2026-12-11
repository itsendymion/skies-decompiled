typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptCmdApplyRouteSnapshotState {
    u8 pad00[0x1C];
    u8 *cursor1C;
} ScriptCmdApplyRouteSnapshotState;

extern void saved_pose_apply(u8 *cursor);

/*
 * Script command 0x9C (script_opcode_table[0x9C], flags 0): consumes the command word
 * and applies the selected route snapshot (saved_pose_apply ignores the cursor).
 */
int script_cmd_apply_route_snapshot(u32 active, ScriptCmdApplyRouteSnapshotState *state) {
    u8 *cursor;

    if (active & 1) {
        cursor = state->cursor1C;
        state->cursor1C = cursor + 4;
        saved_pose_apply(cursor);
    }
    return 0;
}
