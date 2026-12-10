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

extern const f32 lbl_8034D040;

extern int geometry_planes_perpendicular(const Plane *first, const Plane *second);
extern f32 geometry_point_plane_distance(const Vec3 *point, const Plane *plane, Vec3 *out);

#pragma fp_contract on
f32 geometry_parallel_planes_distance(const Plane *first, const Plane *second, Vec3 *out)
{
    Vec3 point;
    f32 plane_term;
    f32 point_term;
    f32 vector_term;
    f32 scale;

    if (geometry_planes_perpendicular(first, second)) {
        point.x = first->point.x;
        point.y = first->point.y;
        point.z = first->point.z;
        return geometry_point_plane_distance(&point, second, out);
    }

    if (out != 0) {
        plane_term = -(second->normal.x * second->point.x +
                       second->normal.y * second->point.y +
                       second->normal.z * second->point.z);
        point_term = second->normal.x * first->point.x +
                     second->normal.y * first->point.y +
                     second->normal.z * first->point.z + plane_term;
        vector_term = second->normal.x * first->normal.x +
                      second->normal.y * first->normal.y +
                      second->normal.z * first->normal.z;
        scale = -point_term / vector_term;
        out->x = first->normal.x * scale + first->point.x;
        out->y = first->normal.y * scale + first->point.y;
        out->z = first->normal.z * scale + first->point.z;
    }

    return lbl_8034D040;
}
#pragma fp_contract reset
