typedef signed int s32;
typedef float f32;

typedef struct Vec3f802226A8 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f802226A8;

typedef struct ShapeHeader802226A8 {
    s32 kind_00;
} ShapeHeader802226A8;

typedef struct BoxShape802226A8 {
    s32 kind_00;
    Vec3f802226A8 points_04[8];
    Vec3f802226A8 world_points_64[8];
} BoxShape802226A8;

typedef struct SphereShape802226A8 {
    s32 kind_00;
    Vec3f802226A8 center_04;
    f32 radius_10;
    Vec3f802226A8 world_center_14;
    f32 world_radius_20;
} SphereShape802226A8;

typedef struct CapsuleShape802226A8 {
    s32 kind_00;
    Vec3f802226A8 start_04;
    Vec3f802226A8 end_10;
    f32 radius_1C;
    Vec3f802226A8 world_start_20;
    Vec3f802226A8 world_end_2C;
    f32 world_radius_38;
} CapsuleShape802226A8;

extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_transform_point(void *matrix, Vec3f802226A8 *input, Vec3f802226A8 *output);

void *collision_shape_to_world(void *matrix, Vec3f802226A8 *scale, void *shape)
{
    switch (((ShapeHeader802226A8 *)shape)->kind_00) {
    case 0: {
        BoxShape802226A8 *box = (BoxShape802226A8 *)shape;

        if (scale != 0) {
            render_matrix_scale(matrix, scale->x, scale->y, scale->z);
        }
        render_matrix_transform_point(matrix, &box->points_04[0], &box->world_points_64[0]);
        render_matrix_transform_point(matrix, &box->points_04[1], &box->world_points_64[1]);
        render_matrix_transform_point(matrix, &box->points_04[2], &box->world_points_64[2]);
        render_matrix_transform_point(matrix, &box->points_04[3], &box->world_points_64[3]);
        render_matrix_transform_point(matrix, &box->points_04[4], &box->world_points_64[4]);
        render_matrix_transform_point(matrix, &box->points_04[5], &box->world_points_64[5]);
        render_matrix_transform_point(matrix, &box->points_04[6], &box->world_points_64[6]);
        render_matrix_transform_point(matrix, &box->points_04[7], &box->world_points_64[7]);
        shape = box + 1;
        break;
    }
    case 1: {
        SphereShape802226A8 *sphere = (SphereShape802226A8 *)shape;
        f32 factor;

        render_matrix_transform_point(matrix, &sphere->center_04, &sphere->world_center_14);
        if (scale != 0) {
            factor = scale->x;
            if (factor < scale->y) {
                factor = scale->y;
            }
            if (factor < scale->z) {
                factor = scale->z;
            }
        } else {
            factor = 1.0f;
        }
        sphere->world_radius_20 = sphere->radius_10 * factor;
        shape = sphere + 1;
        break;
    }
    case 2: {
        CapsuleShape802226A8 *capsule = (CapsuleShape802226A8 *)shape;

        render_matrix_transform_point(matrix, &capsule->start_04, &capsule->world_start_20);
        render_matrix_transform_point(matrix, &capsule->end_10, &capsule->world_end_2C);
        capsule->world_radius_38 = capsule->radius_1C;
        shape = capsule + 1;
        break;
    }
    }
    return shape;
}
