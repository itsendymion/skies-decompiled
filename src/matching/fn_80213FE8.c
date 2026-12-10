typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern const f32 lbl_8034C388;

extern f32 script_eval_expression(u8 **cursor);
extern void ship_script_configure_basic_camera(void *values);

typedef struct DecodedValues {
    s32 integers[5];
    f32 scalars[20];
} DecodedValues;

static inline s32 ReadInteger(u8 **cursor)
{
    if (lbl_8034C388 == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s32 script_op_ship_basic_camera(u32 flags, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor;
        DecodedValues values;

        cursor += 4;
        values.integers[0] = ReadInteger(&cursor);
        values.integers[1] = ReadInteger(&cursor);
        values.integers[2] = ReadInteger(&cursor);
        values.integers[3] = ReadInteger(&cursor);
        values.integers[4] = ReadInteger(&cursor);
        values.scalars[0] = script_eval_expression(&cursor);
        values.scalars[1] = script_eval_expression(&cursor);
        values.scalars[2] = script_eval_expression(&cursor);
        values.scalars[3] = script_eval_expression(&cursor);
        values.scalars[4] = script_eval_expression(&cursor);
        values.scalars[5] = script_eval_expression(&cursor);
        values.scalars[6] = script_eval_expression(&cursor);
        values.scalars[7] = script_eval_expression(&cursor);
        values.scalars[8] = script_eval_expression(&cursor);
        values.scalars[9] = script_eval_expression(&cursor);
        values.scalars[10] = script_eval_expression(&cursor);
        values.scalars[11] = script_eval_expression(&cursor);
        values.scalars[12] = script_eval_expression(&cursor);
        values.scalars[13] = script_eval_expression(&cursor);
        values.scalars[14] = script_eval_expression(&cursor);
        values.scalars[15] = script_eval_expression(&cursor);
        values.scalars[16] = script_eval_expression(&cursor);
        values.scalars[17] = script_eval_expression(&cursor);
        values.scalars[18] = script_eval_expression(&cursor);
        values.scalars[19] = script_eval_expression(&cursor);

        *state_cursor = cursor;
        ship_script_configure_basic_camera(&values);
        return 0;
    }
    return 1;
}
