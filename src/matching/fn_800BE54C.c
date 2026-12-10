typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 math_signed_sqrt(double value);

static inline f32 square(f32 v)
{
    return v * v;
}

s32 point_push_from_centre(Vec3f *point, Vec3f *center, s32 planar, f32 distance)
{
    Vec3f delta;
    Vec3f *view = &delta;
    f32 length;
    f32 scale;

    if (planar) {
        delta.x = point->x - center->x;
        delta.z = point->z - center->z;
        if (!view->x && !view->z) {
            return 0;
        }
        length = math_signed_sqrt(view->x * view->x + view->z * view->z);
        scale = (length + distance) / length;
        point->x = view->x * scale + center->x;
        point->z = view->z * scale + center->z;
    } else {
        delta.x = point->x - center->x;
        delta.y = point->y - center->y;
        delta.z = point->z - center->z;
        if (!delta.x && !delta.y && !delta.z) {
            return 0;
        }
        {
            f32 zz = view->z * view->z;

            length = math_signed_sqrt(square(view->x) + square(view->y) + zz);
        }
        scale = 1.0f / length * (length + distance);
        point->z = view->z * scale + center->z;
        point->y = view->y * scale + center->y;
        point->x = view->x * scale + center->x;
        if (!view->x && !view->z) {
            return 0;
        }
    }
    return 1;
}
