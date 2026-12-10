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

extern f32 lbl_8034C1E0;
extern f32 lbl_8034C204;
extern f32 lbl_8034C234;
extern f32 lbl_8034C23C;
extern f32 lbl_8034C240;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_request_set_vector1c(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_request_set_vector10(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_request_set_limit(f32 scalar);
extern void camera_request_set_angle(s32 value);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_flag0(s8 enabled);

s16 script_cmd_camera_effect1_full_vector1c(u32 flags, ParserState *state)
{
    s32 value;
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 fifth;
    f32 sixth;
    u16 masked_flags = flags;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        cursor += 4;
        first = script_eval_expression(&cursor);
        second = script_eval_expression(&cursor);
        third = script_eval_expression(&cursor);
        fourth = script_eval_expression(&cursor);
        fifth = script_eval_expression(&cursor);
        sixth = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = cursor;
        camera_view_request_start(1);
        if (lbl_8034C1E0 != first) {
            camera_request_set_vector1c(first, second, third);
        }
        if (lbl_8034C1E0 == fourth) {
            fourth = lbl_8034C234;
        }
        camera_request_set_vector10(lbl_8034C204, fourth, lbl_8034C204);
        if (lbl_8034C1E0 == fifth) {
            fifth = lbl_8034C23C;
        }
        camera_request_set_limit(fifth);
        if (lbl_8034C1E0 == sixth) {
            sixth = lbl_8034C240;
        }
        camera_request_set_angle((s32)sixth);
        if (value == 0) {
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
