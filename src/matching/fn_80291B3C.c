typedef signed int s32;
typedef float f32;

extern const f32 lbl_8034D168;
extern double fn_80262918(double value);

f32 render_math_angle_function(s32 angle) {
    const f32 scaled_angle = lbl_8034D168 * (f32)angle;
    return (f32)fn_80262918(scaled_angle);
}
