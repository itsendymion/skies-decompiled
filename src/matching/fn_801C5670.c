typedef float f32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern Vec3f menu_length_vector;

extern void render_matrix_set_identity(void *arg0);
extern void render_matrix_rotate_zyx(void *arg0, u32 arg1, u32 arg2, u32 arg3);
extern void render_matrix_transform_point(void *arg0, Vec3f *arg1, Vec3f *arg2);

/*
 * Rotates the vector (0, 0, length) by the three angle words at arg0 and
 * writes the result to arg1. The length is left in the shared global
 * menu_length_vector.z.
 */
void menu_rotate_length_vector(u32 *arg0, Vec3f *arg1, f32 arg2) {
    u8 matrix[0x3C];
    Vec3f output;
    Vec3f input;
    Vec3f *global;
    u32 word0;
    u32 word1;
    u32 word2;

    if (arg1 != 0 && arg0 != 0) {
        global = &menu_length_vector;
        global->z = arg2;
        word2 = arg0[2];
        word1 = arg0[1];
        word0 = arg0[0];

        /* Always-true guards from an inlined helper. */
        if (global != 0 && &output != 0) {
            render_matrix_set_identity(matrix);
            render_matrix_rotate_zyx(matrix, word0, word1, word2);

            if (matrix != 0) {
                global = &menu_length_vector;
                if (global != 0 && &output != 0) {
                    input.x = global->x;
                    input.y = global->y;
                    input.z = global->z;
                    render_matrix_transform_point(matrix, &input, &output);
                }
            }
        }

        arg1->x = output.x;
        arg1->y = output.y;
        arg1->z = output.z;
    }
}
