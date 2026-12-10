typedef float f32;
typedef f32 Mtx34[3][4];
typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern f32 fn_80262A10(f32 angle);
extern f32 fn_80262A34(f32 angle);
extern void fn_80238E94(Mtx34 matrix, Vec3f *axis, f32 sine, f32 cosine);

void fn_80238F44(Mtx34 matrix, Vec3f *axis, f32 angle)
{
    f32 sine = fn_80262A10(angle);
    f32 cosine = fn_80262A34(angle);

    fn_80238E94(matrix, axis, sine, cosine);
}
