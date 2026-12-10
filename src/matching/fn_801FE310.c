typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef struct SharedState {
    u8 pad_00[0xC50];
    s32 limit;
    s32 position;
    f32 intensity;
    s32 active;
    u8 value;
    u8 red;
    u8 green;
    u8 blue;
    f32 scale;
} SharedState;

extern SharedState field_script_state;
extern f32 lbl_8034C1E0;
extern f32 lbl_8034C200;
extern f32 script_eval_expression(u8 **cursor);

s32 script_cmd_fade_colour_in(u32 flags, ParserState *state)
{
    s32 red;
    s32 green;
    s32 blue;
    u16 masked_flags = flags;

    if (flags & 1) {
        u8 *cursor = (u8 *)(state->cursor + 4);
        s32 limit;
        s32 normalized;
        f32 scale;

        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            red = 0x7FFFFFFF;
        } else {
            red = (s32)script_eval_expression(&cursor);
        }
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            green = 0x7FFFFFFF;
        } else {
            green = (s32)script_eval_expression(&cursor);
        }
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            blue = 0x7FFFFFFF;
        } else {
            blue = (s32)script_eval_expression(&cursor);
        }
        scale = script_eval_expression(&cursor);
        field_script_state.scale = scale;
        if (lbl_8034C1E0 == *(f32 *)cursor) {
            cursor += 4;
            limit = 0x7FFFFFFF;
        } else {
            limit = (s32)script_eval_expression(&cursor);
        }
        state->cursor = (u32)cursor;
        normalized = limit;

        if ((u32)normalized == 0) {
            normalized = 1;
        }
        if ((u32)normalized == 0x7FFFFFFF) {
            normalized = 30;
        }
        field_script_state.position = 0;
        field_script_state.limit = normalized;
        field_script_state.value = 0;
        field_script_state.red = red;
        field_script_state.green = green;
        field_script_state.blue = blue;
    }

    if (masked_flags & 2) {
        f32 intensity;

        field_script_state.active = 1;
        field_script_state.position += 1;
        intensity =
            lbl_8034C200 * ((f32)field_script_state.position /
                            (f32)field_script_state.limit);
        field_script_state.intensity = intensity;
        if (intensity > lbl_8034C200) {
            field_script_state.value = 0xFF;
            return 0;
        }
        field_script_state.value = (u8)(s32)intensity;
        if (field_script_state.limit == field_script_state.position) {
            return 0;
        }
    }

    if (masked_flags & 8) {
        field_script_state.active = 0;
        return 1;
    }
    return 1;
}
