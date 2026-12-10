typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef struct SharedValues {
    u8 pad_0000[0x14B8];
    s32 values[3];
    u8 pad_14C4[7];
    u8 modes[3];
} SharedValues;

extern SharedValues field_script_state;
extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_set_indexed_value_mode(u32 flags, ParserState *state) {
    s32 index;
    s32 value;

    if ((flags & 1) != 0) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        u8 mode;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            index = 0x7FFFFFFF;
        } else {
            index = (s32)script_eval_expression(&cursor);
        }
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        mode = (u8)script_eval_expression(&cursor);
        state->cursor = (u32)cursor;
        field_script_state.values[index] = value;
        field_script_state.modes[index] = mode;
    }
    return 0;
}
