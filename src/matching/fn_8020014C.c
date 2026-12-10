typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern u8 field_script_state[];
extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_second_pair_value(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        s32 value;
        s32 mode;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        mode = (s32)script_eval_expression(&cursor);
        state->cursor = (u32)cursor;
        *(s32 *)(field_script_state + 0x14B4) = value;
        *(u8 *)(field_script_state + 0x14CA) = mode;
    }
    return 0;
}
