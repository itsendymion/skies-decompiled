typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern const f32 lbl_8034C388;

extern f32 script_eval_expression(u8 **cursor);
extern void ship_script_place_enemy_action(s32 first, s32 second, s32 third, s32 fourth,
                        s32 fifth);

static inline s32 ReadInteger(u8 **cursor)
{
    if (lbl_8034C388 == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s32 script_op_ship_place_enemy_action(u32 flags, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor;
        s32 first;
        s32 second;
        s32 third;
        s32 fourth;
        s32 fifth;

        cursor += 4;
        first = ReadInteger(&cursor);
        second = ReadInteger(&cursor);
        third = ReadInteger(&cursor);
        fourth = ReadInteger(&cursor);
        fifth = ReadInteger(&cursor);
        *state_cursor = cursor;
        ship_script_place_enemy_action(first, second, third, fourth, fifth);
        return 0;
    }
    return 1;
}
