typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void script_tasks_destroy_kind(u32 identifier, s32 kind);

s32 script_cmd_destroy_kind5_tasks(u32 flags, ParserState *state)
{
    u8 *cursor;
    u8 *values;
    f32 sentinel;
    s32 i;
    s32 count;
    s32 value;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;
        sentinel = lbl_8034C1E0;
        values = (cursor += 4);
        cursor += 4;
        count = *(s32 *)values;

        for (i = 0; i < count; i++) {
            if (sentinel == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }
            script_tasks_destroy_kind((u16)value, 5);
        }
        state->cursor_1C = cursor;
    }

    return 0;
}
