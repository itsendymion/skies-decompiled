typedef float f32;

typedef struct GeometryPointLineDistanceVec {
    f32 x;
    f32 y;
    f32 z;
} GeometryPointLineDistanceVec;

typedef struct GeometryPointLineDistanceLine {
    GeometryPointLineDistanceVec origin;
    GeometryPointLineDistanceVec direction;
} GeometryPointLineDistanceLine;

#include "msl_sqrtf.h"

static inline f32 length_squared(f32 x, f32 y, f32 z)
{
    f32 xx = x * x;
    f32 yy = y * y;
    f32 zz = z * z;

    return xx + yy + zz;
}

#pragma fp_contract on
f32 geometry_point_line_distance(const GeometryPointLineDistanceVec *point, const GeometryPointLineDistanceLine *line, GeometryPointLineDistanceVec *out)
{
    f32 t;
    f32 distance;
    f32 dy;
    f32 dx;
    f32 dz;
    f32 ox;
    f32 oy;
    f32 py;
    f32 px;
    f32 oz;
    f32 pz;

    px = point->x;
    py = point->y;
    pz = point->z;
    ox = line->origin.x;
    oy = line->origin.y;
    oz = line->origin.z;
    t = (line->direction.x * (px - ox) + line->direction.y * (py - oy) + line->direction.z * (pz - oz)) /
        (line->direction.x * line->direction.x + line->direction.y * line->direction.y +
         line->direction.z * line->direction.z);
    if (out != 0) {
        out->x = line->direction.x * t + ox;
        out->y = line->direction.y * t + line->origin.y;
        out->z = line->direction.z * t + line->origin.z;
        dx = point->x - out->x;
        dy = point->y - out->y;
        dz = point->z - out->z;
        distance = length_squared(dx, dy, dz);
    } else {
        dz = pz - (line->direction.z * t + oz);
        dx = px - (line->direction.x * t + ox);
        dy = py - (line->direction.y * t + oy);
        distance = length_squared(dx, dy, dz);
    }
    if (distance < 0.025f) {
        return 0.0f;
    }
    return sqrtf(distance);
}
#pragma fp_contract reset
