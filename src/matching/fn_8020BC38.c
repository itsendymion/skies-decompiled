typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C248;
extern f32 script_eval_expression(u8 **cursor);
extern void camera_angle_panel_set_step_kind(signed char value);
extern void altitude_panel_set_step_kind(unsigned char value);

s16 script_cmd_flight_panels_hide(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    u8 *cursor;
    s32 value;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;

        if ((u32)value == 0) {
            camera_angle_panel_set_step_kind(8);
            altitude_panel_set_step_kind(8);
        } else {
            camera_angle_panel_set_step_kind(3);
            altitude_panel_set_step_kind(1);
        }
    }

    return (s16)((masked_flags & 8) >> 3);
}
