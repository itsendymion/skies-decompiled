typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern const f32 lbl_8034C388;

extern f32 script_eval_expression(u8 **cursor);
extern void ship_script_publish_parameter_record(void *values);

typedef struct DecodedValues {
    u32 first;
    s32 integers[7];
    u32 second;
    u16 shorts[4];
    f32 scalars[4];
    u16 trailing[2];
} DecodedValues;

static inline s32 ReadInteger(u8 **cursor)
{
    if (lbl_8034C388 == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s32 script_op_ship_parameter_record(u32 message, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    /* Bit 0 of the message word is the parse message. */
    if ((message & 1) != 0) {
        u8 *cursor = *state_cursor;
        DecodedValues values;

        cursor += 4;
        values.first = (u16)ReadInteger(&cursor);
        values.integers[0] = ReadInteger(&cursor);
        values.integers[1] = ReadInteger(&cursor);
        values.integers[2] = ReadInteger(&cursor);
        values.integers[3] = ReadInteger(&cursor);
        values.integers[4] = ReadInteger(&cursor);
        values.integers[5] = ReadInteger(&cursor);
        values.integers[6] = ReadInteger(&cursor);
        values.second = (u16)ReadInteger(&cursor);
        values.shorts[0] = (u16)ReadInteger(&cursor);
        values.shorts[1] = (u16)ReadInteger(&cursor);
        values.shorts[2] = (u16)ReadInteger(&cursor);
        values.shorts[3] = (u16)ReadInteger(&cursor);
        values.scalars[0] = script_eval_expression(&cursor);
        values.scalars[1] = script_eval_expression(&cursor);
        values.scalars[2] = script_eval_expression(&cursor);
        values.scalars[3] = script_eval_expression(&cursor);
        values.trailing[0] = (u16)ReadInteger(&cursor);
        values.trailing[1] = (u16)ReadInteger(&cursor);

        *state_cursor = cursor;
        ship_script_publish_parameter_record(&values);
        return 0;
    }
    return 1;
}
