typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ModelAnimLinearF32KeysState {
    u32 base;
    char pad_04[8];
    f32 value;
} ModelAnimLinearF32KeysState;

typedef struct ModelAnimLinearF32KeysKey {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} ModelAnimLinearF32KeysKey;

typedef union ModelAnimLinearF32KeysScale {
    u32 word;
    f32 value;
} ModelAnimLinearF32KeysScale;

extern ModelAnimLinearF32KeysState anim_track_state;
extern u32 model_linear_f32_scale_a;
extern u32 model_linear_f32_scale_b;
extern const f32 lbl_8034BFD8;

void model_anim_linear_f32_keys(ModelAnimLinearF32KeysKey *keys, u32 index, u32 count, f32 *out) {
    ModelAnimLinearF32KeysKey *current;
    ModelAnimLinearF32KeysKey *next;
    ModelAnimLinearF32KeysScale scales[2];
    u32 next_index;
    u32 current_offset;
    s32 delta;
    f32 t;
    f32 inverse;

    scales[0].word = model_linear_f32_scale_a;
    scales[1].word = model_linear_f32_scale_b;
    next_index = index + 1;
    current_offset = index << 4;
    current = (ModelAnimLinearF32KeysKey *)((char *)keys + current_offset);
    count = (u32)&keys[next_index % count];
    next = (ModelAnimLinearF32KeysKey *)count;
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (anim_track_state.value - (f32)current->time) /
        scales[delta > 0].value;
    inverse = lbl_8034BFD8 - t;

    out[0] = current->x * inverse + next->x * t;
    out[1] = current->y * inverse + next->y * t;
    out[2] = current->z * inverse + next->z * t;
}
