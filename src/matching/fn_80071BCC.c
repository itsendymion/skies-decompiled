typedef float f32;
typedef int s32;

extern f32 angle_sine_16bit(s32);
extern f32 angle_cosine_16bit(s32);

/* Sets out.x = scale * sin(angle) and out.z = scale * cos(angle); out.y is
   unchanged. */
void battle_vector_from_angle(f32 *out, f32 scale, s32 angle) {
    out[0] = scale * angle_sine_16bit(angle);
    out[2] = scale * angle_cosine_16bit(angle);
}
