typedef signed int s32;
typedef float f32;

typedef struct OscillationStepCurve {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
} OscillationStepCurve;

extern const f32 lbl_8034C738;
extern const f32 lbl_8034C73C;
extern const f32 lbl_8034C740;
extern const double lbl_8034C748;

s32 oscillation_step(const OscillationStepCurve *curve, s32 index, f32 *first,
                f32 *second, f32 *third, f32 *fourth) {
    f32 difference;
    f32 oldFourth;
    s32 result = 1;

    if (index > 300) {
        return 0;
    }

    if (index == 0) {
        f32 product;

        *third = curve->c;
        *second = curve->d;
        *first = -curve->a * *second - *third * (curve->b * curve->b);
        product = *first * curve->e;
        *second += product * lbl_8034C738;
        *third += *second * curve->e;
        *fourth = -*third;
        return result;
    }

    oldFourth = *fourth;
    *first = -curve->a * *second - *third * (curve->b * curve->b);
    *second += *first * curve->e;
    *third += *second * curve->e;
    *fourth = -*third;
    difference = oldFourth - *fourth;
    if (difference < lbl_8034C740) {
        difference *= lbl_8034C73C;
    }
    if (difference < lbl_8034C748) {
        result = 0;
    }
    return result;
}
