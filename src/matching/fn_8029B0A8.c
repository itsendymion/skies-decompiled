typedef unsigned int u32;

extern void fn_8024D25C(u32 first, u32 second, u32 third);
extern void fn_8024CD94(u32 selector, u32 value);

void vertex_desc_set_position_colour_uv(u32 first, u32 second, u32 third) {
    fn_8024D25C(first, second, third);
    fn_8024CD94(9, first);
    fn_8024CD94(11, second);
    fn_8024CD94(13, third);
}
