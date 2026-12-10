typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ParserState;

extern const f32 lbl_8034C16C;
extern f32 script_eval_expression(u8** cursor);

s32 script_cmd_if(u32 unused, ParserState* state)
{
    u8* cursor;
    f32 value;

    cursor = state->cursor_1C;
    cursor += 4;
    value = script_eval_expression(&cursor);

    if (lbl_8034C16C == value) {
        cursor += *(u32*)cursor & ~3U;
        state->cursor_1C = cursor;
        return 0;
    }

    cursor += 4;
    state->cursor_1C = cursor;
    return 0;
}
