typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C248;
extern f32 script_eval_expression(u8 **cursor);
extern void selection_screen_dispatch(s32 value);

s16 script_cmd_selection_screen_open(u32 flags, ParserState *state) {
    u16 masked_flags = flags;
    u8 *cursor;
    s32 value;

    if (flags & 1) {
        cursor = (u8 *)(state->cursor_1C + 4);
        if (lbl_8034C248 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;

        switch (value) {
        case 0:
            selection_screen_dispatch(1);
            break;
        case 1:
            selection_screen_dispatch(2);
            break;
        case 2:
            selection_screen_dispatch(3);
            break;
        case 3:
            selection_screen_dispatch(4);
            break;
        case 4:
            selection_screen_dispatch(5);
            break;
        }
    }

    return (s16)((masked_flags & 8) >> 3);
}
