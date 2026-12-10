typedef signed char s8;
typedef signed short s16;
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
extern void panned_sfx_start(s32 first, f32 first_float, f32 second_float,
                        f32 third_float, f32 fourth_float, s32 second,
                        s32 third, s32 fourth, s32 fifth, u8 sixth);

s16 script_cmd_panned_sfx(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    u8 *cursor;
    s32 value;
    u16 first;
    s32 third;
    s8 fourth;
    s8 fifth;
    s8 second;
    f32 first_float;
    f32 second_float;
    f32 third_float;
    f32 fourth_float;
    s32 sixth;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = (u16)value;

        first_float = script_eval_expression(&cursor);
        second_float = script_eval_expression(&cursor);
        third_float = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second = (s8)value;

        fourth_float = script_eval_expression(&cursor);

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        third = value;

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
        fifth = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        sixth = value;

        if (sixth == 0x7FFFFFFF) {
            sixth = 0;
        } else {
            sixth += 1;
        }

        state->cursor_1C = cursor;
        panned_sfx_start(third, first_float, second_float, third_float,
                    fourth_float, fourth, fifth, second, first, sixth);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
