typedef float f32;
typedef signed int s32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct VertexSetMoveTowardPointOutput {
    f32 distance;
    Vec3f position;
    Vec3f direction;
} VertexSetMoveTowardPointOutput;

typedef struct VertexSetMoveTowardPointPoint {
    Vec3f position;
    Vec3f direction;
} VertexSetMoveTowardPointPoint;

typedef struct VertexSetMoveTowardPointBounds {
    Vec3f minimum;
    Vec3f maximum;
    f32 radius;
} VertexSetMoveTowardPointBounds;

extern void render_matrix_transform_point(const void *matrix, Vec3f *input, Vec3f *output);
extern void geometry_point_plane_distance(Vec3f *input, Vec3f *matrix, Vec3f *output);
extern f32 vector_normalise(f32 *vector);
extern void render_matrix_transform_direction(void *matrix, f32 *source, Vec3f *destination);
extern f32 math_signed_sqrt(double value);
extern f32 vertex_set_box_attenuation(Vec3f *position, VertexSetMoveTowardPointBounds *bounds);
extern const f32 lbl_8034BF28;

void vertex_set_move_toward_point(VertexSetMoveTowardPointOutput *output, VertexSetMoveTowardPointPoint *point, void *matrix,
                 VertexSetMoveTowardPointBounds *bounds)
{
    Vec3f transformed;
    Vec3f intersection;
    f32 delta[3];
    f32 scale;

    render_matrix_transform_point(0, &output->position, &transformed);
    if (transformed.x > bounds->minimum.x &&
        transformed.y > bounds->minimum.y &&
        transformed.z > bounds->minimum.z &&
        transformed.x < bounds->maximum.x &&
        transformed.y < bounds->maximum.y &&
        transformed.z < bounds->maximum.z) {
        geometry_point_plane_distance(&transformed, &point->position, &intersection);

        delta[0] = intersection.x - point->position.x;
        delta[1] = intersection.y - point->position.y;
        delta[2] = intersection.z - point->position.z;
        output->distance = math_signed_sqrt(delta[0] * delta[0] +
                                       delta[1] * delta[1] +
                                       delta[2] * delta[2]);

        delta[0] = transformed.x - intersection.x;
        delta[1] = transformed.y - intersection.y;
        delta[2] = transformed.z - intersection.z;
        if (delta[0] == 0.0f && delta[1] == 0.0f && delta[2] == 0.0f) {
            delta[0] = point->direction.x;
            delta[1] = point->direction.y;
            delta[2] = point->direction.z;
        }
        vector_normalise(delta);
        render_matrix_transform_direction(matrix, delta, &output->direction);
    } else {
        if (lbl_8034BF28 == bounds->radius) {
            output->direction.z = lbl_8034BF28;
            output->direction.y = lbl_8034BF28;
            output->direction.x = lbl_8034BF28;
            return;
        }

        scale = vertex_set_box_attenuation(&transformed, bounds);
        if (lbl_8034BF28 == scale) {
            output->direction.z = lbl_8034BF28;
            output->direction.y = lbl_8034BF28;
            output->direction.x = lbl_8034BF28;
            return;
        }

        geometry_point_plane_distance(&transformed, &point->position, &intersection);
        delta[0] = intersection.x - point->position.x;
        delta[1] = intersection.y - point->position.y;
        delta[2] = intersection.z - point->position.z;
        output->distance = math_signed_sqrt(delta[0] * delta[0] +
                                       delta[1] * delta[1] +
                                       delta[2] * delta[2]);

        delta[0] = transformed.x - intersection.x;
        delta[1] = transformed.y - intersection.y;
        delta[2] = transformed.z - intersection.z;
        if (delta[0] == 0.0f && delta[1] == 0.0f && delta[2] == 0.0f) {
            delta[0] = point->direction.x;
            delta[1] = point->direction.y;
            delta[2] = point->direction.z;
        }
        vector_normalise(delta);
        delta[0] *= scale;
        delta[1] *= scale;
        delta[2] *= scale;
        render_matrix_transform_direction(matrix, delta, &output->direction);
    }
}
