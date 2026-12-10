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

extern f32 lbl_8034C1E0;
extern f32 lbl_8034C1F0;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_request_set_opt1000_value_scalars(u16 value, f32 scalar0, f32 scalar1);
extern void camera_request_set_words34(s32 value0, s32 value1, s32 value2);
extern void camera_request_set_vector10(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_flag0(s16 enabled);

s32 script_cmd_camera_effect10(u32 flags, ParserState *state)
{
    u16 masked_flags = flags;
    s32 value;
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 fifth;
    f32 sixth;
    f32 seventh;
    u16 first_value;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first_value = value;
        first = script_eval_expression(&cursor);
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        fourth = script_eval_expression(&cursor);
        fifth = script_eval_expression(&cursor);
        sixth = script_eval_expression(&cursor);
        seventh = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        camera_view_request_start(10);
        camera_request_set_opt1000_value_scalars(first_value, first, second);
        camera_request_set_vector10(third, fourth, fifth);
        camera_request_set_words34((s32)(lbl_8034C1F0 * sixth),
                    (s32)(lbl_8034C1F0 * seventh), 0);
        if ((u16)value == 0) {
            camera_request_set_flag0(1);
        } else {
            camera_request_set_flag0(0);
        }
        state->cursor_1C = cursor;
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
