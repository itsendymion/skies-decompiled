typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn80006DA0State {
    u32 base;
    u32 *table_a;
    u32 *table_b;
    f32 value;
} Fn80006DA0State;

typedef struct Fn80006DA0Entry {
    u32 value;
    char pad_04[0xC];
} Fn80006DA0Entry;

typedef struct Fn80006DA0Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn80006DA0Vector;

typedef void (*Fn80006DA0Callback)(Fn80006DA0Entry *table, u32 index,
                                   u32 count, Fn80006DA0Vector *out);

extern u16 motion_channel_mask;
extern u16 motion_cursor_kind;
extern Fn80006DA0State motion_sampler_state;
extern Fn80006DA0Callback motion_f32_interpolators;
extern const f32 lbl_80348038;

extern u32 fn_8025A1A4(f32 value);

s32 motion_sampler_scale_channel(Fn80006DA0Vector *out, s32 callback_index) {
    u32 selector;
    Fn80006DA0Entry *table;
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
        Fn80006DA0State *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 4);
        break;
    }
    case 2: {
        Fn80006DA0State *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 8);
        break;
    }
    case 3: {
        Fn80006DA0State *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0xC);
        break;
    }
    case 4: {
        Fn80006DA0State *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0x10);
        break;
    }
    }

    low = 0;
    table = (Fn80006DA0Entry *)motion_sampler_state.table_a[selector];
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
