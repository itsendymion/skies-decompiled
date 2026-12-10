typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_8034C1E0;

extern f32 script_eval_expression(u8 **cursor);
extern void collision_resource_select_entry(u32 first, u16 second, s16 third);

static inline s32 ReadInteger(u8 **cursor)
{
    if (lbl_8034C1E0 == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s32 script_cmd_collision_select_entry(u32 flags, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor + 4;
        u16 second;
        s16 third;

        second = (u16)ReadInteger(&cursor);
        third = (s16)ReadInteger(&cursor);
        *state_cursor = cursor;
        collision_resource_select_entry(0xFFFF, second, third);
    }
    return 0;
}
