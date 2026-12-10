typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern const f32 lbl_8034C388;

extern f32 script_eval_expression(u8 **cursor);
extern void ship_state_pair_publish_forward(s32 first, s32 second);

s32 script_op_ship_state_pair(u32 message, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    /* Bit 0 of the message word is the parse message. */
    if ((message & 1) != 0) {
        u8 *cursor = *state_cursor;
        s32 first;
        s32 second;

        cursor += 4;
        if (lbl_8034C388 == *(f32 *)cursor) {
            cursor += 4;
            first = 0x7FFFFFFF;
        } else {
            first = (s32)script_eval_expression(&cursor);
        }

        if (lbl_8034C388 == *(f32 *)cursor) {
            cursor += 4;
            second = 0x7FFFFFFF;
        } else {
            second = (s32)script_eval_expression(&cursor);
        }

        ship_state_pair_publish_forward(first, second);
        *state_cursor = cursor;
        return 0;
    }
    return 1;
}
