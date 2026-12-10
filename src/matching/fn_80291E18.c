typedef int s32;
typedef unsigned int u32;

extern s32 render_matrix_depth;
extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

s32 render_matrix_pop_several(s32 arg0) {
    s32 count = render_matrix_depth - arg0;

    if ((u32)count < 1U) {
        return 0;
    }

    render_matrix_depth = count;
    matrix_stack_top = (void *)((char *)matrix_stack_top - (arg0 * 0x30));
    loaded_position_matrix = 5;
    return 1;
}
