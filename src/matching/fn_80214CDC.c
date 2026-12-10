typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C388;
extern f32 script_eval_expression(u8** cursor);
extern void ship_script_command_empty_a(s32 value);

/* Script opcode 0xC1 (script_opcode_table handler): read one optional integer and pass it
 * to ship_script_command_empty_a (an empty function). */
s32 script_op_ship_empty_a(u32 flags, ParserState* state) {
    u8* cursor;
    s32 value;

    if (flags & 1) {
        cursor = (u8*)state->cursor_1C;
        cursor += 4;
        if (lbl_8034C388 == *(f32*)cursor) {
            cursor += 4;
            /* FLT_MAX in the operand stream means "no value". */
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;
        ship_script_command_empty_a(value);
        return 0;
    }

    return 1;
}
