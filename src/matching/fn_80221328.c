typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Capsule {
    Vec3f endpoint_a;
    Vec3f endpoint_b;
    f32 radius;
} Capsule;

typedef struct Segment {
    Vec3f endpoint_b;
    Vec3f delta;
} Segment;

extern f32 geometry_point_line_distance(Vec3f *point, Segment *segment, Vec3f *closest);
extern void geometry_closest_points_of_lines(Segment *left, Segment *right,
                        Vec3f *left_closest, Vec3f *right_closest);
extern f32 vector_normalise(Vec3f *vector);

#define SET_POINT_PROJECTS_INSIDE(result, point, capsule, distance, radius_sum) \
    do { \
        if ((distance) <= (radius_sum)) { \
            Vec3f endpoint_b_delta; \
            Vec3f endpoint_a_delta; \
            endpoint_a_delta.x = (capsule)->endpoint_a.x - (point)->x; \
            endpoint_b_delta.x = (capsule)->endpoint_b.x - (point)->x; \
            endpoint_a_delta.y = (capsule)->endpoint_a.y - (point)->y; \
            endpoint_a_delta.z = (capsule)->endpoint_a.z - (point)->z; \
            endpoint_b_delta.y = (capsule)->endpoint_b.y - (point)->y; \
            endpoint_b_delta.z = (capsule)->endpoint_b.z - (point)->z; \
            if (0.0f >= endpoint_a_delta.x * endpoint_b_delta.x && \
                0.0f >= endpoint_a_delta.y * endpoint_b_delta.y && \
                0.0f >= endpoint_a_delta.z * endpoint_b_delta.z) { \
                (result) = 1; \
            } else { \
                (result) = 0; \
            } \
        } else { \
            (result) = 0; \
        } \
    } while (0)

void volume_push_capsule_from_capsule(Vec3f *out, Capsule *left, Capsule *right)
{
    Segment segments[2];
    Vec3f closest[4];
    Vec3f selected;
    Vec3f delta;
    f32 left_distance_a;
    f32 left_distance_b;
    f32 right_distance_a;
    f32 right_distance_b;
    f32 radius_sum;
    s32 inside_a;
    s32 inside_b;
    s32 choice;

    segments[0].delta.x = left->endpoint_a.x - left->endpoint_b.x;
    segments[0].delta.y = left->endpoint_a.y - left->endpoint_b.y;
    segments[0].delta.z = left->endpoint_a.z - left->endpoint_b.z;
    segments[0].endpoint_b.x = left->endpoint_b.x;
    segments[0].endpoint_b.y = left->endpoint_b.y;
    segments[0].endpoint_b.z = left->endpoint_b.z;

    segments[1].delta.x = right->endpoint_a.x - right->endpoint_b.x;
    segments[1].delta.y = right->endpoint_a.y - right->endpoint_b.y;
    segments[1].delta.z = right->endpoint_a.z - right->endpoint_b.z;
    segments[1].endpoint_b.x = right->endpoint_b.x;
    segments[1].endpoint_b.y = right->endpoint_b.y;
    segments[1].endpoint_b.z = right->endpoint_b.z;

    left_distance_a =
        geometry_point_line_distance(&left->endpoint_a, &segments[1], &closest[0]);
    left_distance_b =
        geometry_point_line_distance(&left->endpoint_b, &segments[1], &closest[1]);
    radius_sum = left->radius + right->radius;

    SET_POINT_PROJECTS_INSIDE(inside_a, &closest[0], right,
                              left_distance_a, radius_sum);
    SET_POINT_PROJECTS_INSIDE(inside_b, &closest[1], right,
                              left_distance_b, radius_sum);
    if (inside_a != 0 || inside_b != 0) {
        if (inside_a != 0 && inside_b != 0) {
            if (left_distance_a > left_distance_b) {
                selected = left->endpoint_b;
                choice = 1;
            } else {
                selected = left->endpoint_a;
                choice = 0;
            }
        } else if (inside_a != 0) {
            selected = left->endpoint_a;
            choice = 0;
        } else {
            selected = left->endpoint_b;
            choice = 1;
        }
        delta.x = selected.x - closest[choice].x;
        delta.y = selected.y - closest[choice].y;
        delta.z = selected.z - closest[choice].z;
        if (delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f) {
            out->z = 0.0f;
            out->y = 0.0f;
            out->x = 0.0f;
        } else {
            vector_normalise(&delta);
            radius_sum += 0.1f;
            delta.x *= radius_sum;
            delta.y *= radius_sum;
            delta.z *= radius_sum;
            out->x = closest[choice].x + delta.x - selected.x;
            out->y = closest[choice].y + delta.y - selected.y;
            out->z = closest[choice].z + delta.z - selected.z;
        }
        return;
    }

    right_distance_a =
        geometry_point_line_distance(&right->endpoint_a, &segments[0], &closest[2]);
    right_distance_b =
        geometry_point_line_distance(&right->endpoint_b, &segments[0], &closest[3]);
    SET_POINT_PROJECTS_INSIDE(inside_a, &closest[2], left,
                              right_distance_a, radius_sum);
    SET_POINT_PROJECTS_INSIDE(inside_b, &closest[3], left,
                              right_distance_b, radius_sum);
    if (inside_a != 0 || inside_b != 0) {
        if (inside_a != 0 && inside_b != 0) {
            if (right_distance_a > right_distance_b) {
                selected = right->endpoint_b;
                choice = 3;
            } else {
                selected = right->endpoint_a;
                choice = 2;
            }
        } else if (inside_a != 0) {
            selected = right->endpoint_a;
            choice = 2;
        } else {
            selected = right->endpoint_b;
            choice = 3;
        }
        delta.x = closest[choice].x - selected.x;
        delta.y = closest[choice].y - selected.y;
        delta.z = closest[choice].z - selected.z;
        if (delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f) {
            out->z = 0.0f;
            out->y = 0.0f;
            out->x = 0.0f;
        } else {
            vector_normalise(&delta);
            radius_sum += 0.1f;
            delta.x *= radius_sum;
            delta.y *= radius_sum;
            delta.z *= radius_sum;
            out->x = selected.x + delta.x - closest[choice].x;
            out->y = selected.y + delta.y - closest[choice].y;
            out->z = selected.z + delta.z - closest[choice].z;
        }
        return;
    }

    geometry_closest_points_of_lines(&segments[0], &segments[1],
                &closest[0], &closest[1]);
    geometry_point_line_distance(&closest[0], &segments[1], &selected);
    delta.x = closest[0].x - selected.x;
    delta.y = closest[0].y - selected.y;
    delta.z = closest[0].z - selected.z;
    if (delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f) {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
        return;
    }
    vector_normalise(&delta);
    radius_sum += 0.1f;
    delta.x *= radius_sum;
    delta.y *= radius_sum;
    delta.z *= radius_sum;
    out->x = selected.x + delta.x - closest[0].x;
    out->y = selected.y + delta.y - closest[0].y;
    out->z = selected.z + delta.z - closest[0].z;
}
