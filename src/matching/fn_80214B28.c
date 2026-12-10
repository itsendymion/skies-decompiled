typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_8034C388;

f32 script_eval_expression(u8 **cursor);
void ship_script_command_empty_pair(u16 first, s32 second);

s32 script_op_ship_empty_pair(u32 flags, u8 *state) {
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor;
        s32 decoded_first;
        u16 first;
        s32 second;

        cursor += 4;
        if (lbl_8034C388 == *(f32 *)cursor) {
            cursor += 4;
            decoded_first = 0x7FFFFFFF;
        } else {
            decoded_first = (s32)script_eval_expression(&cursor);
        }
        first = decoded_first;

        if (lbl_8034C388 == *(f32 *)cursor) {
            cursor += 4;
            second = 0x7FFFFFFF;
        } else {
            second = (s32)script_eval_expression(&cursor);
        }

        *state_cursor = cursor;
        ship_script_command_empty_pair(first, second);
        return 0;
    }
    return 1;
}
