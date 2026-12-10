#pragma fp_contract on
typedef signed int s32;
typedef float f32;

/* Matching-only pool ownership: preserve the preceding shared retail epsilon
 * so the compiler's eight-byte-aligned pool places zero at 0x8034BDB4.
 * This epsilon is not used by this function. */
__declspec(section ".sdata2") const f32 lbl_8034BDB0 = -0.001f;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Line {
    Vec3 start;
    Vec3 delta;
} Line;

extern f32 geometry_closest_points_of_lines(Line *line, Line *edge, Vec3 *point, Vec3 *unused);

int triangle_move_crossed_edge(Vec3 *result, Vec3 *start, Vec3 *end, Vec3 points[3])
{
    Line line;
    Line edge;
    Vec3 candidate;
    Vec3 unused;
    f32 min_x;
    f32 min_z;
    f32 max_x;
    f32 max_z;
    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;
    f32 current_x;
    f32 current_z;
    f32 candidate_x;
    f32 candidate_z;
    f32 dx;
    s32 status;

    status = -1;
    dx = end->x - start->x;
    line.delta.y = 0.0f;
    line.delta.x = dx;
    edge.delta.y = 0.0f;
    line.delta.z = end->z - start->z;
    line.start.x = start->x;
    line.start.y = start->y;
    edge.start.y = start->y;
    line.start.z = start->z;
    if (start->x < end->x) {
        min_x = start->x;
        max_x = end->x;
    } else {
        min_x = end->x;
        max_x = start->x;
    }
    if (start->z < end->z) {
        min_z = start->z;
        max_z = end->z;
    } else {
        min_z = end->z;
        max_z = start->z;
    }
    edge.delta.x = points[0].x - points[1].x;
    edge.delta.z = points[0].z - points[1].z;
    edge.start.x = points[1].x;
    edge.start.z = points[1].z;
    if (0.0f == geometry_closest_points_of_lines(&line, &edge, &candidate, &unused) &&
        min_x <= candidate.x && max_x >= candidate.x && min_z <= candidate.z &&
        max_z >= candidate.z) {
        z0 = points[0].z - candidate.z;
        z1 = points[1].z - candidate.z;
        x0 = points[0].x - candidate.x;
        x1 = points[1].x - candidate.x;
        if (0.0f >= x0 * x1 + z0 * z1) {
            result->x = candidate.x;
            status = 0;
            result->z = candidate.z;
        }
    }

    edge.delta.x = points[1].x - points[2].x;
    edge.delta.z = points[1].z - points[2].z;
    edge.start.x = points[2].x;
    edge.start.z = points[2].z;
    if (0.0f == geometry_closest_points_of_lines(&line, &edge, &candidate, &unused) &&
        min_x <= candidate.x && max_x >= candidate.x && min_z <= candidate.z &&
        max_z >= candidate.z) {
        z0 = points[1].z - candidate.z;
        z1 = points[2].z - candidate.z;
        x0 = points[1].x - candidate.x;
        x1 = points[2].x - candidate.x;
        if (0.0f >= x0 * x1 + z0 * z1) {
            if (status < 0) {
                result->x = candidate.x;
                status = 1;
                result->z = candidate.z;
            } else {
                current_x = result->x - start->x;
                current_z = result->z - start->z;
                candidate_x = candidate.x - start->x;
                candidate_z = candidate.z - start->z;
                if (current_x * current_x + current_z * current_z >
                    candidate_x * candidate_x + candidate_z * candidate_z) {
                    result->x = candidate.x;
                    status = 1;
                    result->z = candidate.z;
                }
                return status;
            }
        }
    }

    edge.delta.x = points[2].x - points[0].x;
    edge.delta.z = points[2].z - points[0].z;
    edge.start.x = points[0].x;
    edge.start.z = points[0].z;
    if (0.0f == geometry_closest_points_of_lines(&line, &edge, &candidate, &unused) &&
        min_x <= candidate.x && max_x >= candidate.x && min_z <= candidate.z &&
        max_z >= candidate.z) {
        z0 = points[2].z - candidate.z;
        z1 = points[0].z - candidate.z;
        x0 = points[2].x - candidate.x;
        x1 = points[0].x - candidate.x;
        if (0.0f >= x0 * x1 + z0 * z1) {
            if (status < 0) {
                result->x = candidate.x;
                status = 2;
                result->z = candidate.z;
            } else {
                current_x = result->x - start->x;
                current_z = result->z - start->z;
                candidate_x = candidate.x - start->x;
                candidate_z = candidate.z - start->z;
                if (current_x * current_x + current_z * current_z >
                    candidate_x * candidate_x + candidate_z * candidate_z) {
                    result->x = candidate.x;
                    status = 2;
                    result->z = candidate.z;
                }
            }
        }
    }

    return status;
}
