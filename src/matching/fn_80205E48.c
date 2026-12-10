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

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_flag0(s8 enabled);

s32 script_cmd_camera_effect9(u32 flags, ParserState *state)
{
    s32 value;
    u8 *cursor;
    u16 masked_flags = flags;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        camera_view_request_start(9);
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
