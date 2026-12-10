typedef signed int s32;
typedef float f32;

extern f32 (*matrix_stack_top)[4];
extern s32 loaded_position_matrix;
extern const f32 lbl_8034D1E8;
extern const f32 lbl_8034D1EC;

void render_matrix_clear_rotation(f32 (*matrix)[4]) {
    f32 (*selected)[4];
    f32 off_diagonal;
    f32 diagonal;

    if (matrix != 0) {
        selected = matrix;
    } else {
        selected = matrix_stack_top;
        loaded_position_matrix = 5;
    }

    diagonal = lbl_8034D1E8;
    off_diagonal = lbl_8034D1EC;
    selected[2][2] = diagonal;
    selected[1][2] = off_diagonal;
    selected[0][2] = off_diagonal;
    selected[2][1] = off_diagonal;
    selected[1][1] = diagonal;
    selected[0][1] = off_diagonal;
    selected[2][0] = off_diagonal;
    selected[1][0] = off_diagonal;
    selected[0][0] = diagonal;
}
