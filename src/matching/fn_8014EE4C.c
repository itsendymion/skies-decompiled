typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipObjectStartRoutePlaybackCount {
    s32 pad_0;
    s32 count;
} ShipObjectStartRoutePlaybackCount;

typedef struct ShipObjectStartRoutePlaybackList {
    u32 count;
    void *items[];
} ShipObjectStartRoutePlaybackList;

typedef struct ShipObjectStartRoutePlaybackListOwner {
    char pad_00[0x1C];
    ShipObjectStartRoutePlaybackList *list;
} ShipObjectStartRoutePlaybackListOwner;

typedef struct ShipObjectStartRoutePlaybackInner {
    char pad_000[0xE8];
    ShipObjectStartRoutePlaybackCount *count;
    void *next_item;
    char pad_0F0[0xA0];
    f32 phase;
    char pad_194[0x34];
    ShipObjectStartRoutePlaybackListOwner *list_owner;
} ShipObjectStartRoutePlaybackInner;

typedef struct ShipObjectStartRoutePlaybackSelf {
    ShipObjectStartRoutePlaybackInner *inner;
    s32 timer;
    s32 index;
    char pad_0C[0x4];
    s32 target;
    f32 fallback;
    s32 wrap_phase;
} ShipObjectStartRoutePlaybackSelf;

extern void actor_switch_motion(s32 arg0, ShipObjectStartRoutePlaybackInner *arg1, f32 arg2);

/*
 * Starts route playback at a target entry unless a higher-priority
 * (timer) playback is still running; caches the following list item.
 */
void ship_object_start_route_playback(ShipObjectStartRoutePlaybackSelf *self, s32 target, s32 value, s32 wrap_phase, s32 timer) {
    ShipObjectStartRoutePlaybackInner *inner;
    ShipObjectStartRoutePlaybackList *list;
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
        list = (ShipObjectStartRoutePlaybackList *)((char *)list + 4);
        items = (void **)list;
        item = items[next];
        if (item != 0) {
            self->inner->next_item = item;
        }
    }
}
