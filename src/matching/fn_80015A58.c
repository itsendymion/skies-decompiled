typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Fn80015A58Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn80015A58Vec3;

extern const f32 lbl_80348240;
extern const f32 lbl_80348244;
extern const f32 lbl_80348248;
extern const f32 lbl_8034824C;
extern const f32 lbl_80348250;

extern void battle_vector_copy(Fn80015A58Vec3 *source, Fn80015A58Vec3 *destination);
extern void curve_catmull_rom(Fn80015A58Vec3 *samples, Fn80015A58Vec3 *out, Fn80015A58Vec3 *scratch, f32 t);

void keyframe_ring_sample_by_angle(Fn80015A58Vec3 *keys, s16 count, Fn80015A58Vec3 *out, f32 angle)
{
    Fn80015A58Vec3 scratch;
    Fn80015A58Vec3 samples[4];
    s32 step;
    s16 position;
    s16 remainder;
    s16 index;
    s16 i;
    s32 quotient;
    f32 t;

    if (angle >= lbl_80348240) {
        angle -= lbl_80348240;
    }
    step = 360 / count;
    position = (s32)angle;
    quotient = position / step;
    remainder = position - quotient * step;
    index = (s16)quotient - 1;
    if (index < 0) {
        index = count - 1;
    }
    for (i = 0; i < 4; i++) {
        battle_vector_copy(&keys[index], &samples[i]);
        index++;
        if (index >= count) {
            index = 0;
        }
    }
    t = (f32)remainder / (f32)step;
    if (t <= lbl_80348248) {
        t = lbl_80348244;
    }
    if (t >= lbl_80348250) {
        t = lbl_8034824C;
    }
    curve_catmull_rom(samples, out, &scratch, t);
}
