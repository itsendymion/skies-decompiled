typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct CollisionShapeTestCapsuleVec3f {
    f32 x;
    f32 y;
    f32 z;
} CollisionShapeTestCapsuleVec3f;

typedef struct CollisionShapeTestCapsuleShapeHeader {
    s32 kind_00;
} CollisionShapeTestCapsuleShapeHeader;

typedef struct CollisionShapeTestCapsuleBoxShape {
    s32 kind_00;
    CollisionShapeTestCapsuleVec3f points_04[8];
    CollisionShapeTestCapsuleVec3f world_points_64[8];
} CollisionShapeTestCapsuleBoxShape;

typedef struct CollisionShapeTestCapsuleSphereShape {
    s32 kind_00;
    CollisionShapeTestCapsuleVec3f center_04;
    f32 radius_10;
    CollisionShapeTestCapsuleVec3f world_center_14;
    f32 world_radius_20;
} CollisionShapeTestCapsuleSphereShape;

typedef struct CollisionShapeTestCapsuleCapsuleShape {
    s32 kind_00;
    CollisionShapeTestCapsuleVec3f start_04;
    CollisionShapeTestCapsuleVec3f end_10;
    f32 radius_1C;
    CollisionShapeTestCapsuleVec3f world_start_20;
    CollisionShapeTestCapsuleVec3f world_end_2C;
    f32 world_radius_38;
} CollisionShapeTestCapsuleCapsuleShape;

extern u8 collision_match_context[];

extern s32 geometry_box_capsule_intersect(CollisionShapeTestCapsuleVec3f *points, void *target);
extern s32 geometry_sphere_capsule_intersect(CollisionShapeTestCapsuleVec3f *sphere, void *target);
extern s32 geometry_capsules_intersect(void *target, CollisionShapeTestCapsuleVec3f *capsule);

void *collision_shape_test_capsule(void *target, void *shape)
{
    switch (((CollisionShapeTestCapsuleShapeHeader *)shape)->kind_00) {
    case 0: {
        CollisionShapeTestCapsuleBoxShape *box = (CollisionShapeTestCapsuleBoxShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 0;
        if (geometry_box_capsule_intersect(box->world_points_64, target) != 0) {
            shape = 0;
        } else {
            shape = box + 1;
        }
        break;
    }
    case 1: {
        CollisionShapeTestCapsuleSphereShape *sphere = (CollisionShapeTestCapsuleSphereShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 1;
        if (geometry_sphere_capsule_intersect(&sphere->world_center_14, target) != 0) {
            shape = 0;
        } else {
            shape = sphere + 1;
        }
        break;
    }
    case 2: {
        CollisionShapeTestCapsuleCapsuleShape *capsule = (CollisionShapeTestCapsuleCapsuleShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 2;
        if (geometry_capsules_intersect(target, &capsule->world_start_20) != 0) {
            shape = 0;
        } else {
            shape = capsule + 1;
        }
        break;
    }
    }
    return shape;
}
