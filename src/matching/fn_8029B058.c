typedef unsigned int u32;

extern void fn_8024D25C(u32 first, u32 second);
extern void fn_8024CD94(u32 selector, u32 value);

void vertex_desc_set_position_normal(u32 first, u32 second) {
    fn_8024D25C(first, second);
    fn_8024CD94(9, first);
    fn_8024CD94(10, second);
}
