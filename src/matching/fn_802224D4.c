typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct CollisionShapeTestSphereVec3f {
    f32 x;
    f32 y;
    f32 z;
} CollisionShapeTestSphereVec3f;

typedef struct CollisionShapeTestSphereShapeHeader {
    s32 kind_00;
} CollisionShapeTestSphereShapeHeader;

typedef struct CollisionShapeTestSphereBoxShape {
    s32 kind_00;
    CollisionShapeTestSphereVec3f points_04[8];
    CollisionShapeTestSphereVec3f world_points_64[8];
} CollisionShapeTestSphereBoxShape;

typedef struct CollisionShapeTestSphereSphereShape {
    s32 kind_00;
    CollisionShapeTestSphereVec3f center_04;
    f32 radius_10;
    CollisionShapeTestSphereVec3f world_center_14;
    f32 world_radius_20;
} CollisionShapeTestSphereSphereShape;

typedef struct CollisionShapeTestSphereCapsuleShape {
    s32 kind_00;
    CollisionShapeTestSphereVec3f start_04;
    CollisionShapeTestSphereVec3f end_10;
    f32 radius_1C;
    CollisionShapeTestSphereVec3f world_start_20;
    CollisionShapeTestSphereVec3f world_end_2C;
    f32 world_radius_38;
} CollisionShapeTestSphereCapsuleShape;

extern u8 collision_match_context[];

extern s32 geometry_box_sphere_intersect(CollisionShapeTestSphereVec3f *points, void *target);
extern s32 geometry_spheres_intersect(void *target, CollisionShapeTestSphereVec3f *sphere);
extern s32 geometry_sphere_capsule_intersect(void *target, CollisionShapeTestSphereVec3f *capsule);

void *collision_shape_test_sphere(void *target, void *shape)
{
    switch (((CollisionShapeTestSphereShapeHeader *)shape)->kind_00) {
    case 0: {
        CollisionShapeTestSphereBoxShape *box = (CollisionShapeTestSphereBoxShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 0;
        if (geometry_box_sphere_intersect(box->world_points_64, target) != 0) {
            shape = 0;
        } else {
            shape = box + 1;
        }
        break;
    }
    case 1: {
        CollisionShapeTestSphereSphereShape *sphere = (CollisionShapeTestSphereSphereShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 1;
        if (geometry_spheres_intersect(target, &sphere->world_center_14) != 0) {
            shape = 0;
        } else {
            shape = sphere + 1;
        }
        break;
    }
    case 2: {
        CollisionShapeTestSphereCapsuleShape *capsule = (CollisionShapeTestSphereCapsuleShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 2;
        if (geometry_sphere_capsule_intersect(target, &capsule->world_start_20) != 0) {
            shape = 0;
        } else {
            shape = capsule + 1;
        }
        break;
    }
    }
    return shape;
}
