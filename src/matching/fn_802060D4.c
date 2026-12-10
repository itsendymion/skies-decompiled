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
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_request_set_opt1000_values_scalar(u16 identifier, f32 rate, s8 value);
extern void camera_request_set_opt2000_values_scalar(u16 identifier, f32 rate, s8 enabled);
extern void camera_view_request_start(u8 value);

s16 script_cmd_camera_effect7(u32 flags, ParserState *state)
{
    u16 masked_flags = flags;
    s32 value;
    s32 rate_value;
    f32 rate;
    s32 identifier;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        identifier = (u16)value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        rate_value = value;
        if (value == 0x7FFFFFFF) {
            rate_value = 100;
        }
        state->cursor_1C = cursor;

        camera_view_request_start(7);
        rate = (f32)rate_value / 100.0f;
        camera_request_set_opt1000_values_scalar(identifier, rate, 0);
        camera_request_set_opt2000_values_scalar(identifier, rate, 1);
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
