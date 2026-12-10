typedef signed int s32;
typedef float f32;

typedef struct Vec3f80223628 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f80223628;

typedef struct Transform80223628 {
    unsigned char pad_00[0x1C];
    Vec3f80223628 *translation_1C;
    Vec3f80223628 *scale_20;
    s32 *rotation_24;
    Vec3f80223628 *translation2_28;
    s32 *rotation2_2C;
    Vec3f80223628 translation_30;
    Vec3f80223628 scale_3C;
    s32 rotation_48[3];
    Vec3f80223628 translation2_54;
    s32 rotation2_60[3];
} Transform80223628;

extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_yxz(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern s32 render_matrix_invert(void *matrix);
extern void render_matrix_transform_point(void *matrix, Vec3f80223628 *input,
                        Vec3f80223628 *output);

void resource_carry_point_two(Vec3f80223628 *destination,
                 Vec3f80223628 *source,
                 Transform80223628 *transform)
{
    Vec3f80223628 transformed;
    unsigned char matrix[0x40];

    render_matrix_set_identity(matrix);
    render_matrix_translate(matrix, transform->translation_30.x,
                transform->translation_30.y, transform->translation_30.z);
    render_matrix_rotate_yxz(matrix, transform->rotation_48[0],
                transform->rotation_48[1], transform->rotation_48[2]);
    render_matrix_scale(matrix, transform->scale_3C.x,
                transform->scale_3C.y, transform->scale_3C.z);
    render_matrix_translate(matrix, transform->translation2_54.x,
                transform->translation2_54.y,
                transform->translation2_54.z);
    render_matrix_rotate_yxz(matrix, transform->rotation2_60[0],
                transform->rotation2_60[1], transform->rotation2_60[2]);
    render_matrix_invert(matrix);
    render_matrix_transform_point(matrix, source, &transformed);

    render_matrix_set_identity(matrix);
    render_matrix_translate(matrix, transform->translation_1C->x,
                transform->translation_1C->y,
                transform->translation_1C->z);
    render_matrix_rotate_yxz(matrix, transform->rotation_24[0],
                transform->rotation_24[1], transform->rotation_24[2]);
    render_matrix_scale(matrix, transform->scale_20->x,
                transform->scale_20->y, transform->scale_20->z);
    render_matrix_translate(matrix, transform->translation2_28->x,
                transform->translation2_28->y,
                transform->translation2_28->z);
    render_matrix_rotate_yxz(matrix, transform->rotation2_2C[0],
                transform->rotation2_2C[1], transform->rotation2_2C[2]);
    render_matrix_transform_point(matrix, &transformed, destination);
}
