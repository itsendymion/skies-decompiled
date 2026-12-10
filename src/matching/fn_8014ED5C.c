typedef int s32;
typedef float f32;

typedef struct Inner8014ED5C {
    char pad_000[0xE8];
    struct Count8014ED5C *count;
    char pad_0EC[0xA0];
    f32 phase;
    f32 value;
    s32 pad_194;
    s32 state;
} Inner8014ED5C;

typedef struct Count8014ED5C {
    s32 pad_0;
    s32 count;
} Count8014ED5C;

typedef struct Struct8014ED5C {
    Inner8014ED5C *inner;
    s32 timer;
    s32 index;
    char pad_0C[0x4];
    s32 target;
    f32 fallback;
    s32 wrap_phase;
} Struct8014ED5C;

extern void ship_object_start_route_playback(Struct8014ED5C *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/*
 * Per-frame route playback controller update: picks the playback rate,
 * and at the end of the entry wraps or stops, then restarts at index.
 */
void ship_object_step_route_playback(Struct8014ED5C *arg0, f32 arg1) {
    if (arg0->index == arg0->target) {
        arg0->inner->value = arg1;
    } else {
        arg0->inner->value = arg0->fallback;
    }

    /* end of the current entry reached */
    if (arg0->inner->state == 1) {
        arg0->timer = 0;
        if (arg0->wrap_phase != 0) {
            Inner8014ED5C *inner = arg0->inner;
            s32 phase = (s32)(100.0f * inner->phase);
            s32 span = (inner->count->count - 1) * 100;
            /* span is 0 when the entry has one key */
            phase = phase % span;
            inner->phase = (f32)phase / 100.0f;
        } else {
            arg0->inner->value = 0.0f;
        }

        if (arg0->index >= 0) {
            ship_object_start_route_playback(arg0, arg0->index, 1, 1, 10);
        }
    }
}
