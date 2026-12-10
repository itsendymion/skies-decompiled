typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_8034C1E0;
extern const f32 lbl_8034C204;
extern const f32 lbl_8034C20C;
extern const f32 lbl_8034C210;

extern f32 script_eval_expression(u8 **cursor);
extern void fade_layer_range_set(f32 first, f32 second);
extern void fade_layer_colour_tween_start(u32 color, s32 steps);
extern void fade_layer_tween_start(s32 steps, f32 first, f32 second);
extern void fade_layer_set_mode(s32 value);

static inline s32 ReadInteger(u8 **cursor)
{
    if (lbl_8034C1E0 == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s32 script_cmd_fade_layer_colour_and_level(u32 flags, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor + 4;
        s32 red;
        s32 green;
        s32 blue;
        u32 color_steps;
        f32 first_value;
        f32 second_value;
        u32 value_steps;
        u32 color;

        red = ReadInteger(&cursor);
        green = ReadInteger(&cursor);
        blue = ReadInteger(&cursor);
        color_steps = ReadInteger(&cursor);
        first_value = script_eval_expression(&cursor);
        second_value = script_eval_expression(&cursor);
        value_steps = ReadInteger(&cursor);
        color = ((red & 0xFF) << 16) | ((green & 0xFF) << 8) | (blue & 0xFF);
        if (color_steps == 0x7FFFFFFF) {
            color_steps = 1;
        }
        if (lbl_8034C1E0 == first_value) {
            first_value = lbl_8034C20C;
        }
        if (lbl_8034C1E0 == second_value) {
            second_value = lbl_8034C210;
        }
        if (value_steps == 0x7FFFFFFF) {
            value_steps = 1;
        }
        *state_cursor = cursor;
        fade_layer_range_set(lbl_8034C204, lbl_8034C20C);
        fade_layer_colour_tween_start(color, color_steps);
        fade_layer_tween_start(value_steps, first_value, second_value);
        fade_layer_set_mode(1);
    }
    return 0;
}
