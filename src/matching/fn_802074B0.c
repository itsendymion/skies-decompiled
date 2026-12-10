typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

extern f32 script_eval_expression(u8 **cursor);
extern void world_map_warp_to_position(f32 x, f32 y, f32 z);

static inline f32 DecodeAndStore(ParserState *state, u8 **cursor)
{
    f32 value = script_eval_expression(cursor);
    state->cursor_1C = *cursor;
    return value;
}

s32 script_cmd_set_route_destination(u32 flags, ParserState *state)
{
    u16 masked_flags = flags;

    if ((flags & 1) != 0) {
        u8 *cursor;
        f32 x;
        f32 y;

        cursor = state->cursor_1C + 4;
        x = script_eval_expression(&cursor);
        y = script_eval_expression(&cursor);
        world_map_warp_to_position(x, y, DecodeAndStore(state, &cursor));
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
