typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MotionKeysSplineF32Key {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} MotionKeysSplineF32Key;

typedef struct MotionKeysSplineF32State {
    u32 base;
    char pad_04[8];
    f32 frame;
} MotionKeysSplineF32State;

typedef union MotionKeysSplineF32Scale {
    u32 word;
    f32 value;
} MotionKeysSplineF32Scale;

extern MotionKeysSplineF32State motion_sampler_state;
extern u32 spline_f32_key_scale_a;
extern u32 spline_f32_key_scale_b;
extern const f32 lbl_80348034;
extern const f32 lbl_80348038;
extern const f32 lbl_8034803C;
extern const f32 lbl_80348040;
extern const f32 lbl_80348044;

void motion_keys_spline_f32(MotionKeysSplineF32Key *keys, u32 index, u32 count, f32 *out) {
    MotionKeysSplineF32Key *current;
    MotionKeysSplineF32Key *next;
    MotionKeysSplineF32Key *previous;
    MotionKeysSplineF32Key *following;
    MotionKeysSplineF32Scale scales[2];
    s32 delta;
    f32 t;
    f32 t2;
    f32 t3;
    f32 previous_weight;
    f32 current_weight;
    f32 next_weight;
    f32 following_weight;

    scales[0].word = spline_f32_key_scale_a;
    scales[1].word = spline_f32_key_scale_b;
    previous = &keys[(index + count - 1) % count];
    next = &keys[(index + 1) % count];
    current = &keys[index];
    following = &keys[(index + 2) % count];
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (motion_sampler_state.frame - (f32)current->time) /
        scales[delta > 0].value;
    t2 = t * t;
    t3 = t2 * t;
    previous_weight = 0.5f * ((-t3 + lbl_80348034 * t2) - t);
    current_weight = lbl_80348038 +
                     (lbl_8034803C * t3 - lbl_80348040 * t2);
    next_weight = 0.5f * t +
                  (lbl_80348044 * t3 + lbl_80348034 * t2);
    following_weight = 0.5f * (t3 - t2);

    out[0] = previous_weight * previous->x + current_weight * current->x +
             next_weight * next->x + following_weight * following->x;
    out[1] = previous_weight * previous->y + current_weight * current->y +
             next_weight * next->y + following_weight * following->y;
    out[2] = previous_weight * previous->z + current_weight * current->z +
             next_weight * next->z + following_weight * following->z;
}
