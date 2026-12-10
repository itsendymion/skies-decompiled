typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80204F04ParserState {
    u8 pad_00[0x1C];
    u8* cursor;
} Fn80204F04ParserState;

extern f32 lbl_8034C1E0;
extern f32 lbl_8034C238;

extern f32 script_eval_expression(u8** cursor);
extern void camera_ease_field_of_view(s32 count, f32 value);

s16 script_cmd_camera_fov(u32 flags, Fn80204F04ParserState* state) {
    u16 narrowed_flags;

    narrowed_flags = flags;
    if ((flags & 1) != 0) {
        u8* cursor;
        f32 zero;
        f32 value;

        cursor = state->cursor;
        cursor += 4;
        value = script_eval_expression(&cursor);
        zero = lbl_8034C1E0;
        state->cursor = cursor;
        if (zero == value) {
            camera_ease_field_of_view(1, lbl_8034C238);
        } else {
            camera_ease_field_of_view(1, value);
        }
    }

    return (narrowed_flags >> 3) & 1;
}
