typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Sphere {
    Vec3f center;
    f32 radius;
} Sphere;

typedef struct Segment {
    Vec3f start;
    Vec3f end;
    f32 radius;
} Segment;

typedef struct Line {
    Vec3f point;
    Vec3f direction;
} Line;

extern f32 geometry_point_line_distance(Vec3f *point, Line *line, Vec3f *closest);
extern void vector_normalise(Vec3f *vector);

void volume_push_sphere_from_capsule(Vec3f *out, Sphere *sphere, Segment *segment)
{
    Line line;
    Vec3f delta;
    Vec3f end_delta;
    Vec3f closest;
    int outside;
    f32 distance;
    f32 start_distance;
    f32 end_distance;

    line.point.x = segment->end.x;
    line.point.y = segment->end.y;
    line.point.z = segment->end.z;
    line.direction.x = segment->start.x - segment->end.x;
    line.direction.y = segment->start.y - segment->end.y;
    line.direction.z = segment->start.z - segment->end.z;
    geometry_point_line_distance(&sphere->center, &line, &closest);

    delta.x = segment->start.x - closest.x;
    delta.y = segment->start.y - closest.y;
    delta.z = segment->start.z - closest.z;
    end_delta.y = segment->end.y - closest.y;
    end_delta.x = segment->end.x - closest.x;
    end_delta.z = segment->end.z - closest.z;
    outside = 0;
    if (0.0f >= delta.y * end_delta.y &&
        0.0f >= delta.x * end_delta.x &&
        0.0f >= delta.z * end_delta.z) {
        outside = 1;
    }
    if (outside == 0) {
        start_distance = delta.z * delta.z +
                         (delta.y * delta.y + delta.x * delta.x);
        end_distance = end_delta.z * end_delta.z +
                       (end_delta.x * end_delta.x +
                        end_delta.y * end_delta.y);
        if (start_distance > end_distance) {
            closest = segment->end;
        } else {
            closest = segment->start;
        }
    }

    delta.x = sphere->center.x - closest.x;
    delta.y = sphere->center.y - closest.y;
    delta.z = sphere->center.z - closest.z;
    if (delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f) {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
    } else {
        vector_normalise(&delta);
        distance = sphere->radius + segment->radius + 0.1f;
        delta.x *= distance;
        delta.y *= distance;
        delta.z *= distance;
        out->x = closest.x + delta.x - sphere->center.x;
        out->y = closest.y + delta.y - sphere->center.y;
        out->z = closest.z + delta.z - sphere->center.z;
    }
}
