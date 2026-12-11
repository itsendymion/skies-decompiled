typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct MotionSamplerScaleChannelState {
    u32 base;
    u32 *table_a;
    u32 *table_b;
    f32 value;
} MotionSamplerScaleChannelState;

typedef struct MotionSamplerScaleChannelEntry {
    u32 value;
    char pad_04[0xC];
} MotionSamplerScaleChannelEntry;

typedef struct MotionSamplerScaleChannelVector {
    f32 x;
    f32 y;
    f32 z;
} MotionSamplerScaleChannelVector;

typedef void (*Fn80006DA0Callback)(MotionSamplerScaleChannelEntry *table, u32 index,
                                   u32 count, MotionSamplerScaleChannelVector *out);

extern u16 motion_channel_mask;
extern u16 motion_cursor_kind;
extern MotionSamplerScaleChannelState motion_sampler_state;
extern Fn80006DA0Callback motion_f32_interpolators;
extern const f32 lbl_80348038;

extern u32 fn_8025A1A4(f32 value);

s32 motion_sampler_scale_channel(MotionSamplerScaleChannelVector *out, s32 callback_index) {
    u32 selector;
    MotionSamplerScaleChannelEntry *table;
    u32 count;
    u32 low;
    u32 high;
    u32 value;
    u32 midpoint;

    selector = 0;
    if (motion_channel_mask & 1) {
        selector = 1;
    }
    if (motion_channel_mask & 2) {
        selector++;
    }

    switch (motion_cursor_kind) {
    case 1: {
        MotionSamplerScaleChannelState *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 4);
        break;
    }
    case 2: {
        MotionSamplerScaleChannelState *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 8);
        break;
    }
    case 3: {
        MotionSamplerScaleChannelState *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0xC);
        break;
    }
    case 4: {
        MotionSamplerScaleChannelState *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0x10);
        break;
    }
    }

    low = 0;
    table = (MotionSamplerScaleChannelEntry *)motion_sampler_state.table_a[selector];
    count = motion_sampler_state.table_b[selector];
    high = count;
    value = fn_8025A1A4(motion_sampler_state.value);

    while (high - low > 1) {
        midpoint = (low + high) >> 1;
        if (value >= table[midpoint].value) {
            low = midpoint;
        } else {
            high = midpoint;
        }
    }

    if (table != 0) {
        (&motion_f32_interpolators)[callback_index](table, low, count, out);
        return 1;
    }

    out->x = lbl_80348038;
    out->y = lbl_80348038;
    out->z = lbl_80348038;
    return 0;
}
