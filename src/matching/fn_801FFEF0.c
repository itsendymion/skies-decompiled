typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void fade_layer_set_enabled(s32 enabled);

s32 script_cmd_fade_layer_enabled(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        s32 value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;

        if (value == 0x7FFFFFFF) {
            fade_layer_set_enabled(1);
        } else if ((u32)value == 1) {
            fade_layer_set_enabled(1);
        } else {
            fade_layer_set_enabled(0);
        }
    }
    return 0;
}
