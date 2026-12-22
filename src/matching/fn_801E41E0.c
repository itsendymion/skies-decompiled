typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ModelAnimSplineS32KeysKey {
    u32 time;
    s32 x;
    s32 y;
    s32 z;
} ModelAnimSplineS32KeysKey;

typedef struct ModelAnimSplineS32KeysState {
    u32 base;
    char pad_04[8];
    f32 frame;
} ModelAnimSplineS32KeysState;

typedef union ModelAnimSplineS32KeysScale {
    u32 word;
    f32 value;
} ModelAnimSplineS32KeysScale;

extern ModelAnimSplineS32KeysState anim_track_state;
extern u32 model_spline_s32_scale_a;
extern u32 model_spline_s32_scale_b;
extern const f32 lbl_8034BFD4;
extern const f32 lbl_8034BFD8;
extern const f32 lbl_8034BFDC;
extern const f32 lbl_8034BFE0;
extern const f32 lbl_8034BFE4;

void model_anim_spline_s32_keys(ModelAnimSplineS32KeysKey *keys, u32 index, u32 count, s32 *out) {
    ModelAnimSplineS32KeysKey *current;
    ModelAnimSplineS32KeysKey *next;
    ModelAnimSplineS32KeysKey *previous;
    ModelAnimSplineS32KeysKey *following;
    ModelAnimSplineS32KeysScale scales[2];
    s32 delta;
    f32 t;
    f32 t2;
    f32 t3;
    f32 previous_weight;
    f32 current_weight;
    f32 next_weight;
    f32 following_weight;

    scales[0].word = model_spline_s32_scale_a;
    scales[1].word = model_spline_s32_scale_b;
    previous = &keys[(index + count - 1) % count];
    next = &keys[(index + 1) % count];
    current = &keys[index];
    following = &keys[(index + 2) % count];
    scales[1].value = (f32)(next->time - current->time);
    delta = next->time;
    delta -= current->time;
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

    out[0] = (s32)(previous_weight * (f32)previous->x + current_weight * (f32)current->x +
                   next_weight * (f32)next->x + following_weight * (f32)following->x);
    out[1] = (s32)(previous_weight * (f32)previous->y + current_weight * (f32)current->y +
                   next_weight * (f32)next->y + following_weight * (f32)following->y);
    out[2] = (s32)(previous_weight * (f32)previous->z + current_weight * (f32)current->z +
                   next_weight * (f32)next->z + following_weight * (f32)following->z);
}
