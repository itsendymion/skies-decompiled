typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C248;
extern f32 script_eval_expression(u8** cursor);
extern void map_display_switch_ship(s32 value);

/* Script opcode 0xEB (script_opcode_table handler): read one optional integer and select
 * that ship route object through map_display_switch_ship. */
s32 script_cmd_select_ship_map(u32 flags, ParserState* state) {
    u16 masked_flags = flags;
    u8* cursor;
    s32 value;

    if (flags & 1) {
        cursor = (u8*)(state->cursor_1C + 4);
        if (lbl_8034C248 == *(f32*)cursor) {
            cursor += 4;
            /* FLT_MAX in the operand stream means "no value". */
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;
        map_display_switch_ship(value);
    }

    /* One-shot command: the parse call returns 0, so no record is inserted. */
    if (masked_flags & 8) {
        return 1;
    }

    return 0;
}
