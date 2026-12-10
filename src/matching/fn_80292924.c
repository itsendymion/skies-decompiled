typedef signed int s32;

extern s32 render_matrix_depth;
extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

s32 render_matrix_pop(void) {
    s32 count = render_matrix_depth - 1;

    if (count < 1) {
        return 0;
    }

    render_matrix_depth = count;
    matrix_stack_top = (void *)((char *)matrix_stack_top - 0x30);
    loaded_position_matrix = 5;
    return 1;
}
