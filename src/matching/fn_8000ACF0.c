typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 math_signed_sqrt(double value);

/* Returns the magnitude of a 3D vector. */
f32 battle_vector_magnitude(Vec3f *vec) {
    return math_signed_sqrt((vec->x * vec->x) + (vec->y * vec->y) + (vec->z * vec->z));
}
