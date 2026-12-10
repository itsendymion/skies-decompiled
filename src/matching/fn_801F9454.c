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

typedef struct TransitionState {
    s32 mode_00;
    f32 value_04;
    s32 value_08;
} TransitionState;

extern f32 lbl_8034C1A0;
extern f32 lbl_8034C1B0;
extern TransitionState script_fade_wave;
extern f32 script_eval_expression(u8 **cursor);
extern void fade_wave_secondary_start(s32 value, s32 count, f32 start, f32 end);
extern void fade_wave_primary_start(s32 value, s32 count, f32 start, f32 end);
extern void effect_intensity_start(s32 value, f32 amount);

s16 script_cmd_transition_three_value(u32 flags, ParserState *state) {
    u8 *cursor;
    s32 first;
    s32 third;
    f32 value;
    u16 masked_flags = flags;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            first = 0x7FFFFFFF;
        } else {
            first = (s32)script_eval_expression(&cursor);
        }

        value = script_eval_expression(&cursor);
        script_fade_wave.value_04 = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            third = 0x7FFFFFFF;
        } else {
            third = (s32)script_eval_expression(&cursor);
        }

        script_fade_wave.value_08 = third;
        state->cursor_1C = cursor;
        if (first != 0) {
            fade_wave_secondary_start(1, third, lbl_8034C1B0, value);
            script_fade_wave.mode_00 = 1;
        } else {
            fade_wave_primary_start(1, third, lbl_8034C1B0, value);
            script_fade_wave.mode_00 = 0;
        }
        effect_intensity_start(1, script_fade_wave.value_04);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
