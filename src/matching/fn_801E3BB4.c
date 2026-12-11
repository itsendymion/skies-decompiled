typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ModelAnimSampleScaleState {
    u32 base;
    u32 *table_a;
    u32 *table_b;
    f32 value;
} ModelAnimSampleScaleState;

typedef struct ModelAnimSampleScaleEntry {
    u32 value;
    char pad_04[0xC];
} ModelAnimSampleScaleEntry;

typedef void (*Fn801E3BB4Callback)(ModelAnimSampleScaleEntry *table, u32 index, u32 count,
                                   void *out);

extern u32 anim_track_selector;
extern s32 anim_track_mode;
extern ModelAnimSampleScaleState anim_track_state;
extern Fn801E3BB4Callback model_position_interpolators;

extern u32 fn_8025A1A4(f32 value);

/*
 * Samples the scale animation track: picks the track slot after the
 * optional position/rotation tracks, binary-searches the key at the current
 * frame and dispatches the interval to interpolator model_position_interpolators[index].
 */
s32 model_anim_sample_scale(void *out, s32 callback_index) {
    u32 flags;
    u32 selector;
    ModelAnimSampleScaleEntry *table;
    u32 count;
    u32 low;
    u32 high;
    u32 value;
    u32 midpoint;
    ModelAnimSampleScaleEntry *entry;

    /* Slot = number of preceding optional tracks (flag bits 1 and 2). */
    selector = 0;
    flags = anim_track_selector;
    if (flags & 1) {
        selector = 1;
    }
    if (flags & 2) {
        selector++;
    }

    switch (anim_track_mode) {
    case 1: {
        ModelAnimSampleScaleState *state = &anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 4);
        break;
    }
    case 2: {
        ModelAnimSampleScaleState *state = &anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 8);
        break;
    }
    case 3: {
        ModelAnimSampleScaleState *state = &anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0xC);
        break;
    }
    case 4: {
        ModelAnimSampleScaleState *state = &anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0x10);
        break;
    }
    }

    low = 0;
    table = (ModelAnimSampleScaleEntry *)anim_track_state.table_a[selector];
    count = anim_track_state.table_b[selector];
    high = count;
    /* __cvt_fp2unsigned of the current frame. */
    value = fn_8025A1A4(anim_track_state.value);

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
        /* 0 = linear (model_anim_linear_f32_keys), 1 = Catmull-Rom (model_anim_spline_f32_keys). */
        (&model_position_interpolators)[callback_index](table, low, count, out);
        return 1;
    }
    return 0;
}
