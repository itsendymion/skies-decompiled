typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed short s16;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C1A0;
extern s32 vsyncs_per_frame;
extern f32 lbl_8034C1C8;
extern f32 script_eval_expression(u8 **cursor);
extern double fn_8026216C(double value);
extern void sound_handle_stop_fading(u32 object, s32 mode);

s32 script_cmd_convert_duration(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    u8 *cursor;
    s32 value;
    s16 duration;
    f32 result;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        duration = (s16)value;
        if (duration <= 0) {
            duration = 1;
        }
        result = fn_8026216C(
            lbl_8034C1C8 * (f32)vsyncs_per_frame * (f32)duration);
        sound_handle_stop_fading(1, (s32)result);
        state->cursor_1C = (u32)cursor;
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
