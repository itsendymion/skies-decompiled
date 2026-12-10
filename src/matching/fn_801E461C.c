typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801E461CState {
    u32 base;
    char pad_04[8];
    f32 value;
} Fn801E461CState;

typedef struct Fn801E461CKey {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} Fn801E461CKey;

typedef union Fn801E461CScale {
    u32 word;
    f32 value;
} Fn801E461CScale;

extern Fn801E461CState anim_track_state;
extern u32 lbl_8034BFB0;
extern u32 lbl_8034BFB4;
extern const f32 lbl_8034BFD8;

void model_anim_linear_f32_keys(Fn801E461CKey *keys, u32 index, u32 count, f32 *out) {
    Fn801E461CKey *current;
    Fn801E461CKey *next;
    Fn801E461CScale scales[2];
    u32 next_index;
    u32 current_offset;
    s32 delta;
    f32 t;
    f32 inverse;

    scales[0].word = lbl_8034BFB0;
    scales[1].word = lbl_8034BFB4;
    next_index = index + 1;
    current_offset = index << 4;
    current = (Fn801E461CKey *)((char *)keys + current_offset);
    count = (u32)&keys[next_index % count];
    next = (Fn801E461CKey *)count;
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (anim_track_state.value - (f32)current->time) /
        scales[delta > 0].value;
    inverse = lbl_8034BFD8 - t;

    out[0] = current->x * inverse + next->x * t;
    out[1] = current->y * inverse + next->y * t;
    out[2] = current->z * inverse + next->z * t;
}
