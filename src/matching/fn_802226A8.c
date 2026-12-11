typedef signed int s32;
typedef float f32;

typedef struct CollisionShapeToWorldVec3f {
    f32 x;
    f32 y;
    f32 z;
} CollisionShapeToWorldVec3f;

typedef struct CollisionShapeToWorldShapeHeader {
    s32 kind_00;
} CollisionShapeToWorldShapeHeader;

typedef struct CollisionShapeToWorldBoxShape {
    s32 kind_00;
    CollisionShapeToWorldVec3f points_04[8];
    CollisionShapeToWorldVec3f world_points_64[8];
} CollisionShapeToWorldBoxShape;

typedef struct CollisionShapeToWorldSphereShape {
    s32 kind_00;
    CollisionShapeToWorldVec3f center_04;
    f32 radius_10;
    CollisionShapeToWorldVec3f world_center_14;
    f32 world_radius_20;
} CollisionShapeToWorldSphereShape;

typedef struct CollisionShapeToWorldCapsuleShape {
    s32 kind_00;
    CollisionShapeToWorldVec3f start_04;
    CollisionShapeToWorldVec3f end_10;
    f32 radius_1C;
    CollisionShapeToWorldVec3f world_start_20;
    CollisionShapeToWorldVec3f world_end_2C;
    f32 world_radius_38;
} CollisionShapeToWorldCapsuleShape;

extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_transform_point(void *matrix, CollisionShapeToWorldVec3f *input, CollisionShapeToWorldVec3f *output);

void *collision_shape_to_world(void *matrix, CollisionShapeToWorldVec3f *scale, void *shape)
{
    switch (((CollisionShapeToWorldShapeHeader *)shape)->kind_00) {
    case 0: {
        CollisionShapeToWorldBoxShape *box = (CollisionShapeToWorldBoxShape *)shape;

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
        CollisionShapeToWorldSphereShape *sphere = (CollisionShapeToWorldSphereShape *)shape;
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
        CollisionShapeToWorldCapsuleShape *capsule = (CollisionShapeToWorldCapsuleShape *)shape;

        render_matrix_transform_point(matrix, &capsule->start_04, &capsule->world_start_20);
        render_matrix_transform_point(matrix, &capsule->end_10, &capsule->world_end_2C);
        capsule->world_radius_38 = capsule->radius_1C;
        shape = capsule + 1;
        break;
    }
    }
    return shape;
}
