typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801E3D20State {
    u32 base;
    char pad_04[8];
    f32 value;
    u32 count;
    u32 pad_14;
    void *callback_data;
} Fn801E3D20State;

typedef struct Fn801E407CDescriptor {
    u32 base;
    u32 count;
    unsigned short selector;
    unsigned short flags;
} Fn801E407CDescriptor;

extern s32 anim_track_mode;
extern s32 lbl_8034774C;
extern Fn801E3D20State anim_track_state;
extern s32 anim_node_cursor_kind;
extern u32 *anim_kind4_node_cursor;
extern u32 *anim_kind3_node_cursor;
extern u32 *anim_kind2_node_cursor;
extern u32 *anim_kind1_node_cursor;

extern void render_matrix_multiply(s32 arg0, void *arg1);
extern u32 anim_track_selector;
extern u32 fn_8025A1A4(f32 value);

typedef struct Fn801E3DE0State {
    u32 base;
    u32 *table_a;
    u32 *table_b;
    f32 value;
} Fn801E3DE0State;

typedef struct Fn801E3DE0Entry {
    u32 value;
    char pad_04[0xC];
} Fn801E3DE0Entry;

typedef void (*Fn801E3DE0Callback)(Fn801E3DE0Entry *table, u32 index, u32 count,
                                   void *out);

extern Fn801E3DE0Callback model_rotation_interpolators;

typedef struct Fn801E3F34Entry {
    u32 value;
    char pad_04[0xC];
} Fn801E3F34Entry;

typedef void (*Fn801E3F34Callback)(Fn801E3F34Entry *table, u32 index, u32 count,
                                   void *out);

extern Fn801E3F34Callback model_position_interpolators;

void model_anim_advance_track_base(void) {
    switch (anim_track_mode) {
    case 1:
        anim_track_state.base += 8;
        break;
    case 2:
        anim_track_state.base += 0x10;
        break;
    case 3:
        anim_track_state.base += 0x18;
        break;
    case 4:
        anim_track_state.base += 0x20;
        break;
    }

    if (anim_track_state.callback_data != 0) {
        render_matrix_multiply(0, anim_track_state.callback_data);
    }
}

s32 model_anim_sample_selected_track(void *out, s32 callback_index) {
    u32 selector;
    Fn801E3DE0Entry *table;
    u32 count;
    u32 low;
    u32 high;
    u32 value;
    u32 midpoint;

    selector = anim_track_selector & 1;

    switch (anim_track_mode) {
    case 1: {
        Fn801E3DE0State *state = (Fn801E3DE0State *)&anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 4);
        break;
    }
    case 2: {
        Fn801E3DE0State *state = (Fn801E3DE0State *)&anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 8);
        break;
    }
    case 3: {
        Fn801E3DE0State *state = (Fn801E3DE0State *)&anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0xC);
        break;
    }
    case 4: {
        Fn801E3DE0State *state = (Fn801E3DE0State *)&anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0x10);
        break;
    }
    }

    low = 0;
    table = (Fn801E3DE0Entry *)((Fn801E3DE0State *)&anim_track_state)->table_a[selector];
    count = ((Fn801E3DE0State *)&anim_track_state)->table_b[selector];
    high = count;
    value = fn_8025A1A4(((Fn801E3DE0State *)&anim_track_state)->value);

    while (high - low > 1) {
        midpoint = (low + high) >> 1;
        if (value >= table[midpoint].value) {
            low = midpoint;
        } else {
            high = midpoint;
        }
    }

    if (table != 0) {
        (&model_rotation_interpolators)[callback_index](table, low, count, out);
        return 1;
    }
    return 0;
}

s32 model_anim_sample_first_track(void *out, s32 callback_index) {
    Fn801E3F34Entry *table;
    u32 count;
    u32 low;
    u32 high;
    u32 value;
    u32 midpoint;
    Fn801E3F34Entry *entry;

    switch (anim_track_mode) {
    case 1: {
        Fn801E3DE0State *state = (Fn801E3DE0State *)&anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 4);
        break;
    }
    case 2: {
        Fn801E3DE0State *state = (Fn801E3DE0State *)&anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 8);
        break;
    }
    case 3: {
        Fn801E3DE0State *state = (Fn801E3DE0State *)&anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0xC);
        break;
    }
    case 4: {
        Fn801E3DE0State *state = (Fn801E3DE0State *)&anim_track_state;
        u32 base = state->base;
        state->table_a = (u32 *)base;
        state->table_b = (u32 *)(base + 0x10);
        break;
    }
    }

    low = 0;
    table = (Fn801E3F34Entry *)((Fn801E3DE0State *)&anim_track_state)->table_a[0];
    count = ((Fn801E3DE0State *)&anim_track_state)->table_b[0];
    high = count;
    value = fn_8025A1A4(((Fn801E3DE0State *)&anim_track_state)->value);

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
        (&model_position_interpolators)[callback_index](table, low, count, out);
        return 1;
    }
    return 0;
}

void model_anim_begin_descriptor(Fn801E407CDescriptor *descriptor, f32 value) {
    u32 flags;

    if (descriptor != 0) {
        if (value >= descriptor->count) {
            return;
        }

        anim_track_mode = (unsigned short)(descriptor->flags & ~0xC0);
        flags = descriptor->flags & 0xC0;
        lbl_8034774C = ((-flags) & ~flags) >> 31;
        anim_track_selector = descriptor->selector;
        anim_track_state.base = descriptor->base;
        anim_track_state.count = descriptor->count;
    } else {
        anim_track_mode = 0;
        lbl_8034774C = 0;
        anim_track_selector = 0;
    }

    anim_track_state.value = value;
    anim_track_state.pad_14 = 0;
    anim_track_state.callback_data = 0;
}

s32 model_anim_component_has_data(Fn801E407CDescriptor *descriptor, s32 mask, s32 index) {
    if (descriptor != 0) {
        if ((descriptor->selector & mask) != 0) {
            switch (anim_node_cursor_kind) {
            case 1:
                if (anim_kind1_node_cursor[index] != 0) {
                    return 1;
                }
                break;
            case 2:
                if (anim_kind2_node_cursor[index] != 0) {
                    return 1;
                }
                break;
            case 3:
                if (anim_kind3_node_cursor[index] != 0) {
                    return 1;
                }
                break;
            case 4:
                if (anim_kind4_node_cursor[index] != 0) {
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}
