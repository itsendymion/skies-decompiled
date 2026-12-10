typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ParsedValues {
    s32 first;
    s32 second;
    s32 third;
} ParsedValues;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 lbl_8034C20C;
extern f32 lbl_8034C210;
extern f32 script_eval_expression(u8 **cursor);
extern void fade_layer_range_set(f32 first, f32 second);
extern void fade_layer_colour_tween_start(u32 packed, s32 count);
extern void fade_layer_tween_start(s32 count, f32 first, f32 second);
extern void fade_layer_set_mode(s32 value);

s32 script_cmd_fade_mode_on(u32 flags, ParserState *state)
{
    u8 *cursor;
    ParsedValues values;
    u32 fourth;
    u32 sixth;
    s32 value;
    f32 fifth;
    f32 eighth;
    f32 seventh;
    f32 ninth;
    u32 packed;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            values.first = 0x7fffffff;
        } else {
            values.first = (s32)script_eval_expression(&cursor);
        }

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            values.second = 0x7fffffff;
        } else {
            values.second = (s32)script_eval_expression(&cursor);
        }

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            values.third = 0x7fffffff;
        } else {
            values.third = (s32)script_eval_expression(&cursor);
        }

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        fourth = value;

        fifth = script_eval_expression(&cursor);
        seventh = script_eval_expression(&cursor);

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7fffffff;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        sixth = value;

        eighth = script_eval_expression(&cursor);
        ninth = script_eval_expression(&cursor);

        packed = ((u8)values.first << 16) | ((u8)values.second << 8) | (u8)values.third;
        if (fourth == 0x7fffffff || fourth == 0) {
            fourth = 1;
        }
        if (lbl_8034C1E0 == fifth) {
            fifth = lbl_8034C20C;
        }
        if (sixth == 0x7fffffff || sixth == 0) {
            sixth = 1;
        }
        if (lbl_8034C1E0 == eighth) {
            eighth = lbl_8034C210;
        }
        state->cursor_1C = cursor;
        fade_layer_range_set(seventh, ninth);
        fade_layer_colour_tween_start(packed, fourth);
        fade_layer_tween_start(sixth, fifth, eighth);
        fade_layer_set_mode(1);
    }

    return 0;
}
