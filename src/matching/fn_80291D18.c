typedef signed int s32;
typedef float f32;

typedef struct RenderMatrixInvertMatrix {
    f32 values[12];
} RenderMatrixInvertMatrix;

extern RenderMatrixInvertMatrix *matrix_stack_top;
extern s32 loaded_position_matrix;
extern f32 lbl_8034D178;
extern void *fn_80238C7C(RenderMatrixInvertMatrix *destination, RenderMatrixInvertMatrix *source);

s32 render_matrix_invert(RenderMatrixInvertMatrix *matrix) {
    RenderMatrixInvertMatrix *selected;

    if (matrix != 0) {
        selected = matrix;
    } else {
        selected = matrix_stack_top;
        loaded_position_matrix = 5;
    }

    if (fn_80238C7C(selected, selected) == 0) {
        f32 zero = lbl_8034D178;
        selected->values[0] = zero;
        selected->values[4] = zero;
        selected->values[8] = zero;
        selected->values[1] = zero;
        selected->values[5] = zero;
        selected->values[9] = zero;
        selected->values[2] = zero;
        selected->values[6] = zero;
        selected->values[10] = zero;
        selected->values[3] = zero;
        selected->values[7] = zero;
        selected->values[11] = zero;
        return 0;
    }

    return 1;
}
