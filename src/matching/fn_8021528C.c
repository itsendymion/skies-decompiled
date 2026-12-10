typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

extern const f32 lbl_8034C388;

extern f32 script_eval_expression(u8 **cursor);
extern void ship_scene_bind_camera_path_ships(u32 first, s32 second);

static inline s32 ReadInteger(u8 **cursor)
{
    if (lbl_8034C388 == *(f32 *)*cursor) {
        *cursor += 4;
        return 0x7FFFFFFF;
    }
    return (s32)script_eval_expression(cursor);
}

s32 script_op_ship_bind_camera_path_ships(u32 flags, u8 *state)
{
    u8 **state_cursor = (u8 **)(state + 0x1C);

    if ((flags & 1) != 0) {
        u8 *cursor = *state_cursor;
        u32 first;
        s32 second;

        cursor += 4;
        first = ReadInteger(&cursor);
        second = ReadInteger(&cursor);
        *state_cursor = cursor;
        ship_scene_bind_camera_path_ships(first, second);
        return 0;
    }
    return 1;
}
