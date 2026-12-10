typedef unsigned int u32;
typedef float f32;

extern void sprite_group_draw_with_texture_list(
    u32 arg0,
    u32 arg1,
    u32 arg2,
    u32 arg3,
    u32 arg4,
    u32 arg5,
    f32 value0,
    f32 value1,
    f32 value2,
    f32 value3
);

void sprite_group_forward_marker_draw(
    u32 arg0,
    u32 arg1,
    u32 arg2,
    u32 arg3,
    u32 arg4,
    f32 value0,
    f32 value1,
    f32 value2,
    f32 value3
) {
    sprite_group_draw_with_texture_list(arg0, arg1, arg2, arg3, 0, arg4, value0, value1, value2, value3);
}
