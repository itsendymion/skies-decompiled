typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 fn_8023940C(const Vec3f* vector);

f32 vector_squared_length(const Vec3f* vector) {
    return fn_8023940C(vector);
}
