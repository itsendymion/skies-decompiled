typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef struct SharedState {
    u8 pad_0000[0xC50];
    s32 base;
    s32 count;
    f32 ratio;
    s32 enabled;
    u8 mode;
    u8 first;
    u8 second;
    u8 third;
    f32 value;
} SharedState;

extern SharedState field_script_state;
extern f32 lbl_8034C1E0;
extern f32 lbl_8034C200;
extern f32 lbl_8034C204;
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_fade_colour_out(u32 flags, ParserState *state)
{
    s32 first;
    s32 second;
    s32 third;
    f32 value;
    s32 parsed;
    s32 count;
    u16 masked_flags = flags;

    if (flags & 1) {
        u8 *cursor = (u8 *)(state->cursor + 4);

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            first = 0x7FFFFFFF;
        } else {
            first = (s32)script_eval_expression(&cursor);
        }
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            second = 0x7FFFFFFF;
        } else {
            second = (s32)script_eval_expression(&cursor);
        }
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            third = 0x7FFFFFFF;
        } else {
            third = (s32)script_eval_expression(&cursor);
        }
        value = script_eval_expression(&cursor);
        field_script_state.value = value;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            parsed = 0x7FFFFFFF;
        } else {
            parsed = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;

        count = parsed;
        if ((u32)parsed == 0) {
            count = 1;
        }
        if (count == 0x7FFFFFFF) {
            count = 30;
        }
        field_script_state.count = count;
        field_script_state.base = count;
        field_script_state.mode = 0xFF;
        field_script_state.first = first;
        field_script_state.second = second;
        field_script_state.third = third;
    }

    if (masked_flags & 2) {
        f32 ratio;

        field_script_state.enabled = 1;
        field_script_state.count -= 1;
        ratio = lbl_8034C200 *
            ((f32)field_script_state.count / (f32)field_script_state.base);
        field_script_state.ratio = ratio;
        if (ratio < lbl_8034C204) {
            field_script_state.mode = 0;
            field_script_state.enabled = 0;
            return 0;
        }
        field_script_state.mode = (u8)(s32)ratio;
        if (field_script_state.count == 0) {
            field_script_state.enabled = 0;
            return 0;
        }
    }
    return 1;
}
