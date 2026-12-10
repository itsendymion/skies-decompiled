typedef signed int s32;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;
/* fn_80238B2C is PSMTXCopy(src, dst). */
extern void fn_80238B2C(void *source, void *destination);

/* Copies the matrix `source` into `destination`, or into the current
   matrix-stack entry when `destination` is null. */
void render_matrix_copy(void *destination, void *source) {
    void *selected;

    if (destination != 0) {
        selected = destination;
    } else {
        loaded_position_matrix = 5;
        selected = matrix_stack_top;
    }

    fn_80238B2C(source, selected);
}
