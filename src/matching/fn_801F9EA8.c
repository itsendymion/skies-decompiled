typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

extern f32 lbl_8034C1A0;
extern f32 script_eval_expression(u8 **cursor);
extern void plain_sfx_start(s32 first, s8 second, s8 third, s32 fourth,
                        f32 fifth, f32 sixth, f32 seventh);

s32 script_cmd_plain_sfx(u32 flags, ParserState *state)
{
    u8 *cursor;
    s32 first;
    s8 second;
    s8 third;
    s32 fourth;
    s32 value;
    f32 fifth;
    f32 sixth;
    f32 seventh;
    u16 masked_flags = flags;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        third = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        fourth = value;

        fifth = script_eval_expression(&cursor);
        sixth = script_eval_expression(&cursor);
        seventh = script_eval_expression(&cursor);
        state->cursor_1C = cursor;
        plain_sfx_start(first, second, third, fourth, fifth, sixth, seventh);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
