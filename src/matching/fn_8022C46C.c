typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_8034C6E0;

extern f32 vector_length(const Vec3f *vector);
extern f32 vector_normalise(Vec3f *vector);

void camera_keep_outside_radius(Vec3f *out, Vec3f *position, f32 radius) {
    Vec3f delta;
    f32 y;

    delta.x = out->x - position->x;
    delta.y = out->y - position->y;
    delta.z = out->z - position->z;
    y = delta.y;
    delta.y = lbl_8034C6E0;

    if (vector_length(&delta) < radius) {
        vector_normalise(&delta);
        out->x = delta.x * radius;
        out->y = delta.y * radius;
        out->z = delta.z * radius;
        out->y = y;
        out->x += position->x;
        out->y += position->y;
        out->z += position->z;
    }
}
