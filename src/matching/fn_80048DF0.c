typedef float f32;
typedef signed int s32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct MatrixTranslateThenRotateConfig {
    s32 unused;
    s32 rotation;
} MatrixTranslateThenRotateConfig;

extern void render_matrix_rotate_y(void *matrix, s32 angle);
extern void render_matrix_translate_by_vector(void *matrix, Vec3f *translation);
extern void render_matrix_set_identity(void *matrix);

void matrix_translate_then_rotate(void *matrix, Vec3f *translation, MatrixTranslateThenRotateConfig *config)
{
    Vec3f translationCopy;

    translationCopy.x = translation->x;
    translationCopy.y = translation->y;
    translationCopy.z = translation->z;

    render_matrix_set_identity(matrix);
    render_matrix_translate_by_vector(matrix, &translationCopy);
    render_matrix_rotate_y(matrix, config->rotation);
}
