typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern u8 *field_index_spawned_object(s32 identifier);

s32 script_cmd_set_member_value(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        s32 value;
        s32 identifier;
        u8 *record;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            identifier = 0x7FFFFFFF;
        } else {
            identifier = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;

        record = field_index_spawned_object(identifier);
        if (record != 0) {
            u8 *member = *(u8 **)(record + 0x24);
            if (member != 0 && *(u8 *)(member + 0x26C) == 1) {
                u8 *target = *(u8 **)(member + 0x1D8);
                *(s32 *)(target + 0x1A0) = value;
            }
        }
    }
    return 0;
}
