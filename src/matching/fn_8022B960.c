typedef unsigned int u32;

extern u32 render_matrix_depth;
extern u32 matrix_stack_base;
extern u32 matrix_stack_top;
extern void render_matrix_set_identity(int value);
extern void render_camera_look_through(void *object);

void camera_reset_view_from_eye(void *object) {
    matrix_stack_top = matrix_stack_base;
    render_matrix_depth = 1;
    render_matrix_set_identity(0);
    render_camera_look_through(object);
}
