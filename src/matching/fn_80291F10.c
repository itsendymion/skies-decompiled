typedef signed int s32;

extern s32 render_matrix_depth;
extern s32 render_matrix_capacity;
extern void *matrix_stack_top;
extern s32 loaded_position_matrix;
extern void fn_80238B2C(void *source, void *destination);

s32 render_matrix_push_copy(void *source)
{
    if (render_matrix_depth >= render_matrix_capacity) {
        return 0;
    }

    source = source != 0 ? source : matrix_stack_top;

    fn_80238B2C(source, (char *)matrix_stack_top + 0x30);
    loaded_position_matrix = 5;
    matrix_stack_top = (char *)matrix_stack_top + 0x30;
    render_matrix_depth++;
    return 1;
}
