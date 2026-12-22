typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct MotionKeysLinearS32Key {
    u32 time;
    s32 x;
    s32 y;
    s32 z;
} MotionKeysLinearS32Key;

typedef struct MotionKeysLinearS32State {
    u32 base;
    char pad_04[8];
    f32 frame;
} MotionKeysLinearS32State;

typedef union MotionKeysLinearS32Scale {
    u32 word;
    f32 value;
} MotionKeysLinearS32Scale;

extern MotionKeysLinearS32State motion_sampler_state;
extern u32 linear_s32_key_scale_a;
extern u32 linear_s32_key_scale_b;
extern const f32 lbl_80348038;

void motion_keys_linear_s32(MotionKeysLinearS32Key *keys, u32 index, u32 count, s32 *out) {
    MotionKeysLinearS32Key *current;
    MotionKeysLinearS32Key *next;
    MotionKeysLinearS32Scale scales[2];
    u32 next_index;
    u32 current_offset;
    s32 delta;
    f32 t;
    f32 inverse;

    scales[0].word = linear_s32_key_scale_a;
    scales[1].word = linear_s32_key_scale_b;
    next_index = index + 1;
    current_offset = index << 4;
    current = (MotionKeysLinearS32Key *)((char *)keys + current_offset);
    count = (u32)&keys[next_index % count];
    next = (MotionKeysLinearS32Key *)count;
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (motion_sampler_state.frame - (f32)current->time) /
        scales[delta > 0].value;
    inverse = lbl_80348038 - t;

    out[0] = (s32)((f32)current->x * inverse + (f32)next->x * t);
    out[1] = (s32)((f32)current->y * inverse + (f32)next->y * t);
    out[2] = (s32)((f32)current->z * inverse + (f32)next->z * t);
}
