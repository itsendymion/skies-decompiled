typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
    u8 pad_20[0x10];
    u32 pending;
} ParserState;

extern u8 event_flag_bits[];
extern s32 screen_fading;
extern f32 fade_level;
extern f32 fade_steps;
extern s32 fade_toward_black;
extern f32 lbl_8034C1E0;
extern f32 lbl_8034C204;
extern f32 lbl_8034C214;
extern f32 script_eval_expression(u8 **cursor);
extern void fade_set_black_now(void);

s32 script_cmd_fade_to_black(u16 flags, ParserState *state) {
    u16 masked_flags = flags;

    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)state->cursor;
        s32 value;

        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;
        state->pending = 0;

        if ((s32)((*(u32 *)(event_flag_bits + 4) >> 17) & 1) == 1) {
            return 0;
        }
        if ((u32)value == 0) {
            fade_set_black_now();
            return 0;
        }

        fade_level = lbl_8034C204;
        if (value == 0x7FFFFFFF) {
            fade_steps = lbl_8034C214;
        } else {
            fade_steps = (f32)(u32)(value + 1);
        }
        fade_toward_black = 1;
    }

    if ((masked_flags & 2) != 0) {
        if (state->pending != 0) {
            if (screen_fading == 0) {
                state->pending = 0;
                return 0;
            }
        } else {
            state->pending = 1;
        }
    }
    if ((masked_flags & 8) != 0) {
        state->pending = 0;
        return 0;
    }
    return 1;
}

extern f32 lbl_8034C20C;
extern void fade_clear_now(void);

s32 fn_8020170C(u16 flags, ParserState *state) {
    u16 masked_flags = flags;

    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)state->cursor;
        s32 value;

        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;
        state->pending = 0;

        if ((u32)value == 0) {
            fade_clear_now();
            return 0;
        }

        if (value == 0x7FFFFFFF) {
            fade_steps = lbl_8034C214;
        } else {
            fade_steps = (f32)(u32)(value + 1);
        }
        fade_level = lbl_8034C20C;
        fade_toward_black = 0;
    }

    if ((masked_flags & 2) != 0) {
        if (state->pending != 0) {
            if (screen_fading == 0) {
                state->pending = 0;
                return 0;
            }
        } else {
            state->pending = 1;
        }
    }
    if ((masked_flags & 8) != 0) {
        state->pending = 0;
        return 0;
    }
    return 1;
}
