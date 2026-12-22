typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ModelAnimLinearS32KeysKey {
    u32 time;
    s32 x;
    s32 y;
    s32 z;
} ModelAnimLinearS32KeysKey;

typedef struct ModelAnimLinearS32KeysState {
    u32 base;
    char pad_04[8];
    f32 frame;
} ModelAnimLinearS32KeysState;

typedef union ModelAnimLinearS32KeysScale {
    u32 word;
    f32 value;
} ModelAnimLinearS32KeysScale;

extern ModelAnimLinearS32KeysState anim_track_state;
extern u32 model_linear_s32_scale_a;
extern u32 model_linear_s32_scale_b;
extern const f32 lbl_8034BFD8;

void model_anim_linear_s32_keys(ModelAnimLinearS32KeysKey *keys, u32 index, u32 count, s32 *out) {
    ModelAnimLinearS32KeysKey *current;
    ModelAnimLinearS32KeysKey *next;
    ModelAnimLinearS32KeysScale scales[2];
    u32 next_index;
    u32 current_offset;
    s32 delta;
    f32 t;
    f32 inverse;

    scales[0].word = model_linear_s32_scale_a;
    scales[1].word = model_linear_s32_scale_b;
    next_index = index + 1;
    current_offset = index << 4;
    current = (ModelAnimLinearS32KeysKey *)((char *)keys + current_offset);
    count = (u32)&keys[next_index % count];
    next = (ModelAnimLinearS32KeysKey *)count;
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (anim_track_state.frame - (f32)current->time) /
        scales[delta > 0].value;
    inverse = lbl_8034BFD8 - t;

    out[0] = (s32)((f32)current->x * inverse + (f32)next->x * t);
    out[1] = (s32)((f32)current->y * inverse + (f32)next->y * t);
    out[2] = (s32)((f32)current->z * inverse + (f32)next->z * t);
}
