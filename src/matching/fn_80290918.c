typedef float f32;
#include "msl_sqrtf.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Plane {
    Vec3 point;
    Vec3 normal;
} Plane;

#pragma fp_contract on
int geometry_planes_parallel(const Plane *first, const Plane *second)
{
    f32 first_length;
    f32 y;
    f32 ratio;
    f32 x;
    f32 second_length;
    f32 z;

    x = first->normal.x;
    y = first->normal.y;
    z = first->normal.z;
    x *= x;
    y *= y;
    z *= z;
    first_length = sqrtf(x + y + z);
    second_length = sqrtf(second->normal.x * second->normal.x +
                          second->normal.y * second->normal.y +
                          second->normal.z * second->normal.z);
    ratio = __fabs((first->normal.x * second->normal.x +
                    first->normal.y * second->normal.y +
                    first->normal.z * second->normal.z) /
                   (first_length * second_length));
    if (ratio > 0.975f) {
        return 1;
    }
    return 0;
}
#pragma fp_contract reset
