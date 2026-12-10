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
extern f32 lbl_8034C204;
extern f32 lbl_8034C210;
extern f32 lbl_8034C234;
extern f32 lbl_8034C244;
extern f32 lbl_8034C1F0;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_request_set_scalar54(f32 scalar);
extern void camera_request_set_words34(s32 value0, s32 value1, s32 value2);
extern void camera_request_set_vector10(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_flag0(s8 enabled);

s16 script_cmd_camera_effect8(u32 flags, ParserState *state)
{
    s32 value;
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 sentinel;

    u16 masked_flags = flags;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        first = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == first) {
            first = lbl_8034C234;
        }
        second = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == second) {
            second = lbl_8034C210;
        }
        third = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == third) {
            third = lbl_8034C244;
        }
        fourth = script_eval_expression(&cursor);
        sentinel = lbl_8034C1E0;
        if (sentinel == fourth) {
            fourth = lbl_8034C244;
        }
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        camera_view_request_start(8);
        camera_request_set_scalar54(second);
        camera_request_set_vector10(lbl_8034C204, first, lbl_8034C204);
        camera_request_set_words34((s32)(lbl_8034C1F0 * third),
                    (s32)(lbl_8034C1F0 * fourth), 0);
        if ((u32)value == 0) {
            camera_request_set_flag0(1);
        } else {
            camera_request_set_flag0(0);
        }
        state->cursor_1C = cursor;
    }

    if ((masked_flags & 8) == 0) {
        goto return_zero;
    }
    return 1;

return_zero:
    return 0;
}
