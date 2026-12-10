extern void view_load_screen_projection(void);
extern void primitive_apply_pipeline_preset(int, void *);

void primitive_begin_textured_strip_2d(void *arg0) {
    view_load_screen_projection();
    primitive_apply_pipeline_preset(0, arg0);
}
