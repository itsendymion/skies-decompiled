typedef signed char s8;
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
extern void sound_handle_fade_volume(u32 object, s8 value, s16 mode);

s16 script_cmd_sound_fade_volume(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    u8 *cursor;
    u32 first;
    s32 second;
    s32 third;
    s32 value;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = value;

        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second = value;

        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        third = value;

        state->cursor_1C = (u32)cursor;
        sound_handle_fade_volume((u32)first, second, third);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
