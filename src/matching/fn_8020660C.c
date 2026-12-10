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
extern f32 lbl_8034C20C;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_request_set_eye(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_request_set_vector10(f32 scalar0, f32 scalar1, f32 scalar2);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_scalar54(f32 scalar);
extern void camera_request_set_words34(s32 value0, s32 value1, s32 value2);
extern void camera_request_set_value58(u16 value);
extern void camera_request_set_scalar4c(f32 scalar);
extern void camera_request_set_scalar50(f32 scalar);
extern void camera_request_set_flag0(s8 enabled);

s16 script_cmd_camera_effect6(u32 flags, ParserState *state)
{
    s32 first_value;
    s32 second_value;
    f32 first;
    f32 second;
    f32 third;
    f32 fourth;
    f32 fifth;
    f32 sixth;
    f32 seventh;
    f32 eighth;
    f32 first_value_scalar;
    f32 ninth;
    f32 tenth;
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
        seventh = script_eval_expression(&cursor);
        eighth = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            first_value = 0x7FFFFFFF;
        } else {
            first_value = (s32)script_eval_expression(&cursor);
        }
        first_value_scalar = (f32)first_value;
        ninth = script_eval_expression(&cursor);
        tenth = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            second_value = 0x7FFFFFFF;
        } else {
            second_value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = cursor;
        camera_view_request_start(6);
        if (lbl_8034C1E0 != first) {
            camera_request_set_eye(first, second, third);
        }
        if (lbl_8034C1E0 != fourth) {
            camera_request_set_vector10(fourth, fifth, sixth);
        }
        camera_request_set_scalar54(seventh);
        camera_request_set_words34((s32)eighth, 0, 0);
        if (lbl_8034C204 == first_value_scalar) {
            camera_request_set_value58(0);
        }
        if (lbl_8034C20C == first_value_scalar) {
            camera_request_set_value58(0x8000);
        }
        if (lbl_8034C1E0 != ninth) {
            camera_request_set_scalar4c(ninth);
        }
        if (lbl_8034C1E0 != tenth) {
            camera_request_set_scalar50(tenth);
        }
        if (second_value == 0) {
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
