typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern void *task_layer1;
extern s32 shop_screen_open;
extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern void menu_root_create_mode0(void *owner, s32 value);

s32 script_cmd_owner_value(u32 flags, ParserState *state) {
    u16 masked_flags = flags;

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
        menu_root_create_mode0(task_layer1, value);
    }

    if ((masked_flags & 2) != 0 && shop_screen_open == 0) {
        return 0;
    }
    if ((masked_flags & 8) != 0) {
        return 0;
    }
    return 1;
}
