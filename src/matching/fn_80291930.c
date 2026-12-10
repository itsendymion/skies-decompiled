typedef signed int s32;
typedef float f32;

extern const f32 lbl_8034D130;
extern double fn_80262840(double value);

f32 angle_sine_16bit(s32 angle) {
    const f32 scaled_angle = lbl_8034D130 * (f32)angle;
    return (f32)fn_80262840(scaled_angle);
}
