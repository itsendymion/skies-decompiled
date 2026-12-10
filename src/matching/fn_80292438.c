typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 fn_80239424(const Vec3f* vector);

f32 vector_length(const Vec3f* vector) {
    return fn_80239424(vector);
}
