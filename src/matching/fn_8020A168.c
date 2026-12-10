typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void route_command_publish_kind2(s32 value, f32 first, f32 second, f32 third,
                        f32 fourth, f32 fifth, f32 sixth);

s16 script_cmd_route_command_kind2(u32 flags, ParserState *state) {
    s32 value;
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 fifth;
    f32 sixth;
    u16 masked_flags = flags;
    u8 *cursor = state->cursor_1C;

    if ((flags & 1) != 0) {
        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = script_eval_expression(&cursor);
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        fourth = script_eval_expression(&cursor);
        fifth = script_eval_expression(&cursor);
        sixth = script_eval_expression(&cursor);
        route_command_publish_kind2(value, first, second, third, fourth, fifth, sixth);
        state->cursor_1C = cursor;
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
