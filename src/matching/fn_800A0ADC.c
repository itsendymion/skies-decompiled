typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern const f32 lbl_80348D74;
extern double fn_802629F0(double base, double exponent);

f32 effect_progress_curve(s32 numerator, s32 denominator, u32 packed, f32 scale) {
    s32 low = packed & 0xFF;
    f32 ratio;
    f32 result;
    f32 value;

    s32 middle = (packed >> 8) & 0xFF;
    s32 high = (packed >> 16) & 0xFF;

    if (denominator > 0) {
        ratio = (f32)numerator / (f32)denominator;
        if (middle != 0) {
            ratio = lbl_80348D74 - ratio;
        }
        value = (f32)fn_802629F0(ratio, (f32)high);
        result = value;
        if (low == 0) {
            result = value * scale;
        }
        return result;
    }
    return scale;
}
