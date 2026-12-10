typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern const f32 lbl_8034C168;
extern u32 event_flag_bits[];
extern f32 script_eval_expression(u8** cursor);

/*
 * Script command handler (descriptor script_opcode_table[0x13], flags 1): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Toggles game flag `bit` in event_flag_bits. The index is not range-checked.
 */
s32 script_cmd_flag_toggle(u32 unused, ParserState* state) {
    u8* cursor;
    f32 sentinel;
    s32 bit;

    sentinel = lbl_8034C168;
    cursor = (u8*)state->cursor_1C;
    cursor += 4;
    if (sentinel == *(f32*)cursor) {
        cursor += 4;
        bit = 0x7FFFFFFF; /* sentinel (FLT_MAX) operand */
    } else {
        bit = (s32)script_eval_expression(&cursor);
    }

    state->cursor_1C = (u32)cursor;
    if (event_flag_bits[(u32)bit >> 5] & (1U << (bit & 0x1F))) {
        event_flag_bits[(u32)bit >> 5] &= ~(1U << (bit & 0x1F));
    } else {
        event_flag_bits[(u32)bit >> 5] |= 1U << (bit & 0x1F);
    }
    return 0;
}
