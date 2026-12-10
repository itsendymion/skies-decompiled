typedef signed int s32;
typedef float f32;

extern f32 fn_80262A10(f32 angle);
extern f32 fn_80262A34(f32 angle);
extern void fn_80238DE4(void *matrix, s32 axis, f32 sine, f32 cosine);

void fn_80238D74(void *matrix, s32 axis, f32 angle)
{
    f32 sine;
    f32 cosine;

    sine = fn_80262A10(angle);
    cosine = fn_80262A34(angle);
    fn_80238DE4(matrix, axis, sine, cosine);
}
