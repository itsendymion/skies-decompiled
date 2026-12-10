typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

typedef struct RouteTransform {
    f32 values[4];
} RouteTransform;

extern f32 script_eval_expression(u8 **cursor);
extern void deferred_publish_four_floats(RouteTransform *transform);

s32 script_cmd_battle_route_transform(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    u8 *cursor;
    RouteTransform transform;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        transform.values[0] = script_eval_expression(&cursor);
        transform.values[1] = script_eval_expression(&cursor);
        transform.values[2] = script_eval_expression(&cursor);
        transform.values[3] = script_eval_expression(&cursor);
        state->cursor_1C = (u32)cursor;
        deferred_publish_four_floats(&transform);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
