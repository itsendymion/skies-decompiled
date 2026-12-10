typedef signed int s32;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

void fn_80238B60(void *destination, void *source, void *fallback);

void render_matrix_multiply(void *destination, void *source) {
    if (destination == 0) {
        destination = matrix_stack_top;
        loaded_position_matrix = 5;
    }

    fn_80238B60(destination, source, destination);
}
