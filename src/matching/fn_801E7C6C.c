typedef float f32;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

extern Vec3f motion_node_origin;

extern u32 motion_sample_first_node(void *anim, f32 frame, Vec3f *arg2, Vec3i *arg3,
                       Vec3f *arg4);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, Vec3f *in, Vec3f *out);

void motion_first_node_difference(Vec3f *out, f32 first_frame, void *anim, f32 second_frame)
{
    u8 matrix[0x3C];
    Vec3f first_transformed;
    Vec3f second_transformed;
    Vec3f translation;
    Vec3i rotation;
    Vec3f extra;
    u16 flags;

    flags = (u16)motion_sample_first_node(anim, second_frame, &translation, &rotation, &extra);

    render_matrix_set_identity(matrix);
    if (flags & 1U) {
        render_matrix_translate(matrix, translation.x, translation.y, translation.z);
    }
    if (flags & 2U) {
        render_matrix_rotate_zyx(matrix, rotation.x, rotation.y, rotation.z);
    }
    if (flags & 4U) {
        render_matrix_translate(matrix, extra.x, extra.y, extra.z);
    }
    render_matrix_transform_point(matrix, &motion_node_origin, &first_transformed);

    motion_sample_first_node(anim, first_frame, &translation, &rotation, &extra);

    render_matrix_set_identity(matrix);
    if (flags & 1U) {
        render_matrix_translate(matrix, translation.x, translation.y, translation.z);
    }
    if (flags & 2U) {
        render_matrix_rotate_zyx(matrix, rotation.x, rotation.y, rotation.z);
    }
    if (flags & 4U) {
        render_matrix_translate(matrix, extra.x, extra.y, extra.z);
    }
    render_matrix_transform_point(matrix, &motion_node_origin, &second_transformed);

    out->x = second_transformed.x - first_transformed.x;
    out->y = second_transformed.y - first_transformed.y;
    out->z = second_transformed.z - first_transformed.z;
}
