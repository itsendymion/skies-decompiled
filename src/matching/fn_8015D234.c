typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8015D234Inner {
    u8 pad0[0x1c];
    float progress;
    u8 pad20[0x148];
    s16 state;
    u8 pad16A[0x52];
    void *resource;
} Fn8015D234Inner;

typedef struct Fn8015D234Outer {
    u32 flags;
    u8 pad4[4];
    Fn8015D234Inner *inner;
} Fn8015D234Outer;

typedef struct Fn8015D234Self {
    u8 pad0[0x1d8];
    Fn8015D234Outer *outer;
} Fn8015D234Self;

typedef struct Fn8015D234Arg {
    u8 pad0[0x1c];
    u32 duration;
} Fn8015D234Arg;

extern float lbl_8034AA40;
extern void actor_angle_deltas_discard(Fn8015D234Self *self);
extern void collision_list_unlink(void *resource);

int actor_fade_progress_down(Fn8015D234Self *self, Fn8015D234Arg *arg) {
    Fn8015D234Outer *outer = self->outer;
    Fn8015D234Inner *inner = outer->inner;
    float amount;
    float limit;

    if (arg->duration == 0) {
        inner->progress = -1.0f;
        outer->flags |= 8;
        collision_list_unlink(inner->resource);
        inner->resource = 0;
        return 0;
    }

    switch (inner->state) {
    case 0:
        actor_angle_deltas_discard(self);
        collision_list_unlink(inner->resource);
        inner->resource = 0;
        outer->flags |= 8;
        inner->state = 1;
    case 1:
        limit = -1.0f;
        amount = lbl_8034AA40 / arg->duration;
        inner->progress -= amount;
        if (inner->progress < limit) {
            inner->progress = limit;
            return 0;
        }
        break;
    default:
        break;
    }
    return 1;
}
