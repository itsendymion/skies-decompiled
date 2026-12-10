typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f802223E4 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f802223E4;

typedef struct ShapeHeader802223E4 {
    s32 kind_00;
} ShapeHeader802223E4;

typedef struct BoxShape802223E4 {
    s32 kind_00;
    Vec3f802223E4 points_04[8];
    Vec3f802223E4 world_points_64[8];
} BoxShape802223E4;

typedef struct SphereShape802223E4 {
    s32 kind_00;
    Vec3f802223E4 center_04;
    f32 radius_10;
    Vec3f802223E4 world_center_14;
    f32 world_radius_20;
} SphereShape802223E4;

typedef struct CapsuleShape802223E4 {
    s32 kind_00;
    Vec3f802223E4 start_04;
    Vec3f802223E4 end_10;
    f32 radius_1C;
    Vec3f802223E4 world_start_20;
    Vec3f802223E4 world_end_2C;
    f32 world_radius_38;
} CapsuleShape802223E4;

extern u8 collision_match_context[];

extern s32 geometry_box_capsule_intersect(Vec3f802223E4 *points, void *target);
extern s32 geometry_sphere_capsule_intersect(Vec3f802223E4 *sphere, void *target);
extern s32 geometry_capsules_intersect(void *target, Vec3f802223E4 *capsule);

void *collision_shape_test_capsule(void *target, void *shape)
{
    switch (((ShapeHeader802223E4 *)shape)->kind_00) {
    case 0: {
        BoxShape802223E4 *box = (BoxShape802223E4 *)shape;

        *(s32 *)(collision_match_context + 0x18) = 0;
        if (geometry_box_capsule_intersect(box->world_points_64, target) != 0) {
            shape = 0;
        } else {
            shape = box + 1;
        }
        break;
    }
    case 1: {
        SphereShape802223E4 *sphere = (SphereShape802223E4 *)shape;

        *(s32 *)(collision_match_context + 0x18) = 1;
        if (geometry_sphere_capsule_intersect(&sphere->world_center_14, target) != 0) {
            shape = 0;
        } else {
            shape = sphere + 1;
        }
        break;
    }
    case 2: {
        CapsuleShape802223E4 *capsule = (CapsuleShape802223E4 *)shape;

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
