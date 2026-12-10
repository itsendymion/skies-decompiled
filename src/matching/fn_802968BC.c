typedef unsigned char u8;
typedef unsigned int u32;

void view_load_projection(void);
void primitive_apply_pipeline_preset(int arg0, int arg1);
void fn_8024F9A8(int arg0, void *arg1);

void primitive_begin_points_or_lines(u32 arg0) {
    u8 color[4];
    u32 packed;

    color[2] = arg0;
    color[3] = arg0 >> 24;
    color[0] = arg0 >> 16;
    color[1] = arg0 >> 8;

    view_load_projection();
    primitive_apply_pipeline_preset(5, 1);

    packed = *(u32 *)color;
    fn_8024F9A8(4, &packed);
}
