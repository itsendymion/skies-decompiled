typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C1A0;
extern f32 script_eval_expression(u8** cursor);
extern void sfx_task_stop_sequence(s32 value);

/*
 * Script command handler (descriptor script_opcode_table[0xCB], flags 0): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Passes one decoded integer to sfx_task_stop_sequence, which removes the first linked
 * entry whose owner equals it.
 */
s32 script_cmd_remove_linked_entry(u32 flags, ParserState* state) {
    u16 masked_flags = flags;
    u8* cursor;
    s32 value;

    if (flags & 1) {
        cursor = (u8*)(state->cursor_1C + 4);
        if (lbl_8034C1A0 == *(f32*)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;
        sfx_task_stop_sequence(value);
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
