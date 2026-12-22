typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct MotionKeysLinearF32Key {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} MotionKeysLinearF32Key;

typedef struct MotionKeysLinearF32State {
    u32 base;
    char pad_04[8];
    f32 frame;
} MotionKeysLinearF32State;

typedef union MotionKeysLinearF32Scale {
    u32 word;
    f32 value;
} MotionKeysLinearF32Scale;

extern MotionKeysLinearF32State motion_sampler_state;
extern u32 linear_f32_key_scale_a;
extern u32 linear_f32_key_scale_b;
extern const f32 lbl_80348038;

void motion_keys_linear_f32(MotionKeysLinearF32Key *keys, u32 index, u32 count, f32 *out) {
    MotionKeysLinearF32Key *current;
    MotionKeysLinearF32Key *next;
    MotionKeysLinearF32Scale scales[2];
    u32 next_index;
    u32 current_offset;
    s32 delta;
    f32 t;
    f32 inverse;

    scales[0].word = linear_f32_key_scale_a;
    scales[1].word = linear_f32_key_scale_b;
    next_index = index + 1;
    current_offset = index << 4;
    current = (MotionKeysLinearF32Key *)((char *)keys + current_offset);
    count = (u32)&keys[next_index % count];
    next = (MotionKeysLinearF32Key *)count;
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (motion_sampler_state.frame - (f32)current->time) /
        scales[delta > 0].value;
    inverse = lbl_80348038 - t;

    out[0] = current->x * inverse + next->x * t;
    out[1] = current->y * inverse + next->y * t;
    out[2] = current->z * inverse + next->z * t;
}
