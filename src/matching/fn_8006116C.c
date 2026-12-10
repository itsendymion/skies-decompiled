typedef unsigned short u16;
typedef float f32;
typedef double f64;

extern const f32 lbl_803488AC;
extern const f32 lbl_803488D4;
extern const f64 lbl_803488D8;
extern const f64 lbl_803488E0;

f32 u16_scale_to_float_wrapped(u16 value) {
    int integer = value;
    f32 result = (f32)((lbl_803488D8 * (f64)integer) / lbl_803488E0);

    if (result < lbl_803488AC) {
        result = lbl_803488D4 + result;
    }

    return result;
}
