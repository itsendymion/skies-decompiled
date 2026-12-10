typedef signed int s32;
typedef float f32;
typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
typedef f32 Mtx34[3][4];

extern void *matrix_stack_top;
extern s32 loaded_position_matrix;
extern f32 lbl_8034D188;
extern void fn_80238F44(Mtx34 matrix, Vec3f *axis, f32 angle);
extern void fn_80238B60(void *first, Mtx34 second, void *output);

void render_matrix_rotate_about_axis(void *matrix, Vec3f *axis, s32 angle)
{
    Mtx34 rotation;
    void *target;

    if (matrix != 0) {
        target = matrix;
    } else {
        loaded_position_matrix = 5;
        target = matrix_stack_top;
    }

    fn_80238F44(rotation, axis, lbl_8034D188 * angle);
    fn_80238B60(target, rotation, target);
}
