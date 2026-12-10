typedef signed short s16;

typedef struct {
    char pad0[0x10];
    s16 state_10;
} StateRecord;

typedef struct {
    char pad0[0x4c];
    StateRecord *state;
} Inner;

typedef struct {
    char pad0[0x24];
    Inner *inner;
} Outer;

/* Returns 0 when the actor state halfword +0x10 is 0x10, 0x17 or 0x1D, else 1. */
int battle_actor_state_not_10_17_1d(Outer *obj) {
    s16 state = obj->inner->state->state_10;

    switch (state) {
    case 0x10:
    case 0x17:
    case 0x1d:
        return 0;
    default:
        return 1;
    }
}
