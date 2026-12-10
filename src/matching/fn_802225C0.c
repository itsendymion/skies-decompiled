typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f802225C0 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f802225C0;

typedef struct ShapeHeader802225C0 {
    s32 kind_00;
} ShapeHeader802225C0;

typedef struct BoxShape802225C0 {
    s32 kind_00;
    Vec3f802225C0 points_04[8];
    Vec3f802225C0 world_points_64[8];
} BoxShape802225C0;

typedef struct SphereShape802225C0 {
    s32 kind_00;
    Vec3f802225C0 center_04;
    f32 radius_10;
    Vec3f802225C0 world_center_14;
    f32 world_radius_20;
} SphereShape802225C0;

typedef struct CapsuleShape802225C0 {
    s32 kind_00;
    Vec3f802225C0 start_04;
    Vec3f802225C0 end_10;
    f32 radius_1C;
    Vec3f802225C0 world_start_20;
    Vec3f802225C0 world_end_2C;
    f32 world_radius_38;
} CapsuleShape802225C0;

extern u8 collision_match_context[];

extern s32 geometry_boxes_intersect(void *target, Vec3f802225C0 *points);
extern s32 geometry_box_sphere_intersect(void *target, Vec3f802225C0 *sphere);
extern s32 geometry_box_capsule_intersect(void *target, Vec3f802225C0 *capsule);

void *collision_shape_test_box(void *target, void *shape)
{
    switch (((ShapeHeader802225C0 *)shape)->kind_00) {
    case 0: {
        BoxShape802225C0 *box = (BoxShape802225C0 *)shape;

        *(s32 *)(collision_match_context + 0x18) = 0;
        if (geometry_boxes_intersect(target, box->world_points_64) != 0) {
            shape = 0;
        } else {
            shape = box + 1;
        }
        break;
    }
    case 1: {
        SphereShape802225C0 *sphere = (SphereShape802225C0 *)shape;

        *(s32 *)(collision_match_context + 0x18) = 1;
        if (geometry_box_sphere_intersect(target, &sphere->world_center_14) != 0) {
            shape = 0;
        } else {
            shape = sphere + 1;
        }
        break;
    }
    case 2: {
        CapsuleShape802225C0 *capsule = (CapsuleShape802225C0 *)shape;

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
