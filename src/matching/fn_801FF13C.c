typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct ScriptCmdRequestFileWaitState {
    char pad_0[0x1c];
    u32 cursor;
    char pad_20[0x10];
    void *route_handle;
} ScriptCmdRequestFileWaitState;

extern s32 named_file_take_if_loaded(void *route_handle);
extern void *named_file_request(char *route);

/*
 * Script command handler (descriptor script_opcode_table[0x17], flags 0): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Requests the file named by an inline self-relative string (named_file_request) and
 * blocks until named_file_take_if_loaded reports it loaded.
 */
s32 script_cmd_request_file_wait(u32 flags, ScriptCmdRequestFileWaitState *state) {
    u16 masked_flags;
    u8 *base;
    u8 *cursor;
    u32 offset;
    void *route_handle;

    masked_flags = flags;
    if (flags & 1) {
        base = (u8 *)state->cursor;
        cursor = base + 4;
        offset = *(u32 *)(base + 4);
        state->cursor = (u32)(cursor + 4);
        route_handle = cursor + offset; /* name string, offset relative to the offset word */
        named_file_request((char *)route_handle);
        state->route_handle = route_handle; /* +0x30 holds the name, not a handle */
    }

    if ((masked_flags & 2) && (named_file_take_if_loaded(state->route_handle) == 1)) {
        state->route_handle = 0;
        return 0;
    }

    if (masked_flags & 8) {
        return 0;
    }

    return 1;
}
