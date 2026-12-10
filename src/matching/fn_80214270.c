typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern const f32 lbl_8034C388;

extern f32 script_eval_expression(u8 **cursor);
extern void ship_script_configure_camera_table(s32 *values);

static inline s32 ReadInteger(u8 **cursor)
{
    if (lbl_8034C388 == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s32 script_op_ship_camera_table(u32 flags, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor;
        s32 values[25];

        cursor += 4;
        values[0] = ReadInteger(&cursor);
        values[1] = ReadInteger(&cursor);
        values[2] = ReadInteger(&cursor);
        values[3] = ReadInteger(&cursor);
        values[4] = ReadInteger(&cursor);
        values[5] = ReadInteger(&cursor);
        values[6] = ReadInteger(&cursor);
        values[7] = ReadInteger(&cursor);
        values[8] = ReadInteger(&cursor);
        values[9] = ReadInteger(&cursor);
        values[10] = ReadInteger(&cursor);
        values[11] = ReadInteger(&cursor);
        values[12] = ReadInteger(&cursor);
        values[13] = ReadInteger(&cursor);
        values[14] = ReadInteger(&cursor);
        values[15] = ReadInteger(&cursor);
        values[16] = ReadInteger(&cursor);
        values[17] = ReadInteger(&cursor);
        values[18] = ReadInteger(&cursor);
        values[19] = ReadInteger(&cursor);
        values[20] = ReadInteger(&cursor);
        values[21] = ReadInteger(&cursor);
        values[22] = ReadInteger(&cursor);
        values[23] = ReadInteger(&cursor);
        values[24] = ReadInteger(&cursor);

        *state_cursor = cursor;
        ship_script_configure_camera_table(values);
        return 0;
    }
    return 1;
}
