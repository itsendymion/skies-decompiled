typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct MotionSamplerRotationChannelState {
    u32 base;
    u32 *table_a;
    u32 *table_b;
    f32 value;
} MotionSamplerRotationChannelState;

typedef struct MotionSamplerRotationChannelEntry {
    u32 value;
    char pad_04[0xC];
} MotionSamplerRotationChannelEntry;

typedef void (*Fn80006F1CCallback)(MotionSamplerRotationChannelEntry *table, u32 index,
                                   u32 count, void *out);

extern MotionSamplerRotationChannelState motion_sampler_state;
extern u16 motion_channel_mask;
extern u16 motion_cursor_kind;
extern Fn80006F1CCallback motion_s32_interpolators;
extern u32 fn_8025A1A4(f32 value);

s32 motion_sampler_rotation_channel(void *out, s32 callback_index) {
    u32 selector;
    MotionSamplerRotationChannelEntry *table;
    u32 count;
    u32 low;
    u32 high;
    u32 value;
    u32 midpoint;

    selector = motion_channel_mask & 1;

    switch (motion_cursor_kind) {
    case 1: {
        MotionSamplerRotationChannelState *state = (MotionSamplerRotationChannelState *)&motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 4);
        break;
    }
    case 2: {
        MotionSamplerRotationChannelState *state = (MotionSamplerRotationChannelState *)&motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 8);
        break;
    }
    case 3: {
        MotionSamplerRotationChannelState *state = (MotionSamplerRotationChannelState *)&motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0xC);
        break;
    }
    case 4: {
        MotionSamplerRotationChannelState *state = (MotionSamplerRotationChannelState *)&motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0x10);
        break;
    }
    }

    low = 0;
    table = (MotionSamplerRotationChannelEntry *)((MotionSamplerRotationChannelState *)&motion_sampler_state)->table_a[selector];
    count = ((MotionSamplerRotationChannelState *)&motion_sampler_state)->table_b[selector];
    high = count;
    value = fn_8025A1A4(((MotionSamplerRotationChannelState *)&motion_sampler_state)->value);

    while (high - low > 1) {
        midpoint = (low + high) >> 1;
        if (value >= table[midpoint].value) {
            low = midpoint;
        } else {
            high = midpoint;
        }
    }

    if (table != 0) {
        (&motion_s32_interpolators)[callback_index](table, low, count, out);
        return 1;
    }

    ((u32 *)out)[0] = 0;
    ((u32 *)out)[1] = 0;
    ((u32 *)out)[2] = 0;
    return 0;
}
