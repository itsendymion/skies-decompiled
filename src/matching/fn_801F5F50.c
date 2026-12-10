typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8* cursor_1C;
} ParserState;

extern f32 script_eval_expression(u8** cursor);
extern u32 fn_8025A1A4(f32 value);

s32 script_cmd_switch(u32 unused, ParserState* state)
{
    u8* cursor;
    u8* count_cursor;
    u8* fallback;
    u32 target;
    u32 count;
    u32 i;

    fallback = 0;
    cursor = state->cursor_1C;
    cursor += 4;
    target = fn_8025A1A4(script_eval_expression(&cursor));

    count_cursor = cursor;
    cursor = count_cursor + 4;
    count = *(u32*)count_cursor;

    for (i = 0; i < count; i++) {
        u32 tag = *(u32*)cursor;

        if (tag == 0xFFFFFFFF) {
            cursor += 4;
            cursor += *(u32*)cursor & ~3U;
            fallback = cursor;
        } else if (target == tag) {
            cursor += 4;
            cursor += *(u32*)cursor & ~3U;
            state->cursor_1C = cursor;
            return 0;
        } else {
            cursor += 8;
        }
    }

    state->cursor_1C = fallback != 0 ? fallback : cursor;
    return 0;
}
