typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef struct ProgressState {
    u8 pad_C50[0xC50];
    s32 limit;
    s32 current;
    f32 progress;
    u32 enabled;
    u8 color;
    u8 pad_C61[3];
    f32 phase;
} ProgressState;

extern ProgressState field_script_state;
extern u8 event_flag_bits[];
extern f32 lbl_8034C1E0;
extern f32 lbl_8034C200;
extern f32 lbl_8034C204;
extern f32 lbl_8034C208;
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_fade_grey_in(u16 flags, ParserState *state)
{
    if (flags & 1) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        s32 value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;

        if ((s32)((*(u32 *)(event_flag_bits + 4) >> 17) & 1) == 1) {
            return 0;
        }

        *(u32 *)&field_script_state.color = 0xC0C0C0;
        field_script_state.progress = lbl_8034C204;
        if ((u32)value == 0) {
            value = 1;
        }
        if (value == 0x7FFFFFFF) {
            value = 30;
        }
        field_script_state.limit = value;
        field_script_state.current = 0;
        field_script_state.phase = lbl_8034C208;
    }

    if (flags & 2) {
        f32 progress;

        field_script_state.enabled = 1;
        field_script_state.current += 1;
        progress =
            lbl_8034C200 * ((f32)field_script_state.current /
                            (f32)field_script_state.limit);
        field_script_state.progress = progress;
        if (progress > lbl_8034C200) {
            field_script_state.color = 0xFF;
            return 0;
        }
        field_script_state.color = (u8)(s32)progress;
        if (field_script_state.limit == field_script_state.current) {
            return 0;
        }
    }

    if (flags & 8) {
        field_script_state.enabled = 0;
        return 1;
    }
    return 1;
}
