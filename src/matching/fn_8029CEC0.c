typedef signed int s32;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

extern void fn_80238B60(void *dst, void *src, void *fallback);

void material_multiply_matrix_onto(void *src, void *dst) {
    void *selected;

    if (src == 0) {
        loaded_position_matrix = 5;
        selected = matrix_stack_top;
    } else {
        selected = src;
    }

    fn_80238B60(dst, selected, selected);
}
