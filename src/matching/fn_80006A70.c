typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80006A70Key {
    u32 time;
    s32 x;
    s32 y;
    s32 z;
} Fn80006A70Key;

typedef struct Fn80006A70State {
    u32 base;
    char pad_04[8];
    f32 frame;
} Fn80006A70State;

typedef union Fn80006A70Scale {
    u32 word;
    f32 value;
} Fn80006A70Scale;

extern Fn80006A70State motion_sampler_state;
extern u32 lbl_80348018;
extern u32 lbl_8034801C;
extern const f32 lbl_80348038;

void motion_keys_linear_s32(Fn80006A70Key *keys, u32 index, u32 count, s32 *out) {
    Fn80006A70Key *current;
    Fn80006A70Key *next;
    Fn80006A70Scale scales[2];
    u32 next_index;
    u32 current_offset;
    s32 delta;
    f32 t;
    f32 inverse;

    scales[0].word = lbl_80348018;
    scales[1].word = lbl_8034801C;
    next_index = index + 1;
    current_offset = index << 4;
    current = (Fn80006A70Key *)((char *)keys + current_offset);
    count = (u32)&keys[next_index % count];
    next = (Fn80006A70Key *)count;
    delta = next->time - current->time;
    scales[1].value = (f32)(u32)delta;
    t = (motion_sampler_state.frame - (f32)current->time) /
        scales[delta > 0].value;
    inverse = lbl_80348038 - t;

    out[0] = (s32)((f32)current->x * inverse + (f32)next->x * t);
    out[1] = (s32)((f32)current->y * inverse + (f32)next->y * t);
    out[2] = (s32)((f32)current->z * inverse + (f32)next->z * t);
}
