typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_8034C388;

f32 script_eval_expression(u8 **cursor);
void ship_script_command_empty_c(s32 value);

s32 script_op_ship_empty_c(u32 flags, u8 *state) {
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor;
        s32 value;

        cursor += 4;
        if (lbl_8034C388 == *(f32 *)cursor) {
            cursor += 4;
            value = 0x7FFFFFFF;
        } else {
            value = (s32)script_eval_expression(&cursor);
        }
        *state_cursor = cursor;
        ship_script_command_empty_c(value);
    }
    return 0;
}
