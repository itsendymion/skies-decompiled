typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern const f32 lbl_8034C388;

extern f32 script_eval_expression(u8 **cursor);
extern void ship_script_float_command_dispatch(u8 *values);

s32 script_op_ship_float_command(u32 message, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    /* Bit 0 of the message word is the parse message. */
    if ((message & 1) != 0) {
        u8 *cursor = *state_cursor;
        u8 *values;
        s32 i;
        s32 count;

        values = (cursor += 4);
        cursor += 4;
        count = *(s32 *)values;

        for (i = 0; i < count; i++) {
            if (lbl_8034C388 == *(f32 *)cursor) {
                cursor += 4;
            } else {
                script_eval_expression(&cursor);
            }
        }

        ship_script_float_command_dispatch(values);
        *state_cursor = cursor;
        return 0;
    }
    return 1;
}
