typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

typedef struct BattleRouteState {
    u8 pad_0000[0x1574];
    s32 selected_1574;
} BattleRouteState;

extern f32 lbl_8034C1E0;
extern BattleRouteState field_script_state;
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_set_variable12(u32 flags, ParserState *state)
{
    u16 narrowed_flags = flags;
    u8 *cursor = state->cursor_1C;

    if ((flags & 1) != 0) {
        s32 value;

        cursor += 4;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        field_script_state.selected_1574 = value;
        state->cursor_1C = cursor;
    }

    if ((narrowed_flags & 8) != 0) {
        return 1;
    }
    return 0;
}
