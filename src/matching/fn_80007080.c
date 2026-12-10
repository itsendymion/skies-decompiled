typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct Fn80007080State {
    u32 base;
    u32 *table_a;
    u32 *table_b;
    f32 value;
} Fn80007080State;

typedef struct Fn80007080Entry {
    u32 value;
    char pad_04[0xC];
} Fn80007080Entry;

typedef struct Fn80007080Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn80007080Vector;

typedef void (*Fn80007080Callback)(Fn80007080Entry *table, u32 index,
                                   u32 count, Fn80007080Vector *out);

extern u16 motion_cursor_kind;
extern Fn80007080State motion_sampler_state;
extern Fn80007080Callback motion_f32_interpolators;
extern const f32 lbl_80348058;

extern u32 fn_8025A1A4(f32 value);

s32 motion_sampler_position_channel(Fn80007080Vector *out, s32 callback_index) {
    Fn80007080Entry *table;
    u32 count;
    u32 low;
    u32 high;
    u32 value;
    u32 midpoint;
    Fn80007080Entry *entry;

    switch (motion_cursor_kind) {
    case 1: {
        Fn80007080State *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 4);
        break;
    }
    case 2: {
        Fn80007080State *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 8);
        break;
    }
    case 3: {
        Fn80007080State *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0xC);
        break;
    }
    case 4: {
        Fn80007080State *state = &motion_sampler_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0x10);
        break;
    }
    }

    low = 0;
    table = (Fn80007080Entry *)motion_sampler_state.table_a[0];
    count = motion_sampler_state.table_b[0];
    high = count;
    value = fn_8025A1A4(motion_sampler_state.value);

    while (high - low > 1) {
        entry = &table[(low + high) >> 1];
        midpoint = (low + high) >> 1;
        if (value >= entry->value) {
            low = midpoint;
        } else {
            high = midpoint;
        }
    }

    if (table != 0) {
        (&motion_f32_interpolators)[callback_index](table, low, count, out);
        return 1;
    }

    out->x = lbl_80348058;
    out->y = lbl_80348058;
    out->z = lbl_80348058;
    return 0;
}
