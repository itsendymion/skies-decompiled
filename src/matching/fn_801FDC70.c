typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_skip_operand(u32 flags, ParserState *state) {
    u8 *cursor;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
        } else {
            script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;
    }

    return 0;
}
