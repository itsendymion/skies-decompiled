typedef unsigned int u32;
typedef float f32;

typedef struct {
    u32 pad0[3];
    void **items;
    u32 *values;
    f32 scale;
    u32 pad18;
    u32 index;
} DispatchState;

extern DispatchState * motion_dispatch;
extern void motion_s16_value_at(void *item, u32 value, void *arg, f32 scale);

u32 motion_read_s16_interpolated(void *arg) {
    DispatchState *state = motion_dispatch;
    u32 index = state->index;
    void *item = state->items[index];

    if (item != 0) {
        motion_s16_value_at(item, state->values[index], arg, state->scale);
        motion_dispatch->index++;
        return 1;
    }

    state->index = index + 1;
    return 0;
}
