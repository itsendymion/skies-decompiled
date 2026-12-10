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
extern f32 lbl_8034C204;
extern f32 lbl_8034C234;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_request_set_opt1000_value_scalar(u16 value, f32 scalar);
extern void camera_request_set_vector28(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_request_set_vector1c(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_request_set_vector10(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_flag0(s16 enabled);

s16 script_cmd_camera_effect_setup(u32 flags, ParserState *state)
{
    u16 masked_flags = flags;
    u16 value;
    u16 enabled;
    s32 parsed_value;
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 fifth;
    f32 sixth;
    f32 fourth_sentinel;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;
        script_camera_path_free();
        cursor += 4;
        first = script_eval_expression(&cursor);
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            parsed_value = 0x7FFFFFFF;
        } else {
            parsed_value = (s32)script_eval_expression(&cursor);
        }
        value = (u16)parsed_value;
        fourth = script_eval_expression(&cursor);
        fifth = script_eval_expression(&cursor);
        sixth = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            parsed_value = 0x7FFFFFFF;
        } else {
            parsed_value = (s32)script_eval_expression(&cursor);
        }
        enabled = (u16)parsed_value;
        fourth_sentinel = lbl_8034C1E0;
        state->cursor_1C = cursor;
        if (fourth_sentinel == fourth) {
            fourth = lbl_8034C204;
        }
        if (lbl_8034C1E0 == fifth) {
            fifth = lbl_8034C234;
        }
        if (lbl_8034C1E0 == sixth) {
            sixth = lbl_8034C204;
        }
        camera_view_request_start(2);
        camera_request_set_opt1000_value_scalar(value, fifth);
        camera_request_set_vector28(lbl_8034C204, lbl_8034C204, lbl_8034C204);
        camera_request_set_vector10(fourth, fifth, sixth);
        camera_request_set_vector1c(first, second, third);
        if (enabled == 0) {
            camera_request_set_flag0(1);
        } else {
            camera_request_set_flag0(0);
        }
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
