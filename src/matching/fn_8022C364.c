typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct CameraKeepWithinRadiusRadius {
    f32 field_00;
    f32 radius;
} CameraKeepWithinRadiusRadius;

extern f32 vector_length(const Vec3f *vector);
extern f32 vector_normalise(Vec3f *vector);

s32 camera_keep_within_radius(Vec3f *out, Vec3f *point, Vec3f *position,
                CameraKeepWithinRadiusRadius *state) {
    Vec3f delta;
    s32 result = 0;

    delta.x = point->x - position->x;
    delta.y = point->y - position->y;
    delta.z = point->z - position->z;

    if (vector_length(&delta) > state->radius) {
        vector_normalise(&delta);
        out->x = delta.x * state->radius;
        out->y = delta.y * state->radius;
        out->z = delta.z * state->radius;
        out->x = position->x + out->x;
        out->y = position->y + out->y;
        out->z = position->z + out->z;
    } else {
        out->x = point->x;
        out->y = point->y;
        out->z = point->z;
        result = 1;
    }

    return result;
}
