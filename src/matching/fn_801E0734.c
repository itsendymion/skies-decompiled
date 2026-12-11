typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct VertexSetMoveTowardPlaneResult {
    f32 distance;
    Vec3f position;
    Vec3f direction;
} VertexSetMoveTowardPlaneResult;

typedef struct VertexSetMoveTowardPlanePlane {
    Vec3f point;
    Vec3f normal;
} VertexSetMoveTowardPlanePlane;

typedef struct VertexSetMoveTowardPlaneBounds {
    Vec3f min;
    Vec3f max;
    f32 scale;
} VertexSetMoveTowardPlaneBounds;

extern const f32 lbl_8034BF28;
extern const f32 lbl_8034BF58;

extern f32 vertex_set_box_attenuation(Vec3f *point, VertexSetMoveTowardPlaneBounds *bounds);
extern f32 geometry_point_line_distance(Vec3f *point, VertexSetMoveTowardPlanePlane *plane,
                      Vec3f *intersection);
extern f32 math_signed_sqrt(double value);
extern void render_matrix_transform_point(const void *matrix, Vec3f *input, Vec3f *output);
extern void render_matrix_transform_direction(void *matrix, Vec3f *input, Vec3f *output);
extern f32 vector_normalise(Vec3f *vector);

void vertex_set_move_toward_plane(VertexSetMoveTowardPlaneResult *result, VertexSetMoveTowardPlanePlane *plane,
                 void *matrix, VertexSetMoveTowardPlaneBounds *bounds)
{
    Vec3f transformed;
    Vec3f intersection;
    Vec3f delta;
    f32 scale;

    render_matrix_transform_point(0, &result->position, &transformed);

    if (transformed.x > bounds->min.x && transformed.y > bounds->min.y &&
        transformed.z > bounds->min.z && transformed.x < bounds->max.x &&
        transformed.y < bounds->max.y && transformed.z < bounds->max.z) {
        geometry_point_line_distance(&transformed, plane, &intersection);

        delta.x = intersection.x - plane->point.x;
        delta.y = intersection.y - plane->point.y;
        delta.z = intersection.z - plane->point.z;
        result->distance = math_signed_sqrt(delta.x * delta.x +
                                       delta.y * delta.y +
                                       delta.z * delta.z);

        if (0.0f >= delta.x * plane->normal.x &&
            0.0f >= delta.y * plane->normal.y &&
            0.0f >= delta.z * plane->normal.z) {
            result->distance *= lbl_8034BF58;
        }

        delta.x = transformed.x - intersection.x;
        delta.y = transformed.y - intersection.y;
        delta.z = transformed.z - intersection.z;
        if (delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f) {
            result->direction.z = 0.0f;
            result->direction.y = 0.0f;
            result->direction.x = 0.0f;
        } else {
            vector_normalise(&delta);
            render_matrix_transform_direction(matrix, &delta, &result->direction);
        }
        return;
    }

    if (lbl_8034BF28 == bounds->scale) {
        result->direction.z = lbl_8034BF28;
        result->direction.y = lbl_8034BF28;
        result->direction.x = lbl_8034BF28;
        return;
    }

    scale = vertex_set_box_attenuation(&transformed, bounds);
    if (lbl_8034BF28 == scale) {
        result->direction.z = lbl_8034BF28;
        result->direction.y = lbl_8034BF28;
        result->direction.x = lbl_8034BF28;
        return;
    }

    geometry_point_line_distance(&transformed, plane, &intersection);

    delta.x = intersection.x - plane->point.x;
    delta.y = intersection.y - plane->point.y;
    delta.z = intersection.z - plane->point.z;
    result->distance = math_signed_sqrt(delta.x * delta.x +
                                   delta.y * delta.y +
                                   delta.z * delta.z);

    if (0.0f >= delta.x * plane->normal.x &&
        0.0f >= delta.y * plane->normal.y &&
        0.0f >= delta.z * plane->normal.z) {
        result->distance *= lbl_8034BF58;
    }

    delta.x = transformed.x - intersection.x;
    delta.y = transformed.y - intersection.y;
    delta.z = transformed.z - intersection.z;
    if (delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f) {
        result->direction.z = 0.0f;
        result->direction.y = 0.0f;
        result->direction.x = 0.0f;
        return;
    }

    vector_normalise(&delta);
    delta.x *= scale;
    delta.y *= scale;
    delta.z *= scale;
    render_matrix_transform_direction(matrix, &delta, &result->direction);
}
