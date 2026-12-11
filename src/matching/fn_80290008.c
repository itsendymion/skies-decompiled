typedef float f32;

typedef struct GeometryPointsDistanceVector {
    f32 x;
    f32 y;
    f32 z;
} GeometryPointsDistanceVector;

#include "msl_sqrtf.h"
extern const f32 lbl_8034D060;
extern const f32 lbl_8034D064;


f32 geometry_points_distance(GeometryPointsDistanceVector *first, GeometryPointsDistanceVector *second)
{
    f32 dx = first->x - second->x;
    f32 dy = first->y - second->y;
    f32 dz = first->z - second->z;
    f32 dx2 = dx * dx;
    f32 dy2 = dy * dy;
    f32 dz2 = dz * dz;
    f32 squared = dx2 + dy2 + dz2;

    if (squared < lbl_8034D060) {
        return lbl_8034D064;
    }
    return sqrtf(squared);
}
