typedef float f32;
typedef unsigned int u32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Line {
    Vec3 point;
    Vec3 direction;
} Line;

#include "msl_sqrtf.h"

extern int geometry_directions_parallel(const f32 *a, const f32 *b);
extern f32 geometry_point_line_distance(const Vec3 *point, const Line *line, Vec3 *closest);
extern f32 geometry_planes_meeting_line(const Line *first_plane, const Line *second_plane, Line *intersection);
extern f32 geometry_points_distance(Vec3 *first, Vec3 *second);
extern void *block_copy_words(void *dst, const void *src, u32 count);

#pragma fp_contract on

static inline void normalize(Vec3 *v)
{
    f32 x2 = v->x * v->x;
    f32 y2 = v->y * v->y;
    f32 z2 = v->z * v->z;
    f32 length = sqrtf(x2 + y2 + z2);
    f32 scale = 1.0f / length;

    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Parameter t at which `first` meets the in-plane `intersection` line: solves
   first->point + t * first->direction = intersection->point + s * intersection->direction
   by Cramer's rule in the first coordinate plane (xy, then yz, then xz) whose
   determinant is not degenerate. */
static inline f32 intersection_parameter(const Line *first, const Line *intersection)
{
    f32 negative_z;
    f32 direction_x;
    f32 negative_y;
    f32 negative_x;
    f32 determinant;

    negative_y = -intersection->direction.y;
    negative_x = -intersection->direction.x;
    direction_x = first->direction.x;
    determinant = direction_x * negative_y - first->direction.y * negative_x;
    if ((f32)__fabs(determinant) > 0.025f) {
        return (negative_y * (intersection->point.x - first->point.x) -
                negative_x * (intersection->point.y - first->point.y)) / determinant;
    }
    negative_z = -intersection->direction.z;
    determinant = first->direction.y * negative_z - first->direction.z * negative_y;
    if ((f32)__fabs(determinant) > 0.025f) {
        return (negative_z * (intersection->point.y - first->point.y) -
                negative_y * (intersection->point.z - first->point.z)) / determinant;
    }
    determinant = direction_x * negative_z - first->direction.z * negative_x;
    return (negative_z * (intersection->point.x - first->point.x) -
            negative_x * (intersection->point.z - first->point.z)) / determinant;
}

#pragma optimization_level 3
f32 geometry_closest_points_of_lines(const Line *first, const Line *second, Vec3 *out_first, Vec3 *out_second)
{
    Line first_plane;
    Line second_plane;
    Line intersection;
    Vec3 parallel_point;
    Vec3 first_point;
    Vec3 second_point;
    f32 parameter;
    f32 distance;

    if (geometry_directions_parallel((const f32 *)first, (const f32 *)second)) {
        if (out_first) {
            out_first->x = first->point.x;
            out_first->y = first->point.y;
            out_first->z = first->point.z;
        }
        parallel_point.x = first->point.x;
        parallel_point.y = first->point.y;
        parallel_point.z = first->point.z;
        return geometry_point_line_distance(&parallel_point, second, out_second);
    }

    first_plane.point.x = first->point.x;
    first_plane.point.y = first->point.y;
    first_plane.point.z = first->point.z;
    first_plane.direction.x = first->direction.y * second->direction.z - first->direction.z * second->direction.y;
    first_plane.direction.y = first->direction.z * second->direction.x - first->direction.x * second->direction.z;
    first_plane.direction.z = first->direction.x * second->direction.y - first->direction.y * second->direction.x;
    normalize(&first_plane.direction);

    second_plane.point.x = second->point.x;
    second_plane.point.y = second->point.y;
    second_plane.point.z = second->point.z;
    second_plane.direction.x =
        first_plane.direction.y * second->direction.z - first_plane.direction.z * second->direction.y;
    second_plane.direction.y =
        first_plane.direction.z * second->direction.x - first_plane.direction.x * second->direction.z;
    second_plane.direction.z =
        first_plane.direction.x * second->direction.y - first_plane.direction.y * second->direction.x;
    normalize(&second_plane.direction);

    geometry_planes_meeting_line(&first_plane, &second_plane, &intersection);
    parameter = intersection_parameter(first, &intersection);
    first_point.x = first->direction.x * parameter + first->point.x;
    first_point.y = first->direction.y * parameter + first->point.y;
    first_point.z = first->direction.z * parameter + first->point.z;
    geometry_point_line_distance(&first_point, second, &second_point);
    distance = geometry_points_distance(&first_point, &second_point);
    if (out_first && out_second) {
        block_copy_words(out_first, &first_point, 3);
        block_copy_words(out_second, &second_point, 3);
    }
    return distance;
}
#pragma optimization_level reset

#pragma fp_contract reset
