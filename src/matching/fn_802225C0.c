typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct CollisionShapeTestBoxVec3f {
    f32 x;
    f32 y;
    f32 z;
} CollisionShapeTestBoxVec3f;

typedef struct CollisionShapeTestBoxShapeHeader {
    s32 kind_00;
} CollisionShapeTestBoxShapeHeader;

typedef struct CollisionShapeTestBoxBoxShape {
    s32 kind_00;
    CollisionShapeTestBoxVec3f points_04[8];
    CollisionShapeTestBoxVec3f world_points_64[8];
} CollisionShapeTestBoxBoxShape;

typedef struct CollisionShapeTestBoxSphereShape {
    s32 kind_00;
    CollisionShapeTestBoxVec3f center_04;
    f32 radius_10;
    CollisionShapeTestBoxVec3f world_center_14;
    f32 world_radius_20;
} CollisionShapeTestBoxSphereShape;

typedef struct CollisionShapeTestBoxCapsuleShape {
    s32 kind_00;
    CollisionShapeTestBoxVec3f start_04;
    CollisionShapeTestBoxVec3f end_10;
    f32 radius_1C;
    CollisionShapeTestBoxVec3f world_start_20;
    CollisionShapeTestBoxVec3f world_end_2C;
    f32 world_radius_38;
} CollisionShapeTestBoxCapsuleShape;

extern u8 collision_match_context[];

extern s32 geometry_boxes_intersect(void *target, CollisionShapeTestBoxVec3f *points);
extern s32 geometry_box_sphere_intersect(void *target, CollisionShapeTestBoxVec3f *sphere);
extern s32 geometry_box_capsule_intersect(void *target, CollisionShapeTestBoxVec3f *capsule);

void *collision_shape_test_box(void *target, void *shape)
{
    switch (((CollisionShapeTestBoxShapeHeader *)shape)->kind_00) {
    case 0: {
        CollisionShapeTestBoxBoxShape *box = (CollisionShapeTestBoxBoxShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 0;
        if (geometry_boxes_intersect(target, box->world_points_64) != 0) {
            shape = 0;
        } else {
            shape = box + 1;
        }
        break;
    }
    case 1: {
        CollisionShapeTestBoxSphereShape *sphere = (CollisionShapeTestBoxSphereShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 1;
        if (geometry_box_sphere_intersect(target, &sphere->world_center_14) != 0) {
            shape = 0;
        } else {
            shape = sphere + 1;
        }
        break;
    }
    case 2: {
        CollisionShapeTestBoxCapsuleShape *capsule = (CollisionShapeTestBoxCapsuleShape *)shape;

        *(s32 *)(collision_match_context + 0x18) = 2;
        if (geometry_box_capsule_intersect(target, &capsule->world_start_20) != 0) {
            shape = 0;
        } else {
            shape = capsule + 1;
        }
        break;
    }
    }
    return shape;
}
