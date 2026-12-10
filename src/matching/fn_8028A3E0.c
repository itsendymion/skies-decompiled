extern void view_load_projection(void);
extern void primitive_apply_pipeline_preset(int, void *);

void primitive_begin_coloured_strip_3d(void *arg0) {
    view_load_projection();
    primitive_apply_pipeline_preset(4, arg0);
}
