typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern void direction_to_rotation(Vec3f *arg0, Vec3f *arg1);

void points_to_rotation_checked(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2) {
    Vec3f delta;

    if (arg0 != 0 && arg1 != 0 && arg2 != 0) {
        delta.x = arg1->x - arg0->x;
        delta.y = arg1->y - arg0->y;
        delta.z = arg1->z - arg0->z;
        direction_to_rotation(&delta, arg2);
    }
}
