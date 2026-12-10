typedef int s32;
typedef float f32;

extern const f32 lbl_803488C0;
extern const f32 lbl_803488C4;
extern const f32 lbl_803488C8;
extern const f32 lbl_803488CC;

f32 angle_cosine_16bit(s32 arg0);
f32 angle_sine_16bit(s32 arg0);

/*
 * Convert a spread value (clamped to <= 180) into an XZ direction:
 * angle = 90 - value / 2 degrees, out[0] = cos, out[2] = sin.
 * out[1] is untouched.
 */
void battle_spread_to_xz_direction(f32 *out, f32 value) {
    s32 angle;

    if (value > lbl_803488C4) {
        value = lbl_803488C4;
    }

    /* 182.04445 * (90 - 0.5 * value): degrees to binary angle. */
    angle = (s32)(lbl_803488C0 * (lbl_803488C8 - (lbl_803488CC * value)));

    out[0] = angle_cosine_16bit(angle);
    out[2] = angle_sine_16bit(angle);
}
