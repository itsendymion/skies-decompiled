typedef signed int s32;
typedef float f32;

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;
extern f32 lbl_8034D1F0;

void render_matrix_clear_translation(f32 *arg0) {
    f32 *selected;
    f32 value;

    if (arg0 != 0) {
        selected = arg0;
    } else {
        selected = (f32 *)matrix_stack_top;
        loaded_position_matrix = 5;
    }

    value = lbl_8034D1F0;
    selected[11] = value;
    selected[7] = value;
    selected[3] = value;
}
