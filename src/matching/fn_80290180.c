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

typedef struct Line {
    Vec3 point;
    Vec3 direction;
} Line;

extern int geometry_planes_parallel(const Plane *first, const Plane *second);
extern f32 geometry_point_plane_distance(const Vec3 *point, const Plane *plane, Vec3 *out);

/* Determinant of the 3x3 matrix with rows (m11 m12 m13), (m21 m22 m23),
   (m31 m32 m33): the first-row cofactor expansion written out term by term
   (positive diagonals first, then the negative ones). */
#define DET3(m11, m12, m13, m21, m22, m23, m31, m32, m33) \
    ((m11) * (m22) * (m33) + (m12) * (m23) * (m31) + (m13) * (m32) * (m21) - \
     (m13) * (m22) * (m31) - (m12) * (m21) * (m33) - (m11) * (m32) * (m23))

#pragma fp_contract on
/* Intersection line of two planes. Parallel planes zero the line and return
   the distance from the first plane's point to the second plane; otherwise
   the line direction is the cross product of the normals and its point
   solves the system {first, second, direction} . p = {d1, d2, d3} by
   Cramer's rule (the direction row pins the point closest to the second
   plane's reference point). Returns 0 when a line was produced. */
f32 geometry_planes_meeting_line(const Plane *first, const Plane *second, Line *out)
{
    Vec3 point;
    f32 first_term;
    f32 second_term;
    f32 line_term;
    f32 determinant;
    f32 inverse;
    f32 numerator_x;
    f32 numerator_y;
    f32 numerator_z;

    if (geometry_planes_parallel(first, second)) {
        point.x = first->point.x;
        point.y = first->point.y;
        point.z = first->point.z;
        if (out) {
            out->point.x = 0.0f;
            out->point.y = 0.0f;
            out->point.z = 0.0f;
            out->direction.x = 0.0f;
            out->direction.y = 0.0f;
            out->direction.z = 0.0f;
        }
        return geometry_point_plane_distance(&point, second, 0);
    }
    if (out) {
        out->direction.x = first->normal.y * second->normal.z - second->normal.y * first->normal.z;
        out->direction.y = first->normal.z * second->normal.x - second->normal.z * first->normal.x;
        out->direction.z = first->normal.x * second->normal.y - second->normal.x * first->normal.y;

        first_term = first->normal.x * first->point.x + first->normal.y * first->point.y +
                     first->normal.z * first->point.z;
        second_term = second->normal.x * second->point.x + second->normal.y * second->point.y +
                      second->normal.z * second->point.z;
        line_term = out->direction.x * second->point.x + out->direction.y * second->point.y +
                    out->direction.z * second->point.z;

        determinant = DET3(first->normal.x, first->normal.y, first->normal.z,
                           second->normal.x, second->normal.y, second->normal.z,
                           out->direction.x, out->direction.y, out->direction.z);
        inverse = 1.0f / determinant;
        numerator_x = DET3(first_term, first->normal.y, first->normal.z,
                           second_term, second->normal.y, second->normal.z,
                           line_term, out->direction.y, out->direction.z);
        numerator_y = DET3(first->normal.x, first_term, first->normal.z,
                           second->normal.x, second_term, second->normal.z,
                           out->direction.x, line_term, out->direction.z);
        numerator_z = DET3(first->normal.x, first->normal.y, first_term,
                           second->normal.x, second->normal.y, second_term,
                           out->direction.x, out->direction.y, line_term);
        out->point.x = numerator_x * inverse;
        out->point.y = numerator_y * inverse;
        out->point.z = numerator_z * inverse;
    }
    return 0.0f;
}
#pragma fp_contract reset
