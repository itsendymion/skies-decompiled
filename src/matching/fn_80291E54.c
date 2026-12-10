typedef float f32;

typedef struct Matrix34 {
    f32 value[3][4];
} Matrix34;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

#pragma fp_contract on

extern Matrix34 *matrix_stack_top;
extern int loaded_position_matrix;
extern f32 projection_state[];
extern const f32 lbl_8034D180;

void render_matrix_project_to_screen(Matrix34 *matrix, const Vec3f *input, Vec2f *output)
{
    f32 denominator;
    f32 reciprocal;
    f32 x;
    f32 y;
    Matrix34 *selected;

    if (matrix != 0) {
        selected = matrix;
    } else {
        selected = matrix_stack_top;
        loaded_position_matrix = 5;
    }

    x = selected->value[0][0] * input->x +
        selected->value[0][1] * input->y +
        selected->value[0][2] * input->z +
        selected->value[0][3];

    y = selected->value[1][0] * input->x +
        selected->value[1][1] * input->y +
        selected->value[1][2] * input->z +
        selected->value[1][3];

    denominator = selected->value[2][0] * input->x +
                 selected->value[2][1] * input->y +
                 selected->value[2][2] * input->z +
                 selected->value[2][3];

    reciprocal = lbl_8034D180 / denominator;
    output->x = projection_state[0] * x * reciprocal + projection_state[2];
    output->y = projection_state[1] * y * reciprocal + projection_state[3];
}

#pragma fp_contract reset
