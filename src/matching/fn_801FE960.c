typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

typedef struct BattleState {
    u8 pad_0000[0xC50];
    s32 field_0C50;
    s32 field_0C54;
    f32 field_0C58;
    u32 field_0C5C;
    u8 field_0C60[4];
    f32 field_0C64;
} BattleState;

extern const f32 lbl_8034C1E0;
extern const f32 lbl_8034C200;
extern const f32 lbl_8034C204;
extern const f32 lbl_8034C208;
extern BattleState field_script_state;
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_fade_grey_out(u32 flags, ParserState *state)
{
    u16 masked_flags = flags;

    if (flags & 1) {
        u8 *cursor = state->cursor_1C + 4;
        u32 parsed_value;
        u32 value;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            parsed_value = 0x7FFFFFFF;
        } else {
            parsed_value = (u32)(s32)script_eval_expression(&cursor);
        }
        state->cursor_1C = cursor;

        value = parsed_value;
        *(u32 *)field_script_state.field_0C60 = 0xFFC0C0C0;
        if (value == 0) {
            value = 1;
        }
        if (value == 0x7FFFFFFF) {
            value = 30;
        }
        field_script_state.field_0C54 = value;
        field_script_state.field_0C50 = value;
        field_script_state.field_0C64 = lbl_8034C208;
    }

    if (masked_flags & 2) {
        f32 progress;

        field_script_state.field_0C5C = 1;
        field_script_state.field_0C54 -= 1;
        progress =
            lbl_8034C200 * ((f32)field_script_state.field_0C54 /
                            (f32)field_script_state.field_0C50);
        field_script_state.field_0C58 = progress;
        if (progress < lbl_8034C204) {
            field_script_state.field_0C60[0] = 0;
            field_script_state.field_0C5C = 0;
            return 0;
        }
        field_script_state.field_0C60[0] = (u8)progress;
        if (field_script_state.field_0C54 == 0) {
            field_script_state.field_0C5C = 0;
            return 0;
        }
    }

    if (masked_flags & 8) {
        field_script_state.field_0C5C = 0;
        return 1;
    }
    return 1;
}
