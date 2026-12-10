typedef unsigned int u32;
typedef float f32;

typedef struct {
    u32 pad0[3];
    void **items;
    u32 *values;
    f32 scale;
    u32 pad18;
    u32 index;
    u32 pad20[2];
    void (*callback)(void *item, u32 value, void *arg, f32 scale);
} DispatchState;

extern DispatchState * motion_dispatch;

u32 motion_read_s32_angles(void *arg) {
    DispatchState *state = motion_dispatch;
    u32 index = state->index;
    void *item = state->items[index];

    if (item != 0) {
        state->callback(item, state->values[index], arg, state->scale);
        motion_dispatch->index++;
        return 1;
    }

    state->index = index + 1;
    return 0;
}
