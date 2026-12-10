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

typedef struct RouteRuntime {
    u8 pad_00[0x88];
    u32 flags_88;
} RouteRuntime;

extern f32 lbl_8034C1E0;
extern RouteRuntime event_flag_bits;
extern f32 script_eval_expression(u8 **cursor);
extern void script_camera_path_free(void);
extern void camera_request_set_opt1000_value_scalar(u16 value, f32 scalar);
extern void camera_view_request_start(u8 value);
extern void camera_request_set_flag0(s8 enabled);

s16 script_cmd_camera_effect2(u32 flags, ParserState *state)
{
    s32 value;
    s32 second;
    f32 scalar;
    u16 identifier;
    u16 masked_flags = flags;
    u8 *cursor;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;

        script_camera_path_free();
        event_flag_bits.flags_88 |= 2;
        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        identifier = (u16)value;
        scalar = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            second = 0x7FFFFFFF;
        } else {
            second = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = cursor;
        camera_view_request_start(2);
        camera_request_set_opt1000_value_scalar(identifier, scalar);
        if ((u16)second == 0) {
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
