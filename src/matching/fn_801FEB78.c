typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor_1C;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8** cursor);
extern void party_member_leave_with_equipment(s32 value);

/*
 * Script command handler (descriptor script_opcode_table[0xE3], flags 1): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Removes party member `value` (party_member_leave_with_equipment, party_remove_member_with_equipment path).
 */
s32 script_cmd_party_remove_e3(u32 flags, ParserState* state) {
    u8* cursor;
    s32 value;

    if (flags & 1) {
        cursor = (u8*)(state->cursor_1C + 4);
        if (lbl_8034C1E0 == *(f32*)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = (u32)cursor;
        party_member_leave_with_equipment(value);
    }

    return 0;
}
