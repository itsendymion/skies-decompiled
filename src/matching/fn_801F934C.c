typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

typedef struct FadeState {
    s32 active;
    f32 start;
    s32 count;
} FadeState;

extern f32 lbl_8034C1A0;
extern f32 lbl_8034C1B0;
extern f64 lbl_8034C1B8;
extern FadeState script_fade_wave;
extern f32 script_eval_expression(u8 **cursor);
extern void fade_wave_secondary_start(s32 value, f32 start, f32 end, s32 count);
extern void fade_wave_primary_start(s32 value, f32 start, f32 end, s32 count);
extern void effect_intensity_start(s32 mode, f32 value);

s32 script_cmd_transition_fade(u32 flags, ParserState *state) {
    u8 *cursor;
    s32 value;
    u16 masked_flags = flags;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = cursor;
        if (script_fade_wave.active) {
            fade_wave_secondary_start(value, script_fade_wave.start, lbl_8034C1B0,
                        script_fade_wave.count);
        } else {
            fade_wave_primary_start(value, script_fade_wave.start, lbl_8034C1B0,
                        script_fade_wave.count);
        }
        effect_intensity_start(2, (f32)value);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
