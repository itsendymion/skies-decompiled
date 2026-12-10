typedef signed int s32;
typedef float f32;

extern void angle_sine_and_cosine(s32 angle, f32 *out0, f32 *out1);

void quaternion_from_euler_other_order(s32 *angles, f32 *out) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 sp0C;
    f32 sp08;

    angle_sine_and_cosine(angles[0] >> 1, &sp10, &sp1C);
    angle_sine_and_cosine(angles[1] >> 1, &sp0C, &sp18);
    angle_sine_and_cosine(angles[2] >> 1, &sp08, &sp14);

    out[3] = (sp14 * (sp1C * sp18)) + (sp08 * (sp10 * sp0C));
    out[0] = (sp08 * (sp1C * sp0C)) + (sp14 * (sp10 * sp18));
    out[1] = (sp10 * (-sp18 * sp08)) + (sp1C * (sp0C * sp14));
    out[2] = (sp0C * (-sp14 * sp10)) + (sp18 * (sp08 * sp1C));
}
