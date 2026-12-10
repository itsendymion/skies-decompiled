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

extern double __fabs(double);
extern f32 math_signed_reciprocal_sqrt(double value);

/* Distance from a point to a plane given by a point and an unnormalised
   normal. When `out` is non-null it receives the projection of the point
   onto the plane. math_signed_reciprocal_sqrt returns the reciprocal square root of the
   squared normal length. */
f32 geometry_point_plane_distance(const Vec3 *point, const Plane *plane, Vec3 *out)
{
    f32 plane_term;
    f32 distance;
    f32 length;
    f32 scale;
    double magnitude;

    plane_term = -(plane->normal.x * plane->point.x +
                   plane->normal.y * plane->point.y +
                   plane->normal.z * plane->point.z);
    distance = plane_term + (plane->normal.x * point->x +
                             plane->normal.y * point->y +
                             plane->normal.z * point->z);
    length = plane->normal.x * plane->normal.x +
             plane->normal.y * plane->normal.y +
             plane->normal.z * plane->normal.z;
    if (out != 0) {
        scale = -distance / length;
        out->x = plane->normal.x * scale + point->x;
        out->y = plane->normal.y * scale + point->y;
        out->z = plane->normal.z * scale + point->z;
    }
    magnitude = __fabs(distance);
    return (f32)magnitude * math_signed_reciprocal_sqrt(length);
}
