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
extern f32 lbl_8034C238;
extern f32 script_eval_expression(u8 **cursor);
extern void camera_ease_field_of_view(s32 count, f32 value);

s16 script_cmd_camera_fov_eased(u32 flags, ParserState *state) {
    u16 narrowed_flags;

    narrowed_flags = flags;
    if ((flags & 1) != 0) {
        u8 *cursor;
        f32 value;
        u32 count;

        cursor = state->cursor_1C + 4;
        value = script_eval_expression(&cursor);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            count = 0x7FFFFFFF;
        } else {
            count = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = cursor;
        if (count == 0) {
            count = 1;
        }
        if (lbl_8034C1E0 == value) {
            camera_ease_field_of_view(count, lbl_8034C238);
        } else {
            camera_ease_field_of_view(count, value);
        }
    }

    return (narrowed_flags >> 3) & 1;
}
