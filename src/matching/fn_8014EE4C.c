typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8014EE4CCount {
    s32 pad_0;
    s32 count;
} Fn8014EE4CCount;

typedef struct Fn8014EE4CList {
    u32 count;
    void *items[];
} Fn8014EE4CList;

typedef struct Fn8014EE4CListOwner {
    char pad_00[0x1C];
    Fn8014EE4CList *list;
} Fn8014EE4CListOwner;

typedef struct Fn8014EE4CInner {
    char pad_000[0xE8];
    Fn8014EE4CCount *count;
    void *next_item;
    char pad_0F0[0xA0];
    f32 phase;
    char pad_194[0x34];
    Fn8014EE4CListOwner *list_owner;
} Fn8014EE4CInner;

typedef struct Fn8014EE4CSelf {
    Fn8014EE4CInner *inner;
    s32 timer;
    s32 index;
    char pad_0C[0x4];
    s32 target;
    f32 fallback;
    s32 wrap_phase;
} Fn8014EE4CSelf;

extern void actor_switch_motion(s32 arg0, Fn8014EE4CInner *arg1, f32 arg2);

/*
 * Starts route playback at a target entry unless a higher-priority
 * (timer) playback is still running; caches the following list item.
 */
void ship_object_start_route_playback(Fn8014EE4CSelf *self, s32 target, s32 value, s32 wrap_phase, s32 timer) {
    Fn8014EE4CInner *inner;
    Fn8014EE4CList *list;
    void **items;
    void *item;
    u32 next;
    f32 phase;
    f32 zero;

    zero = 0.0f;
    phase = self->inner->phase;
    /* phase here is the rate at +0x190: still playing */
    if (phase != zero && timer < self->timer) {
        return;
    }

    self->target = target;
    self->wrap_phase = wrap_phase;
    self->timer = timer;
    self->fallback = (f32)value;

    actor_switch_motion(target, self->inner, 1.0f);

    if (self->inner->count == 0) {
        self->target = -1;
    }

    inner = self->inner;
    list = inner->list_owner->list;
    inner->next_item = 0;

    next = target + 1;
    if (next < list->count) {
        list = (Fn8014EE4CList *)((char *)list + 4);
        items = (void **)list;
        item = items[next];
        if (item != 0) {
            self->inner->next_item = item;
        }
    }
}
