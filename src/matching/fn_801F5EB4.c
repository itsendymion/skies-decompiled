typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ParserState;

extern const f32 lbl_8034C168;
extern u8 script_byte_variables[];
extern f32 script_eval_expression(u8** cursor);

s32 script_cmd_set_indexed_byte(u32 unused, ParserState* state)
{
    u8* cursor;
    f32 encoded;
    s16 index;
    s32 value;

    cursor = state->cursor_1C;
    cursor += 4;
    encoded = *(f32*)cursor;
    index = (s16)(*(u32*)cursor - 0x10000000);

    if (lbl_8034C168 == encoded) {
        cursor += 4;
        value = 0x7FFFFFFF;
    } else {
        value = (s32)script_eval_expression(&cursor);
    }

    script_byte_variables[index] = value;
    state->cursor_1C = cursor;

    return 0;
}
