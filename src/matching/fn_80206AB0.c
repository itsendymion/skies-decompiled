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

extern const f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_request_set_vector28(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_request_set_vector10(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_request_set_scalars54_5c(f32 scalar0, f32 scalar1);
extern void camera_request_set_value62(s16 value);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_flag0(s8 enabled);

s16 script_cmd_camera_effect4(u32 flags, ParserState *state)
{
    f32 fourth;
    f32 fifth;
    f32 sixth;
    f32 first;
    f32 second;
    f32 third;
    f32 pair0;
    f32 pair1;
    s32 first_value;
    s32 second_value;
    u16 masked_flags = flags;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        camera_view_request_start(4);
        cursor += 4;
        first = script_eval_expression(&cursor);
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        camera_request_set_vector28(first, second, third);
        fourth = script_eval_expression(&cursor);
        fifth = script_eval_expression(&cursor);
        sixth = script_eval_expression(&cursor);
        camera_request_set_vector10(fourth, fifth, sixth);
        pair0 = script_eval_expression(&cursor);
        pair1 = script_eval_expression(&cursor);
        camera_request_set_scalars54_5c(pair0, pair1);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            first_value = 0x7FFFFFFF;
        } else {
            first_value = (s32)script_eval_expression(&cursor);
        }
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            second_value = 0x7FFFFFFF;
        } else {
            second_value = (s32)script_eval_expression(&cursor);
        }
        camera_request_set_value62((s16)second_value);
        state->cursor_1C = cursor;
        if (lbl_8034C1E0 != first) {
            camera_request_set_vector28(first, second, third);
        }
        if (first_value == 0) {
            camera_request_set_flag0(1);
        } else {
            camera_request_set_flag0(0);
        }
    }

    return (masked_flags & 8) != 0;
}
