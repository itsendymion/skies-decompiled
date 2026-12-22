typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MotionKeysSplineS32Key {
    u32 time;
    s32 x;
    s32 y;
    s32 z;
} MotionKeysSplineS32Key;

typedef struct MotionKeysSplineS32State {
    u32 base;
    char pad_04[8];
    f32 frame;
} MotionKeysSplineS32State;

typedef union MotionKeysSplineS32Scale {
    u32 word;
    f32 value;
} MotionKeysSplineS32Scale;

extern MotionKeysSplineS32State motion_sampler_state;
extern u32 spline_s32_key_scale_a;
extern u32 spline_s32_key_scale_b;
extern const f32 lbl_80348030;
extern const f32 lbl_80348034;
extern const f32 lbl_80348038;
extern const f32 lbl_8034803C;
extern const f32 lbl_80348040;
extern const f32 lbl_80348044;

void motion_keys_spline_s32(MotionKeysSplineS32Key *keys, u32 index, u32 count, s32 *out) {
    MotionKeysSplineS32Key *current;
    MotionKeysSplineS32Key *next;
    MotionKeysSplineS32Key *previous;
    MotionKeysSplineS32Key *following;
    MotionKeysSplineS32Scale scales[2];
    s32 delta;
    f32 t;
    f32 t2;
    f32 t3;
    f32 previous_weight;
    f32 current_weight;
    f32 next_weight;
    f32 following_weight;

    scales[0].word = spline_s32_key_scale_a;
    scales[1].word = spline_s32_key_scale_b;
    previous = &keys[(index + count - 1) % count];
    next = &keys[(index + 1) % count];
    current = &keys[index];
    following = &keys[(index + 2) % count];
    scales[1].value = (f32)(next->time - current->time);
    delta = next->time;
    delta -= current->time;
    t = (motion_sampler_state.frame - (f32)current->time) / scales[delta > 0].value;
    t2 = t * t;
    t3 = t2 * t;
    previous_weight = lbl_80348030 * ((-t3 + lbl_80348034 * t2) - t);
    current_weight = lbl_80348038 + (lbl_8034803C * t3 - lbl_80348040 * t2);
    next_weight = lbl_80348030 * t + (lbl_80348044 * t3 + lbl_80348034 * t2);
    following_weight = lbl_80348030 * (t3 - t2);

    out[0] = (s32)(previous_weight * (f32)previous->x + current_weight * (f32)current->x +
                   next_weight * (f32)next->x + following_weight * (f32)following->x);
    out[1] = (s32)(previous_weight * (f32)previous->y + current_weight * (f32)current->y +
                   next_weight * (f32)next->y + following_weight * (f32)following->y);
    out[2] = (s32)(previous_weight * (f32)previous->z + current_weight * (f32)current->z +
                   next_weight * (f32)next->z + following_weight * (f32)following->z);
}
