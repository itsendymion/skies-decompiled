typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern void battle_vector_copy(Vec3f *src, Vec3f *dst);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_copy(int arg0, void *arg1);
extern void render_matrix_transform_point(int arg0, Vec3f *arg1, Vec3f *arg2);
extern void render_matrix_pop(void);

/*
 * Transform a point by an optional matrix: a null matrix copies the
 * point; otherwise load the matrix as the current matrix and multiply.
 */
void battle_point_transform_optional(Vec3f *arg0, Vec3f *arg1, void *arg2) {
    Vec3f input;
    Vec3f output;

    if (arg2 == 0) {
        battle_vector_copy(arg0, arg1);
    } else {
        input.x = arg0->x;
        input.y = arg0->y;
        input.z = arg0->z;

        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        /* Load arg2 into the current matrix. */
        render_matrix_copy(0, arg2);
        render_matrix_transform_point(0, &input, &output);
        render_matrix_pop();

        arg1->x = output.x;
        arg1->y = output.y;
        arg1->z = output.z;
    }
}
