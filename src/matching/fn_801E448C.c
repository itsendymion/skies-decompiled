typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801E448CKey {
    u32 time;
    s32 x;
    s32 y;
    s32 z;
} Fn801E448CKey;

typedef struct Fn801E448CState {
    u32 base;
    char pad_04[8];
    f32 frame;
} Fn801E448CState;

typedef union Fn801E448CScale {
    u32 word;
    f32 value;
} Fn801E448CScale;

extern Fn801E448CState anim_track_state;
extern u32 lbl_8034BFB8;
extern u32 lbl_8034BFBC;
extern const f32 lbl_8034BFD8;

void model_anim_linear_s32_keys(Fn801E448CKey *keys, u32 index, u32 count, s32 *out) {
    Fn801E448CKey *current;
    Fn801E448CKey *next;
    Fn801E448CScale scales[2];
    u32 next_index;
    u32 current_offset;
    s32 delta;
    f32 t;
    f32 inverse;

    scales[0].word = lbl_8034BFB8;
    scales[1].word = lbl_8034BFBC;
    next_index = index + 1;
    current_offset = index << 4;
    current = (Fn801E448CKey *)((char *)keys + current_offset);
    count = (u32)&keys[next_index % count];
    next = (Fn801E448CKey *)count;
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (anim_track_state.frame - (f32)current->time) /
        scales[delta > 0].value;
    inverse = lbl_8034BFD8 - t;

    out[0] = (s32)((f32)current->x * inverse + (f32)next->x * t);
    out[1] = (s32)((f32)current->y * inverse + (f32)next->y * t);
    out[2] = (s32)((f32)current->z * inverse + (f32)next->z * t);
}
