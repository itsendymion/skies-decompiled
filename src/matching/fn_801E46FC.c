typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ModelAnimSplineF32KeysKey {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} ModelAnimSplineF32KeysKey;

typedef struct ModelAnimSplineF32KeysState {
    u32 base;
    char pad_04[8];
    f32 frame;
} ModelAnimSplineF32KeysState;

typedef union ModelAnimSplineF32KeysScale {
    u32 word;
    f32 value;
} ModelAnimSplineF32KeysScale;

extern ModelAnimSplineF32KeysState anim_track_state;
extern u32 model_spline_f32_scale_a;
extern u32 model_spline_f32_scale_b;
extern const f32 lbl_8034BFD4;
extern const f32 lbl_8034BFD8;
extern const f32 lbl_8034BFDC;
extern const f32 lbl_8034BFE0;
extern const f32 lbl_8034BFE4;

void model_anim_spline_f32_keys(ModelAnimSplineF32KeysKey *keys, u32 index, u32 count, f32 *out) {
    ModelAnimSplineF32KeysKey *current;
    ModelAnimSplineF32KeysKey *next;
    ModelAnimSplineF32KeysKey *previous;
    ModelAnimSplineF32KeysKey *following;
    ModelAnimSplineF32KeysScale scales[2];
    s32 delta;
    f32 t;
    f32 t2;
    f32 t3;
    f32 previous_weight;
    f32 current_weight;
    f32 next_weight;
    f32 following_weight;

    scales[0].word = model_spline_f32_scale_a;
    scales[1].word = model_spline_f32_scale_b;
    previous = &keys[(index + count - 1) % count];
    next = &keys[(index + 1) % count];
    current = &keys[index];
    following = &keys[(index + 2) % count];
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (anim_track_state.frame - (f32)current->time) /
        scales[delta > 0].value;
    t2 = t * t;
    t3 = t2 * t;
    previous_weight = 0.5f * ((-t3 + lbl_8034BFD4 * t2) - t);
    current_weight = lbl_8034BFD8 +
                     (lbl_8034BFDC * t3 - lbl_8034BFE0 * t2);
    next_weight = 0.5f * t +
                  (lbl_8034BFE4 * t3 + lbl_8034BFD4 * t2);
    following_weight = 0.5f * (t3 - t2);

    out[0] = previous_weight * previous->x + current_weight * current->x +
             next_weight * next->x + following_weight * following->x;
    out[1] = previous_weight * previous->y + current_weight * current->y +
             next_weight * next->y + following_weight * following->y;
    out[2] = previous_weight * previous->z + current_weight * current->z +
             next_weight * next->z + following_weight * following->z;
}
