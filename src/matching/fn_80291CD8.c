typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 fn_80239468(const Vec3f* first, const Vec3f* second);

f32 vector_dot_product(const Vec3f* first, const Vec3f* second) {
    return fn_80239468(first, second);
}
