typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct CurveBezierAnyDegreeCurve {
    void *field_00;
    s32 *count;
} CurveBezierAnyDegreeCurve;

extern s32 curve_binomial_coefficient(s32 n, s32 k);
extern f64 fn_802629F0(f64 base, f64 exponent);

void curve_bezier_any_degree(const Vec3 *points, Vec3 *out, CurveBezierAnyDegreeCurve *curve, f32 t)
{
    s32 n;
    s32 i;
    s32 coefficient;
    f32 inverse;
    f32 a;
    f32 b;
    f32 weight;

    n = *curve->count - 1;
    inverse = 1.0f - t;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    for (i = 0; i <= n; i++) {
        coefficient = curve_binomial_coefficient(n, i);
        a = fn_802629F0(t, (f32)i);
        b = fn_802629F0(inverse, (f32)(n - i));
        weight = b * ((f32)coefficient * a);
        out->x += weight * points[i].x;
        out->y += weight * points[i].y;
        out->z += weight * points[i].z;
    }
}
