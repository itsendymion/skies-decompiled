typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Segment {
    Vec3 start;
    Vec3 end;
} Segment;

typedef struct Ray {
    Vec3 point;
    Vec3 normal;
} Ray;


extern void matrix_transform_point(Vec3 *destination, const Vec3 *source, s32 transform);
extern f32 vector_normalise(Vec3 *vec);
extern f32 geometry_parallel_planes_distance(const Ray *first, const Ray *second, Vec3 *out);

#pragma fp_contract on
s32 camera_probe_wall_crossing(Vec3 *out, const Segment *segment, const Vec3 *reference,
                const Segment *wall)
{
    s32 hit = 0;
    Ray probe;
    Ray edge;
    Vec3 point;
    f32 x_term;
    f32 z_term;

    if (reference != 0) {
        probe.normal.x = segment->start.x - reference->x;
        probe.normal.y = 0.0f;
        probe.normal.z = segment->start.z - reference->z;
    } else {
        probe.normal.x = segment->start.x - segment->end.x;
        probe.normal.y = 0.0f;
        probe.normal.z = segment->start.z - segment->end.z;
    }

    probe.point.x = segment->start.x;
    probe.point.y = segment->start.y;
    probe.point.z = segment->start.z;
    matrix_transform_point(&probe.normal, &probe.normal, 0x4000);

    point.x = wall->start.x - probe.point.x;
    point.y = 0.0f;
    point.z = wall->start.z - probe.point.z;
    if (0.0f > point.x * probe.normal.x + point.z * probe.normal.z) {
        probe.normal.x = -probe.normal.x;
        probe.normal.z = -probe.normal.z;
    }

    vector_normalise(&probe.normal);
    probe.point.x = 4.0f * probe.normal.x + probe.point.x;
    probe.point.z = 4.0f * probe.normal.z + probe.point.z;

    edge.normal.x = wall->start.x - wall->end.x;
    edge.normal.y = wall->start.y - wall->end.y;
    edge.normal.z = wall->start.z - wall->end.z;
    edge.point.x = wall->end.x;
    edge.point.y = wall->end.y;
    edge.point.z = wall->end.z;

    if (geometry_parallel_planes_distance(&edge, &probe, &point) == 0.0f) {
        x_term = (wall->start.x - point.x) * (edge.point.x - point.x);
        z_term = (wall->start.z - point.z) * (edge.point.z - point.z);
        if (0.0f >= x_term + z_term) {
            out->x = point.x;
            hit = 1;
            out->y = point.y;
            out->z = point.z;
        }
    }

    return hit;
}
#pragma fp_contract reset
