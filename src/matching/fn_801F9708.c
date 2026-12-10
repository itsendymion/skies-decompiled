typedef signed char s8;
typedef signed short s16;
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
    u8 pad_0000[0x157C];
    void *field_157C;
} BattleRouteState;

extern f32 lbl_8034C1A0;
extern BattleRouteState field_script_state;
extern f32 script_eval_expression(u8 **cursor);
extern void *sound_effect_play_wrapper(s32 first, s32 second, s8 third);

/*
 * Script command handler (descriptor script_opcode_table[0x42], flags 0): message 1 = parse
 * (script_command_parse), 2 = per-tick update (field_script_runtime_tick), 8 = destruct gate.
 * Starts a sound effect (sound_effect_play_wrapper -> sound_effect_play) from three operands and
 * keeps a non-null handle at field_script_state + 0x157C.
 */
s16 script_cmd_sound_effect(u32 flags, ParserState *state) {
    u8 *cursor;
    s32 first;
    s8 second;
    s8 third;
    s32 value;
    void *result;
    u16 masked_flags = flags;

    if (flags & 1) {
        cursor = state->cursor_1C + 4;
        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        first = value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        second = (s8)value;

        if (lbl_8034C1A0 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        third = (s8)value;

        state->cursor_1C = cursor;
        if ((result = sound_effect_play_wrapper(first, second, third)) != 0) { /* priority, index, variant */
            field_script_state.field_157C = result;
        }
    }

    if (masked_flags & 8) {
        return 1;
    }
    return 0;
}
