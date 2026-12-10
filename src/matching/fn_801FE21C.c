typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern s32 field_script_state[];
extern f32 lbl_8034C1E0;
extern f32 lbl_8034C1F8;
extern f32 lbl_8034C1FC;
extern f32 script_eval_expression(u8 **cursor);
extern s32 game_rand(void);

s32 script_cmd_random_to_variable(u32 flags, ParserState *state) {
    s32 index;
    u16 masked_flags = flags;

    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            index = 0x7FFFFFFF;
        } else {
            index = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;
        field_script_state[0x561 + index] =
            (s32)(lbl_8034C1F8 * (lbl_8034C1FC * game_rand()));
    }

    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
