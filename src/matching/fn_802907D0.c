typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Plane {
    Vec3 point;
    Vec3 normal;
} Plane;

#include "msl_sqrtf.h"

extern double __fabs(double value);

/* Returns 1 when the normals of two planes are perpendicular within a
   cosine tolerance of 0.025, else 0. A zero normal gives a NaN ratio and
   therefore 0. */
int geometry_planes_perpendicular(const Plane *first, const Plane *second)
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
    ratio = (f32)__fabs((first->normal.x * second->normal.x +
                         first->normal.y * second->normal.y +
                         first->normal.z * second->normal.z) /
                        (first_length * second_length));
    if (ratio < 0.025f) {
        return 1;
    }
    return 0;
}
