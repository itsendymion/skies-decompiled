typedef signed char s8;
typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

typedef struct BattleRouteState {
    u8 pad_0000[0x157C];
    void *field_157C;
} BattleRouteState;

extern f32 lbl_8034C1A0;
extern BattleRouteState field_script_state;
extern f32 script_eval_expression(u8 **cursor);
extern void *sound_effect_play(s32 value, s8 first, s8 second);

s16 script_cmd_sound_effect_priority(u32 flags, ParserState *state)
{
    u8 *cursor;
    s32 first_value;
    s32 value;
    s8 first;
    s8 second;
    void *result;
    u16 masked_flags = flags;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            first_value = 0x7FFFFFFF;
        } else {
            first_value = (s32)script_eval_expression(&cursor);
        }

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
        } else {
            script_eval_expression(&cursor);
        }

        state->cursor_1C = cursor;
        first_value = 0x10 - first_value;
        if (first_value >= 0x10) {
            first_value = 0;
        } else if (first_value < 1) {
            first_value = 1;
        }
        result = sound_effect_play(first_value, first, second);
        if (result != 0) {
            field_script_state.field_157C = result;
        }
    }

    return (s16)((masked_flags >> 3) & 1);
}
