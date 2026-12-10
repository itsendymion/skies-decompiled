typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct RouteParserState {
    u8 pad_00[0x04];
    u32 field_04;
    u8 pad_08[0x14];
    u32 cursor_1C;
    u8 pad_20[0x10];
    void *route_handle_30;
} RouteParserState;

extern s32 named_file_take_if_loaded(void *route_handle);

s32 script_cmd_wait_file(u32 flags, RouteParserState *state) {
    u16 masked_flags;
    u8 *base;
    u8 *payload;
    void *route_handle;

    masked_flags = flags;
    if (flags & 1) {
        base = (u8 *)state->cursor_1C;
        payload = base + 4;
        route_handle = payload + *(u32 *)(base + 4);
        state->cursor_1C = (u32)(payload + 4);
        state->field_04 = 0;
        state->route_handle_30 = route_handle;
    }

    if ((masked_flags & 2) && (named_file_take_if_loaded(state->route_handle_30) == 1)) {
        state->route_handle_30 = 0;
        return 0;
    }

    if (masked_flags & 8) {
        return 0;
    }

    return 1;
}
