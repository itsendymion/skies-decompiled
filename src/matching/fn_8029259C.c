typedef signed int s32;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;

void fn_80238B00(void *value);

void render_matrix_set_identity(void *value) {
    void *selected;

    if (value != 0) {
        selected = value;
    } else {
        selected = matrix_stack_top;
        loaded_position_matrix = 5;
    }

    fn_80238B00(selected);
}
