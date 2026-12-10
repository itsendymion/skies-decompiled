typedef signed int s32;

extern s32 render_matrix_depth;
extern s32 render_matrix_capacity;
extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

/* fn_80238B2C is PSMTXCopy(src, dst). */
extern void fn_80238B2C(void *src, void *dst);

s32 render_matrix_push(void) {
    if (render_matrix_depth >= render_matrix_capacity) {
        return 0;
    }

    /* Push: duplicate the current matrix into the next stack entry. */
    fn_80238B2C(matrix_stack_top, (void *)((char *)matrix_stack_top + 0x30));
    loaded_position_matrix = 5;
    matrix_stack_top = (void *)((char *)matrix_stack_top + 0x30);
    render_matrix_depth++;
    return 1;
}
