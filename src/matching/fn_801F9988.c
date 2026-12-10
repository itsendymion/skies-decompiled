typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C1A0;
extern f32 script_eval_expression(u8 **cursor);
extern void positional_sfx_start(s32 first, s8 second, s8 third, s8 fourth,
                        u16 fifth, u8 sixth, f32 value0, f32 value1,
                        f32 value2, f32 value3);

s32 script_cmd_positional_sfx(u32 flags, ParserState *state) {
    u8 *cursor;
    u16 masked_flags = flags;
    u16 first;
    s32 fifth;
    s8 third;
    s8 fourth;
    s8 second;
    s32 value;
    f32 value0;
    f32 value1;
    f32 value2;
    f32 value3;
    u8 sixth;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = (u16)value;

        value0 = script_eval_expression(&cursor);
        value1 = script_eval_expression(&cursor);
        value2 = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second = (s8)value;

        value3 = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        fifth = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        third = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        fourth = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }

        sixth = (u8)((value == 0x7FFFFFFF) ? 0 : value + 1);
        state->cursor_1C = (u32)cursor;
        positional_sfx_start(fifth, third, fourth, second, first, sixth,
                    value0, value1, value2, value3);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
