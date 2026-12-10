typedef signed int s32;
typedef float f32;

extern const f32 lbl_8034D0F0;
extern double fn_802622D8(double value);

f32 angle_cosine_16bit(s32 angle) {
    const f32 scaled_angle = lbl_8034D0F0 * (f32)angle;
    return (f32)fn_802622D8(scaled_angle);
}
