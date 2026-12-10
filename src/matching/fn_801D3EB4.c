#pragma fp_contract on
typedef signed int s32;
typedef float f32;
typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Line { Vec3 start, delta; } Line;
typedef struct Plane { Vec3 point, normal; } Plane;
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_y(void *matrix, s32 angle);
extern void render_matrix_transform_direction(void *matrix, Vec3 *input, Vec3 *output);
extern f32 geometry_parallel_planes_distance(Line *line, Plane *plane, Vec3 *out);

s32 triangle_move_crossing_with_slide(Vec3 *result, Vec3 *start, Vec3 *end, Vec3 points[3])
{
    f32 matrix[16];
    Line line;
    Plane plane;
    Vec3 candidate;
    Vec3 fallback;
    Vec3 direction;
    f32 min_x, min_z, max_x, max_z;
    f32 current_x, current_z, candidate_x, candidate_z;
    f32 best_distance, distance, other_distance;
    s32 status, fallback_status;

    status = -1;
    fallback_status = -1;
    line.delta.x = end->x - start->x;
    line.delta.y = end->y - start->y;
    line.delta.z = end->z - start->z;
    line.start.x = start->x;
    line.start.y = start->y;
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
    render_matrix_set_identity(matrix);
    render_matrix_rotate_y(matrix, 0x4000);
    direction.x = points[0].x - points[1].x;
    direction.y = 0.0f;
    direction.z = points[0].z - points[1].z;
    render_matrix_transform_direction(matrix, &direction, &plane.normal);
    plane.point.x = points[1].x;
    plane.point.y = points[1].y;
    plane.point.z = points[1].z;
    if (0.0f == geometry_parallel_planes_distance(&line, &plane, &candidate) &&
        min_x <= candidate.x && max_x >= candidate.x &&
        min_z <= candidate.z && max_z >= candidate.z) {
        f32 x0;
        f32 z0;
        f32 x1;
        f32 z1;

        z0 = points[0].z - candidate.z;
        z1 = points[1].z - candidate.z;
        x0 = points[0].x - candidate.x;
        x1 = points[1].x - candidate.x;
        if (0.0f >= x0 * x1 + z0 * z1) {
            result->x = candidate.x;
            status = 0;
            result->y = candidate.y;
            result->z = candidate.z;
        } else {
            best_distance = x0 * x0 + z0 * z0;
            other_distance = x1 * x1 + z1 * z1;
            fallback = candidate;
            if (best_distance > other_distance) {
                best_distance = other_distance;
            }
            fallback_status = 0;
        }
    }

    direction.x = points[1].x - points[2].x;
    direction.z = points[1].z - points[2].z;
    render_matrix_transform_direction(matrix, &direction, &plane.normal);
    plane.point.x = points[2].x;
    plane.point.y = points[2].y;
    plane.point.z = points[2].z;
    if (0.0f == geometry_parallel_planes_distance(&line, &plane, &candidate) &&
        min_x <= candidate.x && max_x >= candidate.x &&
        min_z <= candidate.z && max_z >= candidate.z) {
        f32 x0;
        f32 z0;
        f32 x1;
        f32 z1;

        z0 = points[1].z - candidate.z;
        z1 = points[2].z - candidate.z;
        x0 = points[1].x - candidate.x;
        x1 = points[2].x - candidate.x;
        if (0.0f >= x0 * x1 + z0 * z1) {
            if (status < 0) {
                result->x = candidate.x;
                status = 1;
                result->y = candidate.y;
                result->z = candidate.z;
            } else {
                current_z = result->z - start->z;
                candidate_x = candidate.x - start->x;
                candidate_z = candidate.z - start->z;
                current_x = result->x - start->x;
                if (current_x * current_x + current_z * current_z >
                    candidate_x * candidate_x + candidate_z * candidate_z) {
                    result->x = candidate.x;
                    status = 1;
                    result->y = candidate.y;
                    result->z = candidate.z;
                }
                return status;
            }
        } else {
            if (fallback_status < 0) {
                best_distance = x0 * x0 + z0 * z0;
                other_distance = x1 * x1 + z1 * z1;
                fallback = candidate;
                if (best_distance > other_distance) {
                    best_distance = other_distance;
                }
                fallback_status = 1;
            } else {
                distance = x0 * x0 + z0 * z0;
                other_distance = x1 * x1 + z1 * z1;
                if (distance > other_distance) {
                    distance = other_distance;
                }
                if (best_distance > distance) {
                    fallback = candidate;
                    best_distance = distance;
                    fallback_status = 1;
                }
            }
        }
    }

    direction.x = points[2].x - points[0].x;
    direction.z = points[2].z - points[0].z;
    render_matrix_transform_direction(matrix, &direction, &plane.normal);
    plane.point.x = points[0].x;
    plane.point.y = points[0].y;
    plane.point.z = points[0].z;
    if (0.0f == geometry_parallel_planes_distance(&line, &plane, &candidate) &&
        min_x <= candidate.x && max_x >= candidate.x &&
        min_z <= candidate.z && max_z >= candidate.z) {
        f32 x0;
        f32 z0;
        f32 x1;
        f32 z1;

        z0 = points[2].z - candidate.z;
        z1 = points[0].z - candidate.z;
        x0 = points[2].x - candidate.x;
        x1 = points[0].x - candidate.x;
        if (0.0f >= x0 * x1 + z0 * z1) {
            if (status < 0) {
                result->x = candidate.x;
                status = 2;
                result->y = candidate.y;
                result->z = candidate.z;
            } else {
                candidate_z = candidate.z - start->z;
                current_z = result->z - start->z;
                candidate_x = candidate.x - start->x;
                current_x = result->x - start->x;
                if (current_x * current_x + current_z * current_z >
                    candidate_x * candidate_x + candidate_z * candidate_z) {
                    result->x = candidate.x;
                    status = 2;
                    result->y = candidate.y;
                    result->z = candidate.z;
                }
            }
        } else {
            if (fallback_status < 0) {
                fallback = candidate;
                fallback_status = 2;
            } else {
                distance = x0 * x0 + z0 * z0;
                other_distance = x1 * x1 + z1 * z1;
                if (distance > other_distance) {
                    distance = other_distance;
                }
                if (best_distance > distance) {
                    fallback = candidate;
                    fallback_status = 2;
                }
            }
        }
    }

    if (status < 0 && fallback_status >= 0) {
        result->x = fallback.x;
        result->y = fallback.y;
        result->z = fallback.z;
        status = fallback_status;
    }
    return status;
}
