typedef int s32;
typedef float f32;

f32 angle_sine_16bit(s32 angle);
f32 angle_cosine_16bit(s32 angle);

void angle_sine_and_cosine(s32 angle, f32 *out0, f32 *out1) {
    s32 local_angle = angle;
    f32 *local_out1 = out1;
    f32 *local_out0 = out0;

    *local_out0 = angle_sine_16bit(local_angle);
    *local_out1 = angle_cosine_16bit(local_angle);
}
