typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern const f32 lbl_8034C388;

extern f32 script_eval_expression(u8 **cursor);
extern void ship_script_copy_byte_pairs(void *values);

typedef struct DecodedValues {
    s32 value;
    u8 first[8];
    u8 second[8];
} DecodedValues;

static inline s32 ReadInteger(u8 **cursor)
{
    if (lbl_8034C388 == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s32 script_op_ship_copy_byte_pairs(u32 flags, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor;
        DecodedValues values;
        s32 i;

        cursor += 4;
        values.value = ReadInteger(&cursor);
        for (i = 0; i < 8; i++) {
            values.first[i] = (u8)ReadInteger(&cursor);
            values.second[i] = (u8)ReadInteger(&cursor);
        }

        *state_cursor = cursor;
        ship_script_copy_byte_pairs(&values);
        return 0;
    }
    return 1;
}
