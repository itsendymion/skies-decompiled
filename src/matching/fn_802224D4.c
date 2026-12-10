typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f802224D4 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f802224D4;

typedef struct ShapeHeader802224D4 {
    s32 kind_00;
} ShapeHeader802224D4;

typedef struct BoxShape802224D4 {
    s32 kind_00;
    Vec3f802224D4 points_04[8];
    Vec3f802224D4 world_points_64[8];
} BoxShape802224D4;

typedef struct SphereShape802224D4 {
    s32 kind_00;
    Vec3f802224D4 center_04;
    f32 radius_10;
    Vec3f802224D4 world_center_14;
    f32 world_radius_20;
} SphereShape802224D4;

typedef struct CapsuleShape802224D4 {
    s32 kind_00;
    Vec3f802224D4 start_04;
    Vec3f802224D4 end_10;
    f32 radius_1C;
    Vec3f802224D4 world_start_20;
    Vec3f802224D4 world_end_2C;
    f32 world_radius_38;
} CapsuleShape802224D4;

extern u8 collision_match_context[];

extern s32 geometry_box_sphere_intersect(Vec3f802224D4 *points, void *target);
extern s32 geometry_spheres_intersect(void *target, Vec3f802224D4 *sphere);
extern s32 geometry_sphere_capsule_intersect(void *target, Vec3f802224D4 *capsule);

void *collision_shape_test_sphere(void *target, void *shape)
{
    switch (((ShapeHeader802224D4 *)shape)->kind_00) {
    case 0: {
        BoxShape802224D4 *box = (BoxShape802224D4 *)shape;

        *(s32 *)(collision_match_context + 0x18) = 0;
        if (geometry_box_sphere_intersect(box->world_points_64, target) != 0) {
            shape = 0;
        } else {
            shape = box + 1;
        }
        break;
    }
    case 1: {
        SphereShape802224D4 *sphere = (SphereShape802224D4 *)shape;

        *(s32 *)(collision_match_context + 0x18) = 1;
        if (geometry_spheres_intersect(target, &sphere->world_center_14) != 0) {
            shape = 0;
        } else {
            shape = sphere + 1;
        }
        break;
    }
    case 2: {
        CapsuleShape802224D4 *capsule = (CapsuleShape802224D4 *)shape;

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
