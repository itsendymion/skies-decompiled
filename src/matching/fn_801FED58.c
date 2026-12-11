typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct ScriptCmdRouteTransitionWaitState {
    char pad_0[0x1c];
    u32 cursor;
} ScriptCmdRouteTransitionWaitState;

extern s32 save_requested;
extern void route_transition_request(u32 value);

/*
 * Script command handler (descriptor script_opcode_table[0x8A], flags 0): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Requests the route transition (route_transition_request -> save_requested = 1) and blocks
 * until save_requested returns to 0.
 */
s32 script_cmd_route_transition_wait(u32 flags, ScriptCmdRouteTransitionWaitState *state) {
    u16 masked_flags;
    u32 value;

    masked_flags = flags;
    if (flags & 1) {
        value = state->cursor;
        state->cursor = value + 4;
        route_transition_request(value);
        return 1;
    }

    if ((masked_flags & 2) && (save_requested == 0)) {
        return 0;
    }

    if (masked_flags & 8) {
        return 0;
    }

    return 1;
}
