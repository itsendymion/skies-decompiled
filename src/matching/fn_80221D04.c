typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec3f;

extern f32 vector_normalise(Vec3f *vector);

void volume_push_sphere_from_sphere(Vec3f *out, Vec3f *left, Vec3f *right)
{
    Vec3f delta;
    f32 scale;

    delta.x = left->x - right->x;
    delta.y = left->y - right->y;
    delta.z = left->z - right->z;

    if (delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f) {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
    } else {
        vector_normalise(&delta);
        scale = left->w + right->w + 0.1f;
        delta.x *= scale;
        delta.y *= scale;
        delta.z *= scale;
        out->x = right->x + delta.x - left->x;
        out->y = right->y + delta.y - left->y;
        out->z = right->z + delta.z - left->z;
    }
}
