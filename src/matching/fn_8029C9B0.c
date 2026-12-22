typedef signed int s32;
typedef float f32;
typedef f32 Fn8029C9B0Matrix34[3][4];
typedef f32 Fn8029C9B0Matrix44[4][4];

extern Fn8029C9B0Matrix34 *matrix_stack_top;
extern Fn8029C9B0Matrix34 screen_texture_base_matrix;
extern f32 view_frustum[];
extern f32 projection_state[];
extern const f32 lbl_8034D2FC;

extern void fn_80238B2C(Fn8029C9B0Matrix34 *source,
                        Fn8029C9B0Matrix34 destination);
extern void fn_8023930C(Fn8029C9B0Matrix44 out, f32 top, f32 bottom,
                        f32 left, f32 right, f32 near, f32 far);
extern void fn_80238B60(void *left, Fn8029C9B0Matrix34 right,
                        Fn8029C9B0Matrix34 out);
extern void fn_802521D8(Fn8029C9B0Matrix34 matrix, s32 duration, s32 value);

void view_load_screen_texture_matrix(s32 mode) {
    Fn8029C9B0Matrix34 matrix;
    Fn8029C9B0Matrix44 projection;
    f32 horizontal;
    f32 vertical;

    switch (mode) {
    case 0:
        break;
    case 1:
        fn_80238B2C(matrix_stack_top, matrix);

        horizontal = lbl_8034D2FC * projection_state[10];
        vertical = lbl_8034D2FC * projection_state[11];
        fn_8023930C(projection, vertical, -vertical,
                    -horizontal, horizontal,
                    view_frustum[1], view_frustum[0]);

        fn_80238B60(projection, matrix, matrix);
        fn_80238B60(screen_texture_base_matrix, matrix, matrix);
        fn_802521D8(matrix, 30, 1);
        break;
    }
}
