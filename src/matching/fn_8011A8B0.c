typedef float f32;

typedef struct Fn8011A8B0Vec {
    f32 x;
    f32 y;
    f32 z;
} Fn8011A8B0Vec;

extern const f32 lbl_80349F08;

#include "msl_sqrtf.h"

f32 points_distance_or_zero(Fn8011A8B0Vec *a, Fn8011A8B0Vec *b)
{
    f32 dx;
    f32 dy;
    f32 dz;
    f32 squared;

    dx = a->x - b->x;
    dy = a->y - b->y;
    dz = a->z - b->z;
    squared = dx * dx + dy * dy + dz * dz;

    if (squared < lbl_80349F08) {
        return 0.0f;
    }
    return sqrtf(squared);
}
