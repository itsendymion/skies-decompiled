extern void *matrix_stack_top;

extern void fn_80239194(void *arg0, void *arg1, void *arg2);

void render_matrix_current_transform_direction(void *arg1, void *arg2) {
    fn_80239194(matrix_stack_top, arg1, arg2);
}
